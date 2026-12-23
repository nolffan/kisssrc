// drawsprite.cpp -- sprites: the queues and the draw.
//
// d3d.ren 0x1002dfd0 .. 0x100305c3 (Shogo 0x100243f0 .. 0x10027640).
//
// Functions (retail address, name):
//   0x1002dfd0  d3d_DrawSprite
//   0x1002e110  d3d_DrawViewSprite (name ours)
//   0x1002ec00  d3d_DrawFlatSprite
//   0x1002f350  d3d_DrawRotatableSprite
//   0x1002fb90  d3d_ProcessSprite
//   0x1002fd00  d3d_DrawSprites
//   0x1002fed0  d3d_SortSprites
//   0x100301d0  d3d_ClipSprite


// Includes...

#include "r_types.h"
#include "visibleset.h"
#include <windows.h>
#include <math.h>
#include <ddraw.h>
#include <d3d.h>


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

#define FLAG_VIEWSPRITE			(1<<1)		// KISS (name ours)
#define FLAG_SURFSPRITE			(1<<2)		// KISS (name ours)
#define FLAG_ROTATEABLESPRITE	(1<<3)
#define FLAG_GLOWSPRITE			(1<<5)
#define FLAG_SATURATE			(1<<4)		// KISS
#define FLAG_REALLYCLOSE		(1<<6)
#define FLAG_SPRITEBIAS			(1<<6)
#define FLAG_SPRITE_NOZ			(1<<7)
#define FLAG_NOLIGHT			(1<<9)

#define INVALID_HPOLY			0xFFFFFFFF

// The clip planes of g_ClipFlags.
#define CPLANE_ALL				0x3F

#define SPRITE_RADIUS_SCALE		362.03867f		// 256 * sqrt(2)
#define SPRITE_MINZ				7.0f
#define SPRITE_BIAS				7.0f
#define SPRITE_PI				3.1415927f

#define MAX_SPRITE_CLIPVERTS	300


// A color as the vertices use it.
struct SpriteColor
{
	BYTE		b, g, r, a;
};


#include "counter.h"
#include "common_draw.h"
#include "d3d_clip.h"
#include "texbind.h"
#include "objtransform.h"
#include "surfsprites.h"
#include "common_stuff.h"

extern StructBank		g_ObjectLinkBank;			// 0x10045a98 (common_init.cpp)
extern DLink			g_TextureList;				// 0x10041958 (d3d_texture.cpp)
extern DWORD			g_CurTextureStage;			// 0x1004603c (d3d_init.cpp)
extern BOOL				g_bZBufferEnable;			// 0x100461f4 (d3d_init.cpp)
extern LPDIRECT3DDEVICE3	g_pD3DDevice;			// 0x100461f8 (d3d_init.cpp)
extern float			g_TextureScale[2][2];		// 0x10046510 (d3d_texture.cpp)
extern RTexture			*g_pCurTexture[2];			// 0x10046520 (d3d_texture.cpp)

RTexture*	d3d_SetTexture(SharedTexture *pTexture, DWORD stage, DWORD flags);	// 0x10023f30 (d3d_texture.cpp)
void	d3d_GetLightGridColor(LightTable *pGrid, DVector *pPos, BYTE *pColor);	// 0x10010af0 (drawmodel.cpp)


// Globals...

// The corners of the rotatable sprite.
DWORD		g_SpriteFrontOrder[4] = {0, 1, 2, 3};	// 0x10046130


// Inline functions...

// The light of a sprite: the light grid, the object's color and the
// dynamic lights, or (FLAG_NOLIGHT) only the object's color.
inline void d3d_GetSpriteColor(LTObject *pObject, SpriteColor *pColor)
{
	SpriteColor lightColor;
	DVector vAdd, vColor;

	pColor->a = pObject->m_ColorA;
	if(pObject->m_Flags & FLAG_NOLIGHT)
	{
		pColor->r = (BYTE)RoundFloatToLong((float)pObject->m_ColorR * g_vLightScale.x);
		pColor->g = (BYTE)RoundFloatToLong((float)pObject->m_ColorG * g_vLightScale.y);
		pColor->b = (BYTE)RoundFloatToLong((float)pObject->m_ColorB * g_vLightScale.z);
	}
	else
	{
		if(g_pRenderWorld)
		{
			d3d_GetLightGridColor(&g_pRenderWorld->m_LightTable, &pObject->m_Pos, (BYTE*)&lightColor);
		}
		else
		{
			lightColor.r = 0;
			lightColor.g = 0;
			lightColor.b = 0;
			lightColor.a = 0;
		}

		d3d_GetDynamicLightColor(pObject, &vAdd);

		vColor.x = (float)pObject->m_ColorR * g_vLightScale.x + (float)lightColor.r + vAdd.x;
		if(vColor.x < 0.0f)
			vColor.x = 0.0f;
		else if(vColor.x > 255.0f)
			vColor.x = 255.0f;

		vColor.y = (float)pObject->m_ColorG * g_vLightScale.y + (float)lightColor.g + vAdd.y;
		if(vColor.y < 0.0f)
			vColor.y = 0.0f;
		else if(vColor.y > 255.0f)
			vColor.y = 255.0f;

		vColor.z = (float)pObject->m_ColorB * g_vLightScale.z + (float)lightColor.b + vAdd.z;
		if(vColor.z < 0.0f)
			vColor.z = 0.0f;
		else if(vColor.z > 255.0f)
			vColor.z = 255.0f;

		pColor->r = (BYTE)RoundFloatToLong(vColor.x);
		pColor->g = (BYTE)RoundFloatToLong(vColor.y);
		pColor->b = (BYTE)RoundFloatToLong(vColor.z);
	}
}

// A camera-space vertex to the screen, its z (and its 1/w) moved by
// fZBias: x and y project where the vertex is, so it keeps its size.
inline void d3d_ProjectBiasedVert(ClipVert *pVert, float fZBias)
{
	DVector vTemp, vBiased, vBiasedOut;

	MatVMul_H(&vTemp, &g_ViewParams.m_DeviceTimesProjection, &pVert->m_vPos);

	vBiased.x = pVert->m_vPos.x;
	vBiased.y = pVert->m_vPos.y;
	vBiased.z = pVert->m_vPos.z + fZBias;
	pVert->m_fRHW = MatVMul_H(&vBiasedOut, &g_ViewParams.m_DeviceTimesProjection, &vBiased);

	pVert->m_vPos.x = vTemp.x;
	pVert->m_vPos.y = vTemp.y;
	pVert->m_vPos.z = vBiasedOut.z;
}

static void d3d_DrawRotatableSprite(ViewParams *pParams, LTObject *pObject, DVector *pPos,
	float scaleX, float scaleY, SharedTexture *pTex);
static void d3d_DrawViewSprite(ViewParams *pParams, LTObject *pObject, DVector *pPos,
	float scaleX, float scaleY, SharedTexture *pTex);
static void d3d_DrawFlatSprite(ViewParams *pParams, LTObject *pObject, DVector *pPos,
	float scaleX, float scaleY, SharedTexture *pTex);
static BOOL d3d_ClipSprite(LTObject *pObject, HPOLY hPoly, ClipVert **ppPoints, int *pnPoints, ClipVert *pOut);


// Transforms the vertices of a sprite (name ours).
inline void d3d_TransformSpriteVerts(DMatrix *pMat, ClipVert *pVert, int nVerts)
{
	int i;

	for(i=nVerts; i; i--)
	{
		MatVMul_InPlace_H(pMat, &pVert->m_vPos);
		pVert++;
	}
}


// Projects the vertices of a sprite (name ours).
inline void d3d_ProjectSpriteVerts(ClipVert *pVert, int nVerts)
{
	int i;

	for(i=nVerts; i; i--)
	{
		d3d_ProjectVert(pVert, &g_ViewParams);
		pVert++;
	}
}


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawSprite   [0x1002dfd0]
//
//	PURPOSE:	Draws one sprite, if it is in the view frustum. The flags of
//				the sprite select the function that draws it.
// ----------------------------------------------------------------------- //

void d3d_DrawSprite(ViewParams *pParams, LTObject *pObject)
{
	SpriteInstance *pSprite;
	SpriteEntry *pFrame;
	DVector *pPos;
	DPlane *pPlane;
	float fRadius, fDist;
	int i;

	pSprite = (SpriteInstance*)pObject;
	pFrame = ((SpriteTrackerFields*)&pSprite->m_SpriteTracker)->m_pCurFrame;
	if(!((SpriteTrackerFields*)&pSprite->m_SpriteTracker)->m_pCurAnim || !pFrame || !pFrame->m_pTex)
		return;

	fRadius = __max(pObject->m_Scale.x, pObject->m_Scale.y) * SPRITE_RADIUS_SCALE;
	pPos = &pObject->m_Pos;

	g_ClipFlags = CPLANE_ALL;
	pPlane = pParams->m_ClipPlanes;
	for(i=0; i < 6; i++)
	{
		fDist = VEC_DOT(pPlane->m_Normal, *pPos) - pPlane->m_Dist;
		if(fDist < -fRadius)
			return;

		if(fDist > fRadius)
			g_ClipFlags &= ~(1 << i);

		pPlane++;
	}

	if(pObject->m_Flags & FLAG_ROTATEABLESPRITE)
		d3d_DrawRotatableSprite(pParams, pObject, pPos, pObject->m_Scale.x, pObject->m_Scale.y, pFrame->m_pTex);
	else if(pObject->m_Flags & FLAG_VIEWSPRITE)
		d3d_DrawViewSprite(pParams, pObject, pPos, pObject->m_Scale.x, pObject->m_Scale.y, pFrame->m_pTex);
	else
		d3d_DrawFlatSprite(pParams, pObject, pPos, pObject->m_Scale.x, pObject->m_Scale.y, pFrame->m_pTex);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawViewSprite   [0x1002e110]
//
//	PURPOSE:	Draws a sprite (FLAG_VIEWSPRITE) that is parallel to the
//				screen of the main view, and turned by its angle around the
//				view direction. In a portal view it does not face the camera
//				of that view.
//
// NEAR: the values are the same. Different: the order of the FPU
// instructions in the rotation and in the corners, the two loads of each
// light color, and the projection with SPRITE_BIAS.
// ----------------------------------------------------------------------- //

static void d3d_DrawViewSprite(ViewParams *pParams, LTObject *pObject, DVector *pPos,
	float scaleX, float scaleY, SharedTexture *pTex)
{
	ClipVert verts[4], *pVerts;
	DMatrix mRot;
	DVector vCamPos, vUp, vRight, vAxis;
	SpriteColor color;
	DWORD specular;
	ClipVert *pVert;
	int i;
	float fWidth, fHeight, fSizeX, fSizeY, fFactor, fAngle;
	float uMin, uMax, vMin, vMax;
	int nVerts;

	if(!d3d_SetPolyTexture(pTex, g_CurTextureStage))
		return;

	MatVMul(&vCamPos, &pParams->m_mWorldToCamera, pPos);
	d3d_GetFogColor(&pObject->m_Pos, (BYTE*)&specular);
	d3d_GetSpriteColor(pObject, &color);

	fWidth = (float)g_pCurTexture[g_CurTextureStage]->m_pSelf->m_Width;
	fHeight = (float)g_pCurTexture[g_CurTextureStage]->m_pSelf->m_Height;

	uMin = g_TextureScale[0][0];
	vMin = g_TextureScale[0][1];
	uMax = (fWidth - 1.0f) * g_TextureScale[0][0];
	vMax = (fHeight - 1.0f) * g_TextureScale[0][1];

	fSizeX = fWidth * scaleX;
	fSizeY = fHeight * scaleY;
	fAngle = ((SpriteInstance*)pObject)->m_Unknown_0x160;

	if(pObject->m_Flags & FLAG_GLOWSPRITE)
	{
		static DVector vDir;			// 0x101756a8

		// The size on the screen does not change with the distance.
		fFactor = vCamPos.z * (1.0f / 256.0f);
		fSizeX *= fFactor;
		fSizeY *= fFactor;

		// RETAIL BUG: the factor goes to 3, and the color has only 8 bits.
		fFactor = vCamPos.z * (1.0f / 768.0f);
		if(fFactor < 0.0f)
			fFactor = 0.0f;
		else if(fFactor > 3.0f)
			fFactor = 3.0f;

		color.a = (BYTE)((float)color.a * fFactor);

		// The glow turns when the view moves. RETAIL BUG: vCamPos is in
		// camera space, but m_Pos is in world space.
		fAngle = vCamPos.z * (SPRITE_PI / 128.0f);
		VEC_SUB(vDir, vCamPos, pParams->m_Pos);
		VEC_NORM(vDir);
		fAngle += VEC_DOT(vDir, pParams->m_vRight) * SPRITE_PI;
	}

	vAxis = pParams->m_vForward;
	Mat_SetupRot(&mRot, &vAxis, fAngle);
	MatVMul_3x3(&vUp, &mRot, &pParams->m_vUp);
	MatVMul_3x3(&vRight, &mRot, &pParams->m_vRight);
	d3d_MatVMul_InPlace_3x3(&pParams->m_mView, &vUp);
	d3d_MatVMul_InPlace_3x3(&pParams->m_mView, &vRight);

	VEC_MULSCALAR(vRight, vRight, fSizeX);
	VEC_MULSCALAR(vUp, vUp, fSizeY);

	VEC_SUB(verts[0].m_vPos, vCamPos, vRight);
	VEC_ADD(verts[0].m_vPos, verts[0].m_vPos, vUp);
	verts[0].m_fU = uMin;
	verts[0].m_fV = vMin;
	verts[0].m_Diffuse = *(DWORD*)&color;
	verts[0].m_Specular = specular;

	VEC_ADD(verts[1].m_vPos, vCamPos, vRight);
	VEC_ADD(verts[1].m_vPos, verts[1].m_vPos, vUp);
	verts[1].m_fU = uMax;
	verts[1].m_fV = vMin;
	verts[1].m_Diffuse = *(DWORD*)&color;
	verts[1].m_Specular = specular;

	VEC_ADD(verts[2].m_vPos, vCamPos, vRight);
	VEC_SUB(verts[2].m_vPos, verts[2].m_vPos, vUp);
	verts[2].m_fU = uMax;
	verts[2].m_fV = vMax;
	verts[2].m_Diffuse = *(DWORD*)&color;
	verts[2].m_Specular = specular;

	VEC_SUB(verts[3].m_vPos, vCamPos, vRight);
	VEC_SUB(verts[3].m_vPos, verts[3].m_vPos, vUp);
	verts[3].m_fU = uMin;
	verts[3].m_fV = vMax;
	verts[3].m_Diffuse = *(DWORD*)&color;
	verts[3].m_Specular = specular;

	pVerts = verts;
	nVerts = 4;
	if(!ClipPoly(g_ClipFlags, &pVerts, &nVerts))
		return;

	if(pObject->m_Flags & FLAG_SPRITEBIAS)
	{
		for(i=0; i < nVerts; i++)
		{
			DVector vTemp;
			float rhw;

			pVert = &pVerts[i];
			MatVMul_H(&vTemp, &g_ViewParams.m_DeviceTimesProjection, &pVert->m_vPos);
			pVert->m_vPos.z += SPRITE_BIAS;
			pVert->m_fRHW = MatVMul_InPlace_H(&g_ViewParams.m_DeviceTimesProjection, &pVert->m_vPos);
			pVert->m_vPos.x = vTemp.x;
			pVert->m_vPos.y = vTemp.y;
		}
	}
	else
	{
		d3d_ProjectSpriteVerts(pVerts, nVerts);
	}

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
		D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawFlatSprite   [0x1002ec00]
//
//	PURPOSE:	Draws a sprite that is parallel to the screen. A sprite nearer
//				than SPRITE_MINZ is not drawn, but FLAG_REALLYCLOSE and the
//				console variable ReallyClose together allow it.
//
// NEAR: the values are the same. Different: the order of the stores of the
// corners, the two loads of each light color, some FPU instructions in the
// projection with SPRITE_BIAS, and the stack slots.
// ----------------------------------------------------------------------- //

static void d3d_DrawFlatSprite(ViewParams *pParams, LTObject *pObject, DVector *pPos,
	float scaleX, float scaleY, SharedTexture *pTex)
{
	ClipVert verts[4], *pVerts;
	DVector vCamPos;
	SpriteColor color;
	DWORD specular;
	ClipVert *pVert;
	int i;
	float fWidth, fHeight, fSizeX, fSizeY, fFactor;
	float uMin, uMax, vMin, vMax;
	int nVerts;

	MatVMul(&vCamPos, &pParams->m_mWorldToCamera, pPos);
	d3d_GetFogColor(&pObject->m_Pos, (BYTE*)&specular);

	if(vCamPos.z <= SPRITE_MINZ && (!(pObject->m_Flags & FLAG_REALLYCLOSE) || !g_CV_ReallyClose))
		return;

	if(!d3d_SetPolyTexture(pTex, g_CurTextureStage))
		return;

	fWidth = (float)g_pCurTexture[g_CurTextureStage]->m_pSelf->m_Width;
	fHeight = (float)g_pCurTexture[g_CurTextureStage]->m_pSelf->m_Height;

	uMin = g_TextureScale[0][0] * 2.0f;
	uMax = (fWidth - 2.0f) * g_TextureScale[0][0];
	vMin = g_TextureScale[0][1] * 2.0f;
	vMax = (fHeight - 2.0f) * g_TextureScale[0][1];

	fSizeX = fWidth * scaleX;
	fSizeY = fHeight * scaleY;

	d3d_GetSpriteColor(pObject, &color);

	if(pObject->m_Flags & FLAG_GLOWSPRITE)
	{
		// The size on the screen does not change with the distance.
		fFactor = vCamPos.z * (3.0f / 1024.0f);
		fSizeX *= fFactor;
		fSizeY *= fFactor;

		// RETAIL BUG: the factor goes to 3, and the color has only 8 bits.
		fFactor = vCamPos.z * (1.0f / 768.0f);
		if(fFactor < 0.0f)
			fFactor = 0.0f;
		else if(fFactor > 3.0f)
			fFactor = 3.0f;

		color.a = (BYTE)((float)color.a * fFactor);
	}

	verts[0].m_vPos.x = vCamPos.x - fSizeX;
	verts[0].m_vPos.y = vCamPos.y + fSizeY;
	verts[0].m_vPos.z = vCamPos.z;
	verts[0].m_fU = uMin;
	verts[0].m_fV = vMin;
	verts[0].m_Diffuse = *(DWORD*)&color;
	verts[0].m_Specular = specular;

	verts[1].m_vPos.x = vCamPos.x + fSizeX;
	verts[1].m_vPos.y = vCamPos.y + fSizeY;
	verts[1].m_vPos.z = vCamPos.z;
	verts[1].m_fU = uMax;
	verts[1].m_fV = vMin;
	verts[1].m_Diffuse = *(DWORD*)&color;
	verts[1].m_Specular = specular;

	verts[2].m_vPos.x = vCamPos.x + fSizeX;
	verts[2].m_vPos.y = vCamPos.y - fSizeY;
	verts[2].m_vPos.z = vCamPos.z;
	verts[2].m_fU = uMax;
	verts[2].m_fV = vMax;
	verts[2].m_Diffuse = *(DWORD*)&color;
	verts[2].m_Specular = specular;

	verts[3].m_vPos.x = vCamPos.x - fSizeX;
	verts[3].m_vPos.y = vCamPos.y - fSizeY;
	verts[3].m_vPos.z = vCamPos.z;
	verts[3].m_fU = uMin;
	verts[3].m_fV = vMax;
	verts[3].m_Diffuse = *(DWORD*)&color;
	verts[3].m_Specular = specular;

	pVerts = verts;
	nVerts = 4;
	if(!ClipPoly(g_ClipFlags, &pVerts, &nVerts))
		return;

	if(pObject->m_Flags & FLAG_SPRITEBIAS)
	{
		for(i=0; i < nVerts; i++)
		{
			DVector vTemp, vBiased, vBiasedOut;

			pVert = &pVerts[i];
			MatVMul_H(&vTemp, &g_ViewParams.m_DeviceTimesProjection, &pVert->m_vPos);
			vBiased.x = pVert->m_vPos.x;
			vBiased.y = pVert->m_vPos.y;
			vBiased.z = pVert->m_vPos.z + SPRITE_BIAS;
			pVert->m_fRHW = MatVMul_H(&vBiasedOut, &g_ViewParams.m_DeviceTimesProjection, &vBiased);
			pVert->m_vPos.x = vTemp.x;
			pVert->m_vPos.y = vTemp.y;
			pVert->m_vPos.z = vBiasedOut.z;
		}
	}
	else
	{
		pVert = pVerts;
		for(i=nVerts; i; i--)
		{
			d3d_ProjectVert(pVert, &g_ViewParams);
			pVert++;
		}
	}

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
		D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawRotatableSprite   [0x1002f350]
//
//	PURPOSE:	Draws a sprite as a quad in the object's rotation and
//				scale, clipped to its ClipperPoly. A sprite with
//				FLAG_SURFSPRITE also goes in the list of the surface sprites
//				of that polygon.
//
//	NOTE:		scaleX, scaleY and pPos are not used. vForward is calculated
//				but not used.
//
// NEAR: retail calls d3d_XFormVert, and ours expands it. The order of the
// loads in the transform (as in d3d_XFormClip) and the two loads of each
// light color are different.
// ----------------------------------------------------------------------- //

static void d3d_DrawRotatableSprite(ViewParams *pParams, LTObject *pObject, DVector *pPos,
	float scaleX, float scaleY, SharedTexture *pTex)
{
	ClipVert verts[4], clippedVerts[MAX_SPRITE_CLIPVERTS];
	ClipVert *pVerts, *pVert;
	DMatrix mTransform;
	DVector vForward;
	SpriteColor color;
	DWORD specular;
	SpriteInstance *pSprite;
	WorldPoly *pPoly;
	SurfSpriteList *pList;
	SurfSprite *pSurfSprite;
	float fWidth, fHeight;
	float uMin, uMax, vMin, vMax;
	int nVerts, i;
	float z, minZ;

	pSprite = (SpriteInstance*)pObject;

	if(!d3d_SetPolyTexture(pTex, g_CurTextureStage))
		return;

	fWidth = (float)g_pCurTexture[g_CurTextureStage]->m_pSelf->m_Width;
	fHeight = (float)g_pCurTexture[g_CurTextureStage]->m_pSelf->m_Height;

	d3d_GetFogColor(&pObject->m_Pos, (BYTE*)&specular);

	uMin = g_TextureScale[0][0] * 2.0f;
	uMax = (fWidth - 2.0f) * g_TextureScale[0][0];
	vMin = g_TextureScale[0][1] * 2.0f;
	vMax = (fHeight - 2.0f) * g_TextureScale[0][1];

	d3d_SetupTransform(&pObject->m_Pos, (float*)&pObject->m_Rotation, &pObject->m_Scale, &mTransform);

	vForward.x = 0.0f;
	vForward.y = 0.0f;
	vForward.z = -1.0f;
	d3d_MatVMul_InPlace_3x3(&mTransform, &vForward);

	d3d_GetSpriteColor(pObject, &color);

	// The quad, in the sprite's own space.
	pVert = &verts[g_SpriteFrontOrder[0]];
	pVert->m_vPos.x = -fWidth;
	pVert->m_vPos.y = fHeight;
	pVert->m_vPos.z = 0.0f;
	pVert->m_fU = uMin;
	pVert->m_fV = vMin;
	pVert->m_Diffuse = *(DWORD*)&color;
	pVert->m_Specular = specular;

	pVert = &verts[g_SpriteFrontOrder[1]];
	pVert->m_vPos.x = fWidth;
	pVert->m_vPos.y = fHeight;
	pVert->m_vPos.z = 0.0f;
	pVert->m_fU = uMax;
	pVert->m_fV = vMin;
	pVert->m_Diffuse = *(DWORD*)&color;
	pVert->m_Specular = specular;

	pVert = &verts[g_SpriteFrontOrder[2]];
	pVert->m_vPos.x = fWidth;
	pVert->m_vPos.y = -fHeight;
	pVert->m_vPos.z = 0.0f;
	pVert->m_fU = uMax;
	pVert->m_fV = vMax;
	pVert->m_Diffuse = *(DWORD*)&color;
	pVert->m_Specular = specular;

	pVert = &verts[g_SpriteFrontOrder[3]];
	pVert->m_vPos.x = -fWidth;
	pVert->m_vPos.y = -fHeight;
	pVert->m_vPos.z = 0.0f;
	pVert->m_fU = uMin;
	pVert->m_fV = vMax;
	pVert->m_Diffuse = *(DWORD*)&color;
	pVert->m_Specular = specular;


	// Into world space.
	d3d_TransformSpriteVerts(&mTransform, verts, 4);

	pVerts = verts;
	nVerts = 4;
	if(pSprite->m_ClipperPoly != INVALID_HPOLY)
	{
		if(pObject->m_Flags & FLAG_SURFSPRITE)
		{
			if(!d3d_ClipSprite(pObject, pSprite->m_ClipperPoly, &pVerts, &nVerts, clippedVerts))
				return;

			pPoly = d3d_GetPolyFromHandle(pSprite->m_ClipperPoly);
			if(pPoly)
			{
				pList = (SurfSpriteList*)pPoly->m_pData;
				if(!pList)
				{
					pList = (SurfSpriteList*)g_pStruct->AllocDword();
					pPoly->m_pData = (PolyData*)pList;
				}

				if(pList)
				{
					pSurfSprite = g_SurfSpriteMgr.Allocate();
					if(!pSurfSprite)
						return;

					// RETAIL BUG: no test for more than 8 vertices.
					memcpy(pSurfSprite->m_Verts, pVerts, nVerts * sizeof(ClipVert));
					pSurfSprite->m_nVerts = nVerts;
					pSurfSprite->m_pTexture = pTex;
					pSurfSprite->m_hPoly = pSprite->m_ClipperPoly;
					pList->AddTail(pSurfSprite);
				}
			}
		}
		else
		{
			if(!d3d_ClipSprite(pObject, pSprite->m_ClipperPoly, &pVerts, &nVerts, clippedVerts))
				return;
		}
	}

	minZ = 100000.0f;
	if(!g_ClipFlags)
	{
		pVert = pVerts;
		for(i=nVerts; i; i--)
		{
			pVert->m_fRHW = MatVMul_InPlace_H(&g_ViewParams.m_mFullTransform, &pVert->m_vPos);
			z = 1.0f / pVert->m_fRHW;
			if(z < minZ)
				minZ = z;

			pVert++;
		}
	}
	else
	{
		pVert = pVerts;
		for(i=nVerts; i; i--)
		{
			d3d_XFormVert(pVert, &g_ViewParams);
			pVert++;
		}

		if(!ClipPoly(g_ClipFlags, &pVerts, &nVerts))
			return;

		pVert = pVerts;
		for(i=nVerts; i; i--)
		{
			if(pVert->m_vPos.z < minZ)
				minZ = pVert->m_vPos.z;

			d3d_ProjectVert(pVert, &g_ViewParams);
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
		if(g_D3DCaps.m_bSaturate == 1)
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
		if(g_D3DCaps.m_bSaturate == 1)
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
//	ROUTINE:	d3d_ClipSprite   [0x100301d0]
//
//	PURPOSE:	Clips the vertices of a sprite to the edges of the world
//				polygon that it is clipped to (its ClipperPoly). FALSE: the
//				viewer is behind the polygon, or nothing is left. The
//				vertices go into pOut. pObject is not used.
//
// NEAR: one "add" is two instructions later.
// ----------------------------------------------------------------------- //

static BOOL d3d_ClipSprite(LTObject *pObject, HPOLY hPoly, ClipVert **ppPoints, int *pnPoints, ClipVert *pOut)
{
	DPlane thePlane;
	float dot, d1, d2, t;
	SPolyVertex *pPrevPoint, *pCurPoint, *pEndPoint;
	DVector vecTo;
	ClipVert *pVerts;
	int nVerts;
	WorldPoly *pPoly;
	int bInside[50], *pInside;
	int nInside, iPrev, iCur;
	ClipVert *pPrev, *pCur, *pEnd, *pOldOut;

	if(!g_pRenderWorld)
		return(FALSE);

	pPoly = d3d_GetPolyFromHandle(hPoly);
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
			pCur = pVerts;
			iCur = 0;
			while(iCur < nVerts)
			{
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
				iCur++;
				pCur++;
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
