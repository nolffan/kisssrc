// drawoverlays.cpp -- the global pan texture on the world.
//
// d3d.ren 0x10020d10 .. 0x10021860: 4 functions, 2896 bytes.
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
// Functions (retail address, size, name):
//   0x10020d10   384  d3d_DrawOverlays
//   0x10020e90  2336  d3d_DrawPanPoly (static: eax only)
//   0x100217b0    96  d3d_QueueTexturedPoly
//   0x10021810    80  d3d_SetupPanCoords

//
// Compiler flags: /Qip (not /Ot: retail pushes the arguments; per-file
// flags in d3d.dsp). The status of each function is in its ROUTINE
// comment (NEAR), or it is identical.

// Includes...

#include "r_types.h"
#include <math.h>
#include <string.h>
#include "d3d_state.h"


#include "common_draw.h"
#include "d3d_clip.h"
#include "texbind.h"

// The vectors are the SDK's DVector (its assignment copies x, y, z).

// A dynamic light that touches a polygon (a singly linked list).


// A polygon in a list (bank g_DeferredPolyBank, 0x18 bytes).

// The polygons of one texture (bank g_PolyGroupBank, 0x0c bytes).

// The global pan texture (RenderStruct +0xe0 (?)): a texture that is
// mapped on the world in the X and Z directions.

// common_draw.cpp


// d3d_draw.cpp
extern PolyGroup	*g_pPolyGroups;			// 0x10045fb8: the texture groups of the texture pass
extern StructBank	g_PolyGroupBank;			// 0x10045fbc: the PolyGroup bank
extern StructBank	g_DeferredPolyBank;			// 0x10045fd8: the DeferredPoly bank
extern DWORD		g_nTLVertPool;				// 0x10046010
extern DWORD		g_nTLVertPool14;			// 0x10046014: the vertices used in g_TLVertPool
extern ClipVert		*g_TLVertPool;				// 0x10046018

BOOL	d3d_GrowTLVertPool(DWORD nWanted);		// 0x10010890 (d3d_draw.cpp)



// Defines...


#define MAX_PANPOLY_VERTS	32
#define TLPOOL_GROWBY		1500


// Inlines...

// Puts a polygon on the texture group of its texture, for the texture
// pass (as lmsurfaces.cpp).
inline DeferredPoly* d3d_QueueTexturePass(WorldPoly *pPoly, int nVerts)
{
	SharedTexture *pTexture;
	PolyGroup *pGroup;
	DeferredPoly *pRef;

	pTexture = pPoly->m_pSurface->m_pTexture;
	pGroup = pTexture->m_pGroup;
	if(!pGroup)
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
	pRef->m_nVerts = nVerts;
	return(pRef);
}

// Gives the vertices of a polygon to draw (as d3d_GetPolyVertices,
// drawworldmodel 0x10027640).
inline void d3d_GetPanPolyVertices(WorldPoly *pPoly, SPolyVertex **ppVerts, DWORD *pnVerts)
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

// Adds the dynamic lights that touch a polygon to the colors of its
// vertices.
//
// RETAIL BUG: the loop uses m_nVertices, not the vertex count of
// d3d_GetPanPolyVertices. With FixTJunc the two counts are different.
inline void d3d_LightPanPoly(WorldPoly *pPoly, ClipVert *pVerts)
{
	ClipVert *pOut;
	DWORD i;
	LightLink *pLightLink;
	LTObject *pLight;
	DPlane *pPlane;
	DVector vLightPos, vDelta;
	float dist, radius, distSqr, scale, oneOverRadius, radiusSqr;
	float fR, fG, fB;
	DWORD r, g, b;
	long newR, newG, newB;

	for(pLightLink=pPoly->m_pLights; pLightLink; pLightLink=pLightLink->m_pNext)
	{
		pLight = pLightLink->m_pLight;
		vLightPos.x = pLight->m_Pos.x;
		vLightPos.y = pLight->m_Pos.y;
		vLightPos.z = pLight->m_Pos.z;
		b = pLight->m_ColorB;
		g = pLight->m_ColorG;
		r = pLight->m_ColorR;
		g_nLightTests++;

		pPlane = pPoly->m_pSurface->m_pPlane;
		dist = pPlane->m_Normal.x*pLight->m_Pos.x + pPlane->m_Normal.y*pLight->m_Pos.y + pPlane->m_Normal.z*pLight->m_Pos.z - pPlane->m_Dist;
		fR = (float)r - (255.0f - (float)r);
		fG = (float)g - (255.0f - (float)g);
		fB = (float)b - (255.0f - (float)b);
		if(0.0f > dist)
			dist = -dist;

		radius = ((DynamicLight*)pLight)->m_LightRadius;
		if(dist < radius)
		{
			oneOverRadius = 1.0f / radius;
			radiusSqr = radius * radius;

			pOut = pVerts;
			for(i=pPoly->m_nVertices; i; i--)
			{
				vDelta.x = pOut->m_vPos.x - vLightPos.x;
				vDelta.y = pOut->m_vPos.y - vLightPos.y;
				vDelta.z = pOut->m_vPos.z - vLightPos.z;
				distSqr = vDelta.x*vDelta.x + vDelta.y*vDelta.y + vDelta.z*vDelta.z;
				if(radiusSqr > distSqr)
				{
					scale = 1.0f - (float)sqrt(distSqr) * oneOverRadius;
					newR = pOut->m_Color[2] + (long)(fR * scale);
					newG = pOut->m_Color[1] + (long)(fG * scale);
					newB = pOut->m_Color[0] + (long)(fB * scale);

					if(newR > 255) newR = 255; else if(newR < 0) newR = 0;
					if(newG > 255) newG = 255; else if(newG < 0) newG = 0;
					if(newB > 255) newB = 255; else if(newB < 0) newB = 0;

					pOut->m_Color[1] = (BYTE)newG;
					pOut->m_Color[2] = (BYTE)newR;
					pOut->m_Color[0] = (BYTE)newB;
				}

				pOut++;
			}
		}
	}
}

// Copies nCount DWORDs from pSrc to pDest with inline assembly, as
// d3d_CopyDWords in lmsurfaces.cpp. Retail has the "repnz movsd" here
// (0x10021789), not a memcpy call.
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

// Globals...
//
// .bss 0x100466a0 .. 0x100466b3. icl puts .bss in the reverse order of
// definition: the first global here has the highest address.

float		g_fPanOffsetZ;					// 0x100466b0
float		g_fPanOffsetX;					// 0x100466ac
float		g_fPanScaleZ;					// 0x100466a8
float		g_fPanScaleX;					// 0x100466a4
DeferredPoly		*g_pPanPolies;					// 0x100466a0


// Functions...

void d3d_SetupPanCoords();
static void d3d_DrawPanPoly(WorldPoly *pPoly);

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawOverlays   [0x10020d10]
//
//	PURPOSE:	Draws the polygons that d3d_QueueTexturedPoly put in the
//				list, with the global pan texture.
//
// ----------------------------------------------------------------------- //

void d3d_DrawOverlays()
{
	DeferredPoly *pRef, *pNext;

	if(g_pPanPolies)
	{
		d3d_SetPolyTexture(g_pGlobalPan->m_pTexture, g_CurTextureStage);
		d3d_SetupPanCoords();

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
//	ROUTINE:	d3d_DrawPanPoly   [0x10020e90]
//
//	PURPOSE:	Draws one world polygon with the global pan texture, and
//				queues it for the texture pass.
//
//	NEAR:		2368 bytes, retail 2336. The vertex copy loop is near. The
//				light part is different: retail keeps the temporaries as
//				doubles, puts _ftol inline, and adds the distance terms in
//				another order (the same differences as
//				d3d_DrawGouraudPoly).
// ----------------------------------------------------------------------- //

static void d3d_DrawPanPoly(WorldPoly *pPoly)
{
	ClipVert verts[MAX_PANPOLY_VERTS], *pVerts, *pOut, *pStart;
	SPolyVertex *pSrc;
	DVector *pVec;
	DWORD nPolyVerts;
	int nVerts, i;
	DeferredPoly *pRef;

	pStart = verts;
	d3d_GetPanPolyVertices(pPoly, &pSrc, &nPolyVerts);
	nVerts = nPolyVerts;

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
		pOut->m_fV = (g_fPanOffsetZ + pVec->z) * g_fPanScaleZ;
		pOut->m_fU = (g_fPanOffsetX + pVec->x) * g_fPanScaleX;
		pOut++;
		pSrc++;
	}

	pVerts = pStart;

	d3d_LightPanPoly(pPoly, verts);

	if(!d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0))
		return;

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
		D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);

	pRef = d3d_QueueTexturePass(pPoly, nVerts);
	if(pVerts == verts)
		pRef->m_bTransform = FALSE;
	else
		pRef->m_bTransform = TRUE;
	pRef->m_ClipFlags = g_ClipFlags;

	if(g_nTLVertPool14 + nVerts > g_nTLVertPool)
	{
		if(!d3d_GrowTLVertPool(g_nTLVertPool + nVerts + TLPOOL_GROWBY))
			return;
	}

	d3d_CopyDWords(&g_TLVertPool[g_nTLVertPool14], pVerts, nVerts * (sizeof(ClipVert) / 4));
	g_nTLVertPool14 += nVerts;
	g_nWorldPoliesDrawn += 1;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_QueueTexturedPoly   [0x100217b0]
//
//	PURPOSE:	Puts a world polygon in the list of d3d_DrawOverlays.
//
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
//	ROUTINE:	d3d_SetupPanCoords   [0x10021810]
//
//	PURPOSE:	Sets the scale and the offset of the pan texture
//				coordinates.
// ----------------------------------------------------------------------- //

void d3d_SetupPanCoords()
{
	if(g_pGlobalPan)
	{
		g_fPanScaleX = g_TextureScale[g_b1PassLightmaps][0] / g_pGlobalPan->m_ScaleX;
		g_fPanScaleZ = g_TextureScale[g_b1PassLightmaps][1] / g_pGlobalPan->m_ScaleZ;
		g_fPanOffsetX = g_pGlobalPan->m_OffsetX;
		g_fPanOffsetZ = g_pGlobalPan->m_OffsetZ;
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
	ClipVert *pOut;
	DWORD i;
	LightLink *pLightLink;
	LTObject *pLight;
	DPlane *pPlane;
	DVector vLightPos, vDelta;
	float dist, radius, distSqr, scale, oneOverRadius, radiusSqr;
	float fR, fG, fB;
	DWORD r, g, b;
	long newR, newG, newB;

	for(pLightLink=pPoly->m_pLights; pLightLink; pLightLink=pLightLink->m_pNext)
	{
		pLight = pLightLink->m_pLight;
		vLightPos.x = pLight->m_Pos.x;
		vLightPos.y = pLight->m_Pos.y;
		vLightPos.z = pLight->m_Pos.z;
		b = pLight->m_ColorB;
		g = pLight->m_ColorG;
		r = pLight->m_ColorR;
		g_nLightTests++;

		pPlane = pPoly->m_pSurface->m_pPlane;
		dist = pPlane->m_Normal.x*pLight->m_Pos.x + pPlane->m_Normal.y*pLight->m_Pos.y + pPlane->m_Normal.z*pLight->m_Pos.z - pPlane->m_Dist;
		fR = (float)r - (255.0f - (float)r);
		fG = (float)g - (255.0f - (float)g);
		fB = (float)b - (255.0f - (float)b);
		if(0.0f > dist)
			dist = -dist;

		radius = ((DynamicLight*)pLight)->m_LightRadius;
		if(dist < radius)
		{
			oneOverRadius = 1.0f / radius;
			radiusSqr = radius * radius;

			pOut = pVerts;
			for(i=pPoly->m_nVertices; i; i--)
			{
				vDelta.x = pOut->m_vPos.x - vLightPos.x;
				vDelta.y = pOut->m_vPos.y - vLightPos.y;
				vDelta.z = pOut->m_vPos.z - vLightPos.z;
				distSqr = vDelta.x*vDelta.x + vDelta.y*vDelta.y + vDelta.z*vDelta.z;
				if(radiusSqr > distSqr)
				{
					scale = 1.0f - (float)sqrt(distSqr) * oneOverRadius;
					newR = pOut->m_Color[2] + (long)(fR * scale);
					newG = pOut->m_Color[1] + (long)(fG * scale);
					newB = pOut->m_Color[0] + (long)(fB * scale);

					if(newR > 255) newR = 255; else if(newR < 0) newR = 0;
					if(newG > 255) newG = 255; else if(newG < 0) newG = 0;
					if(newB > 255) newB = 255; else if(newB < 0) newB = 0;

					pOut->m_Color[1] = (BYTE)newG;
					pOut->m_Color[2] = (BYTE)newR;
					pOut->m_Color[0] = (BYTE)newB;
				}

				pOut++;
			}
		}
	}
}
