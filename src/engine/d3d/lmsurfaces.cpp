// lmsurfaces.cpp -- the world with light maps in two passes.
//
// d3d.ren 0x1000bf00 .. 0x1000d5b8 (Shogo 0x1002b9f0 .. 0x1002cb70), then
// the clippers of d3d_clip.h for the two kinds of vertices.
//
// A world polygon with a light map is drawn in two passes when the device
// cannot do it in one pass. This file draws the light map pass and puts the
// polygon in the group of its texture (g_pPolyGroups).
// d3d_FlushLMTexGroups draws the texture pass.
//
// KISS: a polygon without dynamic lights waits in a list of its light map
// texture. Thus the renderer changes the light map texture less often. The
// texture pass can add a detail texture on stage 1.
//
// Functions (retail address, name; the names with (*) are ours):
//   0x1000bf00  d3d_DrawLightmapPoly (*)
//   0x1000c5a0  d3d_CopyLightmapVerts (*)
//   0x1000c5f0  d3d_QueueLightmapPoly
//   0x1000c6f0  d3d_FlushLMTexGroups
//   0x1000cbc0  d3d_DrawPolyGroup (*)
//   0x1000cf60  d3d_DrawDetailPolyGroup (*)
//   0x1000d460  d3d_DrawLightmapGroups (*)
//   0x1000d510  d3d_SetLightmapCoords (*)


// Includes...

#include "r_types.h"
#include <string.h>
#include <stdlib.h>
#include "d3d_state.h"
#include "common_draw.h"
#include "d3d_clip.h"
#include "texbind.h"
#include "polyqueue.h"


// Defines...

#define MAX_LMPOLY_VERTS	80


// Externs...

BOOL	d3d_GrowTLVertPool(DWORD nWanted);				// 0x1001ae50 (d3d_draw.cpp)
void	d3d_DeferPoly(WorldPoly *pPoly);				// 0x1001af10 (d3d_draw.cpp)
void	d3d_FreeDeferredPolies(DeferredPoly *pRef);		// 0x1001bca0 (d3d_draw.cpp)
int		d3d_UpdateLightmap(WorldPoly *pPoly);			// 0x10024d00 (d3d_texture.cpp)


// Prototypes...

inline void	d3d_SetLightmapCoords(WorldPoly *pPoly, ClipVert *pOut, SPolyVertex *pVert, int nVerts, DWORD unused);
void	d3d_DrawPolyGroup(PolyGroup *pGroup, BOOL bFree);
void	d3d_DrawDetailPolyGroup(PolyGroup *pGroup, BOOL bFree, float *pMat);


// Globals...

LMTexture	*g_pLMDrawList;			// 0x1011f874: the light map textures that have polygons


// Inlines...

inline void d3d_CopyDynLightmapVerts(WorldPoly *pPoly, ClipVert *pOut, SPolyVertex *pVert, int nVerts)
{
	DVector d;
	int i;

	for(i=nVerts; i > 0; i--)
	{
		pOut->m_vPos.x = pVert->m_Vertex->m_Vec.x;
		pOut->m_vPos.y = pVert->m_Vertex->m_Vec.y;
		pOut->m_vPos.z = pVert->m_Vertex->m_Vec.z;
		pOut->m_Diffuse = g_LMColor;
		d.x = pVert->m_Vertex->m_Vec.x - pPoly->m_LMOrigin[0];
		d.y = pVert->m_Vertex->m_Vec.y - pPoly->m_LMOrigin[1];
		d.z = pVert->m_Vertex->m_Vec.z - pPoly->m_LMOrigin[2];
		d3d_SetUV(pOut,
			(VEC_DOT(pPoly->m_pSurface->m_Vectors[3], d) / g_pRenderWorld->m_LMGridSize + 0.5f) * g_TextureScale[0][0],
			(VEC_DOT(pPoly->m_pSurface->m_Vectors[4], d) / g_pRenderWorld->m_LMGridSize + 0.5f) * g_TextureScale[0][1]);
		pVert++;
		pOut++;
	}
}

// Makes the vertices of a polygon for the light map pass. 0x1000c5a0.
inline void d3d_CopyLightmapVerts(ClipVert *pOut, SPolyVertex *pVert, int nVerts)
{
	int i;

	for(i=nVerts; i > 0; i--)
	{
		pOut->m_vPos.x = pVert->m_Vertex->m_Vec.x;
		pOut->m_vPos.y = pVert->m_Vertex->m_Vec.y;
		pOut->m_vPos.z = pVert->m_Vertex->m_Vec.z;
		pOut->m_Diffuse = g_LMColor;
		d3d_SetUV(pOut, pVert->m_LMU, pVert->m_LMV);
		pVert++;
		pOut++;
	}
}

// The stage 1 state of the detail texture. The same code as
// d3d_SetDetailTextureStage (0x1000c6b0) and d3d_UnsetDetailTextureStage
// (0x1000c6d0): retail expands them here.
static inline void d3d_DetailStageOn()
{
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
}

static inline void d3d_DetailStageOff()
{
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
}

// Retail expands three levels of inline functions here.
static inline void d3d_SetGroupTexture(SharedTexture *pTexture)
{
	d3d_SetPolyTexture(pTexture, g_CurTextureStage);
}

static inline BOOL d3d_SetDetailTexture(SharedTexture *pTexture)
{
	if(g_bDetailCapable && g_CV_DetailTextures && g_pCurTexture[0] &&
		pTexture->m_pDetailTexture && d3d_SetPolyTexture(pTexture->m_pDetailTexture, 1))
	{
		d3d_DetailStageOn();
		return(TRUE);
	}
	return(FALSE);
}

// Draws the texture pass of a group, with the detail texture of its texture
// if there is one.
static inline void d3d_DrawGroupTexture(PolyGroup *pGroup, SharedTexture *pTexture, BOOL bFree)
{
	d3d_SetGroupTexture(pTexture);

	if(d3d_SetDetailTexture(pTexture))
	{
		d3d_DrawDetailPolyGroup(pGroup, bFree, &g_pCurTexture[0]->m_pSelf->m_DetailMat[0][0]);
		d3d_DetailStageOff();
	}
	else
	{
		d3d_DrawPolyGroup(pGroup, bFree);
	}
}


// Makes the position of a vertex of a view where the world warbles.
inline void d3d_SetWarblePos(DVector *pOut, SPolyVertex *pVert)
{
	float offset;

	offset = d3d_GetWarbleOffset(pVert->m_Vertex->m_Vec.y);
	pOut->x = pVert->m_Vertex->m_Vec.x + offset;
	pOut->y = pVert->m_Vertex->m_Vec.y + offset;
	pOut->z = pVert->m_Vertex->m_Vec.z + offset;
}


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawLightmapPoly   [0x1000bf00]
//
//	PURPOSE:	Draws the light map pass of a world polygon, and puts the
//				polygon in the group of its texture for the texture pass.
//				The vertices of the texture pass go into g_TLVertPool.
//
//	RETAIL BUG:	The clip path copies the vertices to a local array of 80
//				without a test of the vertex count.
// ----------------------------------------------------------------------- //

void d3d_DrawLightmapPoly(WorldPoly *pPoly)
{
	ClipVert verts[MAX_LMPOLY_VERTS], *pVerts, *pOut;
	SPolyVertex *pPolyVerts, *pVert;
	int nPolyVerts, nVerts, i;
	DVector d;
	DeferredPoly *pRef;

	d3d_GetPolyVertList(pPoly, &pPolyVerts, (DWORD*)&nPolyVerts);
	nVerts = nPolyVerts;

	if(g_ClipFlags)
	{
		// Clipped: the vertices are made here. The texture pass uses
		// them again only when the clip did not change them.
		pVerts = verts;
		d3d_CopyLightmapVerts(pVerts, pPolyVerts, nVerts);
		if(!d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0))
			return;

		if(pPoly->m_pLights)
		{
			if(d3d_UpdateLightmap(pPoly))
			{
				if(pVerts == verts)
				{
					d3d_SetLightmapCoords(pPoly, pVerts, pPolyVerts, nVerts, 0);
				}
				else
				{
					// Clipped: make the vertices again with the
					// light map coordinates, and clip them again.
					pVerts = verts;
					nVerts = nPolyVerts;
					d3d_CopyDynLightmapVerts(pPoly, pVerts, pPolyVerts, nPolyVerts);

					if(!d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0))
						return;
				}
			}
			else if(!d3d_SetPolyLMTexture(pPoly))
			{
				d3d_DeferPoly(pPoly);
				return;
			}
		}
		else if(!d3d_SetPolyLMTexture(pPoly))
		{
			d3d_DeferPoly(pPoly);
			return;
		}

		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
			D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);

		pRef = d3d_QueuePolyGroup(pPoly, &g_pPolyGroups, POLYGROUP_TEXTURE);
#ifdef KISSSRC_MODERN
		if(!pRef)
			return;
#endif
		pRef->m_iVert = g_nTLVertPool14;
		pRef->m_nVerts = nVerts;
		pRef->m_bTransform = (pVerts != verts);
		pRef->m_ClipFlags = g_ClipFlags;

		if(g_nTLVertPool14 + nVerts > g_nTLVertPool)
		{
			if(!d3d_GrowTLVertPool(g_nTLVertPool + nVerts + TLPOOL_GROWBY))
				return;
		}

		d3d_CopyDWords(&g_TLVertPool[g_nTLVertPool14], pVerts, nVerts * (sizeof(ClipVert) / 4));
		g_nTLVertPool14 += nVerts;
		g_nWorldPoliesDrawn++;
	}
	else
	{
		// Not clipped: the vertices go into g_TLVertPool, and the
		// texture pass uses them again.
		if(g_nTLVertPool14 + nVerts > g_nTLVertPool)
		{
			if(!d3d_GrowTLVertPool(g_nTLVertPool + nVerts + TLPOOL_GROWBY))
				return;
		}

		pVerts = &g_TLVertPool[g_nTLVertPool14];
		d3d_CopyLightmapVerts(pVerts, pPolyVerts, nVerts);

		if(pPoly->m_pLights)
		{
			if(d3d_UpdateLightmap(pPoly))
			{
				d3d_SetLightmapCoords(pPoly, pVerts, pPolyVerts, nVerts, 0);
			}
			else if(!d3d_SetPolyLMTexture(pPoly))
			{
				d3d_DeferPoly(pPoly);
				return;
			}
		}
		else if(!d3d_SetPolyLMTexture(pPoly))
		{
			d3d_DeferPoly(pPoly);
			return;
		}

		d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0);

		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
			D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);

		pRef = d3d_QueuePolyGroup(pPoly, &g_pPolyGroups, POLYGROUP_TEXTURE);
#ifdef KISSSRC_MODERN
		if(!pRef)
			return;
#endif
		pRef->m_iVert = g_nTLVertPool14;
		pRef->m_nVerts = nVerts;
		pRef->m_bTransform = FALSE;
		pRef->m_ClipFlags = g_ClipFlags;

		g_nTLVertPool14 += nVerts;
		g_nWorldPoliesDrawn++;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_QueueLightmapPoly   [0x1000c5f0]
//
//	PURPOSE:	The draw function of the light map polygons. A polygon with
//				dynamic lights is drawn now. The others go to the list of
//				their light map texture (d3d_DrawLightmapGroups).
// ----------------------------------------------------------------------- //

void d3d_QueueLightmapPoly(WorldPoly *pPoly)
{
	LMTexture *pTexture;
	DeferredPoly *pRef;

	if(pPoly->m_pLights)
	{
		d3d_DrawLightmapPoly(pPoly);
		d3d_AddPolySurfSprites(pPoly);
	}
	else
	{
		pTexture = pPoly->m_pLMTexture;
		if(pTexture)
		{
			pRef = (DeferredPoly*)sb_Allocate(&g_DeferredPolyBank);
			if(pRef)
			{
				if(!pTexture->m_pPolies)
				{
					pTexture->m_pNextDraw = g_pLMDrawList;
					g_pLMDrawList = pTexture;
				}

				pRef->m_ClipFlags = g_ClipFlags;
				pRef->m_pPoly = pPoly;
				pRef->m_pNext = pTexture->m_pPolies;
				pTexture->m_pPolies = pRef;
			}
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FlushLMTexGroups   [0x1000c6f0]
//
//	PURPOSE:	Draws the texture pass of the polygon groups, blended with
//				the light maps in the frame buffer. The groups of a
//				fullbrite texture come last, with another blend.
// ----------------------------------------------------------------------- //

void d3d_FlushLMTexGroups()
{
	PolyGroup *pCur, *pNext, *pFullbrite;
	SharedTexture *pTexture;
	DWORD oldAlphaBlend;

	if(!g_pPolyGroups)
		return;

	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, &oldAlphaBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
	if(g_bSaturate == 1)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_DESTCOLOR);
	else
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_ZERO);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_SRCCOLOR);

	pFullbrite = NULL;
	pCur = g_pPolyGroups;
	while(pCur)
	{
		pNext = pCur->m_pNext;

		if(g_CV_LightmapsOnly)
		{
			d3d_FreeDeferredPolies(pCur->m_pPolies);
		}
		else if(pCur->m_pPolies)
		{
			pTexture = pCur->m_pPolies->m_pPoly->m_pSurface->m_pTexture;
			if(d3d_GetTextureFullbrite(pTexture, 0))
			{
				if(g_bSaturate == 1)
					d3d_DrawGroupTexture(pCur, pTexture, FALSE);

				pCur->m_pNext = pFullbrite;
				pFullbrite = pCur;
				pCur = pNext;
				continue;
			}

			d3d_DrawGroupTexture(pCur, pTexture, TRUE);
		}

		pCur->m_pTexture->m_pGroup = NULL;
		sb_Free(&g_PolyGroupBank, pCur);
		pCur = pNext;
	}

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
	if(g_bSaturate == 1)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);

	pCur = pFullbrite;
	while(pCur)
	{
		pNext = pCur->m_pNext;
		d3d_DrawGroupTexture(pCur, pCur->m_pPolies->m_pPoly->m_pSurface->m_pTexture, TRUE);
		pCur->m_pTexture->m_pGroup = NULL;
		sb_Free(&g_PolyGroupBank, pCur);
		pCur = pNext;
	}

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, oldAlphaBlend);
	g_pPolyGroups = NULL;
	g_nTLVertPool14 = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawPolyGroup   [0x1000cbc0]
//
//	PURPOSE:	Draws the texture pass of the polygons of a group. A
//				polygon that the clip did not change uses the vertices in
//				g_TLVertPool. The others are transformed and clipped again,
//				and get the positions of the first pass.
//
//	RETAIL BUG:	If the second clip gives a different vertex count, the
//				polygon has no texture pass (d3d_DrawDetailPolyGroup does
//				not have this test).
//
//	NEAR:		The code has the length of the retail code. The order of
//				the two loads in one sum of the projection is different.
// ----------------------------------------------------------------------- //

void d3d_DrawPolyGroup(PolyGroup *pGroup, BOOL bFree)
{
	ClipVert verts[MAX_LMPOLY_VERTS], *pVerts, *pSrc;
	SPolyVertex *pVert;
	DeferredPoly *pRef, *pNext;
	DWORD i;
	int nVerts, iVert;
	float offset;

	for(pRef=pGroup->m_pPolies; pRef; pRef=pNext)
	{
		pNext = pRef->m_pNext;
		d3d_GetPolyVertList(pRef->m_pPoly, &pVert, (DWORD*)&nVerts);

		if(pRef->m_bTransform)
		{
			pVerts = verts;
			if(g_ViewParams.m_bUnknown46C)
			{
				i = nVerts;
				while(i--)
				{
					d3d_SetWarblePos(&pVerts->m_vPos, pVert);
					d3d_SetUV(pVerts, pVert->m_U * g_TextureScale[0][0], pVert->m_V * g_TextureScale[0][1]);
					pVerts->m_Diffuse = 0xFFFFFFFF;
					pVert++;
					pVerts++;
				}
			}
			else
			{
				i = nVerts;
				while(i--)
				{
					pVerts->m_vPos.x = pVert->m_Vertex->m_Vec.x;
					pVerts->m_vPos.y = pVert->m_Vertex->m_Vec.y;
					pVerts->m_vPos.z = pVert->m_Vertex->m_Vec.z;
					d3d_SetUV(pVerts, pVert->m_U * g_TextureScale[0][0], pVert->m_V * g_TextureScale[0][1]);
					pVerts->m_Diffuse = 0xFFFFFFFF;
					pVert++;
					pVerts++;
				}
			}

			pVerts = verts;
			g_ClipFlags = pRef->m_ClipFlags;
			if(d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0))
			{
				if(nVerts == (int)pRef->m_nVerts)
				{
					pSrc = &g_TLVertPool[pRef->m_iVert];
					for(iVert=0; iVert < nVerts; iVert++)
					{
						pVerts[iVert].m_vPos = pSrc[iVert].m_vPos;
					}

					g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
						D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
				}
			}
		}
		else
		{
			pVerts = &g_TLVertPool[pRef->m_iVert];
			pSrc = pVerts;
			i = pRef->m_nVerts;
			while(i--)
			{
				d3d_SetUV(pVerts, pVert->m_U * g_TextureScale[0][0], pVert->m_V * g_TextureScale[0][1]);
				pVerts->m_Diffuse = 0xFFFFFFFF;
				pVert++;
				pVerts++;
			}

			g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pSrc, pRef->m_nVerts,
				D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
		}

		if(bFree)
			sb_Free(&g_DeferredPolyBank, pRef);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawDetailPolyGroup   [0x1000cf60]
//
//	PURPOSE:	d3d_DrawPolyGroup with a detail texture on stage 1. pMat is
//				the 2x2 matrix from the texture coordinates to the detail
//				texture coordinates.
//
//	NEAR:		The code has the length of the retail code. The order of
//				the loads in the sums of the transform and the place of
//				two instructions are different.
// ----------------------------------------------------------------------- //

void d3d_DrawDetailPolyGroup(PolyGroup *pGroup, BOOL bFree, float *pMat)
{
	LMVert verts[MAX_LMPOLY_VERTS], *pVerts;
	ClipVert *pSrc;
	SPolyVertex *pVert;
	DeferredPoly *pRef, *pNext;
	DWORD i;
	int nVerts, iVert;
	float offset;
	float mat[4];

	mat[0] = pMat[0] * g_TextureScale[1][0];
	mat[1] = pMat[1] * g_TextureScale[1][1];
	mat[2] = pMat[2] * g_TextureScale[1][0];
	mat[3] = pMat[3] * g_TextureScale[1][1];

	for(pRef=pGroup->m_pPolies; pRef; pRef=pNext)
	{
		pNext = pRef->m_pNext;
		d3d_GetPolyVertList(pRef->m_pPoly, &pVert, (DWORD*)&nVerts);

		pVerts = verts;
		if(pRef->m_bTransform)
		{
			if(g_ViewParams.m_bUnknown46C)
			{
				i = nVerts;
				while(i--)
				{
					d3d_SetWarblePos(&pVerts->m_vPos, pVert);
					pVerts->m_Diffuse = 0xFFFFFFFF;
					d3d_SetUV(pVerts, pVert->m_U * g_TextureScale[0][0], pVert->m_V * g_TextureScale[0][1]);
					pVerts->m_fU2 = pVert->m_U * mat[0] + pVert->m_V * mat[1];
					pVerts->m_fV2 = pVert->m_U * mat[2] + pVert->m_V * mat[3];
					pVert++;
					pVerts++;
				}
			}
			else
			{
				i = nVerts;
				while(i--)
				{
					pVerts->m_vPos.x = pVert->m_Vertex->m_Vec.x;
					pVerts->m_vPos.y = pVert->m_Vertex->m_Vec.y;
					pVerts->m_vPos.z = pVert->m_Vertex->m_Vec.z;
					pVerts->m_Diffuse = 0xFFFFFFFF;
					d3d_SetUV(pVerts, pVert->m_U * g_TextureScale[0][0], pVert->m_V * g_TextureScale[0][1]);
					pVerts->m_fU2 = pVert->m_U * mat[0] + pVert->m_V * mat[1];
					pVerts->m_fV2 = pVert->m_U * mat[2] + pVert->m_V * mat[3];
					pVert++;
					pVerts++;
				}
			}

			pVerts = verts;
			g_ClipFlags = pRef->m_ClipFlags;
			if(d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0))
			{
				pSrc = &g_TLVertPool[pRef->m_iVert];
				for(iVert=0; iVert < nVerts; iVert++)
				{
					pVerts[iVert].m_vPos = pSrc[iVert].m_vPos;
				}

				g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, LMVERT_FVF, pVerts, nVerts,
					D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
			}
		}
		else
		{
			pSrc = &g_TLVertPool[pRef->m_iVert];
			i = pRef->m_nVerts;
			while(i--)
			{
				*((ClipVert*)pVerts) = *pSrc;
				pVerts->m_Diffuse = 0xFFFFFFFF;
				pVerts->m_Specular = pSrc->m_Specular;
				d3d_SetUV(pVerts, pVert->m_U * g_TextureScale[0][0], pVert->m_V * g_TextureScale[0][1]);
				pVerts->m_fU2 = pVert->m_U * mat[0] + pVert->m_V * mat[1];
				pVerts->m_fV2 = pVert->m_U * mat[2] + pVert->m_V * mat[3];
				pSrc++;
				pVert++;
				pVerts++;
			}

			g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, LMVERT_FVF, verts, pRef->m_nVerts,
				D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
		}

		if(bFree)
			sb_Free(&g_DeferredPolyBank, pRef);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawLightmapGroups   [0x1000d460]
//
//	PURPOSE:	Draws the light map pass of the polygons that
//				d3d_QueueLightmapPoly put in the lists of the light map
//				textures.
// ----------------------------------------------------------------------- //

void d3d_DrawLightmapGroups()
{
	LMTexture *pCur, *pNextTexture;
	DeferredPoly *pRef, *pNext;

	pCur = g_pLMDrawList;
	while(pCur)
	{
		pNextTexture = pCur->m_pNextDraw;

		pRef = pCur->m_pPolies;
		while(pRef)
		{
			pNext = pRef->m_pNext;
			g_ClipFlags = pRef->m_ClipFlags;
			d3d_DrawLightmapPoly(pRef->m_pPoly);
			d3d_AddPolySurfSprites(pRef->m_pPoly);
			sb_Free(&g_DeferredPolyBank, pRef);
			pRef = pNext;
		}

		pCur->m_pNextDraw = NULL;
		pCur->m_pPolies = NULL;
		pCur = pNextTexture;
	}

	g_pLMDrawList = NULL;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetLightmapCoords   [0x1000d510]
//
//	PURPOSE:	Sets the coordinates in the updated light map.
// ----------------------------------------------------------------------- //

inline void d3d_SetLightmapCoords(WorldPoly *pPoly, ClipVert *pOut, SPolyVertex *pVert, int nVerts, DWORD unused)
{
	DVector d;
	int i;

	for(i=nVerts; i > 0; i--)
	{
		d.x = pVert->m_Vertex->m_Vec.x - pPoly->m_LMOrigin[0];
		d.y = pVert->m_Vertex->m_Vec.y - pPoly->m_LMOrigin[1];
		d.z = pVert->m_Vertex->m_Vec.z - pPoly->m_LMOrigin[2];
		d3d_SetUV(pOut,
			(VEC_DOT(pPoly->m_pSurface->m_Vectors[3], d) / g_pRenderWorld->m_LMGridSize + 0.5f) * g_TextureScale[0][0],
			(VEC_DOT(pPoly->m_pSurface->m_Vectors[4], d) / g_pRenderWorld->m_LMGridSize + 0.5f) * g_TextureScale[0][1]);
		pVert++;
		pOut++;
	}
}
