// drawpoly.h -- the functions that draw the world polygons
// (d3d_SetDrawFunctions of d3d_draw.cpp selects them).

#ifndef __DRAWPOLY_H__
#define __DRAWPOLY_H__

	#include "r_types.h"


	// Surface flags.
	#define SURF_INVISIBLE		4
	#define SURF_LIGHTMAP		0x80
	#define SURF_TEXTUREPASS	0x8000		// (name ours)
	#define SURF_UNKNOWN400000	0x400000	// KISS: a pass with m_bDrawHidden does not draw it.
	#define SURF_WARBLE			0x800000	// KISS (name ours)


	typedef void (*DrawPolyFn)(WorldPoly *pPoly);

	extern DrawPolyFn	g_pfnDrawDeferredPoly;		// 0x10166ff4
	extern DrawPolyFn	g_pfnDrawGouraudPoly;		// 0x10166ff8
	extern DrawPolyFn	g_pfnDrawTexturedPoly;		// 0x10166ffc
	extern DrawPolyFn	g_pfnDrawLightmapPoly;		// 0x10167000
	extern DrawPolyFn	g_pfnDrawWarblePoly;		// 0x10167004


	// Gives a polygon to its draw function.
	inline void d3d_DrawWorldPoly(WorldPoly *pPoly)
	{
		if ((pPoly->m_pSurface->m_Flags & SURF_UNKNOWN400000) && g_ViewParams.m_bDrawHidden == 1)
			return;

		if (pPoly->m_pSurface->m_Flags & SURF_INVISIBLE)
			return;

		if (pPoly->m_pSurface->m_pTexture)
		{
			if (pPoly->m_pSurface->m_Flags & SURF_WARBLE)
				g_pfnDrawWarblePoly(pPoly);
			else if (pPoly->m_pSurface->m_Flags & SURF_LIGHTMAP)
				g_pfnDrawLightmapPoly(pPoly);
			else if (pPoly->m_pSurface->m_Flags & SURF_TEXTUREPASS)
				g_pfnDrawTexturedPoly(pPoly);
			else
				g_pfnDrawGouraudPoly(pPoly);
		}
		else
		{
			if (pPoly->m_pSurface->m_Flags & SURF_WARBLE)
				g_pfnDrawWarblePoly(pPoly);
			else
				g_pfnDrawDeferredPoly(pPoly);
		}
	}

#endif  // __DRAWPOLY_H__
