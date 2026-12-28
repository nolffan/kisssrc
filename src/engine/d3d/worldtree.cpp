// worldtree.cpp -- the world tree walk with callbacks.
//
// d3d.ren (KISS) 0x100376d0 .. 0x10037e40.
//
// The walk over the object tree of the world (WorldBsp::m_ObjRootNode).
// The leaf lists of the viewer's leaf (the PVS) give one bit for each
// node in the order of the walk. The walk gives each visible leaf and
// each visible object to the callbacks of a FindObjInfo.
//
// Related source: PH: FindObjectsInVisibleArea / world tree code (names
// only)
//

// Includes...

#include "r_types.h"
#include <windows.h>


// The portals of the world (0x24 bytes) (?).
struct WorldPortal
{
	char		*m_pName;			// +0x00
	WORD		m_Unknown04;		// +0x04
	BYTE		m_Flags;			// +0x06 (bit 1: open (?))
	BYTE		m_Pad07[0x24 - 0x07];
};


#include "worldtree.h"


// Defines...

#define MAX_VISIBLE_OBJECTS		5000


// Globals... (.bss is in the reverse order of definition)
//

BYTE				*g_pVisBits = NULL;		// 0x10176d88
DWORD				g_iVisBit = 0;			// 0x10176d84
FindObjInfo			*g_pFindInfo = NULL;		// 0x10176d80
LTObject			**g_pObjListEnd = NULL;	// 0x10176d8c

DWORD				g_nTreeWalks = 0;		// 0x10176d90 KISS: the calls of wt_RecurseTree; not read (name ours)
BYTE				g_Unknown10176d94 = 0;	// 0x10176d94 KISS: not read

LTObject			**g_pNewObjList;	// 0x10177120
LTObject			**g_pCurObj;		// 0x10177118
int					g_nNewObjects;		// 0x1017711c


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	Unknown58   [0x100305d0]
//
//	PURPOSE:	Does nothing. The linker folds all the empty functions
//				into this one (the FindObjInfo default callbacks and
//				RenderStruct 0x58).
// ----------------------------------------------------------------------- //

void Unknown58()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	wt_DefaultObjectFn, wt_DefaultLeafFn   [0x100305d0 (ICF)]
//
//	PURPOSE:	The default callbacks of FindObjInfo. They do nothing; the
//				linker folds them into Unknown58. Evidence: the FindObjInfo
//				constructor in tagnodes.cpp (0x10032900) stores 0x100305d0
//				as two immediates, not one register.
// ----------------------------------------------------------------------- //

void wt_DefaultObjectFn(LTObject *pObject, void *pUser)
{
}

void wt_DefaultLeafFn(Leaf *pLeaf, void *pUser)
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	wt_AddNodeObjects   [0x100376d0]
//
//	PURPOSE:	Adds the objects of a node to the object list.
//
// RETAIL BUG: The test against the end of the list uses only the start
// of the list (*pppList), not the next free entry. A node with many
// objects can write past the end of the list.
// ----------------------------------------------------------------------- //

void wt_AddNodeObjects(ObjectTreeNode *pNode, LTObject ***pppList, int *pnObjects)
{
	DLink *pCur;
	LTObject *pObject;

	for (pCur=pNode->m_Objects.m_pPrev; pCur != &pNode->m_Objects; pCur=pCur->m_pPrev)
	{
		pObject = (LTObject*)pCur->m_pData;
		if (pObject->sd)
			return;

#ifdef KISSSRC_MODERN
		if (*pppList + *pnObjects < g_pObjListEnd && pObject->m_FrameCode != g_pFindInfo->m_FrameCode)
#else
		if (*pppList < g_pObjListEnd && pObject->m_FrameCode != g_pFindInfo->m_FrameCode)
#endif
		{
			(*pppList)[(*pnObjects)++] = pObject;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	wt_ReturnTrue   [0x1001f590]
// ----------------------------------------------------------------------- //

BOOL wt_ReturnTrue(WorldPortal *pPortal)
{
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	wt_NextVisBit
//
//	PURPOSE:	Gets the next bit of the PVS.
// ----------------------------------------------------------------------- //

__inline BYTE wt_NextVisBit()
{
	BYTE bit;

	bit = (BYTE)(g_pVisBits[g_iVisBit >> 3] & (1 << (g_iVisBit & 7)));
	g_iVisBit++;
	return(bit);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	wt_RecurseTree   [0x10037b50]
//
//	PURPOSE:	Walks a node of the object tree. pList has the objects
//				that can be in the node. The front side goes to a new
//				list after the objects (if the back side is visible
//				too) or in place.
//
// NEAR: the same code; ebx and edi are exchanged, and retail loads g_iVisBit
// again before each jump to the test of the sides.
// ----------------------------------------------------------------------- //

__inline void wt_RecurseTree(ObjectTreeNode *pNode, LTObject **pList, int nObjects)
{
	DWORD bBack;
	DPlane *pPlane;
	LTObject **pCur, **pNewList;
	int i;

	g_nTreeWalks++;

	while (1)
	{
		g_pFindInfo->m_ObjListCB(pNode, &pList, &nObjects);

		if (pNode->m_pNode->m_pLeaf)
		{
			if (wt_NextVisBit())
			{
				g_pFindInfo->m_LeafCB(pNode->m_pNode->m_pLeaf, g_pFindInfo->m_pUser);

				g_pCurObj = pList;
				while (nObjects--)
				{
					if ((*g_pCurObj)->m_FrameCode != g_pFindInfo->m_FrameCode)
					{
						(*g_pCurObj)->m_FrameCode = g_pFindInfo->m_FrameCode;
						g_pFindInfo->m_ObjectCB(*g_pCurObj, g_pFindInfo->m_pUser);
					}

					g_pCurObj++;
				}

				nObjects = 0;
			}
		}

		bBack = pNode->m_Sides[1]->m_pNode->m_Flags & NF_UNKNOWN8;

		if (pNode->m_Sides[0]->m_pNode->m_Flags & NF_UNKNOWN8)
		{
			if (wt_NextVisBit())
			{
				pPlane = pNode->m_pNode->m_pPlane;
				pCur = pList;
				pNewList = pList;
				i = nObjects;
				if (bBack)
					pNewList = &pCur[nObjects];

				g_nNewObjects = 0;
				if (&pNewList[i] < g_pObjListEnd)
				{
					while (i--)
					{
						if ((*pCur)->m_FrameCode != g_pFindInfo->m_FrameCode)
						{
							if (pPlane->m_Normal.x*(*pCur)->m_Pos.x + pPlane->m_Normal.y*(*pCur)->m_Pos.y + pPlane->m_Normal.z*(*pCur)->m_Pos.z - pPlane->m_Dist < (*pCur)->m_Radius)
								pNewList[g_nNewObjects++] = *pCur;
						}

						pCur++;
					}
				}

				g_pNewObjList = pNewList;
				if (bBack)
				{
					wt_RecurseTree(pNode->m_Sides[0], g_pNewObjList, g_nNewObjects);
				}
				else
				{
					pList = g_pNewObjList;
					nObjects = g_nNewObjects;
					pNode = pNode->m_Sides[0];
					continue;
				}
			}
		}

		if (bBack)
		{
			if (wt_NextVisBit())
			{
				pPlane = pNode->m_pNode->m_pPlane;
				pCur = pList;
				pNewList = pList;
				i = nObjects;
				nObjects = 0;

				if (&pNewList[i] < g_pObjListEnd)
				{
					while (i--)
					{
						if ((*pCur)->m_FrameCode != g_pFindInfo->m_FrameCode)
						{
							if (pPlane->m_Normal.x*(*pCur)->m_Pos.x + pPlane->m_Normal.y*(*pCur)->m_Pos.y + pPlane->m_Normal.z*(*pCur)->m_Pos.z - pPlane->m_Dist > -(*pCur)->m_Radius)
								pNewList[nObjects++] = *pCur;
						}

						pCur++;
					}
				}

				pList = pNewList;
				pNode = pNode->m_Sides[1];
				continue;
			}
		}

		return;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	wt_FindObjectsInVisibleArea   [0x10037730]
//
//	PURPOSE:	Walks the object tree of the world. It uses the PVS of
//				the viewer's leaf if there is one.
//
// NEAR: only the registers of the expanded walk (see wt_RecurseTree).
// ----------------------------------------------------------------------- //

void wt_FindObjectsInVisibleArea(FindObjInfo *pInfo)
{
	LTObject *objectList[MAX_VISIBLE_OBJECTS];
	int nObjects;
	LTObject **pList;
	DWORD i;
	int j;
	LeafList *pLeafList;
	WorldPortal *pPortal;

	g_nTreeWalks = 0;
	g_Unknown10176d94 = 0;

	g_pObjListEnd = &objectList[MAX_VISIBLE_OBJECTS];
	g_pFindInfo = pInfo;

	if (pInfo->m_pViewLeaf && pInfo->m_pViewLeaf->m_nLeafLists > 0)
	{
		for (i=0; i < pInfo->m_pViewLeaf->m_nLeafLists; i++)
		{
			pLeafList = &pInfo->m_pViewLeaf->m_LeafLists[i];

			if (i != 0)
			{
				pPortal = &((WorldPortal*)pInfo->m_pWorld->m_Unknown_0x5c)[pLeafList->m_Unknown_0x0];
				if (!(pPortal->m_Flags & 1))
					continue;

				if (!pInfo->m_PortalFilterCB(pPortal))
					continue;
			}

			g_pVisBits = pLeafList->m_pData;
			g_iVisBit = 0;
			wt_RecurseTree(pInfo->m_pWorld->m_ObjRootNode, objectList, 0);
		}
	}
	else
	{
		for (i=0; i < pInfo->m_pWorld->m_nObjNodes; i++)
		{
			nObjects = 0;
			pList = objectList;
			pInfo->m_ObjListCB(&pInfo->m_pWorld->m_ObjNodes[i], &pList, &nObjects);

			for (j=0; j < nObjects; j++)
				pInfo->m_ObjectCB(pList[j], pInfo->m_pUser);
		}
	}
}
