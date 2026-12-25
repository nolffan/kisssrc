// BossNode.cpp -- CBossNode and CBossNodeMgr, the points that a flying boss moves between.
//
// object.lto 0x10007900 to 0x10008ab0. The names are ours, but for the names
// of the classes and of the properties.

#include <stdio.h>
#include "BossNode.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "Rotation.h"
#include "Trace.h"


BEGIN_CLASS(CBossNode)
	ADD_REALPROP_FLAG(MaxLinkDist, 1024.0f, 0)
	ADD_STRINGPROP_FLAG(DontLink1, "", 0)
	ADD_STRINGPROP_FLAG(DontLink2, "", 0)
	ADD_STRINGPROP_FLAG(DontLink3, "", 0)
	ADD_STRINGPROP_FLAG(DontLink4, "", 0)
	ADD_STRINGPROP_FLAG(LinkOnRemove1, "", 0)
	ADD_STRINGPROP_FLAG(LinkOnRemove2, "", 0)
	ADD_STRINGPROP_FLAG(LinkOnRemove3, "", 0)
	ADD_STRINGPROP_FLAG(LinkOnRemove4, "", 0)
END_CLASS_DEFAULT_FLAGS(CBossNode, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)

BEGIN_CLASS(CBossNodeMgr)
END_CLASS_DEFAULT_FLAGS(CBossNodeMgr, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)


BossNodeMgrList		g_BossNodeMgrs;


CBossNodeMgr::CBossNodeMgr(DBYTE nType) : CBaseClass(nType)
{
	m_nNodes = 0;
	m_nCurNode = 0;
	memset(m_Nodes, 0, MAX_BOSSNODES * sizeof(CBossNode*));		// one half of the array
}


CBossNodeMgr::~CBossNodeMgr()
{
}


void CBossNodeMgr::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	*pCreate->m_pFlags = 0;
}


void CBossNodeMgr::InitialUpdate(int nType)
{
	if(g_BossNodeMgrs.m_nMgrs < MAX_BOSSNODEMGRS)
	{
		g_BossNodeMgrs.m_pMgrs[g_BossNodeMgrs.m_nMgrs++] = this;
	}
}


CBossNode* CBossNodeMgr::FindNearest(DVector *pPos, float fMaxDist)
{
	float fNearest = fMaxDist * fMaxDist + 1.0f;
	CBossNode *pNearest = 0;

	for(int i=0; i < m_nNodes; i++)
	{
		CBossNode *pNode = m_Nodes[i].m_pNode;
		if(pNode)
		{
			DVector vNode;
			g_pServerDE->GetObjectPos(pNode->m_hObject, &vNode);
			float fDist = VEC_DISTSQR(*pPos, vNode);
			if(fDist < fNearest)
			{
				fNearest = fDist;
				pNearest = pNode;
			}
		}
	}
	return pNearest;
}


CBossNode* CBossNodeMgr::FindNextNode(DVector *pPos, DVector *pTarget)
{
	CBossNode *pCur = FindNearest(pPos, 99999.0f);
	CBossNode *pNearest = 0;
	float fNearest = 9999999.0f;

	for(int i=0; i < pCur->m_nLinks; i++)
	{
		CBossNode *pNode = pCur->m_Links[i];
		DVector vNode;
		g_pServerDE->GetObjectPos(pNode->m_hObject, &vNode);
		DVector vDiff;
		VEC_SUB(vDiff, *pTarget, vNode);
		float fDist = VEC_MAGSQR(vDiff);
		if(fDist < fNearest)
		{
			fNearest = fDist;
			pNearest = pNode;
		}
	}
	return pNearest;
}


CBossNode* CBossNodeMgr::FindFarthest(DVector *pPos, float fMaxDist)
{
	float fMaxSqr = fMaxDist * fMaxDist;
	float fFarthest = 0.0f;
	CBossNode *pFarthest = 0;

	for(int i=0; i < m_nNodes; i++)
	{
		CBossNode *pNode = m_Nodes[i].m_pNode;
		if(pNode)
		{
			DVector vNode;
			g_pServerDE->GetObjectPos(pNode->m_hObject, &vNode);
			float fDist = VEC_DISTSQR(*pPos, vNode);
			if(fDist > fFarthest && fDist < fMaxSqr)
			{
				fFarthest = fDist;
				pFarthest = pNode;
			}
		}
	}
	return pFarthest;
}


CBossNode* CBossNodeMgr::FindByName(char *pName)
{
	for(int i=0; i < m_nNodes; i++)
	{
		CBossNode *pNode = m_Nodes[i].m_pNode;
		if(pNode)
		{
			char *pNodeName = g_pServerDE->GetObjectName(pNode->m_hObject);
			if(pNodeName && stricmp(pNodeName, pName) == 0)
				return pNode;
		}
	}
	return 0;
}


CBossNode::CBossNode(DBYTE nType) : CBaseClass(nType)
{
	m_nLinks = 0;
	m_nStep = 0;
	m_nDontLinks = 0;
	m_fMaxLinkDistSqr = 1024.0f*1024.0f;
	for(int i=0; i < MAX_BOSSNODENAMES; i++)
		m_DontLink[i][0] = 0;
	m_nMgr = 0;
	m_pMgr = 0;
}


CBossNode::~CBossNode()
{
}


void CBossNode::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	*pCreate->m_pFlags = 0;

	PropReader props;
	if(nType == 1)
	{
		float fVal;
		char *pVal;
		char name[16];
		int i;

		props.GetFloat(&fVal, "MaxLinkDist");
		m_fMaxLinkDist = fVal;
		m_fMaxLinkDistSqr = fVal * fVal;

		m_nDontLinks = 0;
		for(i=1; i <= MAX_BOSSNODENAMES; i++)
		{
			_snprintf(name, 15, "DontLink%i", i);
			props.GetString(&pVal, name);
			if(pVal && pVal[0])
				strcpy(m_DontLink[m_nDontLinks++], pVal);
		}

		m_nLinkOnRemoves = 0;
		for(i=1; i <= MAX_BOSSNODENAMES; i++)
		{
			_snprintf(name, 15, "LinkOnRemove%i", i);
			props.GetString(&pVal, name);
			if(pVal && pVal[0])
				strcpy(m_LinkOnRemove[m_nLinkOnRemoves++], pVal);
		}
	}
}


void CBossNode::InitialUpdate(int nType)
{
	m_nStep = 0;
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


static inline void FindRef(char *pName, SafeRef &hRef)
{
	if(pName && pName[0])
	{
		ObjectFinder finder;
		finder.m_hObject = 0;
		finder.Find(pName);
		hRef.Set(finder.m_hObject);
	}
	else
		hRef.Clear();
}


void CBossNode::Update()
{
	if(m_nStep == 0)
	{
		m_pMgr = g_BossNodeMgrs.m_pMgrs[m_nMgr];
		for(int i=0; i < MAX_BOSSNODENAMES; i++)
			FindRef(m_LinkOnRemove[i], m_hLinkOnRemove[i]);

		if(m_pMgr && !IsBlocked())
			m_pMgr->AddNode(this);
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	}
	else if(m_nStep == 1)
	{
		if(!IsBlocked())
		{
			LinkNodes();
			g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
		}
		else
			g_pServerDE->SetNextUpdate(m_hObject, 0.05f);
	}
	else
	{
		if(!IsBlocked())
		{
			m_pMgr->AddNode(this);
			LinkNodes();
			for(int i=0; i < m_nLinks; i++)
				m_Links[i]->LinkNodes();
			m_nLinkOnRemoves = 0;
			g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
		}
		else
			g_pServerDE->SetNextUpdate(m_hObject, 0.05f);
	}
	m_nStep++;
}


void CBossNode::LinkNodes()
{
	if(m_pMgr)
	{
		DVector vPos, vNode;

		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		m_nLinks = 0;
		CBossNode *pNode = m_pMgr->GetFirst();
		while(pNode)
		{
			if(pNode->m_hObject != m_hObject)
			{
				g_pServerDE->GetObjectPos(pNode->m_hObject, &vNode);
				DVector vDiff;
				VEC_SUB(vDiff, vNode, vPos);
				if(VEC_MAGSQR(vDiff) <= m_fMaxLinkDistSqr)
				{
					char *pName = g_pServerDE->GetObjectName(pNode->m_hObject);
					if(!IsDontLink(pName) && !pNode->IsBlocked())
					{
						TraceInfo trace;
						trace.Trace(vPos, vNode, IGNORE_NONSOLID | INTERSECT_HPOLY, TraceFilterWorld, m_hObject, 0x6003);
						if(trace.m_fFraction == 1.0f)
						{
							if(m_nLinks < MAX_BOSSNODELINKS)
							{
								m_Links[m_nLinks] = pNode;
								m_nLinks++;
							}
							else
								PrintAll("Cound not link %s to %s.", g_pServerDE->GetObjectName(m_hObject),
									g_pServerDE->GetObjectName(pNode->m_hObject));
						}
					}
				}
			}
			pNode = m_pMgr->GetNext();
		}
		m_pMgr->SetLinked(this, true);
	}
}


void CBossNodeMgr::SetLinked(CBossNode *pNode, bool bLinked)
{
	for(int i=0; i < m_nNodes; i++)
	{
		if(m_Nodes[i].m_pNode == pNode)
		{
			m_Nodes[i].m_bLinked = bLinked;
			return;
		}
	}
}


bool CBossNode::IsBlocked()
{
	for(int i=0; i < MAX_BOSSNODENAMES; i++)
	{
		if(m_hLinkOnRemove[i].m_hObject)
			return true;
	}
	return false;
}


void CBossNode::SetMgr(int nMgr)
{
	if(nMgr >= 0 && nMgr < MAX_BOSSNODEMGRS)
		m_nMgr = nMgr;
}


CBossNode* CBossNode::GetRandomLink()
{
	if(!m_nLinks)
		return 0;
	return m_Links[RandomInt(m_nLinks - 1)];
}


void ClearBossNodeMgrs()
{
	g_BossNodeMgrs.Clear();
}
