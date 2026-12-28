// polyqueue.h -- the inline functions of the world polygon passes.
//
// The first pass of a world polygon draws its lightmap (lmsurfaces.cpp) or
// the global pan texture (drawoverlays.cpp). It keeps the vertices in
// g_TLVertPool, and puts the polygon in the group of its texture. A later
// pass draws the texture. KISS has one copy of each function here. The
// names are ours.

#ifndef __POLYQUEUE_H__
#define __POLYQUEUE_H__

	#include "r_types.h"
	#include "d3d_state.h"
	#include "common_draw.h"
	#include "surfsprites.h"


	// The texture of the light maps of many polygons. KISS puts the
	// polygons that it draws with the light map on the texture.
	struct LMTexture
	{
		LMTexture		*m_pNextDraw;			// +0x00 the next texture that has polygons
		DeferredPoly	*m_pPolies;				// +0x04
		BYTE			m_Pad08[0x10 - 0x08];
		DWORD			m_MemoryUse;			// +0x10
		DWORD			m_FrameCode;			// +0x14
		BYTE			m_Pad18[0x1c - 0x18];
		LPDIRECT3DTEXTURE2	m_pD3DTexture;		// +0x1c
	};


	#define TLPOOL_GROWBY		1500

	// The index of the group in SharedTexture (+0x24).
	#define POLYGROUP_TEXTURE	0
	#define POLYGROUP_GOURAUD	1

	// d3d_draw.cpp
	extern PolyGroup	*g_pPolyGroups;			// 0x10166fbc: the groups of the texture pass
	extern StructBank	g_PolyGroupBank;		// 0x10167028
	extern StructBank	g_DeferredPolyBank;		// 0x10167008
	extern DWORD		g_nTLVertPool;			// 0x10167044
	extern DWORD		g_nTLVertPool14;		// 0x10166fdc: the vertices used in g_TLVertPool
	extern ClipVert		*g_TLVertPool;			// 0x10166fe0


	// Gives the vertices of a polygon to draw. 0x1000a6d0 (drawoverlays.cpp).
	void d3d_GetPolyVerts(WorldPoly *pPoly, SPolyVertex **ppVerts, DWORD *pnVerts);

	// Puts a polygon in the group of its texture. 0x1000a720.
	inline DeferredPoly* d3d_QueuePolyGroup(WorldPoly *pPoly, PolyGroup **ppGroups, DWORD iGroup)
	{
		SharedTexture *pTexture;
		PolyGroup *pGroup;
		DeferredPoly *pRef;

		pTexture = pPoly->m_pSurface->m_pTexture;
		pGroup = (PolyGroup*)pTexture->m_Unknown_0x24[iGroup];
		if(!pGroup || !*ppGroups)
		{
			pGroup = (PolyGroup*)sb_Allocate(&g_PolyGroupBank);
#ifdef KISSSRC_MODERN
			if(!pGroup)
				return(NULL);
#endif
			pGroup->m_pTexture = pTexture;
			pTexture->m_Unknown_0x24[iGroup] = (DDWORD)pGroup;
			pGroup->m_pPolies = NULL;
			pGroup->m_pNext = *ppGroups;
			*ppGroups = pGroup;
		}

		pRef = (DeferredPoly*)sb_Allocate(&g_DeferredPolyBank);
#ifdef KISSSRC_MODERN
		if(!pRef)
			return(NULL);
#endif
		pRef->m_pNext = pGroup->m_pPolies;
		pGroup->m_pPolies = pRef;
		pRef->m_pPoly = pPoly;
		return(pRef);
	}

	// Copies nCount DWORDs. Retail has the "repnz" prefix.
	inline void d3d_CopyDWords(void *pDest, void *pSrc, DWORD nCount)
	{
		__asm
		{
			mov		ecx, nCount
			mov		edi, pDest
			mov		esi, pSrc
			repnz movsd
		}
	}

	template<class V>
	inline void d3d_SetUV(V *pVert, float u, float v)
	{
		pVert->m_fU = u;
		pVert->m_fV = v;
	}

	// d3d_GetPolyVerts, for the files that have an inline copy.
	inline void d3d_GetPolyVertList(WorldPoly *pPoly, SPolyVertex **ppVerts, DWORD *pnVerts)
	{
		if(g_CV_FixTJunc)
		{
			*ppVerts = &pPoly->m_Vertices[pPoly->m_nVertices];
			*pnVerts = pPoly->m_nExtraVertices;
		}
		else
		{
			*ppVerts = pPoly->m_Vertices;
			*pnVerts = pPoly->m_nVertices;
		}
	}

	// The offset of a vertex of a polygon that warbles.
	inline float d3d_GetWarbleOffset(float y)
	{
		int i, j;

		i = (int)y % 256;
		if(i < 0)
			i = -i;

		j = i + g_WarbleTable.m_iOffset;
		if(j >= 256)
			j -= 256;

		return(g_WarbleTable.m_Sin[j]);
	}

	// Puts the surface sprites of a polygon in the list of the visible
	// ones.
	inline void d3d_AddPolySurfSprites(WorldPoly *pPoly)
	{
		SurfSpriteList *pList;
		SurfSprite *pSprite, **ppSprite;

		pList = (SurfSpriteList*)pPoly->m_pData;
		if(pList)
		{
			for(pSprite=pList->m_pHead; pSprite; pSprite=pSprite->m_pNext)
			{
				if((int)g_nVisibleSurfSprites < MAX_SURFSPRITES)
				{
					ppSprite = &g_VisibleSurfSprites[g_nVisibleSurfSprites];
					*ppSprite = pSprite;
					g_nVisibleSurfSprites++;
				}
			}
		}
	}

	// Sets the light map texture of a polygon on the light map stage.
	// FALSE: the polygon has no light map texture. 0x1000c520.
	inline BOOL d3d_SetPolyLMTexture(WorldPoly *pPoly)
	{
		LMTexture *pTexture;

		pTexture = pPoly->m_pLMTexture;
		if(!pTexture)
			return(FALSE);

		if(pTexture != (LMTexture*)g_pCurTexture[g_b1PassLightmaps])
		{
			if(pTexture->m_FrameCode != g_CurFrameCode)
			{
				g_pStruct->m_nPolysDrawn += pTexture->m_MemoryUse;
				pTexture->m_FrameCode = g_CurFrameCode;
			}

			g_pD3DDevice->SetTexture(g_b1PassLightmaps, pTexture->m_pD3DTexture);
			g_pCurTexture[g_b1PassLightmaps] = (RTexture*)pTexture;
		}

		return(TRUE);
	}

#endif  // __POLYQUEUE_H__
