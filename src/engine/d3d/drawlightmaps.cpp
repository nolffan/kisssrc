// drawlightmaps.cpp -- the world with the texture and the light map in one
// pass.
//
// d3d.ren 0x100325d0 .. 0x10033a28 (Shogo: lmworld.cpp, lmclip.cpp and
// drawlightmaps.cpp).
//
// d3d_QueueLMPoly puts each polygon in the group of its texture.
// d3d_DrawMultiPassPolies draws the groups: the texture on stage 0 and the
// light map on stage 1. The polygons of a surface with flag 0x8000 go to a
// second list, and it draws them with the global pan texture on stage 1.
// It draws the groups of a fullbrite texture again with the texture only,
// blended.
//
// KISS uses the clippers of d3d_clip.h (templates) for these vertices: the
// Shogo file lmclip.cpp does not exist.
//
// Functions (retail address, name):
//   0x100325d0  d3d_DrawMultiPassPolies
//   0x10032940  d3d_DrawLMPoly
//   0x10032ca0  d3d_DrawWarbleLMPoly
//   0x10033050  d3d_SetupWarbleLMVerts
//   0x10033160  d3d_DrawLMOnlyPoly
//   0x100333a0  d3d_DrawPanLMPoly
//   0x100337e0  d3d_FlushPolyQueue
//   0x100338a0  d3d_QueueLMPoly
//   0x10033950  d3d_SetLightmapTextureStages
//   0x10033a00  d3d_ResetTextureStages
//   0x10033a30  d3d_XFormClipLM


// Includes...

#include "r_types.h"
#include <math.h>
#include "d3d_state.h"
#include "common_draw.h"
#include "d3d_clip.h"
#include "texbind.h"
#include "polyqueue.h"


// Defines...

// Surface flag: draw the polygon with the pan texture, not with a light
// map.
#define SURF_PANTEXTURE		0x8000

#define MAX_LMVERTS			64


// Externs...

extern float		g_fPanOffsetZ;			// 0x1011f7dc (drawoverlays.cpp)
extern float		g_fPanOffsetX;			// 0x1011f7d8
extern float		g_fPanScaleZ;			// 0x1011f7d4
extern float		g_fPanScaleX;			// 0x1011f7d0

void	d3d_SetupPanCoords();									// 0x1000a390 (drawoverlays.cpp)
void	d3d_FreeDeferredPolies(DeferredPoly *pRef);				// 0x1001bca0 (d3d_draw.cpp)
void	d3d_DeferPoly(WorldPoly *pPoly);						// 0x1001af10 (d3d_draw.cpp)
int		d3d_UpdateLightmap(WorldPoly *pPoly);					// 0x10024d00 (d3d_texture.cpp)


// Types...

typedef BOOL (*DrawPolyFn)(WorldPoly *pPoly);


// Prototypes...

BOOL	d3d_XFormClipLM(LMVert **ppVerts, int *pnVerts, ViewParams *pParams, DWORD unused);
BOOL	d3d_DrawLMPoly(WorldPoly *pPoly);
BOOL	d3d_DrawWarbleLMPoly(WorldPoly *pPoly);
void	d3d_SetupWarbleLMVerts(WorldPoly *pPoly, LMVert *pOut, SPolyVertex *pVert, int nVerts);
BOOL	d3d_DrawLMOnlyPoly(WorldPoly *pPoly);
BOOL	d3d_DrawPanLMPoly(WorldPoly *pPoly);
inline BOOL	d3d_FlushPolyQueue(DeferredPoly *pList, DrawPolyFn fn, BOOL bFree, DeferredPoly **ppDeferred);


// Inlines...

// d3d_SetPolyLMTexture for d3d_DrawLMPoly. With this second level the
// compiler does not expand it, as in retail.
inline BOOL d3d_SetWorldLMTexture(WorldPoly *pPoly)
{
	return(d3d_SetPolyLMTexture(pPoly));
}

// Sets the coordinates in the texture from the coordinates of the polygon.
inline void d3d_SetScaledUV(LMVert *pVert, float u, float v)
{
	d3d_SetUV(pVert, u * g_TextureScale[0][0], v * g_TextureScale[0][1]);
}

// Transforms and clips a polygon with the view of the frame. With this second
// level the compiler expands the function as in retail (d3d_DrawLMOnlyPoly).
inline BOOL d3d_XFormClipView(ClipVert **ppVerts, int *pnVerts)
{
	return(d3d_XFormClip(ppVerts, pnVerts, &g_ViewParams, 0));
}

// Sets the light map coordinates of a vertex from the light map vectors of
// the surface.
inline void d3d_SetLMVertCoords(WorldPoly *pPoly, SPolyVertex *pVert, LMVert *pOut)
{
	float dx, dy, dz;

	dx = pVert->m_Vertex->m_Vec.x - pPoly->m_LMOrigin[0];
	dy = pVert->m_Vertex->m_Vec.y - pPoly->m_LMOrigin[1];
	dz = pVert->m_Vertex->m_Vec.z - pPoly->m_LMOrigin[2];
	pOut->m_fU2 = ((pPoly->m_pSurface->m_Vectors[3].x*dx + pPoly->m_pSurface->m_Vectors[3].y*dy + pPoly->m_pSurface->m_Vectors[3].z*dz) / g_pRenderWorld->m_LMGridSize + 0.5f) * g_TextureScale[1][0];
	pOut->m_fV2 = ((pPoly->m_pSurface->m_Vectors[4].x*dx + pPoly->m_pSurface->m_Vectors[4].y*dy + pPoly->m_pSurface->m_Vectors[4].z*dz) / g_pRenderWorld->m_LMGridSize + 0.5f) * g_TextureScale[1][1];
}

// Makes the vertices of a polygon.
inline void d3d_CopyLMVerts(LMVert *pOut, SPolyVertex *pVert, int nVerts)
{
	int i;

	for(i=nVerts; i > 0; i--)
	{
		pOut->m_vPos.x = pVert->m_Vertex->m_Vec.x;
		pOut->m_vPos.y = pVert->m_Vertex->m_Vec.y;
		pOut->m_vPos.z = pVert->m_Vertex->m_Vec.z;
		pOut->m_Diffuse = g_LMColor;
		d3d_SetUV(pOut, pVert->m_U, pVert->m_V);
		pOut->m_fU2 = pVert->m_LMU;
		pOut->m_fV2 = pVert->m_LMV;
		pVert++;
		pOut++;
	}
}

// The same for a view where the world warbles.
inline void d3d_CopyWarbleLMVerts(LMVert *pOut, SPolyVertex *pVert, int nVerts)
{
	float offset;
	DVector *pVec;
	int i;

	for(i=nVerts; i > 0; i--)
	{
		pVec = &pVert->m_Vertex->m_Vec;
		pOut->m_vPos.x = pVec->x;
		pOut->m_vPos.y = pVec->y;
		pOut->m_vPos.z = pVec->z;
		offset = d3d_GetWarbleOffset(pOut->m_vPos.y);
		pOut->m_vPos.x += offset;
		pOut->m_vPos.y += offset;
		pOut->m_vPos.z += offset;
		pOut->m_Diffuse = g_LMColor;
		d3d_SetUV(pOut, pVert->m_U, pVert->m_V);
		pOut->m_fU2 = pVert->m_LMU;
		pOut->m_fV2 = pVert->m_LMV;
		pVert++;
		pOut++;
	}
}

// Sets the coordinates in the updated light map.
inline void d3d_SetLMPolyCoords(WorldPoly *pPoly, LMVert *pOut, SPolyVertex *pVert, int nVerts)
{
	float dx, dy, dz;
	int i;

	for(i=nVerts; i > 0; i--)
	{
		dx = pVert->m_Vertex->m_Vec.x - pPoly->m_LMOrigin[0];
		dy = pVert->m_Vertex->m_Vec.y - pPoly->m_LMOrigin[1];
		dz = pVert->m_Vertex->m_Vec.z - pPoly->m_LMOrigin[2];
		pOut->m_fU2 = ((pPoly->m_pSurface->m_Vectors[3].x*dx + pPoly->m_pSurface->m_Vectors[3].y*dy + pPoly->m_pSurface->m_Vectors[3].z*dz) / g_pRenderWorld->m_LMGridSize + 0.5f) * g_TextureScale[1][0];
		pOut->m_fV2 = ((pPoly->m_pSurface->m_Vectors[4].x*dx + pPoly->m_pSurface->m_Vectors[4].y*dy + pPoly->m_pSurface->m_Vectors[4].z*dz) / g_pRenderWorld->m_LMGridSize + 0.5f) * g_TextureScale[1][1];
		pVert++;
		pOut++;
	}
}

// Makes the vertices of a polygon, with the coordinates in the updated
// light map.
inline void d3d_SetupLMVerts(WorldPoly *pPoly, LMVert *pOut, SPolyVertex *pVert, int nVerts)
{
	float dx, dy, dz;
	int i;

	for(i=nVerts; i > 0; i--)
	{
		pOut->m_vPos.x = pVert->m_Vertex->m_Vec.x;
		pOut->m_vPos.y = pVert->m_Vertex->m_Vec.y;
		pOut->m_vPos.z = pVert->m_Vertex->m_Vec.z;
		pOut->m_Diffuse = g_LMColor;
		d3d_SetUV(pOut, pVert->m_U, pVert->m_V);
		dx = pVert->m_Vertex->m_Vec.x - pPoly->m_LMOrigin[0];
		dy = pVert->m_Vertex->m_Vec.y - pPoly->m_LMOrigin[1];
		dz = pVert->m_Vertex->m_Vec.z - pPoly->m_LMOrigin[2];
		pOut->m_fU2 = ((pPoly->m_pSurface->m_Vectors[3].x*dx + pPoly->m_pSurface->m_Vectors[3].y*dy + pPoly->m_pSurface->m_Vectors[3].z*dz) / g_pRenderWorld->m_LMGridSize + 0.5f) * g_TextureScale[1][0];
		pOut->m_fV2 = ((pPoly->m_pSurface->m_Vectors[4].x*dx + pPoly->m_pSurface->m_Vectors[4].y*dy + pPoly->m_pSurface->m_Vectors[4].z*dz) / g_pRenderWorld->m_LMGridSize + 0.5f) * g_TextureScale[1][1];
		pVert++;
		pOut++;
	}
}

// Adds the dynamic lights that touch a polygon to the colors of its
// vertices (d3d_LightPoly in drawoverlays.cpp, with its RETAIL BUG).
inline void d3d_LightLMPoly(WorldPoly *pPoly, LMVert *pVerts, int nVerts)
{
	LightLink *pLightLink;
	LTObject *pLight;
	DVector vLightPos, vDelta;
	float fR, fG, fB, dist, distSqr, scale, oneOverRadius, radiusSqr;
	long newR, newG, newB;
	LMVert *pOut;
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
			for(i=pPoly->m_nVertices; i > 0; i--)
			{
				VEC_SUB(vDelta, pOut->m_vPos, vLightPos);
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


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawMultiPassPolies   [0x100325d0]
//
//	PURPOSE:	Draws the queued texture groups with their light maps. The
//				polygons of a SURF_PANTEXTURE surface are drawn after, with
//				the pan texture. The groups of a fullbrite texture are
//				drawn a second time with only the texture, blended.
// ----------------------------------------------------------------------- //

void d3d_DrawMultiPassPolies()
{
	PolyGroup *pCur, *pNext, *pDrawn;
	DeferredPoly *pDeferred;
	SharedTexture *pTexture;
	DrawPolyFn fn;
	DWORD oldColorOp;

	pDrawn = NULL;
	pDeferred = NULL;

	fn = d3d_DrawWarbleLMPoly;
	if(g_ViewParams.m_bUnknown46C != 1)
		fn = d3d_DrawLMPoly;

	pCur = g_pPolyGroups;
	while(pCur)
	{
		pNext = pCur->m_pNext;

		if(pCur->m_pPolies)
		{
			if(d3d_GetTextureFullbrite(pCur->m_pPolies->m_pPoly->m_pSurface->m_pTexture, g_CurTextureStage))
			{
				if(d3d_FlushPolyQueue(pCur->m_pPolies, fn, FALSE, &pDeferred))
				{
					pCur->m_pNext = pDrawn;
					pDrawn = pCur;
					pCur->m_pTexture->m_pGroup = NULL;
					pCur = pNext;
					continue;
				}

				d3d_FreeDeferredPolies(pCur->m_pPolies);
			}
			else
			{
				d3d_FlushPolyQueue(pCur->m_pPolies, fn, TRUE, &pDeferred);
			}
		}

		pCur->m_pTexture->m_pGroup = NULL;
		sb_Free(&g_PolyGroupBank, pCur);
		pCur = pNext;
	}

	if(pDeferred)
	{
		if(g_pGlobalPan && g_pGlobalPan->m_pTexture)
			d3d_SetPolyTexture(g_pGlobalPan->m_pTexture, g_b1PassLightmaps);

		d3d_SetupPanCoords();
		d3d_FlushPolyQueue(pDeferred, d3d_DrawPanLMPoly, TRUE, (DeferredPoly**)-1);
	}

	if(pDrawn)
	{
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
		g_pD3DDevice->GetTextureStageState(1, D3DTSS_COLOROP, &oldColorOp);
		g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);

		for(pCur=pDrawn; pCur; pCur=pNext)
		{
			pNext = pCur->m_pNext;

			if(pCur->m_pPolies && (pTexture = pCur->m_pPolies->m_pPoly->m_pSurface->m_pTexture))
			{
				d3d_SetPolyTexture(pTexture, g_CurTextureStage);
				d3d_FlushPolyQueue(pCur->m_pPolies, d3d_DrawLMOnlyPoly, TRUE, (DeferredPoly**)-1);
			}

			sb_Free(&g_PolyGroupBank, pCur);
		}

		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
		g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, oldColorOp);
	}

	g_pPolyGroups = NULL;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawLMPoly   [0x10032940]
//
//	PURPOSE:	Draws a world polygon with its texture and its light map.
//				FALSE: the polygon is not drawn.
// ----------------------------------------------------------------------- //

BOOL d3d_DrawLMPoly(WorldPoly *pPoly)
{
	static LMVert verts[MAX_LMVERTS];		// 0x10175e20
	LMVert *pVerts, *pOut;
	SPolyVertex *pPolyVerts, *pVert;
	int nPolyVerts, nVerts, i;

	d3d_GetPolyVertList(pPoly, &pPolyVerts, (DWORD*)&nPolyVerts);

	nVerts = nPolyVerts;
	pVerts = verts;
	d3d_CopyLMVerts(pVerts, pPolyVerts, nPolyVerts);

	if(!d3d_XFormClipLM(&pVerts, &nVerts, &g_ViewParams, 0))
		return(FALSE);

	if(pPoly->m_pLights)
	{
		if(d3d_UpdateLightmap(pPoly))
		{
			if(pVerts == verts)
			{
				// Not clipped: set the light map coordinates.
				pOut = pVerts;
				pVert = pPolyVerts;
				for(i=nVerts; i > 0; i--)
				{
					d3d_SetLMVertCoords(pPoly, pVert, pOut);
					pVert++;
					pOut++;
				}
			}
			else
			{
				// Clipped: make the vertices again with the light map
				// coordinates, and clip them again.
				pVerts = verts;
				nVerts = nPolyVerts;
				d3d_SetupLMVerts(pPoly, pVerts, pPolyVerts, nPolyVerts);
				if(!d3d_XFormClipLM(&pVerts, &nVerts, &g_ViewParams, 0))
					return(FALSE);
			}
		}
		else if(!d3d_SetWorldLMTexture(pPoly))
		{
			d3d_DeferPoly(pPoly);
			return(FALSE);
		}
	}
	else if(!d3d_SetWorldLMTexture(pPoly))
	{
		d3d_DeferPoly(pPoly);
		return(FALSE);
	}

	d3d_SetPolyTexture(pPoly->m_pSurface->m_pTexture, g_CurTextureStage);

	pOut = pVerts;
	for(i=nVerts; i; i--)
	{
		d3d_SetScaledUV(pOut, pOut->m_fU, pOut->m_fV);
		pOut++;
	}

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, LMVERT_FVF, pVerts, nVerts,
		D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
	g_nWorldPoliesDrawn++;

	d3d_AddPolySurfSprites(pPoly);
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawWarbleLMPoly   [0x10032ca0]
//
//	PURPOSE:	d3d_DrawLMPoly for a view where the world warbles
//				(ViewParams::m_bUnknown46C). KISS: new. The name is ours.
// ----------------------------------------------------------------------- //

BOOL d3d_DrawWarbleLMPoly(WorldPoly *pPoly)
{
	LMVert verts[MAX_LMVERTS], *pVerts, *pOut;
	SPolyVertex *pPolyVerts, *pVert;
	int nPolyVerts, nVerts, i;

	d3d_GetPolyVertList(pPoly, &pPolyVerts, (DWORD*)&nPolyVerts);

	nVerts = nPolyVerts;
	pVerts = verts;
	d3d_CopyWarbleLMVerts(pVerts, pPolyVerts, nPolyVerts);

	if(!d3d_XFormClipLM(&pVerts, &nVerts, &g_ViewParams, 0))
		return(FALSE);

	if(pPoly->m_pLights)
	{
		if(d3d_UpdateLightmap(pPoly))
		{
			if(pVerts == verts)
			{
				pOut = pVerts;
				pVert = pPolyVerts;
				for(i=nVerts; i > 0; i--)
				{
					d3d_SetLMVertCoords(pPoly, pVert, pOut);
					pVert++;
					pOut++;
				}
			}
			else
			{
				pVerts = verts;
				nVerts = nPolyVerts;
				d3d_SetupWarbleLMVerts(pPoly, pVerts, pPolyVerts, nPolyVerts);
				if(!d3d_XFormClipLM(&pVerts, &nVerts, &g_ViewParams, 0))
					return(FALSE);
			}
		}
		else if(!d3d_SetPolyLMTexture(pPoly))
		{
			d3d_DeferPoly(pPoly);
			return(FALSE);
		}
	}
	else if(!d3d_SetPolyLMTexture(pPoly))
	{
		d3d_DeferPoly(pPoly);
		return(FALSE);
	}

	d3d_SetPolyTexture(pPoly->m_pSurface->m_pTexture, g_CurTextureStage);

	pOut = pVerts;
	for(i=nVerts; i; i--)
	{
		d3d_SetScaledUV(pOut, pOut->m_fU, pOut->m_fV);
		pOut++;
	}

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, LMVERT_FVF, pVerts, nVerts,
		D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
	g_nWorldPoliesDrawn++;

	d3d_AddPolySurfSprites(pPoly);
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupWarbleLMVerts   [0x10033050]
//
//	PURPOSE:	d3d_SetupLMVerts for a view where the world warbles. The
//				name is ours.
// ----------------------------------------------------------------------- //

void d3d_SetupWarbleLMVerts(WorldPoly *pPoly, LMVert *pOut, SPolyVertex *pVert, int nVerts)
{
	float dx, dy, dz;
	float offset;
	int i;

	for(i=nVerts; i > 0; i--)
	{
		offset = d3d_GetWarbleOffset(pVert->m_Vertex->m_Vec.y);
		pOut->m_vPos.x = pVert->m_Vertex->m_Vec.x + offset;
		pOut->m_vPos.y = pVert->m_Vertex->m_Vec.y + offset;
		pOut->m_vPos.z = pVert->m_Vertex->m_Vec.z + offset;
		pOut->m_Diffuse = g_LMColor;
		d3d_SetUV(pOut, pVert->m_U, pVert->m_V);
		dx = pVert->m_Vertex->m_Vec.x - pPoly->m_LMOrigin[0];
		dy = pVert->m_Vertex->m_Vec.y - pPoly->m_LMOrigin[1];
		dz = pVert->m_Vertex->m_Vec.z - pPoly->m_LMOrigin[2];
		pOut->m_fU2 = ((pPoly->m_pSurface->m_Vectors[3].x*dx + pPoly->m_pSurface->m_Vectors[3].y*dy + pPoly->m_pSurface->m_Vectors[3].z*dz) / g_pRenderWorld->m_LMGridSize + 0.5f) * g_TextureScale[1][0];
		pOut->m_fV2 = ((pPoly->m_pSurface->m_Vectors[4].x*dx + pPoly->m_pSurface->m_Vectors[4].y*dy + pPoly->m_pSurface->m_Vectors[4].z*dz) / g_pRenderWorld->m_LMGridSize + 0.5f) * g_TextureScale[1][1];
		pVert++;
		pOut++;
	}
}

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawLMOnlyPoly   [0x10033160]
//
//	PURPOSE:	Draws a world polygon with the texture only (the second
//				pass of a fullbrite texture).
// ----------------------------------------------------------------------- //

BOOL d3d_DrawLMOnlyPoly(WorldPoly *pPoly)
{
	ClipVert verts[MAX_LMVERTS], *pVerts, *pOut;
	SPolyVertex *pPolyVerts, *pVert;
	DVector *pVec;
	DWORD nPolyVerts, i;
	int nVerts;

	d3d_GetPolyVertList(pPoly, &pPolyVerts, &nPolyVerts);

	pVerts = verts;
	pVert = pPolyVerts;
	for(i=nPolyVerts; i > 0; i--)
	{
		pVec = &pVert->m_Vertex->m_Vec;
		pVerts->m_vPos.x = pVec->x;
		pVerts->m_vPos.y = pVec->y;
		pVerts->m_vPos.z = pVec->z;
		pVerts->m_Diffuse = g_LMColor;
		d3d_SetUV(pVerts, pVert->m_U * g_TextureScale[0][0], pVert->m_V * g_TextureScale[0][1]);
		pVert++;
		pVerts++;
	}

	nVerts = nPolyVerts;
	pVerts = verts;
	if(!d3d_XFormClipView(&pVerts, &nVerts))
		return(FALSE);

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
		D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);

	d3d_AddPolySurfSprites(pPoly);
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawPanLMPoly   [0x100333a0]
//
//	PURPOSE:	Draws a world polygon with its texture on the current
//				stage and the global pan texture on the other stage. The
//				vertex colors come from the light tables and the dynamic
//				lights.
//
//	RETAIL BUG:	The vertices go to a 64-entry local array without a test
//				of the vertex count (the other functions of this file
//				also).
// ----------------------------------------------------------------------- //

BOOL d3d_DrawPanLMPoly(WorldPoly *pPoly)
{
	LMVert verts[MAX_LMVERTS], *pVerts, *pOut;
	SPolyVertex *pPolyVerts, *pVert;
	DVector *pVec;
	DWORD nPolyVerts, i;
	int nVerts;

	d3d_GetPolyVertList(pPoly, &pPolyVerts, &nPolyVerts);

	pVerts = verts;
	pVert = pPolyVerts;
	for(i=nPolyVerts; i > 0; i--)
	{
		pVec = &pVert->m_Vertex->m_Vec;
		pVerts->m_vPos.x = pVec->x;
		pVerts->m_vPos.y = pVec->y;
		pVerts->m_vPos.z = pVec->z;
		pVerts->m_Color[2] = g_LightTableR[pVert->m_ColorR];
		pVerts->m_Color[1] = g_LightTableG[pVert->m_ColorG];
		pVerts->m_Color[0] = g_LightTableB[pVert->m_ColorB];
		pVerts->m_Color[3] = g_CurObjectAlpha;
		d3d_SetUV(pVerts, pVert->m_U, pVert->m_V);
		pVerts->m_fU2 = (g_fPanOffsetX + pVec->x) * g_fPanScaleX;
		pVerts->m_fV2 = (g_fPanOffsetZ + pVec->z) * g_fPanScaleZ;
		pVert++;
		pVerts++;
	}

	pVerts = verts;
	nVerts = nPolyVerts;
	d3d_LightLMPoly(pPoly, verts, nVerts);
	if(!d3d_XFormClipLM(&pVerts, &nVerts, &g_ViewParams, 0))
		return(FALSE);

	d3d_SetPolyTexture(pPoly->m_pSurface->m_pTexture, g_CurTextureStage);

	pOut = pVerts;
	for(i=nVerts; i; i--)
	{
		d3d_SetScaledUV(pOut, pOut->m_fU, pOut->m_fV);
		pOut++;
	}

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, LMVERT_FVF, pVerts, nVerts,
		D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FlushPolyQueue   [0x100337e0]
//
//	PURPOSE:	Calls fn for each polygon of a list. With ppDeferred (not -1), the
//				polygons of a surface with SURF_PANTEXTURE go to the list *ppDeferred
//				and fn does not draw them. With bFree, it frees the list. TRUE: fn
//				gave TRUE for a polygon, or a polygon went to *ppDeferred.
// ----------------------------------------------------------------------- //

inline BOOL d3d_FlushPolyQueue(DeferredPoly *pList, DrawPolyFn fn, BOOL bFree, DeferredPoly **ppDeferred)
{
	DeferredPoly *pCur, *pNext, *pNew;
	BOOL bRet;

	bRet = FALSE;
	for (pCur=pList; pCur; pCur=pNext)
	{
		pNext = pCur->m_pNext;

		if ((pCur->m_pPoly->m_pSurface->m_Flags & SURF_PANTEXTURE) && ppDeferred != (DeferredPoly**)-1)
		{
			if ((pNew = (DeferredPoly*)sb_Allocate(&g_DeferredPolyBank)) != NULL)
			{
				bRet |= TRUE;
				pNew->m_pPoly = pCur->m_pPoly;
				pNew->m_ClipFlags = pCur->m_ClipFlags;
				pNew->m_pNext = *ppDeferred;
				*ppDeferred = pNew;
			}
		}
		else
		{
			g_ClipFlags = pCur->m_ClipFlags;
			bRet |= fn(pCur->m_pPoly);
		}

		if (bFree)
			sb_Free(&g_DeferredPolyBank, pCur);
	}

	return(bRet);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_QueueLMPoly   [0x100338a0]
//
//	PURPOSE:	The world polygon callback for one-pass lightmaps: adds
//				the polygon to the list of its texture.
//
//	RETAIL BUG:	The two sb_Allocate results are not tested for NULL.
// ----------------------------------------------------------------------- //

void d3d_QueueLMPoly(WorldPoly *pPoly)
{
	SharedTexture *pTexture;
	PolyGroup *pGroup;
	DeferredPoly *pRef;

	pTexture = pPoly->m_pSurface->m_pTexture;
	pGroup = pTexture->m_pGroup;
	if (!pGroup || !g_pPolyGroups)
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
	pRef->m_ClipFlags = g_ClipFlags;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetLightmapTextureStages   [0x10033950]
//
//	PURPOSE:	Sets the texture stages for one-pass lightmaps: stage 0
//				modulates the texture with the diffuse color, stage 1
//				adds the lightmap (or shows only the lightmap).
// ----------------------------------------------------------------------- //

void d3d_SetLightmapTextureStages()
{
	DWORD colorOp;

	g_pD3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	g_pD3DDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	g_pD3DDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);

	colorOp = D3DTOP_MODULATE;
	if(g_bSaturate == 1)
		colorOp = D3DTOP_MODULATE2X;

	if(g_CV_LightmapsOnly)
		g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	else
		g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, colorOp);

	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ResetTextureStages   [0x10033a00]
//
//	PURPOSE:	Turns off texture stage 1.
// ----------------------------------------------------------------------- //

void d3d_ResetTextureStages()
{
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	g_pD3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_XFormClipLM   [0x10033a30]
//
//	PURPOSE:	d3d_XFormClip (d3d_clip.h) for the vertices with two pairs
//				of texture coordinates. It is not an inline function. The
//				name is ours.
//
//	NEAR:		The order of the loads in the sums of the transform is
//				different. Retail stores m_fRHW and loads it again.
// ----------------------------------------------------------------------- //

BOOL d3d_XFormClipLM(LMVert **ppVerts, int *pnVerts, ViewParams *pParams, DWORD unused)
XFORM_CLIP_BODY(LMVert)
