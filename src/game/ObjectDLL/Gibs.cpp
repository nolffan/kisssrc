// Gibs.cpp -- blood, and the parts that come off a body.
//
// object.lto 0x100d82c0 to 0x100d9980. The names are ours.

#include <math.h>
#include "Gibs.h"
#include "Gib.h"
#include "ModelMgr.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "IndexFile.h"
#include "CacheList.h"
#include "Random.h"
#include "Print.h"
#include "../Shared/MsgIds.h"

#define NUM_GIBS			4

#define GIB_LIFETIME		3.0f

#define SPLIT_RADIUS		32.0f		// a node that is so near to the shot can come off
#define SPLIT_LENGTH		256.0f
#define SPLIT_DISTANCE		128.0f

static char	*s_GibModels[NUM_GIBS] =
{
	"models/gibs/generic_gib1.abc",
	"models/gibs/generic_gib2.abc",
	"models/gibs/generic_gib3.abc",
	"models/gibs/generic_gib4.abc",
};

static char	*s_GibSkins[NUM_GIBS] =
{
	"skins/creatures/gas_gibs.dtx",
	"skins/creatures/gas_gibs.dtx",
	"skins/creatures/gas_gibs.dtx",
	"skins/creatures/gas_gibs.dtx",
};

char	*g_SplatSprites[NUM_SPLATS] =
{
	"sprites/surface/Splat1.spr",
	"sprites/surface/Splat2.spr",
	"sprites/surface/Splat3.spr",
	"sprites/surface/Splat4.spr",
	"sprites/surface/Splat5.spr",
};

char	*g_GreenSplatSprites[NUM_GREENSPLATS] =
{
	"sprites/surface/GreenSplat1.spr",
	"sprites/surface/GreenSplat2.spr",
	"sprites/surface/GreenSplat3.spr",
	"sprites/surface/GreenSplat4.spr",
};


static void		SendLimbOff(GibNode *pNode, HOBJECT hObject, int nBlood);		// 0x100d82c0
static void		SendLimbGone(GibNode *pNode, HOBJECT hObject, int nBlood);		// 0x100d84b0
static void		SendBlood(DVector *pPos, DVector *pDir, DVector *pVel, int nBlood);	// 0x100d85c0
static int		BreakChildren(HOBJECT hObject, GibInfo *pInfo, GibNode *pNode, DamageInfo *pDamage, DVector *pVel,
					int nBlood, OwnerPtrList<GibNode> *pList, int nMax, int *pnGibs);	// 0x100d86a0
static int		RemoveChildren(HOBJECT hObject, GibInfo *pInfo, GibNode *pNode, DamageInfo *pDamage, DVector *pVel,
					bool bNoBlood, int nBlood, OwnerPtrList<GibNode> *pList, int nMax, int *pnGibs);	// 0x100d8880
static int		ThrowNode(HOBJECT hObject, GibInfo *pInfo, GibNode *pNode, DamageInfo *pDamage, DVector *pVel,
					int nBlood, int nMax, int *pnGibs);							// 0x100d8aa0


// The velocity of a part: away from the shot, and up.
inline void GetGibVel(DVector *pVel, DamageInfo *pDamage)
{
	pVel->x = pDamage->m_vDir.x * Random(150.0f, 350.0f);
	pVel->y = pDamage->m_vDir.y * Random(150.0f, 350.0f);
	pVel->z = pDamage->m_vDir.z * Random(150.0f, 350.0f);
	pVel->y += Random(150.0f, 250.0f);
}


// The part flies away from the shot.
inline void ThrowPart(HOBJECT hObject, GibNode *pNode, DamageInfo *pDamage, int nBlood)
{
	if(pNode->m_pModel)
	{
		DVector vPos, vVel;
		DRotation rRot;

		g_pServerDE->GetModelNodeTransform(hObject, pNode->m_pName, &vPos, &rRot);
		GetGibVel(&vVel, pDamage);
		SpawnGib(pNode->m_pModel, pNode->m_pSkin, hObject, &vPos, &vVel, &rRot, 1.0f, 0, GIB_LIFETIME, nBlood, true);
	}
}


// The same, but the velocity of the body is added. It is only for a node with a model.
inline void ThrowPart(HOBJECT hObject, GibNode *pNode, DamageInfo *pDamage, DVector *pVel, int nBlood)
{
	DVector vPos, vVel;
	DRotation rRot;

	g_pServerDE->GetModelNodeTransform(hObject, pNode->m_pName, &vPos, &rRot);
	GetGibVel(&vVel, pDamage);
	VEC_ADD(vVel, vVel, *pVel);
	SpawnGib(pNode->m_pModel, pNode->m_pSkin, hObject, &vPos, &vVel, &rRot, 1.0f, 0, GIB_LIFETIME, nBlood, true);
}


// The clients show blood where the node was.
static void SendLimbOff(GibNode *pNode, HOBJECT hObject, int nBlood)
{
	int nNode, nParent;
	nNode = nParent = -1;
	for(DBYTE i=0; i < g_pNodeIndices->m_nNames; i++)
	{
		if(stricmp(g_pNodeIndices->m_ppNames[i], pNode->m_pName) == 0)
		{
			nNode = i;
			break;
		}
	}

	if(pNode->m_pParent && !pNode->m_bFixed && pNode->m_bWhenAlive == true)
	{
		for(DBYTE i=0; g_pNodeIndices->m_ppNames[i]; i++)
		{
			if(i >= g_pNodeIndices->m_nNames)
				break;
			if(stricmp(g_pNodeIndices->m_ppNames[i], pNode->m_pParent) == 0)
			{
				nParent = i;
				break;
			}
		}
	}

	if(nNode >= 0)
	{
		if(nParent >= 0)
		{
			ObjectMessage msg(0);
			msg.WriteObject(hObject);
			msg.WriteByte(9);
			if(nBlood == BLOOD_GREEN)
				msg.WriteByte(2);
			else
				msg.WriteByte(0);
			msg.WriteByte(nNode);
			msg.WriteByte(nParent);
			msg.SendToAll(MID_SFX);
		}
		else
		{
			ObjectMessage msg(0);
			msg.WriteObject(hObject);
			msg.WriteByte(8);
			if(nBlood == BLOOD_GREEN)
				msg.WriteByte(2);
			else
				msg.WriteByte(0);
			msg.WriteByte(nNode);
			msg.SendToAll(MID_SFX);
		}
	}
}


// The parent of a node that is already off comes off.
static void SendLimbGone(GibNode *pNode, HOBJECT hObject, int nBlood)
{
	int nNode = -1;
	for(DBYTE i=0; i < g_pNodeIndices->m_nNames; i++)
	{
		if(stricmp(g_pNodeIndices->m_ppNames[i], pNode->m_pName) == 0)
		{
			nNode = i;
			break;
		}
	}
	if(nNode >= 0)
	{
		ObjectMessage msg(0);
		msg.WriteObject(hObject);
		msg.WriteByte(10);
		if(nBlood == BLOOD_GREEN)
			msg.WriteByte(2);
		else
			msg.WriteByte(0);
		msg.WriteByte(nNode);
		msg.SendToAll(MID_SFX);
	}
}


static void SendBlood(DVector *pPos, DVector *pDir, DVector *pVel, int nBlood)
{
	ObjectMessage msg(0);

	if(nBlood == BLOOD_GREEN)
		msg.WriteByte(0x18);
	else
		msg.WriteByte(7);
	msg.WriteCompPos(*pPos);
	msg.WriteCompVector(*pDir);
	msg.WriteCompVector(*pVel);
	msg.SendSFX(*pPos);
}


void AddBlood(DVector *pPos, DVector *pDir, DVector *pVel, int nBlood, DDWORD nDamageType)
{
	if(nDamageType & 0x805)
		SendBlood(pPos, pDir, pVel, nBlood);
}


// The children of a node of a body that breaks. pnGibs gets the count.
static int BreakChildren(HOBJECT hObject, GibInfo *pInfo, GibNode *pNode, DamageInfo *pDamage, DVector *pVel,
	int nBlood, OwnerPtrList<GibNode> *pList, int nMax, int *pnGibs)
{
	bool bHidden;

	for(char *pName = pNode->FirstChild(); pName; pName = pNode->NextChild())
	{
		g_pServerDE->GetModelNodeHideStatus(hObject, pName, (DBOOL*)&bHidden);
		GibNode *pChild = pInfo->FindNode(pName);
		if(!pChild)
			break;

		if(!bHidden)
		{
			g_pServerDE->SetModelNodeHideStatus(hObject, pName, DTRUE);
			if(pChild->m_pModel)
			{
				ThrowPart(hObject, pChild, pDamage, pVel, nBlood);
				(*pnGibs)++;
			}

			if(pList)
			{
				int i = pList->FindItem(pChild);
				if(i >= 0)
				{
					pList->RemoveItem(i);
					if(!pList->m_nItems)
						break;
				}
			}
		}
	}

	return 0;
}


// The children of a node that comes off. It gives the number of parts.
static int RemoveChildren(HOBJECT hObject, GibInfo *pInfo, GibNode *pNode, DamageInfo *pDamage, DVector *pVel,
	bool bNoBlood, int nBlood, OwnerPtrList<GibNode> *pList, int nMax, int *pnGibs)
{
	bool bHidden;

	char *pName = pNode->FirstChild();
	int nGibs = 0;
	for(; pName; pName = pNode->NextChild())
	{
		g_pServerDE->GetModelNodeHideStatus(hObject, pName, (DBOOL*)&bHidden);
		GibNode *pChild = pInfo->FindNode(pName);
		if(!pChild)
			break;

		if(bHidden == true && !bNoBlood)
			SendLimbGone(pChild, hObject, nBlood);

		if(!bHidden)
		{
			g_pServerDE->SetModelNodeHideStatus(hObject, pName, DTRUE);
			if(pChild->m_pModel && *pnGibs < nMax)
			{
				ThrowPart(hObject, pChild, pDamage, pVel, nBlood);
				nGibs++;
				(*pnGibs)++;
			}

			if(pList)
			{
				int i = pList->FindItem(pChild);
				if(i >= 0)
				{
					pList->RemoveItem(i);
					if(!pList->m_nItems)
						break;
				}
			}
		}
	}

	return nGibs;
}


// One node. pInfo is not used.
static int ThrowNode(HOBJECT hObject, GibInfo *pInfo, GibNode *pNode, DamageInfo *pDamage, DVector *pVel,
	int nBlood, int nMax, int *pnGibs)
{
	if(*pnGibs < nMax)
	{
		g_pServerDE->SetModelNodeHideStatus(hObject, pNode->m_pName, DTRUE);
		if(pNode->m_pModel)
		{
			ThrowPart(hObject, pNode, pDamage, pVel, nBlood);
			(*pnGibs)++;
			return DTRUE;
		}
	}

	return DFALSE;
}


// Does the segment (its infinite line) go through the sphere?
inline bool LineHitsSphere(DVector *pStart, DVector *pEnd, DVector *pCenter, float fRadius)
{
	DVector vDir, vDelta;

	VEC_SUB(vDir, *pEnd, *pStart);
	VEC_SUB(vDelta, *pStart, *pCenter);

	float a = vDir.x*vDir.x + vDir.y*vDir.y + vDir.z*vDir.z;
	float b = 2*(vDelta.x*vDir.x) + 2*(vDelta.y*vDir.y) + 2*(vDelta.z*vDir.z);
	float c = vDelta.x*vDelta.x + vDelta.y*vDelta.y + vDelta.z*vDelta.z - fRadius*fRadius;

	return b*b - 4.0*(a*c) >= 0.0;
}


inline float GetDistance(DVector *p1, DVector *p2)
{
	float x = p1->x - p2->x;
	float y = p1->y - p2->y;
	float z = p1->z - p2->z;
	return (float)sqrt(x*x + y*y + z*z);
}


// The node that is the nearest to the shot comes off, with its children.
// It gives true if there was a node that can come off.
bool RemoveLimb(HOBJECT hObject, GibInfo *pInfo, bool bDead, bool bDeadDone, DamageInfo *pDamage, int nBlood)
{
	GibNode *pBest = 0;
	bool bFound = false;
	bool bHidden;

	if(!g_nGibs)
		return false;

	if(pInfo)
	{
		GibNode *pNode = pInfo->First();
		float fBest = SPLIT_DISTANCE;

		DVector vStart, vEnd;
		VEC_MULSCALAR(vEnd, pDamage->m_vDir, SPLIT_LENGTH);
		VEC_COPY(vStart, pDamage->m_vPos);
		VEC_ADD(vEnd, vEnd, vStart);

		for(; pNode; pNode = pInfo->Next())
		{
			if(!pNode->m_bFixed && ((pNode->m_bWhenDead == true && bDead == true) || pNode->m_bWhenAlive == true))
			{
				g_pServerDE->GetModelNodeHideStatus(hObject, pNode->m_pName, (DBOOL*)&bHidden);
				if(!bHidden)
				{
					DVector vNode;
					DRotation rRot;

					bFound = true;
					g_pServerDE->GetModelNodeTransform(hObject, pNode->m_pName, &vNode, &rRot);
					if(LineHitsSphere(&vStart, &vEnd, &vNode, SPLIT_RADIUS))
					{
						float fDist = GetDistance(&vNode, &pDamage->m_vPos);
						if(fDist < fBest)
						{
							fBest = fDist;
							pBest = pNode;
						}
					}
				}
			}
		}

		if(pBest)
		{
			g_pServerDE->SetModelNodeHideStatus(hObject, pBest->m_pName, DTRUE);
			ThrowPart(hObject, pBest, pDamage, nBlood);

			if(!bDeadDone)
				SendLimbOff(pBest, hObject, nBlood);

			for(char *pName = pBest->FirstChild(); pName; pName = pBest->NextChild())
			{
				g_pServerDE->GetModelNodeHideStatus(hObject, pName, (DBOOL*)&bHidden);
				GibNode *pChild = pInfo->FindNode(pName);

				if(bHidden == true && !bDeadDone)
					SendLimbGone(pChild, hObject, nBlood);

				if(!bHidden)
				{
					g_pServerDE->SetModelNodeHideStatus(hObject, pName, DTRUE);
					ThrowPart(hObject, pChild, pDamage, nBlood);
				}
			}
		}
	}

	return bFound;
}


// Random nodes come off, with their children.
bool RemoveLimbs(HOBJECT hObject, GibInfo *pInfo, bool bDead, bool bDeadDone, DamageInfo *pDamage, int nGibs, int nBlood)
{
	if(!pInfo || !pInfo->m_bCanBreak || !nGibs)
		return false;

	DVector vVel;
	int nCount = 0;
	g_pServerDE->GetVelocity(hObject, &vVel);

	OwnerPtrList<GibNode> list(MAX_GIBNODES);
	int i;
	for(i=0; i < pInfo->m_nItems; i++)
	{
		GibNode *pNode = pInfo->GetNode(i);
		if(!pNode->m_bFixed && !pNode->m_bMain)
		{
			bool bHidden;
			g_pServerDE->GetModelNodeHideStatus(hObject, pNode->m_pName, (DBOOL*)&bHidden);
			if(!bHidden)
				list.AddItem(pNode);
		}
	}

	if(list.m_nItems <= 0)
		return true;

	for(i=0; i < nGibs; i++)
	{
		int n = RandomInt(0, list.m_nItems-1);
		GibNode *pNode = list.m_pItems[n];

		ThrowNode(hObject, pInfo, pNode, pDamage, &vVel, nBlood, nGibs, &nCount);
		list.RemoveItem(n);
		if(!list.m_nItems || nCount >= nGibs)
			break;

		RemoveChildren(hObject, pInfo, pNode, pDamage, &vVel, bDeadDone, nBlood, &list, nGibs, &nCount);
		if(!list.m_nItems || nCount >= nGibs)
			break;
	}

	list.m_nItems = 0;			// the nodes stay
	return true;
}


// The full body breaks.
void BreakBody(HOBJECT hObject, GibInfo *pInfo, DamageInfo *pDamage, int nGibs, int nBlood)
{
	if(!pInfo || !pInfo->m_bCanBreak || !nGibs)
		return;

	GibNode *pMain = pInfo->m_pMain;
	if(!pMain)
		return;

	DVector vVel;
	int nCount = 0;
	g_pServerDE->GetVelocity(hObject, &vVel);
	ThrowNode(hObject, pInfo, pMain, pDamage, &vVel, nBlood, nGibs, &nCount);

	OwnerPtrList<GibNode> list(MAX_GIBNODES);
	int i;
	for(i=0; i < pInfo->m_nItems; i++)
	{
		GibNode *pNode = pInfo->GetNode(i);
		if(!pNode->m_bFixed && !pNode->m_bMain)
		{
			bool bHidden;
			g_pServerDE->GetModelNodeHideStatus(hObject, pNode->m_pName, (DBOOL*)&bHidden);
			if(!bHidden)
				list.AddItem(pNode);
		}
	}

	if(list.m_nItems <= 0)
		return;

	for(i=0; i < nGibs; i++)
	{
		int n = RandomInt(0, list.m_nItems-1);
		GibNode *pNode = list.m_pItems[n];

		ThrowNode(hObject, pInfo, pNode, pDamage, &vVel, nBlood, nGibs, &nCount);
		list.RemoveItem(n);
		if(!list.m_nItems || nCount >= nGibs)
			break;

		BreakChildren(hObject, pInfo, pNode, pDamage, &vVel, nBlood, &list, nGibs, &nCount);
		if(!list.m_nItems || nCount >= nGibs)
			break;
	}

	list.m_nItems = 0;
}


// If the gib is only for the clients, they make it. If not, it is an object of the server.
HOBJECT SpawnGib(char *pModel, char *pSkin, HOBJECT hObject, DVector *pPos, DVector *pVel, DRotation *pRot,
	float fScale, int nType, float fTime, int nBlood, bool bClient)
{
	if(bClient == true)
	{
		DVector vDir;
		float fSpeed = VEC_MAG(*pVel);
		float fInv = 1.0f / fSpeed;
		VEC_MULSCALAR(vDir, *pVel, fInv);

		int nModel = g_pGibIndices->FindFile(pModel);
		if(nModel < 0)
		{
			nModel = 0;
			DebugPrintf("Could not find %s in GibIndices.txt!", pModel);
		}

		ObjectMessage msg(0);
		msg.WriteByte(0x23);
		msg.WriteByte(nModel);
		msg.WriteByte(nType);
		msg.WriteCompPos(*pPos);
		msg.WriteCompVector(vDir);
		msg.WriteRotation(*pRot);
		msg.WriteWord((D_WORD)fSpeed);
		msg.WriteByte((DBYTE)(fScale * 16.0f));
		msg.SendSFX(*pPos);
	}
	else
	{
		if(*pModel == '@')
			pModel++;

		ObjectCreate create;
		create.SetFilename(pModel);
		create.SetSkinName(pSkin);

		CGib *pGib = CreateGib(&create, hObject, pPos, pRot, pVel, nBlood);
		if(pGib)
		{
			pGib->m_fEndTime = g_pServerDE->GetTime() + fTime;
			g_pServerDE->SetNextUpdate(pGib->m_hObject, fTime);
			return pGib->m_hObject;
		}
	}

	return 0;
}


void CacheGibs()
{
	int i;
	for(i=0; i < NUM_GIBS; i++)
	{
		g_CacheList.Add(FT_MODEL, s_GibModels[i]);
		g_CacheList.Add(FT_TEXTURE, s_GibSkins[i]);
	}
	for(i=0; i < NUM_SPLATS; i++)
		g_CacheList.Add(FT_SPRITE, g_SplatSprites[i]);
	for(i=0; i < NUM_GREENSPLATS; i++)
		g_CacheList.Add(FT_SPRITE, g_GreenSplatSprites[i]);
}


// A generic gib at a random position in a box. nBlood is not used: the blood is always red.
void AddGib(HOBJECT hObject, DVector *pPos, DVector *pMin, DVector *pMax, DVector *pVel, float fScale, float fTime, int nBlood, bool bClient)
{
	DVector vSize, vPos;
	DRotation rRot;

	VEC_SUB(vSize, *pMax, *pMin);
	VEC_ADD(vPos, *pMin, *pPos);
	vPos.x += Random(0.0f, vSize.x);
	vPos.y += Random(0.0f, vSize.y);
	vPos.y += Random(0.0f, vSize.z);			// a bug of the retail version: this is not z
	ROT_INIT(rRot);

	int n = RandomInt(0, NUM_GIBS-1);
	SpawnGib(s_GibModels[n], s_GibSkins[n], hObject, &vPos, pVel, &rRot, fScale, 1, fTime, BLOOD_RED, bClient);
}
