// lmsurfaces.cpp -- the lightmap pass of the two-pass lightmapped world.
//
// d3d.ren 0x1002b9f0 .. 0x1002cb70: 2 functions, 4480 bytes.
//
// A world polygon with a lightmap is drawn in two passes when the device
// cannot do the lightmap in one pass. This file draws the lightmap pass
// at once (0x1002bc20) and queues the polygon on the texture group of its
// texture. lmworld.cpp (d3d_DrawLMTexGroups) draws the texture pass later.
// 0x1002b9f0 transforms and clips the vertices with the view that it gets.
//
// Evidence: A new pool starts at 0x1002b9f0 (0x1004c100 .. 0x1004c10f).
// Only 0x1002bc20 calls 0x1002b9f0. d3d_SetDrawFunctions (d3d_draw.cpp)
// gives 0x1002bc20 as the draw function of the lightmapped polygons.
// 0x1002b900 is a function of lmpaging.cpp (the stand-in had it here).
// 0x1002bcdc (in the function list) is a label in 0x1002bc20.
//
// Related source: none (PH lmsurfaces.cpp is another module).
//
// Functions (retail address, size, name):
//   0x1002bc20  3920  d3d_QueueLightmapPoly


// Includes...

#include "r_types.h"
#include <string.h>
#include "d3d_state.h"


#include "common_draw.h"
#include "d3d_clip.h"


// The 32-byte TL vertex (D3DTLVERTEX, FVF 0x1c4) as the clippers see it
// (d3d_draw.cpp).
// This file keeps its own copy of ClipVert (clipvert.h has the shared
// one). With clipvert.h (the SDK DVector, which has a constructor)
// the functions of this file change. The layout is the same.


// The view of the frame (common_draw.cpp). Only the fields that this file
// uses.


// The render data of a texture (only the group of the two-pass draw).

// A surface of the world.

// The lightmap texture of a polygon (d3d_texture.cpp).
struct LMTexture
{
	BYTE			m_Pad00[0x08];
	DWORD			m_MemoryUse;			// +0x08
	DWORD			m_FrameCode;			// +0x0c
	BYTE			m_Pad10[0x14 - 0x10];
	LPDIRECT3DTEXTURE2	m_pD3DTexture;		// +0x14
};

// The vertex of a world polygon (0x18 bytes).


// A polygon of the texture pass (bank g_DeferredPolyBank, 0x18 bytes).

// The polygons of one texture (bank g_PolyGroupBank, 0x0c bytes).

// common_draw.cpp

// d3d_draw.cpp (lmworld.cpp has other names for the group list and the
// banks: g_pPolyGroups, g_PolyGroupBank, g_DeferredPolyBank)
extern PolyGroup	*g_pPolyGroups;			// 0x10045fb8: the texture groups of the texture pass
extern StructBank	g_PolyGroupBank;			// 0x10045fbc: the PolyGroup bank
extern StructBank	g_DeferredPolyBank;			// 0x10045fd8: the DeferredPoly bank
extern DWORD		g_nTLVertPool;				// 0x10046010
extern DWORD		g_nTLVertPool14;			// 0x10046014: the vertices used in g_TLVertPool
extern ClipVert		*g_TLVertPool;				// 0x10046018

BOOL	d3d_GrowTLVertPool(DWORD nWanted);								// 0x10010890 (d3d_draw.cpp)
void	d3d_DeferPoly(WorldPoly *pPoly);								// 0x10010900 (d3d_draw.cpp)
int		d3d_UpdateLightmap(WorldPoly *pPoly);						// 0x10019730 (d3d_texture.cpp)
void	d3d_GetPolyVertices(WorldPoly *pPoly, SPolyVertex **ppVerts, DWORD *pnVerts);	// 0x10027640 (drawworldmodel.cpp)



// Defines...


#define MAX_LMPOLY_VERTS	80
#define TLPOOL_GROWBY		1500


// Inlines...

// Sets the lightmap texture of a polygon on the lightmap texture stage.
// FALSE: the polygon has no lightmap texture (then it is deferred and
// drawn flat).
inline BOOL d3d_SetPolyLMTexture(WorldPoly *pPoly)
{
	LMTexture *pTexture;

	pTexture = pPoly->m_pLMTexture;
	if (!pTexture)
	{
		d3d_DeferPoly(pPoly);
		return(FALSE);
	}

	if (pTexture != (LMTexture*)g_pCurTexture[g_b1PassLightmaps])
	{
		if (pTexture->m_FrameCode != g_CurFrameCode)
		{
			g_pStruct->m_nPolysDrawn += pTexture->m_MemoryUse;
			pTexture->m_FrameCode = g_CurFrameCode;
		}

		g_pD3DDevice->SetTexture(g_b1PassLightmaps, pTexture->m_pD3DTexture);
		g_pCurTexture[g_b1PassLightmaps] = (RTexture*)pTexture;
	}

	return(TRUE);
}

// Sets the lightmap texture coordinates of a vertex from the lightmap
// vectors of the surface.
inline void d3d_SetLMCoords(WorldPoly *pPoly, SPolyVertex *pVert, ClipVert *pOut)
{
	DVector d;
	float u, v;

	d.x = pVert->m_Vertex->m_Vec.x - pPoly->m_LMOrigin[0];
	d.y = pVert->m_Vertex->m_Vec.y - pPoly->m_LMOrigin[1];
	d.z = pVert->m_Vertex->m_Vec.z - pPoly->m_LMOrigin[2];
	u = pPoly->m_pSurface->m_Vectors[3].x*d.x + pPoly->m_pSurface->m_Vectors[3].y*d.y + pPoly->m_pSurface->m_Vectors[3].z*d.z;
	v = pPoly->m_pSurface->m_Vectors[4].x*d.x + pPoly->m_pSurface->m_Vectors[4].y*d.y + pPoly->m_pSurface->m_Vectors[4].z*d.z;
	// Calculate u and v before the stores: the retail code reads both
	// texture scales before it writes pOut.
	u = (u * 0.05f + 0.5f) * g_TextureScale[0][0];
	v = (v * 0.05f + 0.5f) * g_TextureScale[0][1];
	pOut->m_fU = u;
	pOut->m_fV = v;
}

// Copies nCount DWORDs from pSrc to pDest. The retail code has the
// inline assembly (with the "repnz" prefix, as d3d_FillDWords in
// drawmodel.cpp). It is not memcpy: icl calls memcpy at /O1.
__inline void d3d_CopyDWords(void *pDest, void *pSrc, DWORD nCount)
{
	__asm
	{
		mov		ecx, nCount
		mov		edi, pDest
		mov		esi, pSrc
		repnz movsd
	}
}

// Puts a polygon on the texture group of its texture, for the texture
// pass.
inline DeferredPoly* d3d_QueueTexturePass(WorldPoly *pPoly)
{
	SharedTexture *pTexture;
	PolyGroup *pGroup;
	DeferredPoly *pRef;

	pTexture = pPoly->m_pSurface->m_pTexture;
	pGroup = pTexture->m_pGroup;
	if (!pGroup)
	{
		pGroup = (PolyGroup*)sb_Allocate(&g_PolyGroupBank);
		pGroup->m_pTexture = pTexture;
		pTexture->m_pGroup = pGroup;
		pGroup->m_pPolies = NULL;
		pGroup->m_pNext = g_pPolyGroups;
		g_pPolyGroups = pGroup;
	}

	pRef = (DeferredPoly*)sb_Allocate(&g_DeferredPolyBank);
	pRef->m_pNext = pGroup->m_pPolies;
	pGroup->m_pPolies = pRef;
	pRef->m_pPoly = pPoly;
	pRef->m_iVert = g_nTLVertPool14;
	return(pRef);
}


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_QueueLightmapPoly   [0x1002bc20]
//
//	PURPOSE:	Draws the lightmap pass of a world polygon, and queues the
//				polygon for the texture pass. The vertices of the texture
//				pass go into the TL vertex pool.
//
//	NEAR:		3872 bytes, retail 3920. Register allocation only: retail
//				keeps pBase in esi (it saves esi to the frame in the first
//				copy loop, and keeps the texture of the texture pass in the
//				frame). Our build keeps pBase in the frame. Because of this,
//				the two lightmap coordinate loops of the clip path have a
//				different FPU schedule. The statements and the frame size
//				(0xac0) are the same.
// ----------------------------------------------------------------------- //

void d3d_QueueLightmapPoly(WorldPoly *pPoly)
{
	ClipVert verts[MAX_LMPOLY_VERTS];
	ClipVert *pBase, *pVerts, *pOut;
	DWORD nPolyVerts;
	SPolyVertex *pPolyVerts, *pVert;
	int nVerts, i;
	float u, v;
	DeferredPoly *pRef;

	d3d_GetPolyVertices(pPoly, &pPolyVerts, &nPolyVerts);
	nVerts = nPolyVerts;

	if (g_ClipFlags)
	{
		// Clipped: the vertices are made here. The texture pass uses
		// them again only when the clip did not change them.
		pBase = verts;
		pVerts = pBase;
		pOut = verts;
		pVert = pPolyVerts;
		for (i=nVerts; i > 0; i--)
		{
			pOut->m_vPos.x = pVert->m_Vertex->m_Vec.x;
			pOut->m_vPos.y = pVert->m_Vertex->m_Vec.y;
			pOut->m_vPos.z = pVert->m_Vertex->m_Vec.z;
			pOut->m_Diffuse = g_LMColor;
			u = pVert->m_LMU;
			v = pVert->m_LMV;
			pOut->m_fU = u;
			pOut->m_fV = v;
			pVert++;
			pOut++;
		}

		if (!d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0))
			return;

		if (pPoly->m_pLMData)
		{
		if (d3d_UpdateLightmap((WorldPoly*)pPoly))
		{
		if (pVerts == pBase)
		{
			pOut = pVerts;
			pVert = pPolyVerts;
			for (i=nVerts; i > 0; i--)
			{
				d3d_SetLMCoords(pPoly, pVert, pOut);
				pVert++;
				pOut++;
			}
		}
		else
		{
			// Clipped: make the vertices again with the lightmap
			// coordinates, and clip them again.
			nVerts = nPolyVerts;
			pVerts = pBase;
			pOut = verts;
			pVert = pPolyVerts;
			for (i=nVerts; i > 0; i--)
			{
				pOut->m_vPos.x = pVert->m_Vertex->m_Vec.x;
				pOut->m_vPos.y = pVert->m_Vertex->m_Vec.y;
				pOut->m_vPos.z = pVert->m_Vertex->m_Vec.z;
				pOut->m_Diffuse = g_LMColor;
				d3d_SetLMCoords(pPoly, pVert, pOut);
				pVert++;
				pOut++;
			}

			if (!d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0))
				return;
		}
		}
		else
		{
			if (!d3d_SetPolyLMTexture(pPoly))
				return;
		}
		}
		else
		{
			if (!d3d_SetPolyLMTexture(pPoly))
				return;
		}

		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
			D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);

		pRef = d3d_QueueTexturePass(pPoly);
		pRef->m_nVerts = nVerts;
		if (pVerts == pBase)
			pRef->m_bTransform = FALSE;
		else
			pRef->m_bTransform = TRUE;
		pRef->m_ClipFlags = g_ClipFlags;

		if (g_nTLVertPool14 + nVerts > g_nTLVertPool)
		{
			if (!d3d_GrowTLVertPool(g_nTLVertPool + nVerts + TLPOOL_GROWBY))
				return;
		}

		d3d_CopyDWords(&g_TLVertPool[g_nTLVertPool14], pVerts, nVerts * (sizeof(ClipVert) / 4));
		g_nTLVertPool14 += nVerts;
		g_nWorldPoliesDrawn += 1;
	}
	else
	{
		// Not clipped: the vertices go into the TL vertex pool, and the
		// texture pass uses them again.
		if (g_nTLVertPool14 + nVerts > g_nTLVertPool)
		{
			if (!d3d_GrowTLVertPool(g_nTLVertPool + nVerts + TLPOOL_GROWBY))
				return;
		}

		pVerts = &g_TLVertPool[g_nTLVertPool14];
		pOut = pVerts;
		pVert = pPolyVerts;
		for (i=nVerts; i > 0; i--)
		{
			pOut->m_vPos.x = pVert->m_Vertex->m_Vec.x;
			pOut->m_vPos.y = pVert->m_Vertex->m_Vec.y;
			pOut->m_vPos.z = pVert->m_Vertex->m_Vec.z;
			pOut->m_Diffuse = g_LMColor;
			u = pVert->m_LMU;
			v = pVert->m_LMV;
			pOut->m_fU = u;
			pOut->m_fV = v;
			pVert++;
			pOut++;
		}

		if (pPoly->m_pLMData)
		{
			if (d3d_UpdateLightmap((WorldPoly*)pPoly))
			{
				pOut = pVerts;
				pVert = pPolyVerts;
				for (i=nVerts; i > 0; i--)
				{
					d3d_SetLMCoords(pPoly, pVert, pOut);
					pVert++;
					pOut++;
				}
			}
			else
			{
				if (!d3d_SetPolyLMTexture(pPoly))
					return;
			}
		}
		else
		{
			if (!d3d_SetPolyLMTexture(pPoly))
				return;
		}

		d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0);

		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
			D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);

		pRef = d3d_QueueTexturePass(pPoly);
		pRef->m_nVerts = nVerts;
		pRef->m_bTransform = FALSE;
		pRef->m_ClipFlags = g_ClipFlags;

		g_nTLVertPool14 += nVerts;
		g_nWorldPoliesDrawn++;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawLightmapGroups   [0x1000d460]
//
//	NOTE:		Retail puts the lightmap polygons in groups, and this
//				function draws the groups. Here d3d_QueueLightmapPoly draws
//				each polygon at once, so there is nothing to do.
// ----------------------------------------------------------------------- //

void d3d_DrawLightmapGroups()
{
}
