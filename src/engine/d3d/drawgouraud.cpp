// drawgouraud.cpp -- gouraud-shaded world polygons.
//
// d3d.ren 0x1001a0c0 .. 0x1001ac60: 5 functions, 2976 bytes.
//
// The world polygons without a lightmap: d3d_QueueGouraudPoly puts them
// in lists, one list for each texture. d3d_FlushGouraudPolies draws the lists with
// d3d_DrawGouraudPoly: the vertex colors, the dynamic lights, the
// transform, the clip, the texture and the projection.
//
// Evidence: Register entry 0x1001a184 is called in the range (0x1001a180
// .. 0x1001abf0 is one TU). A new pool starts at 0x1001a180
// (0x1004bc5c .. 0x1004bc6c).
//
// Related source: PH drawgouraud.cpp, d3d_skyobjects.cpp (0x100126a0 has
// the same light code)
//
// Functions (retail address, size, name):
//   0x1001a0c0   192  d3d_QueueGouraudPoly (after the initializer of
//                     d3d_texture.cpp, thus the first function here)
//   0x1001a180  2544  d3d_DrawGouraudPoly (register entry 0x1001a184)
//   0x1001ab70    80  d3d_SetGouraudBlend
//   0x1001abc0    48  d3d_UnsetGouraudBlend
//   0x1001abf0   112  d3d_FlushGouraudPolies

//
// Compiler flags: /Qip (not /Ot: retail pushes the arguments) (per-file flags in d3d.dsp). The status of
// each function is in its ROUTINE comment (NEAR), or it is identical.

// Includes...

#include "r_types.h"
#include <math.h>
#include "d3d_state.h"


#include "common_draw.h"
#include "d3d_clip.h"
#include "texbind.h"

// The vectors are the SDK's DVector (its assignment copies x, y, z).

// A dynamic light that touches a polygon (a singly linked list).


// A polygon in a list (bank g_DeferredPolyBank, 0x18 bytes).

// The polygons of one texture (bank g_PolyGroupBank, 0x0c bytes).

// common_draw.cpp

// d3d_draw.cpp
extern GouraudGroup	*g_pGouraudPolies;			// 0x10045fb4
extern StructBank	g_PolyGroupBank;			// 0x10045fbc: the GouraudGroup bank
extern StructBank	g_DeferredPolyBank;			// 0x10045fd8: the DeferredPoly bank
extern DWORD		g_bDrawGouraudFullbrites;	// 0x10045cac

void	d3d_DrawPolyFlat(WorldPoly *pPoly);		// 0x10010e20 (d3d_draw.cpp)



// Defines...


#define MAX_GOURAUD_VERTS	40


// Inlines...

// Gives the vertices of a polygon to draw (as d3d_GetPolyVertices,
// drawworldmodel 0x10027640).
inline void d3d_GetGouraudPolyVertices(WorldPoly *pPoly, SPolyVertex **ppVerts, DWORD *pnVerts)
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

// Changes a color of a light from 0..255 to -255..255.
inline float d3d_SignLightColor(float color)
{
	return(color - (255.0f - color));
}

// Adds the dynamic lights that touch a polygon to the colors of its
// vertices.
//
// RETAIL BUG: the loop uses m_nVertices, not the vertex count of
// d3d_GetGouraudPolyVertices. With FixTJunc the two counts are different.
#ifdef KISSSRC_MODERN
inline void d3d_LightGouraudPoly(WorldPoly *pPoly, ClipVert *pVerts, DWORD nVerts)
#else
inline void d3d_LightGouraudPoly(WorldPoly *pPoly, ClipVert *pVerts)
#endif
{
	ClipVert *pOut;
	DWORD i;
	LightLink *pLightLink;
	LTObject *pLight;
	DPlane *pPlane;
	DVector vLightPos, vDelta;
	float dist, radius, distSqr, scale, oneOverRadius, radiusSqr;
	float fR, fG, fB;
	long newR, newG, newB;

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
		fR = d3d_SignLightColor(fR);
		fG = d3d_SignLightColor(fG);
		fB = d3d_SignLightColor(fB);
		pPlane = pPoly->m_pSurface->m_pPlane;
		dist = VEC_DOT(pPlane->m_Normal, vLightPos) - pPlane->m_Dist;
		if(dist < 0.0f)
			dist = -dist;

		if(dist < ((DynamicLight*)pLight)->m_LightRadius)
		{
			radius = ((DynamicLight*)pLight)->m_LightRadius;
			radiusSqr = radius * radius;
			oneOverRadius = 1.0f / ((DynamicLight*)pLight)->m_LightRadius;

			pOut = pVerts;
#ifdef KISSSRC_MODERN
			for(i=nVerts; i > 0; i--)
			{
				vDelta.x = pOut->m_vPos.x - vLightPos.x;
#else
			for(i=pPoly->m_nVertices; i > 0; i--)
			{
				vDelta.x = pOut->m_vPos.x - vLightPos.x;
#endif
				vDelta.y = pOut->m_vPos.y - vLightPos.y;
				vDelta.z = pOut->m_vPos.z - vLightPos.z;
				distSqr = vDelta.x*vDelta.x + vDelta.y*vDelta.y + vDelta.z*vDelta.z;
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

// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_QueueGouraudPoly   [0x1001a0c0]
//
//	PURPOSE:	Puts a polygon in the list of its texture.
//				d3d_FlushGouraudPolies draws the lists.
// ----------------------------------------------------------------------- //

void d3d_QueueGouraudPoly(WorldPoly *pPoly)
{
	SharedTexture *pTexture;
	GouraudGroup *pGroup;
	DeferredPoly *pRef;

	pTexture = pPoly->m_pSurface->m_pTexture;
	pGroup = (GouraudGroup*)pTexture->m_pGouraudGroup;
	if(!pGroup || !g_pGouraudPolies)
	{
		pGroup = (GouraudGroup*)sb_Allocate(&g_PolyGroupBank);
		pGroup->m_pTexture = pTexture;
		pTexture->m_pGouraudGroup = pGroup;
		pGroup->m_pPolies = NULL;
		pGroup->m_pNext = g_pGouraudPolies;
		g_pGouraudPolies = pGroup;
	}

	pRef = (DeferredPoly*)sb_Allocate(&g_DeferredPolyBank);
	pRef->m_pNext = pGroup->m_pPolies;
	pGroup->m_pPolies = pRef;
	pRef->m_pPoly = pPoly;
	pRef->m_ClipFlags = g_ClipFlags;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawGouraudPoly   [0x10026e40]
//
//	PURPOSE:	Draws one world polygon with the vertex colors and the
//				dynamic lights. With g_bDrawGouraudFullbrites, it draws
//				a fullbrite texture a second time in white, with alpha
//				blend.
// ----------------------------------------------------------------------- //

// Sets the texture coordinates of a vertex.
inline void d3d_SetVertUV(ClipVert *pVert, float u, float v)
{
	pVert->m_fU = u;
	pVert->m_fV = v;
}

// Copies a vector member by member through the two pointers.
inline void d3d_CopyVec(DVector *pDest, DVector *pSrc)
{
	pDest->x = pSrc->x;
	pDest->y = pSrc->y;
	pDest->z = pSrc->z;
}

void d3d_DrawGouraudPoly(WorldPoly *pPoly)
{
	ClipVert verts[MAX_GOURAUD_VERTS], *pVerts, *pOut;
	SPolyVertex *pSrc;
	DWORD nVerts, i;

	d3d_GetGouraudPolyVertices(pPoly, &pSrc, &nVerts);

	pOut = verts;
	for(i=nVerts; i > 0; i--)
	{
		d3d_CopyVec(&pOut->m_vPos, &pSrc->m_Vertex->m_Vec);
		pOut->m_Color[2] = g_LightTableR[pSrc->m_ColorR];
		pOut->m_Color[1] = g_LightTableG[pSrc->m_ColorG];
		pOut->m_Color[0] = g_LightTableB[pSrc->m_ColorB];
		pOut->m_Color[3] = g_CurObjectAlpha;
		d3d_SetVertUV(pOut, pSrc->m_U, pSrc->m_V);
		pOut++;
		pSrc++;
	}

	pVerts = verts;

#ifdef KISSSRC_MODERN
	d3d_LightGouraudPoly(pPoly, verts, nVerts);
#else
	d3d_LightGouraudPoly(pPoly, verts);
#endif

	if(!d3d_XFormClip(&pVerts, (int*)&nVerts, &g_ViewParams, 0))
		return;

	if(!d3d_SetPolyTexture(pPoly->m_pSurface->m_pTexture, g_CurTextureStage))
	{
		d3d_DrawPolyFlat(pPoly);
		return;
	}

	pOut = pVerts;
	i = nVerts;
	while(i--)
	{
		// The inner scope is necessary for the match: the inline functions
		// that VC6 expands after it change without it.
		{
			float u = pOut->m_fU, v = pOut->m_fV;

			d3d_SetVertUV(pOut, u * g_TextureScale[0][0], v * g_TextureScale[0][1]);
		}
		pOut++;
	}

	if(!g_pCurTexture[g_CurTextureStage]->m_pSelf->m_bFullbrite || !g_bDrawGouraudFullbrites)
	{
		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
			D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
	}
	else
	{
		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
			D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);

		if(g_CV_FogEnable)
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);

		pOut = pVerts;
		i = nVerts;
		while(i--)
		{
			*((DWORD*)pOut->m_Color) = 0xFFFFFFFF;
			pOut++;
		}

		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
			D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);

		if(g_CV_FogEnable)
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, TRUE);
	}

	g_nWorldPoliesDrawn++;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetGouraudBlend   [0x1001ab70]
// ----------------------------------------------------------------------- //

void d3d_SetGouraudBlend(int bNoBlend)
{
	if(!bNoBlend)
	{
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
	}

	if(g_CV_InvertHack)
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATEALPHA_ADDCOLOR);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_UnsetGouraudBlend   [0x1001abc0]
// ----------------------------------------------------------------------- //

void d3d_UnsetGouraudBlend()
{
	if(g_CV_InvertHack)
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FlushGouraudPolies   [0x1001abf0]
//
//	PURPOSE:	Draws all the polygons that d3d_QueueGouraudPoly put in
//				the lists, and frees the lists.
// ----------------------------------------------------------------------- //

void d3d_FlushGouraudPolies()
{
	GouraudGroup *pGroup, *pNextGroup;
	DeferredPoly *pRef, *pNextRef;

	for(pGroup=g_pGouraudPolies; pGroup; pGroup=pNextGroup)
	{
		pRef = pGroup->m_pPolies;
		pNextGroup = pGroup->m_pNext;
		while(pRef)
		{
			pNextRef = pRef->m_pNext;
			g_ClipFlags = pRef->m_ClipFlags;
			d3d_DrawGouraudPoly(pRef->m_pPoly);
			sb_Free(&g_DeferredPolyBank, pRef);
			pRef = pNextRef;
		}

		pGroup->m_pTexture->m_pGouraudGroup = NULL;
		sb_Free(&g_PolyGroupBank, pGroup);
	}

	g_pGouraudPolies = NULL;
}
