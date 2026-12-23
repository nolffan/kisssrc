// surfsprites.h -- the surface sprites (surfsprites.cpp): small sprites on
// the world polygons, for example the bullet marks.
//
// They are new in KISS. The console variable SurfSprites gives the maximum.

#ifndef __SURFSPRITES_H__
#define __SURFSPRITES_H__

	#include "r_types.h"
	#include "common_draw.h"


	#define MAX_SURFSPRITES		1024

	struct SurfSprite
	{
		ClipVert	m_Verts[8];				// +0x000 in world space
		int			m_nVerts;				// +0x100
		HPOLY		m_hPoly;				// +0x104
		SharedTexture *m_pTexture;			// +0x108
		SurfSprite	*m_pNext;				// +0x10c in the list of the polygon
	};
	typedef char __check_SurfSprite[(sizeof(SurfSprite) == 0x110) ? 1 : -1];

	// The list of the surface sprites of a polygon: WorldPoly::m_pData
	// points to it.
	class SurfSpriteList
	{
	public:

		void		AddTail(SurfSprite *pSprite);		// 0x10016130

		SurfSprite	*m_pHead;				// +0x00
	};

	// All the surface sprites. When the array is full, a new sprite uses
	// the memory of the oldest sprite.
	class SurfSpriteMgr
	{
	public:

					SurfSpriteMgr()		{ Reset(); }	// 0x10015f30 (the initializer)
					~SurfSpriteMgr()	{}				// 0x10015fb0

		SurfSprite*	Allocate();							// 0x10015ff0

		void		Reset()
		{
			int i;

			for(i=0; i < MAX_SURFSPRITES; i++)
				m_Sprites[i].m_pNext = NULL;

			m_nSprites = 0;
			m_iCur = 0;
			m_iOldest = 0;
			if(g_CV_SurfSprites > MAX_SURFSPRITES || g_CV_SurfSprites < 0)
				m_nMax = MAX_SURFSPRITES;
			else
				m_nMax = g_CV_SurfSprites;
		}

		SurfSprite	m_Sprites[MAX_SURFSPRITES];	// +0x00000
		int			m_iCur;						// +0x44000 (-1: the array is full)
		int			m_nSprites;					// +0x44004
		int			m_iOldest;					// +0x44008
		int			m_nMax;						// +0x4400c
	};

	// The surface sprites to draw in this frame. The counter is in the
	// same structure as the array: the code reads it again after each write
	// to the array. Name ours.
	struct VisibleSurfSprites
	{
		SurfSprite	*m_Sprites[MAX_SURFSPRITES];	// +0x0000
		DWORD		m_nSprites;						// +0x1000
	};

	extern SurfSpriteMgr		g_SurfSpriteMgr;			// 0x101218c0
	extern VisibleSurfSprites	g_VisibleSurfSpriteList;	// 0x101208b8

	#define g_VisibleSurfSprites	(g_VisibleSurfSpriteList.m_Sprites)
	#define g_nVisibleSurfSprites	(g_VisibleSurfSpriteList.m_nSprites)

	// Finds a world polygon from its handle (name ours). Retail has only
	// inline copies.
	inline WorldPoly* d3d_GetPolyFromHandle(HPOLY hPoly)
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

	void	d3d_ResetSurfSprites();						// 0x10016170
	void	d3d_CheckSurfSprites();						// 0x100161c0

#endif  // __SURFSPRITES_H__
