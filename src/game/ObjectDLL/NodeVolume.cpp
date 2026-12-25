// NodeVolume.cpp -- CNodeVolume, a part of the level in the net of paths.
//
// object.lto 0x10094ce0 to 0x10095c00.

#include <math.h>
#include "NodeGraph.h"
#include "NodeLink.h"
#include "NodeVolume.h"
#include "ObjectCreate.h"
#include "Print.h"

#define MAX_CONTAINERS	32

bool	g_Unknown101587e4;

BEGIN_CLASS(CNodeVolume)
	ADD_STRINGPROP(NodeLink0, "")
	ADD_STRINGPROP(NodeLink1, "")
	ADD_STRINGPROP(NodeLink2, "")
	ADD_STRINGPROP(NodeLink3, "")
	ADD_STRINGPROP(NodeLink4, "")
	ADD_STRINGPROP(NodeLink5, "")
	ADD_STRINGPROP(NodeLink6, "")
	ADD_STRINGPROP(NodeLink7, "")
END_CLASS_DEFAULT(CNodeVolume, CBaseClass, NULL, NULL)

IMPLEMENT_FROMHANDLE(CNodeVolume)


CNodeVolume::CNodeVolume(DBYTE nType) : CBaseClass(nType)
{
	m_pNode = 0;
	m_pPaths = 0;
	for(int i=0; i < NODE_LINKS; i++)
		m_pLinks[i] = 0;
	m_nLinks = 0;
	m_nIndex = 0;
	m_nStep = 0;
}


CNodeVolume::~CNodeVolume()
{
	if(m_pNode)
		delete m_pNode;
	m_pNode = 0;
	if(m_pPaths)
		delete[] m_pPaths;
	m_pPaths = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CNodeVolume::PreCreate   [0x10095000]
// ----------------------------------------------------------------------- //

void CNodeVolume::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->m_pStruct->m_ObjectType = OT_CONTAINER;
	strncpy(pCreate->m_pFilename, pCreate->m_pName, MAX_CS_FILENAME_LEN);
	pCreate->m_pFilename[MAX_CS_FILENAME_LEN] = 0;
	pCreate->SetSkinName("");
	*pCreate->m_pFlags |= FLAG_GOTHRUWORLD | FLAG_BOXPHYSICS;
	*pCreate->m_pContainerCode = 0x24;
	g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
	g_Unknown101587e4 = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CNodeVolume::InitialUpdate   [0x100950b0]
// ----------------------------------------------------------------------- //

void CNodeVolume::InitialUpdate(int nType)
{
	m_pNode = new GraphNode;
	m_nIndex = g_pNodeGraph->Add(m_pNode);
	if(m_nIndex < 0)
	{
		PrintAll("Could not add %s to NodeGraph.", g_pServerDE->GetObjectName(m_hObject));
		if(m_pNode)
		{
			delete m_pNode;
			m_pNode = 0;
		}
	}
	GetBox(&m_vMin, &m_vMax);
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CNodeVolume::Update   [0x10095210]
//
//	PURPOSE:	Finds the links, then the paths. Each step uses one update.
// ----------------------------------------------------------------------- //

void CNodeVolume::Update()
{
	m_nStep++;
	if(m_nStep == 1)
	{
		FindLinks();
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	}
	else if(m_nStep == 2)
	{
		g_pNodeGraph->BuildPaths(m_nIndex, &m_pPaths);
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	}
	else if(m_nStep == 3)
	{
		g_pNodeGraph->Clear();
		delete m_pNode;
		m_pNode = 0;
		g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
		g_Unknown101587e4 = true;
	}
}


bool CNodeVolume::HasLink(ObjectList *pList, char *pName)
{
	if(pName && pName[0])
	{
		for(ObjectLink *pLink=pList->m_pFirstLink; pLink; pLink=pLink->m_pNext)
		{
			CNodeLink *pNodeLink = CNodeLink::Get(pLink->m_hObject);
			if(pNodeLink)
			{
				if(!stricmp(g_pServerDE->GetObjectName(pNodeLink->m_hObject), pName))
					return true;
			}
		}
	}
	return false;
}


// The caller must release the list.
static ObjectList* FindObjectsOfClass(HCLASS hClass)		// 0x10095350
{
	ObjectList *pList = g_pServerDE->CreateObjectList();
	HOBJECT hObject = g_pServerDE->GetNextObject(0);

	while(hObject)
	{
		if(hClass == g_pServerDE->GetObjectClass(hObject))
			g_pServerDE->AddObjectToList(pList, hObject);
		hObject = g_pServerDE->GetNextObject(hObject);
	}
	return pList;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CNodeVolume::FindLinks   [0x100953c0]
//
//	PURPOSE:	Finds the links in this volume and the volumes at their other ends.
//				Retail does not release the list of the links.
// ----------------------------------------------------------------------- //

bool CNodeVolume::FindLinks()
{
	HOBJECT hContainers[MAX_CONTAINERS];
	HOBJECT hStart[NODE_LINKS], hEnd[NODE_LINKS], hVolume[NODE_LINKS];
	CNodeLink *pStart[NODE_LINKS], *pEnd[NODE_LINKS];
	DVector vPos;
	int i, j, nCount;

	char *pName = g_pServerDE->GetObjectName(m_hObject);
	ObjectList *pList = FindObjectsOfClass(g_pServerDE->GetClass("CNodeLink"));
	if(!pList)
	{
		PrintAll("Could not find any CNodeLinks for CNodeVolume %s.", pName);
		return false;
	}

	ObjectLink *pLink = pList->m_pFirstLink;
	if(!pLink)
	{
		PrintAll("Could not find any CNodeLinks for CNodeVolume %s.", pName);
		g_pServerDE->RelinquishList(pList);
		return false;
	}

	// The links that are in this volume.
	m_nLinks = 0;
	while(pLink && m_nLinks <= NODE_LINKS)
	{
		g_pServerDE->GetObjectPos(pLink->m_hObject, &vPos);
		nCount = g_pServerDE->GetPointContainers(&vPos, hContainers, MAX_CONTAINERS);
		if(nCount)
		{
			for(i=0; i < nCount; i++)
			{
				if(hContainers[i] != m_hObject)
					continue;

				CNodeLink *pNodeLink = CNodeLink::Get(pLink->m_hObject);
				if(pNodeLink && pNodeLink->m_NodeLink && pNodeLink->m_NodeLink[0])
				{
					if(HasLink(pList, pNodeLink->m_NodeLink))
					{
						if(m_nLinks >= NODE_LINKS)
						{
							PrintAll("Error: CNodeLink %s has too many links!", pNodeLink->m_NodeLink);
							goto Done;
						}
						hStart[m_nLinks] = pLink->m_hObject;
						pStart[m_nLinks] = CNodeLink::Get(pLink->m_hObject);
						m_nLinks++;
						if(!pStart[m_nLinks-1])
							PrintAll("Error: found something named %s that is not a CNodeLink!", g_pServerDE->GetObjectName(pLink->m_hObject));
						break;
					}
					else
						PrintAll("Link %s has an invalid NodeLink name.", g_pServerDE->GetObjectName(pNodeLink->m_hObject));
				}
			}
		}
		else
			PrintAll("CNodeLink %s does not have a CNodeVolume.", g_pServerDE->GetObjectName(pLink->m_hObject));
		pLink = pLink->m_pNext;
	}

Done:
	// The other end of each link.
	int nEnds = 0;
	for(i=0; i < NODE_LINKS; i++)
		hEnd[i] = 0;
	for(i=0; i < m_nLinks; i++)
	{
		bool bFound = false;
		for(pLink=pList->m_pFirstLink; pLink; pLink=pLink->m_pNext)
		{
			CNodeLink *pNodeLink = CNodeLink::Get(pLink->m_hObject);
			if(!pNodeLink)
				PrintAll("Error: found something named %s that is not a CNodeLink!", g_pServerDE->GetObjectName(pLink->m_hObject));
			else if(!stricmp(pStart[i]->m_NodeLink, g_pServerDE->GetObjectName(pNodeLink->m_hObject)))
			{
				nEnds++;
				hEnd[i] = pLink->m_hObject;
				pEnd[i] = pNodeLink;
				bFound = true;
			}
		}
		if(!bFound)
			PrintAll("Count not find EndPoint %s for CNodeLink %s", pStart[i]->m_NodeLink, g_pServerDE->GetObjectName(pStart[i]->m_hObject));
	}
	if(m_nLinks != nEnds)
	{
		PrintAll("Error:  Number of link start points for %s does not match number of link end points!", g_pServerDE->GetObjectName(m_hObject));
		return false;
	}

	// The volume of each end.
	HCLASS hClass = g_pServerDE->GetClass("CNodeVolume");
	for(i=0; i < NODE_LINKS; i++)
		hVolume[i] = 0;
	int nVolumes = 0;
	for(i=0; i < m_nLinks; i++)
	{
		HOBJECT hObject = hEnd[i];
		if(!hObject)
			continue;

		g_pServerDE->GetObjectPos(hObject, &vPos);
		int nFound = 0;
		nCount = g_pServerDE->GetPointContainers(&vPos, hContainers, MAX_CONTAINERS);
		for(j=0; j < nCount; j++)
		{
			if(g_pServerDE->IsKindOf(hClass, g_pServerDE->GetObjectClass(hContainers[j])) == DTRUE)
			{
				if(nFound > 0)
					PrintAll("CNodeLink %s (EndPoint from %s) is in multiple volumes! Can't tell which to link to!",
						g_pServerDE->GetObjectName(hObject), g_pServerDE->GetObjectName(hStart[i]));
				else
				{
					hVolume[nVolumes] = hContainers[j];
					nVolumes++;
					nFound++;
				}
			}
		}
		if(!nCount || !nFound)
		{
			PrintAll("CNodeLink %s (EndPoint from %s) does not have a CNodeVolume.",
				g_pServerDE->GetObjectName(hObject), g_pServerDE->GetObjectName(hStart[i]));
			hStart[i] = 0;
			hEnd[i] = 0;
			pEnd[i] = 0;
		}
	}

	int nLinks = 0;
	for(i=0; i < m_nLinks; i++)
	{
		if(hVolume[i] && hStart[i] && hEnd[i])
		{
			m_pLinks[nLinks] = CNodeVolume::Get(hVolume[i]);
			g_pServerDE->GetObjectPos(hStart[i], &vPos);
			m_vStart[nLinks] = vPos;
			g_pServerDE->GetObjectPos(hEnd[i], &vPos);
			m_vEnd[nLinks] = vPos;
			m_fDist[nLinks] = VEC_DIST(m_vEnd[nLinks], m_vStart[nLinks]);
			nLinks++;
		}
	}
	for(i=0; i < m_nLinks; i++)
	{
		if(hVolume[i] && hStart[i] && hEnd[i])
			m_pNode->AddLink(CNodeVolume::Get(hVolume[i])->m_nIndex, m_fDist[i]);
	}
	m_nLinks = nVolumes;
	return true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CNodeVolume::GetBox   [0x10095a10]
//
//	PURPOSE:	Finds the box of the polygons.
// ----------------------------------------------------------------------- //

bool CNodeVolume::GetBox(DVector *pMin, DVector *pMax)
{
	DVector vMin, vMax;
	PolyVertexInfo vertex;
	DDWORD nPolies, nVerts;

	VEC_SET(vMin, 1000000.0f, 1000000.0f, 1000000.0f);
	VEC_SET(vMax, -1000000.0f, -1000000.0f, -1000000.0f);
	if(!g_pServerDE->GetWorldModelNumPolies(m_hObject, &nPolies))
		return false;

	for(int i=0; i < (int)nPolies; i++)
	{
		if(!g_pServerDE->GetWorldModelNumVerts(m_hObject, i, &nVerts))
			return false;

		for(int j=0; j < (int)nVerts; j++)
		{
			g_pServerDE->GetWorldModelVertex(m_hObject, i, j, &vertex);
			if(vertex.m_Pos.x > vMax.x)
				vMax.x = vertex.m_Pos.x;
			if(vertex.m_Pos.x < vMin.x)
				vMin.x = vertex.m_Pos.x;
			if(vertex.m_Pos.y > vMax.y)
				vMax.y = vertex.m_Pos.y;
			if(vertex.m_Pos.y < vMin.y)
				vMin.y = vertex.m_Pos.y;
			if(vertex.m_Pos.z > vMax.z)
				vMax.z = vertex.m_Pos.z;
			if(vertex.m_Pos.z < vMin.z)
				vMin.z = vertex.m_Pos.z;
		}
	}
	*pMin = vMin;
	*pMax = vMax;
	return true;
}


void CNodeVolume::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}
