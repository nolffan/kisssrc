// drawsprite.cpp -- sprites: the queues and the draw.
//
// d3d.ren 0x100243f0 .. 0x10027640: 6 functions, 12880 bytes.
//
// Sprites (the module table type 3: 0x10025e70, 0x10025ea0) and their
// draw: the two sprite queues (normal, and FLAG_SPRITE_NOZ), the flat
// sprite draw 0x100260a0 and the rotatable sprite draw 0x10024460.
//
// Evidence: Register entry 0x100260a8 is called in 0x10025f30 ..
// 0x100260a0. 0x10024460 is static: it has only a register entry (eax,
// edx, ecx, st0 and two stack arguments), and only 0x100260a0 calls it.
// 0x100243f0 is the SDK's __inline MatVMul (matrix_ops.h). icl did not
// inline it in the large 0x10024460 (it inlined it in 0x100260a0), so it
// is a COMDAT copy of this file. Its only caller is 0x10024460. The .data
// 0x10041a70 and 0x10041a80 (the vertex orders) and the .bss 0x10047790 ..
// 0x100477a7 (the two queues) are used only here.
//
// Related source: PH drawsprite.cpp (d3d_DrawFlatSprite,
// d3d_DrawRotatableSprite, d3d_ClipSprite, d3d_ClipPoly)
//
// Functions (retail address, size, name):
//   0x100243f0   112  MatVMul (SDK matrix_ops.h, COMDAT)
//   0x10024460  6672  d3d_DrawRotatableSprite (static)
//   0x10025e70    48  d3d_SpritePreFrame (module table type 3)
//   0x10025ea0   144  d3d_ProcessSprite (module table type 3)
//   0x10025f30   368  d3d_DrawSprites
//   0x100260a0  5536  d3d_DrawSprite


// Includes...

#include "r_types.h"
#include "visibleset.h"
#include <windows.h>
#include <math.h>
#include <ddraw.h>
#include <d3d.h>


// The SDK class has an empty constructor. With it, the compiler keeps
// the vector locals in memory (retail stores them with "fsts").


// The tag is not the SDK's DPlane_t: with the empty constructor of
// DVector, icl makes an unused DPlane_t constructor here, and the one of
// drawmodel.cpp (0x1000a810) is not a COMDAT. The layout is the SDK's.


#define VEC_DOT(v1, v2) ( (v1).x*(v2).x + (v1).y*(v2).y + (v1).z*(v2).z )

#define VEC_SUB(d, v1, v2) \
	{\
	(d).x = (v1).x - (v2).x;\
	(d).y = (v1).y - (v2).y;\
	(d).z = (v1).z - (v2).z;\
	}

#define VEC_CROSS(dest, v1, v2) \
	{\
	(dest).x = ((v2).y*(v1).z - (v2).z*(v1).y);\
	(dest).y = ((v2).z*(v1).x - (v2).x*(v1).z);\
	(dest).z = ((v2).x*(v1).y - (v2).y*(v1).x);\
	}

#define VEC_MAGSQR(v) ((v).x*(v).x + (v).y*(v).y + (v).z*(v).z)
#define VEC_MAG(v) ((float)sqrt(VEC_MAGSQR(v)))

#define VEC_NORM(v) \
	{\
		float __temp_normalizer_____;\
		__temp_normalizer_____ = 1.0f / VEC_MAG(v);\
		(v).x *= __temp_normalizer_____;\
		(v).y *= __temp_normalizer_____;\
		(v).z *= __temp_normalizer_____;\
	}


__inline float d3d_Floor(float val)
{
	return((float)floor(val));
}

inline long RoundFloatToLong(float val)
{
	long ret;

	__asm
	{
		fld		val
		fistp	ret
	}

	return(ret);
}


// Defines...

#define FLAG_ROTATEABLESPRITE	(1<<3)
#define FLAG_GLOWSPRITE			(1<<5)
#define FLAG_SATURATE			(1<<4)		// KISS
#define FLAG_REALLYCLOSE		(1<<6)
#define FLAG_SPRITEBIAS			(1<<6)
#define FLAG_SPRITE_NOZ			(1<<7)
#define FLAG_NOLIGHT			(1<<9)

#define INVALID_HPOLY			0xFFFFFFFF

// The clip planes of g_ClipFlags.
#define CPLANE_NEAR				0x01
#define CPLANE_FAR				0x02
#define CPLANE_LEFT				0x04
#define CPLANE_TOP				0x08
#define CPLANE_RIGHT			0x10
#define CPLANE_BOTTOM			0x20
#define CPLANE_ALL				0x3F

#define SPRITE_RADIUS_SCALE		362.03867f		// 256 * sqrt(2)
#define SPRITE_MINZ				7.0f
#define SPRITE_POSITION_ZBIAS	-20.0f

#define MAX_SPRITE_CLIPVERTS	300


// Structures...

// The engine's texture (only the render data is used here).

// A frame of a sprite animation.


// OT_SPRITE (de_objects.h SpriteInstance).

// The 32-byte TL vertex (D3DTLVERTEX, FVF 0x1c4) as the clippers see it.
// This file keeps its own copy of ClipVert (clipvert.h has the shared
// one). With clipvert.h (its color union) d3d_DrawRotatableSprite and
// d3d_DrawSprite change. The layout is the same.

// A fixed array of clip vertices. Its constructor is not inline: the
// calls go to 0x1001b190 (an empty function that ICF shares with
// drawlight.cpp).
template<class T, int N>
class CFixedArray
{
public:
				CFixedArray(int nElements);

	T			m_Array[N];
};


// A color as the vertices use it.
struct SpriteColor
{
	BYTE		b, g, r, a;
};

// A texture in video memory (d3d_state.h, range B).

// The engine's RenderStruct (render.h): only +0x40 here.

// common_draw.cpp: the view state (only the fields used here).

// The world's light grid (one sample of 4 bytes per cell: b, g, r, a).


// The world of the scene (common_draw.cpp g_pRenderWorld).

// The scene description of the engine (only +0x0c here).

// A link of an object queue (0x10 bytes, from g_ObjectLinkBank).

// StdLith struct_bank.h.


// The counters (counter.h).


#include "counter.h"
#include "common_draw.h"

extern StructBank		g_ObjectLinkBank;			// 0x10045a98 (common_init.cpp)
extern DLink			g_TextureList;				// 0x10041958 (d3d_texture.cpp)
extern DWORD			g_CurTextureStage;			// 0x1004603c (d3d_init.cpp)
extern BOOL				g_bZBufferEnable;			// 0x100461f4 (d3d_init.cpp)
extern LPDIRECT3DDEVICE3	g_pD3DDevice;			// 0x100461f8 (d3d_init.cpp)
extern float			g_TextureScale[2][2];		// 0x10046510 (d3d_texture.cpp)
extern RTexture			*g_pCurTexture[2];			// 0x10046520 (d3d_texture.cpp)

int		d3d_SetTexture(void *pTexture, DWORD stage, DWORD flags);			// 0x10019690 (d3d_texture.cpp)
int		d3d_SetTextureStage(SharedTexture *pTexture, DWORD iStage);			// 0x10007d10 (drawpsys_tri.cpp)
void	d3d_SetupTransform(DVector *pPos, float *pRot, DVector *pScale, DMatrix *pMat);	// 0x10007b20 (drawpsys_tri.cpp)

// drawmodel_tri.cpp: the six clippers.
int ClipNear(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut);		// 0x10005f20
int ClipLeft(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut);		// 0x100061f0
int ClipTop(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut);		// 0x100064c0
int ClipRight(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut);		// 0x10006780
int ClipBottom(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut);	// 0x10006a40
int ClipFar(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut);		// 0x10006d10


// Globals...

// The corners of the rotatable sprite in the order that the view sees
// them, from the front and from the back.
DWORD		g_SpriteFrontOrder[4] = {0, 1, 2, 3};	// 0x10041a70
DWORD		g_SpriteBackOrder[4] = {3, 2, 1, 0};	// 0x10041a80

// The sprite queues (.bss is in the reverse order of definition).


// Inline functions...

// A texture's copy for a stage.
inline RTexture* d3d_FindStageTexture(RTexture *pTexture, DWORD iStage)
{
	while(pTexture)
	{
		if(pTexture->m_Stage == (BYTE)iStage)
			return pTexture;

		pTexture = pTexture->m_pNext;
	}

	return NULL;
}

// d3d_SetTextureDirect (drawpsys_tri.cpp 0x10007c60), inline.
inline void d3d_SetTextureDirectInline(RTexture *pTexture)
{
	DWORD iStage;
	float fInvWidth, fInvHeight;

	g_pCurTexture[pTexture->m_Stage] = pTexture;

	if(pTexture->m_FrameCode != g_CurFrameCode)
	{
		pTexture->m_Link.m_pPrev->m_pNext = pTexture->m_Link.m_pNext;
		pTexture->m_Link.m_pNext->m_pPrev = pTexture->m_Link.m_pPrev;
		dl_Insert(g_TextureList.m_pPrev, &pTexture->m_Link);
		g_pStruct->m_nTrisDrawn += pTexture->m_MemoryUse;
		pTexture->m_FrameCode = g_CurFrameCode;
	}

	g_pD3DDevice->SetTexture(pTexture->m_Stage, pTexture->m_pD3DTexture);

	fInvWidth = pTexture->m_fInvWidth;
	iStage = pTexture->m_Stage;
	fInvHeight = pTexture->m_fInvHeight;
	g_nTextureBinds++;
	g_TextureScale[iStage][0] = fInvWidth;
	g_TextureScale[iStage][1] = fInvHeight;
}

// d3d_SetTextureStage (drawpsys_tri.cpp 0x10007d10), inline.
inline int d3d_SetTextureStageInline(SharedTexture *pTexture, DWORD iStage)
{
	RTexture *pRenderData, *pCur;

	pRenderData = pTexture->m_pRenderData;

	if(pRenderData)
		pCur = d3d_FindStageTexture(pRenderData, iStage);
	else
		pCur = NULL;

	if(pCur)
	{
		if(pCur == g_pCurTexture[iStage])
			return(TRUE);
	}
	else if(pRenderData)
	{
		pCur = (RTexture*)d3d_SetTexture(pTexture, iStage, TRUE);
		if(!pCur)
			return(FALSE);

		pCur->m_pNext = pRenderData->m_pNext;
		pRenderData->m_pNext = pCur;
	}
	else
	{
		pCur = (RTexture*)d3d_SetTexture(pTexture, iStage, FALSE);
		if(!pCur)
			return(FALSE);
	}

	d3d_SetTextureDirectInline(pCur);
	return(TRUE);
}

// The light of the world's light grid at a point (the eight cells around
// it). pColor gets b, g, r. (d3d_matrix.cpp 0x10009670 is the same code.)
inline void d3d_GetLightGridColorInline(LightTable *pGrid, DVector *pPos, BYTE *pColor)
{
	int iCell[3];
	DVector v;
	DVector vSample[8];
	DVector vLeft, vRight, vNear, vFar;
	DVector vInv;
	DVector vColor;
	BYTE *pCell;

	v.x = pPos->x - pGrid->m_Origin.x;
	v.y = pPos->y - pGrid->m_Origin.y;
	v.z = pPos->z - pGrid->m_Origin.z;
	v.x *= pGrid->m_InvCellSize.x;
	v.y *= pGrid->m_InvCellSize.y;
	v.z *= pGrid->m_InvCellSize.z;

	iCell[0] = (int)v.x;
	iCell[1] = (int)v.y;
	iCell[2] = (int)v.z;

	iCell[0] = (iCell[0] < 0) ? 0 : ((iCell[0] > pGrid->m_MaxX) ? pGrid->m_MaxX : iCell[0]);
	iCell[1] = (iCell[1] < 0) ? 0 : ((iCell[1] > pGrid->m_MaxY) ? pGrid->m_MaxY : iCell[1]);
	iCell[2] = (iCell[2] < 0) ? 0 : ((iCell[2] > pGrid->m_MaxZ) ? pGrid->m_MaxZ : iCell[2]);

	v.x -= d3d_Floor(v.x);
	v.y -= d3d_Floor(v.y);
	v.z -= d3d_Floor(v.z);

	vInv.y = 1.0f - v.y;
	vInv.x = 1.0f - v.x;
	vInv.z = 1.0f - v.z;

	pCell = pGrid->m_pData + (iCell[0] + pGrid->m_YStride * iCell[1] + pGrid->m_ZStride * iCell[2]) * 4;

	vSample[0].x = pCell[pGrid->m_YStride*4 + 2];
	vSample[0].y = pCell[pGrid->m_YStride*4 + 1];
	vSample[0].z = pCell[pGrid->m_YStride*4 + 0];
	vSample[1].x = pCell[pGrid->m_YStride*4 + 6];
	vSample[1].y = pCell[pGrid->m_YStride*4 + 5];
	vSample[1].z = pCell[pGrid->m_YStride*4 + 4];
	vSample[2].x = pCell[2];
	vSample[2].y = pCell[1];
	vSample[2].z = pCell[0];
	vSample[3].x = pCell[6];
	vSample[3].y = pCell[5];
	vSample[3].z = pCell[4];

	pCell += pGrid->m_ZStride * 4;

	vSample[4].x = pCell[pGrid->m_YStride*4 + 2];
	vSample[4].y = pCell[pGrid->m_YStride*4 + 1];
	vSample[4].z = pCell[pGrid->m_YStride*4 + 0];
	vSample[5].x = pCell[pGrid->m_YStride*4 + 6];
	vSample[5].y = pCell[pGrid->m_YStride*4 + 5];
	vSample[5].z = pCell[pGrid->m_YStride*4 + 4];
	vSample[6].x = pCell[2];
	vSample[6].y = pCell[1];
	vSample[6].z = pCell[0];
	vSample[7].x = pCell[6];
	vSample[7].y = pCell[5];
	vSample[7].z = pCell[4];

	vLeft.x = v.y * vSample[0].x + vInv.y * vSample[2].x;
	vLeft.y = v.y * vSample[0].y + vInv.y * vSample[2].y;
	vLeft.z = v.y * vSample[0].z + vInv.y * vSample[2].z;

	vRight.x = v.y * vSample[1].x + vInv.y * vSample[3].x;
	vRight.y = v.y * vSample[1].y + vInv.y * vSample[3].y;
	vRight.z = v.y * vSample[1].z + vInv.y * vSample[3].z;

	vNear.x = v.x * vRight.x + vInv.x * vLeft.x;
	vNear.y = v.x * vRight.y + vInv.x * vLeft.y;
	vNear.z = v.x * vRight.z + vInv.x * vLeft.z;

	vLeft.x = v.y * vSample[4].x + vInv.y * vSample[6].x;
	vLeft.y = v.y * vSample[4].y + vInv.y * vSample[6].y;
	vLeft.z = v.y * vSample[4].z + vInv.y * vSample[6].z;

	vRight.x = v.y * vSample[5].x + vInv.y * vSample[7].x;
	vRight.y = v.y * vSample[5].y + vInv.y * vSample[7].y;
	vRight.z = v.y * vSample[5].z + vInv.y * vSample[7].z;

	vFar.x = v.x * vRight.x + vInv.x * vLeft.x;
	vFar.y = v.x * vRight.y + vInv.x * vLeft.y;
	vFar.z = v.x * vRight.z + vInv.x * vLeft.z;

	vColor.x = v.z * vFar.x + vInv.z * vNear.x;
	vColor.y = v.z * vFar.y + vInv.z * vNear.y;
	vColor.z = v.z * vFar.z + vInv.z * vNear.z;

	pColor[2] = (BYTE)vColor.x;
	pColor[1] = (BYTE)vColor.y;
	pColor[0] = (BYTE)vColor.z;
}

// The light of a sprite: the light grid, the object's color and the
// dynamic lights, or (FLAG_NOLIGHT) only the object's color.
inline void d3d_GetSpriteColor(LTObject *pObject, SpriteColor *pColor)
{
	BYTE lightColor[3];
	DVector vAdd;
	float r, g, b;

	pColor->a = pObject->m_ColorA;
	if(!(pObject->m_Flags & FLAG_NOLIGHT))
	{
		d3d_GetLightGridColorInline(&g_pRenderWorld->m_LightTable, &pObject->m_Pos, lightColor);
		d3d_GetDynamicLightColor(pObject, &vAdd);

		r = (float)lightColor[2] + (float)pObject->m_ColorR * g_vLightScale.x + vAdd.x;
		if(r < 0.0f)
			r = 0.0f;
		else if(r > 255.0f)
			r = 255.0f;

		g = (float)lightColor[1] + (float)pObject->m_ColorG * g_vLightScale.y + vAdd.y;
		if(g < 0.0f)
			g = 0.0f;
		else if(g > 255.0f)
			g = 255.0f;

		b = (float)lightColor[0] + (float)pObject->m_ColorB * g_vLightScale.z + vAdd.z;
		if(b < 0.0f)
			b = 0.0f;
		else if(b > 255.0f)
			b = 255.0f;

		pColor->r = (BYTE)RoundFloatToLong(r);
		pColor->g = (BYTE)RoundFloatToLong(g);
		pColor->b = (BYTE)RoundFloatToLong(b);
	}
	else
	{
		pColor->r = (BYTE)RoundFloatToLong((float)pObject->m_ColorR * g_vLightScale.x);
		pColor->g = (BYTE)RoundFloatToLong((float)pObject->m_ColorG * g_vLightScale.y);
		pColor->b = (BYTE)RoundFloatToLong((float)pObject->m_ColorB * g_vLightScale.z);
	}
}

// Clips a polygon against the planes in nClipFlags, into the clip
// scratch buffer. FALSE when nothing is left.
inline BOOL d3d_ClipPoly(DWORD nClipFlags, ClipVert **ppVerts, int *pnVerts)
{
	ClipVert *pOut;
	ClipVert *pVerts;
	int nVerts;
	BYTE nearPlane, leftPlane, topPlane, rightPlane, bottomPlane, farPlane;

	pOut = g_pClipScratch;
	nVerts = *pnVerts;
	pVerts = *ppVerts;

	if(nClipFlags & CPLANE_NEAR)
	{
		if(!ClipNear(&nearPlane, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if(nClipFlags & CPLANE_LEFT)
	{
		if(!ClipLeft(&leftPlane, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if(nClipFlags & CPLANE_TOP)
	{
		if(!ClipTop(&topPlane, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if(nClipFlags & CPLANE_RIGHT)
	{
		if(!ClipRight(&rightPlane, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if(nClipFlags & CPLANE_BOTTOM)
	{
		if(!ClipBottom(&bottomPlane, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if(nClipFlags & CPLANE_FAR)
	{
		if(!ClipFar(&farPlane, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}

	*pnVerts = nVerts;
	*ppVerts = pVerts;
	return(TRUE);
}

// A camera-space vertex to the screen.
inline void d3d_ProjectVert(ClipVert *pVert)
{
	float rhw;

	rhw = 1.0f / pVert->m_vPos.z;
	pVert->m_fRHW = rhw;
	pVert->m_vPos.x = (pVert->m_vPos.x*g_ViewParams.m_fProjX + pVert->m_vPos.z*g_ViewParams.m_fProjXZ) * rhw;
	pVert->m_vPos.y = (pVert->m_vPos.y*g_ViewParams.m_fProjY + pVert->m_vPos.z*g_ViewParams.m_fProjYZ) * rhw;
	pVert->m_vPos.z = rhw * (pVert->m_vPos.z*g_ViewParams.m_fProjZW + g_ViewParams.m_fProjZ);
}

// A camera-space vertex to the screen, its z (and its 1/w) moved by
// fZBias: x and y project where the vertex is, so it keeps its size.
inline void d3d_ProjectBiasedVert(ClipVert *pVert, float fZBias)
{
	DVector vTemp, vBiased, vBiasedOut;

	MatVMul_H(&vTemp, &g_ViewParams.m_mProjection, &pVert->m_vPos);

	vBiased.x = pVert->m_vPos.x;
	vBiased.y = pVert->m_vPos.y;
	vBiased.z = pVert->m_vPos.z + fZBias;
	pVert->m_fRHW = MatVMul_H(&vBiasedOut, &g_ViewParams.m_mProjection, &vBiased);

	pVert->m_vPos.x = vTemp.x;
	pVert->m_vPos.y = vTemp.y;
	pVert->m_vPos.z = vBiasedOut.z;
}

// Clips the vertices of a sprite to the edges of the world polygon that
// it is clipped to (its ClipperPoly), when the viewer is in front of it.
// The vertices go into pOut.
inline BOOL d3d_ClipSprite(DWORD hPoly, ClipVert **ppPoints, int *pnPoints, ClipVert *pOut)
{
	DPlane thePlane;
	float dot, d1, d2, t;
	SPolyVertex *pPrevPoint, *pCurPoint, *pEndPoint;
	DVector vecTo;
	ClipVert *pVerts;
	int nVerts;
	WorldBsp *pBsp;
	WorldPoly *pPoly;
	DWORD iWorld, iPoly;
	int bInside[50], *pInside;
	int nInside, iPrev, iCur;
	ClipVert *pPrev, *pCur, *pEnd, *pOldOut;

	if(!g_pRenderWorld)
		return(FALSE);

	// Get the poly.
	iWorld = hPoly >> 16;
	iPoly = hPoly & 0xFFFF;
	if(iWorld == 0xFFFF)
	{
		pBsp = g_pRenderWorld->m_pWorldBsp;
	}
	else
	{
		if(iWorld >= g_pRenderWorld->m_nWorldModels)
			return(FALSE);

		pBsp = g_pRenderWorld->m_WorldModels[iWorld]->m_pOriginalBsp;
	}

	if(iPoly >= pBsp->m_nNodes)
		return(FALSE);

	pPoly = pBsp->m_Nodes[iPoly].m_pPoly;
	if(!pPoly)
		return(FALSE);

	// First see if the viewer is on the front side of the poly.
	dot = VEC_DOT(g_ViewParams.m_Pos, pPoly->m_pSurface->m_pPlane->m_Normal) - pPoly->m_pSurface->m_pPlane->m_Dist;
	if(dot <= 0.01f)
		return(FALSE);

	pVerts = *ppPoints;
	nVerts = *pnPoints;

	// Clip on each edge plane.
	pEndPoint = &pPoly->m_Vertices[pPoly->m_nVertices];
	pPrevPoint = pEndPoint - 1;
	for(pCurPoint=pPoly->m_Vertices; pCurPoint != pEndPoint; )
	{
		VEC_SUB(vecTo, *(&pCurPoint->m_Vertex->m_Vec), *(&pPrevPoint->m_Vertex->m_Vec));
		VEC_CROSS(thePlane.m_Normal, vecTo, pPoly->m_pSurface->m_pPlane->m_Normal);
		VEC_NORM(thePlane.m_Normal);
		thePlane.m_Dist = VEC_DOT(thePlane.m_Normal, *(&pCurPoint->m_Vertex->m_Vec));

		g_nClipTests++;

		nInside = 0;
		pCur = pVerts;
		pEnd = pCur + nVerts;
		pInside = bInside;
		while(pCur != pEnd)
		{
			*pInside = (VEC_DOT(thePlane.m_Normal, pCur->m_vPos) - thePlane.m_Dist > 0.0f);
			nInside += *pInside;
			++pInside;
			++pCur;
		}

		if(nInside == 0)
		{
			return(FALSE);
		}
		else if(nInside != nVerts)
		{
			pOldOut = pOut;

			iPrev = nVerts - 1;
			pPrev = pVerts + iPrev;
			for(iCur=0; iCur < nVerts; iCur++)
			{
				pCur = pVerts + iCur;

				if(bInside[iPrev])
					*pOut++ = *pPrev;

				if(bInside[iPrev] != bInside[iCur])
				{
					d1 = VEC_DOT(thePlane.m_Normal, pPrev->m_vPos) - thePlane.m_Dist;
					d2 = VEC_DOT(thePlane.m_Normal, pCur->m_vPos) - thePlane.m_Dist;
					t = -d1 / (d2 - d1);
					pOut->m_vPos.x = pPrev->m_vPos.x + ((pCur->m_vPos.x - pPrev->m_vPos.x) * t);
					pOut->m_vPos.y = pPrev->m_vPos.y + ((pCur->m_vPos.y - pPrev->m_vPos.y) * t);
					pOut->m_vPos.z = pPrev->m_vPos.z + ((pCur->m_vPos.z - pPrev->m_vPos.z) * t);
					pOut->m_fU = pPrev->m_fU + ((pCur->m_fU - pPrev->m_fU) * t);
					pOut->m_fV = pPrev->m_fV + ((pCur->m_fV - pPrev->m_fV) * t);
					((BYTE*)&pOut->m_Diffuse)[2] = (BYTE)RoundFloatToLong((float)(((BYTE*)&pPrev->m_Diffuse)[2]) + (float)(((BYTE*)&pCur->m_Diffuse)[2] - ((BYTE*)&pPrev->m_Diffuse)[2]) * t);
					((BYTE*)&pOut->m_Diffuse)[1] = (BYTE)RoundFloatToLong((float)(((BYTE*)&pPrev->m_Diffuse)[1]) + (float)(((BYTE*)&pCur->m_Diffuse)[1] - ((BYTE*)&pPrev->m_Diffuse)[1]) * t);
					((BYTE*)&pOut->m_Diffuse)[0] = (BYTE)RoundFloatToLong((float)(((BYTE*)&pPrev->m_Diffuse)[0]) + (float)(((BYTE*)&pCur->m_Diffuse)[0] - ((BYTE*)&pPrev->m_Diffuse)[0]) * t);
					((BYTE*)&pOut->m_Diffuse)[3] = (BYTE)RoundFloatToLong((float)(((BYTE*)&pPrev->m_Diffuse)[3]) + (float)(((BYTE*)&pCur->m_Diffuse)[3] - ((BYTE*)&pPrev->m_Diffuse)[3]) * t);
					++pOut;
				}

				iPrev = iCur;
				pPrev = pCur;
			}

			nVerts = pOut - pOldOut;
			pVerts = pOldOut;
			pOut += nVerts;
		}

		pPrevPoint = pCurPoint;
		++pCurPoint;
	}

	*ppPoints = pVerts;
	*pnPoints = nVerts;
	return(TRUE);
}


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawRotatableSprite   [0x10024460]
//
//	PURPOSE:	Draws a sprite as a quad in the object's rotation and
//				scale, facing the way that the view sees it, clipped to its
//				ClipperPoly.
//
//	NOTE:		scaleX and scaleY are not used. vCamPos is calculated but
//				not used.
//
// NEAR: the same size (6672 bytes). Retail has an inline fsqrt in the
// normal of the clip plane; ours calls _sqrt (this file needs /Oi for
// fsqrt). The FPU schedule of the light grid and the clip is different.
// Tried: one exit label for some or all of the returns.
// ----------------------------------------------------------------------- //

static void d3d_DrawRotatableSprite(ViewParams *pParams, LTObject *pObject, DVector *pPos,
	float scaleX, float scaleY, SharedTexture *pTex)
{
	CFixedArray<ClipVert, 4> verts(4);
	CFixedArray<ClipVert, MAX_SPRITE_CLIPVERTS> clippedVerts(MAX_SPRITE_CLIPVERTS);
	DMatrix mTransform;
	DVector vForward, vToView, vCamPos;
	ClipVert *pVerts, *pVert;
	int nVerts, i;
	DWORD *pOrder;
	SpriteColor color;
	DWORD specular;
	float fWidth, fHeight;
	float uMin, uMax, vMin, vMax;
	float fBias;
	SpriteInstance *pSprite;

	pSprite = (SpriteInstance*)pObject;

	if(!d3d_SetTextureStage(pTex, g_CurTextureStage))
		return;

	fWidth = (float)g_pCurTexture[g_CurTextureStage]->m_pSelf->m_Width;
	fHeight = (float)g_pCurTexture[g_CurTextureStage]->m_pSelf->m_Height;

	d3d_GetFogColor(&pObject->m_Pos, (BYTE*)&specular);

	uMax = (fWidth - 2.0f) * g_TextureScale[0][0];
	uMin = 2.0f * g_TextureScale[0][0];
	vMin = 2.0f * g_TextureScale[0][1];
	vMax = (fHeight - 2.0f) * g_TextureScale[0][1];

	d3d_SetupTransform(&pObject->m_Pos, (float*)&pObject->m_Rotation, &pObject->m_Scale, &mTransform);

	vForward.x = 0.0f;
	vForward.y = 0.0f;
	vForward.z = -1.0f;
	MatVMul_InPlace_3x3(&mTransform, &vForward);

	VEC_SUB(vToView, pParams->m_Pos, *pPos);
	if(VEC_DOT(vToView, vForward) < 0.0f)
		pOrder = g_SpriteBackOrder;
	else
		pOrder = g_SpriteFrontOrder;

	MatVMul(&vCamPos, &pParams->m_mWorldToCamera, &pObject->m_Pos);

	d3d_GetSpriteColor(pObject, &color);

	// The quad, in the sprite's own space.
	pVert = &verts.m_Array[pOrder[0]];
	pVert->m_Specular = specular;
	pVert->m_Diffuse = *(DWORD*)&color;
	pVert->m_fV = (float)vMin;
	pVert->m_vPos.z = 0.0f;
	pVert->m_fU = (float)uMin;
	pVert->m_vPos.y = (float)fHeight;
	pVert->m_vPos.x = -(float)fWidth;

	pVert = &verts.m_Array[pOrder[1]];
	pVert->m_Specular = specular;
	pVert->m_Diffuse = *(DWORD*)&color;
	pVert->m_fU = (float)uMax;
	pVert->m_vPos.z = 0.0f;
	pVert->m_fV = (float)vMin;
	pVert->m_vPos.y = (float)fHeight;
	pVert->m_vPos.x = (float)fWidth;

	pVert = &verts.m_Array[pOrder[2]];
	pVert->m_Specular = specular;
	pVert->m_Diffuse = *(DWORD*)&color;
	pVert->m_fU = (float)uMax;
	pVert->m_vPos.x = (float)fWidth;
	pVert->m_vPos.z = 0.0f;
	pVert->m_vPos.y = -(float)fHeight;
	pVert->m_fV = (float)vMax;

	pVert = &verts.m_Array[pOrder[3]];
	pVert->m_fV = (float)vMax;
	pVert->m_fU = (float)uMin;
	pVert->m_vPos.y = -(float)fHeight;
	pVert->m_vPos.x = -(float)fWidth;
	pVert->m_Specular = specular;
	pVert->m_Diffuse = *(DWORD*)&color;
	pVert->m_vPos.z = 0.0f;

	// Into world space.
	pVert = verts.m_Array;
	for(i=4; i; i--)
	{
		MatVMul_InPlace_H(&mTransform, &pVert->m_vPos);
		pVert++;
	}

	nVerts = 4;
	pVerts = verts.m_Array;
	if(pSprite->m_ClipperPoly != INVALID_HPOLY)
	{
		if(!d3d_ClipSprite(pSprite->m_ClipperPoly, &pVerts, &nVerts, clippedVerts.m_Array))
			return;
	}

	if(!g_ClipFlags)
	{
		// Directly to the screen.
		pVert = pVerts;
		for(i=nVerts; i; i--)
		{
			pVert->m_fRHW = MatVMul_InPlace_H(&g_ViewParams.m_mFullTransform, &pVert->m_vPos);
			pVert++;
		}
	}
	else
	{
		// To camera space, clip, and project.
		pVert = pVerts;
		for(i=nVerts; i; i--)
		{
			MatVMul_InPlace(&g_ViewParams.m_mWorldToCamera, &pVert->m_vPos);
			pVert++;
		}

		if(!d3d_ClipPoly(g_ClipFlags, &pVerts, &nVerts))
			return;

		pVert = pVerts;
		for(i=nVerts; i; i--)
		{
			d3d_ProjectVert(pVert);
			pVert++;
		}
	}

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
		D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProcessSprite   [0x1002fb90]
//
//	PURPOSE:	Puts a visible sprite in a set.
// ----------------------------------------------------------------------- //

void d3d_ProcessSprite(LTObject *pObject)
{
	if(!g_CV_DrawSprites)
		return;

	if(pObject->m_Flags & FLAG_SATURATE)
	{
		if(pObject->m_Flags & FLAG_REALLYCLOSE)
			d3d_GetVisibleSet()->m_CloseSaturationSprites.Add(pObject);
		else if(pObject->m_Flags & FLAG_SPRITE_NOZ)
			d3d_GetVisibleSet()->m_NoZSaturationSprites.Add(pObject);
		else
			d3d_GetVisibleSet()->m_SaturationSprites.Add(pObject);
	}
	else if(pObject->m_Flags & FLAG_REALLYCLOSE)
	{
		if(pObject->m_Flags & FLAG_SPRITE_NOZ)
			d3d_GetVisibleSet()->m_CloseNoZSprites.Add(pObject);
		else
			d3d_GetVisibleSet()->m_CloseSprites.Add(pObject);
	}
	else if(!(pObject->m_Flags & FLAG_SPRITE_NOZ))
		d3d_GetVisibleSet()->m_TranslucentSprites.Add(pObject);
	else
		d3d_GetVisibleSet()->m_NoZSprites.Add(pObject);
}


void d3d_DrawSprite(ViewParams *pParams, LTObject *pObject);
static void d3d_SortSprites(BaseObjectSet *pSet);


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawSprites   [0x1002fd00]
//
//	PURPOSE:	Draws the sprite sets, the far sprites first. The sprites
//				with FLAG_SPRITE_NOZ are last, with the Z buffer off.
// ----------------------------------------------------------------------- //

void d3d_DrawSprites()
{
	BaseObjectSet *pSprites, *pSaturation, *pNoZ, *pNoZSaturation;
	VisibleSet *pVisibleSet;
	BOOL bNoZSaturation;

	pNoZSaturation = NULL;
	pVisibleSet = d3d_GetVisibleSet();
	bNoZSaturation = FALSE;

	if(g_bReallyClose == 1)
	{
		pSprites = &pVisibleSet->m_CloseSprites;
		pSaturation = &pVisibleSet->m_CloseSaturationSprites;
		pNoZ = &pVisibleSet->m_CloseNoZSprites;
		g_ViewParams.m_NearZ = 0.01f;
		g_ClipFlags |= 1;
	}
	else
	{
		pNoZSaturation = &pVisibleSet->m_NoZSaturationSprites;
		pSprites = &pVisibleSet->m_TranslucentSprites;
		pSaturation = &pVisibleSet->m_SaturationSprites;
		pNoZ = &pVisibleSet->m_NoZSprites;
		if(pNoZSaturation->m_nObjects > 0)
			bNoZSaturation = TRUE;
	}

	if(pSprites->m_nObjects > 0)
	{
		d3d_SortSprites(pSprites);
		pSprites->Draw(&g_ViewParams, d3d_DrawSprite);
	}

	if(pSaturation->m_nObjects > 0 || bNoZSaturation == TRUE)
	{
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
		if(g_bSaturateCapable == 1)
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);

		if(pSaturation->m_nObjects > 0)
		{
			d3d_SortSprites(pSaturation);
			pSaturation->Draw(&g_ViewParams, d3d_DrawSprite);
		}

		if(bNoZSaturation == TRUE)
		{
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, FALSE);
			d3d_SortSprites(pNoZSaturation);
			pNoZSaturation->Draw(&g_ViewParams, d3d_DrawSprite);
		}

		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
		if(g_bSaturateCapable == 1)
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
	}

	if(pNoZ->m_nObjects > 0)
	{
		if(!bNoZSaturation)
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, FALSE);

		d3d_SortSprites(pNoZ);
		pNoZ->Draw(&g_ViewParams, d3d_DrawSprite);
	}

	if(bNoZSaturation == TRUE || pNoZ->m_nObjects > 0)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, g_bZBufferEnable);
}


// The sort of the sprites: a bucket for each range of the squared distance.
#define NUM_SPRITE_BUCKETS		11
#define MAX_BUCKET_SPRITES		1024

struct SpriteBucket
{
				SpriteBucket()	{m_nObjects = 0;}

	void		Add(LTObject *pObject)
	{
		if(m_nObjects < MAX_BUCKET_SPRITES)
			m_Objects[m_nObjects++] = pObject;
	}

	LTObject	*m_Objects[MAX_BUCKET_SPRITES];		// +0x0000
	int			m_nObjects;							// +0x1000
};

static SpriteBucket		g_SpriteBuckets[NUM_SPRITE_BUCKETS];	// 0x1016a678


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SortSprites   [0x1002fed0]
//
//	PURPOSE:	Sorts the sprites of a set by their distance (roughly).
// ----------------------------------------------------------------------- //

static void d3d_SortSprites(BaseObjectSet *pSet)
{
	DWORD i;
	int iBucket, iObject;
	LTObject *pObject;
	float dx, dy, dz, distSqr;

	for(iBucket=0; iBucket < NUM_SPRITE_BUCKETS; iBucket++)
		g_SpriteBuckets[iBucket].m_nObjects = 0;

	for(i=0; i < pSet->m_nObjects; i++)
	{
		pObject = pSet->m_pObjects[i];
		dx = pObject->m_Pos.x - g_ViewParams.m_Pos.x;
		dy = pObject->m_Pos.y - g_ViewParams.m_Pos.y;
		dz = pObject->m_Pos.z - g_ViewParams.m_Pos.z;
		distSqr = dx*dx + dy*dy + dz*dz;

		if(distSqr < 16384.0f)
		{
			if(distSqr < 1024.0f)
			{
				if(distSqr < 64.0f)
					g_SpriteBuckets[0].Add(pObject);
				else if(distSqr < 256.0f)
					g_SpriteBuckets[1].Add(pObject);
				else
					g_SpriteBuckets[2].Add(pObject);
			}
			else if(distSqr < 4096.0f)
				g_SpriteBuckets[3].Add(pObject);
			else
				g_SpriteBuckets[4].Add(pObject);
		}
		else if(distSqr < 1048576.0f)
		{
			if(distSqr < 65536.0f)
				g_SpriteBuckets[5].Add(pObject);
			else if(distSqr < 262144.0f)
				g_SpriteBuckets[6].Add(pObject);
			else
				g_SpriteBuckets[7].Add(pObject);
		}
		else if(distSqr < 4194304.0f)
			g_SpriteBuckets[8].Add(pObject);
		else if(distSqr < 16777216.0f)
			g_SpriteBuckets[9].Add(pObject);
		else
			g_SpriteBuckets[10].Add(pObject);
	}

	pSet->m_nObjects = 0;
	for(iBucket=0; iBucket < NUM_SPRITE_BUCKETS; iBucket++)
	{
		for(iObject=0; iObject < g_SpriteBuckets[iBucket].m_nObjects; iObject++)
			pSet->Add(g_SpriteBuckets[iBucket].m_Objects[iObject]);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawSprite   [0x100260a0]
//
//	PURPOSE:	Draws one sprite: a flat quad that faces the view, or (with
//				FLAG_ROTATEABLESPRITE) d3d_DrawRotatableSprite.
//
//	All the exits go to one label: retail has one epilogue only.
//
// NEAR: 5816 of 5528 bytes. The flow is the same. The FPU schedule and
// the spills (doubles) of the inline light grid code are different, and
// retail compares the constants of the clamps with "fld; fcomp st(1)".
// Tried: float or double sizes, the clamp forms of the glow factor.
// ----------------------------------------------------------------------- //

void d3d_DrawSprite(ViewParams *pParams, LTObject *pObject)
{
	ClipVert verts[4], *pVerts, *pVert;
	SpriteInstance *pSprite;
	SpriteEntry *pFrame;
	SharedTexture *pTex;
	RTexture *pTexture;
	DVector vCamPos, *pPos;
	SpriteColor color;
	DWORD specular;
	float fRadius, fDist, fFactor, fBias, scaleX, scaleY;
	float fWidth, fHeight, fSizeX, fSizeY;
	float uMin, uMax, vMin, vMax;
	DPlane *pPlane;
	int nVerts, i;

	pVerts = verts;
	pSprite = (SpriteInstance*)pObject;

	pFrame = ((SpriteTrackerFields*)&pSprite->m_SpriteTracker)->m_pCurFrame;
	if(!((SpriteTrackerFields*)&pSprite->m_SpriteTracker)->m_pCurAnim || !pFrame || !pFrame->m_pTex)
		goto Done;

	// Is it in the view frustum?
	fRadius = ((pObject->m_Scale.y < pObject->m_Scale.x) ? pObject->m_Scale.x : pObject->m_Scale.y) * SPRITE_RADIUS_SCALE;
	pPos = &pObject->m_Pos;

	g_ClipFlags = CPLANE_ALL;
	pPlane = pParams->m_ClipPlanes;
	for(i=0; i < 6; i++)
	{
		fDist = VEC_DOT(pPlane->m_Normal, pObject->m_Pos) - pPlane->m_Dist;
		if(fDist < -fRadius)
			goto Done;

		if(fDist > fRadius)
			g_ClipFlags &= ~(1 << i);

		pPlane++;
	}

	if(pObject->m_Flags & FLAG_ROTATEABLESPRITE)
	{
		d3d_DrawRotatableSprite(pParams, pObject, pPos, pObject->m_Scale.x, pObject->m_Scale.y, pFrame->m_pTex);
		goto Done;
	}

	pTex = pFrame->m_pTex;
	scaleY = pObject->m_Scale.y;
	scaleX = pObject->m_Scale.x;

	MatVMul(&vCamPos, &pParams->m_mWorldToCamera, &pObject->m_Pos);
	d3d_GetFogColor(pPos, (BYTE*)&specular);

	if(vCamPos.z <= SPRITE_MINZ)
		goto Done;

	if(!d3d_SetTextureStageInline(pTex, g_CurTextureStage))
		goto Done;

	pTexture = g_pCurTexture[g_CurTextureStage];
	fWidth = (float)pTexture->m_pSelf->m_Width;
	fHeight = (float)pTexture->m_pSelf->m_Height;

	fSizeY = scaleY * fHeight * pParams->m_fFovYScale;
	uMin = g_TextureScale[0][0] * 2.0f;
	vMax = (fHeight - 2.0f) * g_TextureScale[0][1];
	fSizeX = scaleX * fWidth * pParams->m_fFovXScale;
	vMin = 2.0f * g_TextureScale[0][1];
	uMax = (fWidth - 2.0f) * g_TextureScale[0][0];

	// A glow sprite gets smaller when the view comes near.
	if(pObject->m_Flags & FLAG_GLOWSPRITE)
	{
		fFactor = (vCamPos.z - 10.0f) * (1.0f / 490.0f);
		if(fFactor < 0.0f)
			fFactor = 0.0f;
		else if(fFactor > 1.0f)
			fFactor = 1.0f;

		fFactor = fFactor * 1.9f + 0.1f;
		fSizeX *= fFactor;
		fSizeY *= fFactor;
	}

	d3d_GetSpriteColor(pObject, &color);

	pVerts[0].m_vPos.x = vCamPos.x - (float)fSizeX;
	pVerts[0].m_vPos.y = vCamPos.y + (float)fSizeY;
	pVerts[0].m_vPos.z = vCamPos.z;
	pVerts[0].m_Diffuse = *(DWORD*)&color;
	pVerts[0].m_Specular = specular;
	pVerts[0].m_fU = (float)uMin;
	pVerts[0].m_fV = (float)vMin;

	pVerts[1].m_vPos.x = vCamPos.x + (float)fSizeX;
	pVerts[1].m_vPos.y = vCamPos.y + (float)fSizeY;
	pVerts[1].m_vPos.z = vCamPos.z;
	pVerts[1].m_Diffuse = *(DWORD*)&color;
	pVerts[1].m_Specular = specular;
	pVerts[1].m_fU = (float)uMax;
	pVerts[1].m_fV = (float)vMin;

	pVerts[2].m_vPos.x = vCamPos.x + (float)fSizeX;
	pVerts[2].m_vPos.y = vCamPos.y - (float)fSizeY;
	pVerts[2].m_vPos.z = vCamPos.z;
	pVerts[2].m_Diffuse = *(DWORD*)&color;
	pVerts[2].m_Specular = specular;
	pVerts[2].m_fU = (float)uMax;
	pVerts[2].m_fV = (float)vMax;

	pVerts[3].m_vPos.x = vCamPos.x - (float)fSizeX;
	pVerts[3].m_vPos.y = vCamPos.y - (float)fSizeY;
	pVerts[3].m_vPos.z = vCamPos.z;
	pVerts[3].m_Diffuse = *(DWORD*)&color;
	pVerts[3].m_Specular = specular;
	pVerts[3].m_fU = (float)uMin;
	pVerts[3].m_fV = (float)vMax;

	nVerts = 4;
	if(!d3d_ClipPoly(g_ClipFlags, &pVerts, &nVerts))
		goto Done;

	if(pObject->m_Flags & FLAG_SPRITEBIAS)
	{
		// Move it to the view, but not past the near Z.
		fBias = SPRITE_POSITION_ZBIAS;
		if(fBias + vCamPos.z < SPRITE_MINZ)
			fBias = SPRITE_MINZ - vCamPos.z;

		for(i=0; i < nVerts; i++)
			d3d_ProjectBiasedVert(&pVerts[i], fBias);
	}
	else
	{
		pVert = pVerts;
		for(i=nVerts; i; i--)
		{
			d3d_ProjectVert(pVert);
			pVert++;
		}
	}

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
		D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
Done:
	;
}


// The constructor of the fixed array is at the end of the file: the
// compiler does not inline it (retail calls it).
template<class T, int N>
CFixedArray<T, N>::CFixedArray(int nElements)
{
}
