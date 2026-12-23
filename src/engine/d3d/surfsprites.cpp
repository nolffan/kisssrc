// surfsprites.cpp -- the surface sprites (surfsprites.h).
//
// The file is new in KISS. Its name and the names of its functions are
// ours.
//
//   0x10015fc0  d3d_ClearSurfSpriteList
//   0x10015ff0  SurfSpriteMgr::Allocate
//   0x10016130  SurfSpriteList::AddTail
//   0x10016170  d3d_ResetSurfSprites
//   0x100161c0  d3d_CheckSurfSprites


// Includes...

#include "r_types.h"
#include <string.h>
#include "d3d_state.h"
#include "common_stuff.h"
#include "common_draw.h"
#include "surfsprites.h"


// Globals...

SurfSpriteMgr	g_SurfSpriteMgr;						// 0x101218c0
DWORD			g_nVisibleSurfSprites;					// 0x101218b8
SurfSprite		*g_VisibleSurfSprites[MAX_SURFSPRITES];	// 0x101208b8

// The value of the console variable at the last reset.
static long		g_LastSurfSprites = 1024;				// 0x10044158


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ClearSurfSpriteList   [0x10015fc0]
// ----------------------------------------------------------------------- //

void d3d_ClearSurfSpriteList()
{
	memset(g_VisibleSurfSprites, 0, sizeof(g_VisibleSurfSprites));
	g_nVisibleSurfSprites = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetPolyFromHandle
//
//	PURPOSE:	Finds a world polygon from its handle.
// ----------------------------------------------------------------------- //

static inline WorldPoly* d3d_GetPolyFromHandle(HPOLY hPoly)
{
	WorldBsp *pBsp;
	DWORD iWorld, iPoly;

	iWorld = hPoly >> 16;
	iPoly = hPoly & 0xFFFF;
	if(iWorld == 0xFFFF)
	{
		pBsp = g_pRenderWorld->m_pWorldBsp;
	}
	else
	{
		if(iWorld >= g_pRenderWorld->m_nWorldModels)
			return(NULL);

		pBsp = g_pRenderWorld->m_WorldModels[iWorld]->m_pOriginalBsp;
	}

	if(iPoly >= pBsp->m_nNodes)
		return(NULL);

	return(pBsp->m_Nodes[iPoly].m_pPoly);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	SurfSpriteMgr::Allocate   [0x10015ff0]
//
//	PURPOSE:	Gives the memory for a new sprite. If the array is full, it
//				removes the oldest sprite from the list of its polygon.
// ----------------------------------------------------------------------- //

SurfSprite* SurfSpriteMgr::Allocate()
{
	SurfSprite *pRet, *pCur, *pPrev;
	SurfSpriteList *pList;
	WorldPoly *pPoly;

	if(!m_nMax)
		return(NULL);

	if(m_iCur == -1)
	{
		pRet = &m_Sprites[m_iOldest];

		pPoly = d3d_GetPolyFromHandle(pRet->m_hPoly);
		if(pPoly)
		{
			pList = (SurfSpriteList*)pPoly->m_pData;
			pPrev = NULL;
			pCur = pList->m_pHead;
			while(pCur != pRet && pCur)
			{
				pPrev = pCur;
				pCur = pCur->m_pNext;
			}

			if(pCur)
			{
				if(!pPrev)
					pList->m_pHead = pList->m_pHead->m_pNext;
				else
					pPrev->m_pNext = pCur->m_pNext;

				pRet->m_pNext = NULL;
			}
		}

		m_iCur = m_iOldest;
		m_nSprites--;
		m_iOldest++;
		if(m_iOldest >= m_nMax)
			m_iOldest = 0;
	}

	pRet = &m_Sprites[m_iCur];
	m_nSprites++;
	if(m_nSprites >= m_nMax)
		m_iCur = -1;
	else
		m_iCur++;

	return(pRet);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	SurfSpriteList::AddTail   [0x10016130]
// ----------------------------------------------------------------------- //

void SurfSpriteList::AddTail(SurfSprite *pSprite)
{
	SurfSprite *pCur;

	pSprite->m_pNext = NULL;

	if(!m_pHead)
	{
		m_pHead = pSprite;
		return;
	}

	pCur = m_pHead;
	while(pCur->m_pNext)
		pCur = pCur->m_pNext;

	pCur->m_pNext = pSprite;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ResetSurfSprites   [0x10016170]
// ----------------------------------------------------------------------- //

void d3d_ResetSurfSprites()
{
	g_SurfSpriteMgr.Reset();
	g_nVisibleSurfSprites = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_CheckSurfSprites   [0x100161c0]
//
//	PURPOSE:	Removes all the surface sprites if the console variable is
//				different.
// ----------------------------------------------------------------------- //

void d3d_CheckSurfSprites()
{
	if(g_CV_SurfSprites != g_LastSurfSprites)
		d3d_ResetSurfSprites();

	g_LastSurfSprites = g_CV_SurfSprites;
}
