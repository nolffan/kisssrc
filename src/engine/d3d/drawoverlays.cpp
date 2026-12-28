// drawoverlays.cpp -- the global pan texture on the world.
//
// d3d.ren 0x1000a3e0 .. 0x1000aaf0 (Shogo 0x10020d10 .. 0x10021860).
//
// The world polygons with the global pan texture (a texture that is
// mapped on the world in X and Z, for example cloud shadows).
// d3d_QueueTexturedPoly puts the polygons in a list (.bss 0x100466a0).
// d3d_DrawOverlays binds the pan texture and draws the list: each
// polygon is drawn with the pan texture, then it goes to the texture
// pass of the lightmapped world (as in lmsurfaces.cpp).
//
// Evidence: The .bss 0x100466a0 .. 0x100466b3 is used only here. The
// file name is not certain.
//
// Related source: lmsurfaces.cpp (the texture pass), drawgouraud.cpp
// (the same vertex and light code)
//
// Functions (retail address, name):
//   0x1000a390  d3d_SetupPanCoords
//   0x1000a3e0  d3d_DrawOverlays
//   0x1000a6d0  d3d_GetPolyVerts
//   0x1000a880  d3d_QueueTexturedPoly
//   0x1000a8d0  d3d_LightPoly

// Includes...

#include "r_types.h"
#include <math.h>
#include <string.h>
#include "d3d_state.h"
#include "common_draw.h"
#include "d3d_clip.h"
#include "texbind.h"
#include "polyqueue.h"


BOOL	d3d_GrowTLVertPool(DWORD nWanted);		// 0x1001ae50 (d3d_draw.cpp)
void	d3d_LightPoly(WorldPoly *pPoly, ClipVert *pVerts, int nVerts);


// Defines...

#define MAX_PANPOLY_VERTS	30


// Globals...

DeferredPoly		*g_pPanPolies;					// 0x1011f7e0
float		g_fPanOffsetZ;					// 0x1011f7dc
float		g_fPanOffsetX;					// 0x1011f7d8
float		g_fPanScaleZ;					// 0x1011f7d4
float		g_fPanScaleX;					// 0x1011f7d0


// Functions...

// Sets the scale and the offset of the pan texture coordinates.
static inline void d3d_CalcPanCoords()
{
	if(g_pGlobalPan)
	{
		g_fPanScaleX = (1.0f / g_pGlobalPan->m_ScaleX) * g_TextureScale[g_b1PassLightmaps][0];
		g_fPanScaleZ = (1.0f / g_pGlobalPan->m_ScaleZ) * g_TextureScale[g_b1PassLightmaps][1];
		g_fPanOffsetX = g_pGlobalPan->m_OffsetX;
		g_fPanOffsetZ = g_pGlobalPan->m_OffsetZ;
	}
}

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupPanCoords   [0x1000a390]
//
//	PURPOSE:	d3d_CalcPanCoords, for drawlightmaps.cpp.
// ----------------------------------------------------------------------- //

void d3d_SetupPanCoords()
{
	d3d_CalcPanCoords();
}

// Draws one world polygon with the global pan texture, and queues it for
// the texture pass.
static inline void d3d_DrawPanPoly(WorldPoly *pPoly)
{
	ClipVert verts[MAX_PANPOLY_VERTS], *pVerts, *pOut;
	SPolyVertex *pSrc;
	DVector *pVec;
	int nVerts, i;
	DeferredPoly *pRef;

	d3d_GetPolyVerts(pPoly, &pSrc, (DWORD*)&nVerts);

	pOut = verts;
	for(i=nVerts; i > 0; i--)
	{
		pVec = &pSrc->m_Vertex->m_Vec;
		pOut->m_vPos.x = pVec->x;
		pOut->m_vPos.y = pVec->y;
		pOut->m_vPos.z = pVec->z;
		pOut->m_Color[2] = g_LightTableR[pSrc->m_ColorR];
		pOut->m_Color[1] = g_LightTableG[pSrc->m_ColorG];
		pOut->m_Color[0] = g_LightTableB[pSrc->m_ColorB];
		pOut->m_Color[3] = g_CurObjectAlpha;
		d3d_SetUV(pOut, (g_fPanOffsetX + pVec->x) * g_fPanScaleX, (g_fPanOffsetZ + pVec->z) * g_fPanScaleZ);
		pSrc++;
		pOut++;
	}

	pVerts = verts;
	d3d_LightPoly(pPoly, verts, nVerts);
	if(!d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0))
		return;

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


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawOverlays   [0x1000a3e0]
//
//	PURPOSE:	Draws the polygons that d3d_QueueTexturedPoly put in the
//				list, with the global pan texture.
// ----------------------------------------------------------------------- //

void d3d_DrawOverlays()
{
	DeferredPoly *pRef, *pNext;

	if(g_pPanPolies)
	{
		d3d_SetPolyTexture(g_pGlobalPan->m_pTexture, g_CurTextureStage);
		d3d_CalcPanCoords();

		for(pRef=g_pPanPolies; pRef; pRef=pNext)
		{
			pNext = pRef->m_pNext;
			g_ClipFlags = pRef->m_ClipFlags;
			d3d_DrawPanPoly(pRef->m_pPoly);
			sb_Free(&g_DeferredPolyBank, pRef);
		}

		g_pPanPolies = NULL;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetPolyVerts   [0x1000a6d0]
//
//	PURPOSE:	Gives the vertices of a polygon to draw: the T-junction
//				fixed vertices when FixTJunc is set. (d3d_GetPolyVertices
//				in drawworldmodel.cpp is the same. The name is ours.)
// ----------------------------------------------------------------------- //

void d3d_GetPolyVerts(WorldPoly *pPoly, SPolyVertex **ppVerts, DWORD *pnVerts)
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


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_QueueTexturedPoly   [0x1000a880]
//
//	PURPOSE:	Puts a world polygon in the list of d3d_DrawOverlays.
// ----------------------------------------------------------------------- //

void d3d_QueueTexturedPoly(WorldPoly *pPoly)
{
	DeferredPoly *pRef;

	pRef = (DeferredPoly*)sb_Allocate(&g_DeferredPolyBank);
	if(pRef)
	{
		pRef->m_ClipFlags = g_ClipFlags;
		pRef->m_pNext = g_pPanPolies;
		g_pPanPolies = pRef;
		pRef->m_pPoly = pPoly;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_LightPoly   [0x1000a8d0]
//
//	PURPOSE:	Adds the dynamic lights that touch a polygon to the colors
//				of its vertices.
//
//	RETAIL BUG:	The loop uses m_nVertices, and not nVerts. With FixTJunc
//				the two counts are different.
// ----------------------------------------------------------------------- //

void d3d_LightPoly(WorldPoly *pPoly, ClipVert *pVerts, int nVerts)
{
	LightLink *pLightLink;
	LTObject *pLight;
	DVector vLightPos, vDelta;
	float fR, fG, fB, dist, distSqr, scale, oneOverRadius, radiusSqr;
	long newR, newG, newB;
	ClipVert *pOut;
	DWORD i;

	for(pLightLink=pPoly->m_pLights; pLightLink; pLightLink=pLightLink->m_pNext)
	{
		pLight = pLightLink->m_pLight;
		vLightPos.x = pLight->m_Pos.x;
		vLightPos.y = pLight->m_Pos.y;
		vLightPos.z = pLight->m_Pos.z;
		fR = (float)pLight->m_ColorR;
		fG = (float)pLight->m_ColorG;
		fB = (float)pLight->m_ColorB;
		g_nLightTests++;

		fR = fR - (255.0f - fR);
		fG = fG - (255.0f - fG);
		fB = fB - (255.0f - fB);

		dist = DIST_TO_PLANE(vLightPos, *pPoly->m_pSurface->m_pPlane);
		if(dist < 0.0f)
			dist = -dist;

		if(dist < ((DynamicLight*)pLight)->m_LightRadius)
		{
			radiusSqr = ((DynamicLight*)pLight)->m_LightRadius * ((DynamicLight*)pLight)->m_LightRadius;
			oneOverRadius = 1.0f / ((DynamicLight*)pLight)->m_LightRadius;

			pOut = pVerts;
#ifdef KISSSRC_MODERN
			for(i=(DWORD)nVerts; i > 0; i--)
			{
				VEC_SUB(vDelta, pOut->m_vPos, vLightPos);
#else
			for(i=pPoly->m_nVertices; i > 0; i--)
			{
				VEC_SUB(vDelta, pOut->m_vPos, vLightPos);
#endif
				distSqr = VEC_MAGSQR(vDelta);
				if(distSqr < radiusSqr)
				{
					scale = 1.0f - (float)sqrt(distSqr) * oneOverRadius;
					newR = pOut->m_Color[2] + (long)(fR * scale);
					newG = pOut->m_Color[1] + (long)(fG * scale);
					newB = pOut->m_Color[0] + (long)(fB * scale);

					if(newR > 255) newR = 255; else if(newR < 0) newR = 0;
					if(newG > 255) newG = 255; else if(newG < 0) newG = 0;
					if(newB > 255) newB = 255; else if(newB < 0) newB = 0;

					pOut->m_Color[2] = (BYTE)newR;
					pOut->m_Color[1] = (BYTE)newG;
					pOut->m_Color[0] = (BYTE)newB;
				}

				pOut++;
			}
		}
	}
}
