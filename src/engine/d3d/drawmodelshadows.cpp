// drawmodelshadows.cpp -- the shadow and the box of a model, and the parts
// of the model draw.
//
// KISS: d3d.ren 0x10029ee0 .. 0x1002b697: 6 functions.
//
// LithTech 1.0 draws the model again, flat and black, as the shadow (one
// for each light direction). KISS does not: it draws one textured quad on
// the floor polygon below the model, with the light grid color of the
// floor, and clips it against the edges of the polygon.
//
// Related source: Shogo's d3d.ren (0x1001d640 .. 0x10020a00), PH
// drawmodelshadows.cpp
//
// Functions (retail address, size, name):
//   0x10029ee0    31  the initializer of g_vShadowUp
//   0x10029f00    31  the initializer of g_vShadowDir
//   0x10029f20  3373  d3d_DrawModelShadows
//   0x1002ac50   884  d3d_DrawModelPart
//   0x1002afd0  1171  d3d_DrawModelBox
//   0x1002b470   551  d3d_SetupModelTexture


// Includes...

#include "r_types.h"
#include "d3d_state.h"
#include "common_draw.h"
#include "d3d_clip.h"
#include "texbind.h"
#include "geomroutines.h"


// Defines...

#define SHADOW_FADE_DIST		1000.0f		// The shadow is not visible at this distance.
#define SHADOW_MAX_ALPHA		110.0f
#define SHADOW_MAX_EDGE_VERTS	64
#define SHADOW_CLIP_VERTS		300


// Globals...

extern "C"
{
	extern ModelInstance	*g_100453d8;		// 0x1011f930 (drawmodel.cpp) the model instance
}
extern float		g_fModelDist;				// 0x1011f97c (drawmodel.cpp)
extern long			g_bModelEnvMap;				// 0x1011fae8 (drawmodel.cpp)
extern ModelHookData g_ModelHookData;			// 0x10044118 (drawmodel.cpp)
extern void			*g_pShadowTexture;			// 0x101671fc (d3d_init.cpp) a SharedTexture
extern float		g_ModelPanU;				// 0x1011f7c0 (drawmodel_tri.cpp)
extern float		g_ModelPanV;				// 0x1011f7c4 (drawmodel_tri.cpp)
extern float		g_Unknown10167050;			// 0x10167050 half a texel: d3d_init.cpp sets it to 0.5

// The vertices of the shadow quad, in the order of the triangle fan.
static int			g_ShadowVertOrder[4] = {0, 1, 2, 3};	// 0x10046034

static DVector		g_vShadowUp(0.0f, 1.0f, 0.0f);		// 0x1016a178 (names ours)
static DVector		g_vShadowDir(0.0f, -1.0f, 0.0f);	// 0x1016a168

DWORD				g_SavedFillMode;			// 0x1016a184 the fill mode before the wireframe model


// Functions...

void	d3d_DrawModelTris(int bFullbright, int bVertUV, long bCoolFog);	// 0x10006710 (drawmodel_tri.cpp)
int		d3d_ModelLineTest(DVector *pPos, DPlane *pPlane, DVector *pDir,
			WorldPoly **ppPoly, DVector *pHit);				// 0x10011290 (drawmodel.cpp)
void	d3d_GetLightGridColor(LightTable *pGrid, DVector *pPos, BYTE *pColor);	// 0x10010af0 (drawmodel.cpp)

void	d3d_DrawModelBox();
void	d3d_SetupModelTexture(float fDist, BOOL *pbFullbrite);


// Makes the transform of an object. A rotation value out of range becomes
// 0 (w: 1). drawmodel.cpp and texstage.cpp have the same function.
static inline void SetupTransform(DVector *pPos, float *pRot, DVector *pScale, DMatrix *pMat)
{
	if(pRot[0] > 100000.0f || pRot[0] < -100000.0f)
		pRot[0] = 0.0f;

	if(pRot[1] > 100000.0f || pRot[1] < -100000.0f)
		pRot[1] = 0.0f;

	if(pRot[2] > 100000.0f || pRot[2] < -100000.0f)
		pRot[2] = 0.0f;

	if(pRot[3] > 100000.0f || pRot[3] < -100000.0f)
		pRot[3] = 1.0f;

	quat_ConvertToMatrix(pRot, pMat->m);

	pMat->m[0][0] *= pScale->x;
	pMat->m[1][0] *= pScale->x;
	pMat->m[2][0] *= pScale->x;

	pMat->m[0][1] *= pScale->y;
	pMat->m[1][1] *= pScale->y;
	pMat->m[2][1] *= pScale->y;

	pMat->m[0][2] *= pScale->z;
	pMat->m[1][2] *= pScale->z;
	pMat->m[2][2] *= pScale->z;

	pMat->m[0][3] = pPos->x;
	pMat->m[1][3] = pPos->y;
	pMat->m[2][3] = pPos->z;
}

// The point where the edge a-b goes through a plane.
static inline float ClipEdgePoly(DPlane *pPlane, DVector *a, DVector *b, DVector *dst)
{
	float t, d1, d2;

	d1 = (pPlane->m_Normal.x*a->x + (pPlane->m_Normal.y*a->y + pPlane->m_Normal.z*a->z)) - pPlane->m_Dist;
	d2 = VEC_DOT(pPlane->m_Normal, *b) - pPlane->m_Dist;
	t = -(d1 / (d2 - d1));
	dst->x = (b->x - a->x) * t + a->x;
	dst->y = (b->y - a->y) * t + a->y;
	dst->z = (b->z - a->z) * t + a->z;
	return(t);
}

// Clips the polygon *ppVerts against pPlane (as CLIP_PLANE of d3d_clip.h).
static inline BOOL ClipPolyEdge(DPlane *pPlane, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut)
{
	DWORD inside[SHADOW_MAX_EDGE_VERTS];
	ClipVert *pV, *pEnd, *pPrev, *pCur, *pOutStart;
	DWORD *pFlag;
	int nInside, i, iPrev;
	float t;

	nInside = 0;
	++g_nClipTests;

	pV = *ppVerts;
	pEnd = pV + *pnVerts;
	pFlag = inside;
	for(; pV != pEnd; ++pV)
	{
		DWORD bIn = (VEC_DOT(pPlane->m_Normal, pV->m_vPos) - pPlane->m_Dist > 0.0f);

		*pFlag = bIn;
		nInside += bIn;
		pFlag++;
	}

	if(nInside == 0)
		return(FALSE);

	if(nInside != *pnVerts)
	{
		pOutStart = *ppOut;
		iPrev = *pnVerts - 1;
		pPrev = &(*ppVerts)[iPrev];
		for(i=0; i < *pnVerts; i++)
		{
			pCur = &(*ppVerts)[i];

			if(inside[iPrev])
			{
				**ppOut = *pPrev;
				++(*ppOut);
			}

			if(inside[iPrev] != inside[i])
			{
				t = ClipEdgePoly(pPlane, &pPrev->m_vPos, &pCur->m_vPos, &(*ppOut)->m_vPos);
				LerpClipVert(pPrev, pCur, *ppOut, t);
				++(*ppOut);
			}

			iPrev = i;
			pPrev = pCur;
		}

		*pnVerts = *ppOut - pOutStart;
		*ppVerts = pOutStart;
		*ppOut += *pnVerts;
	}

	return(TRUE);
}


static inline void SetShadowVert(ClipVert *pVert, float x, float y, float z, float u, float v, DWORD color, DWORD specular)
{
	pVert->m_vPos.x = x;
	pVert->m_vPos.y = y;
	pVert->m_vPos.z = z;
	pVert->m_fU = u;
	pVert->m_fV = v;
	pVert->m_Diffuse = color;
	pVert->m_Specular = specular;
}


static inline void GetTextureUVs(float fWidth, float fHeight, float *pU0, float *pV0, float *pU1, float *pV1)
{
	*pU0 = 0.0f;
	*pV0 = 0.0f;
	*pU1 = fWidth * g_TextureScale[0][0];
	*pV1 = fHeight * g_TextureScale[0][1];
}


// Puts the shadow quad in the world (name ours).
static inline void d3d_XFormShadow(DMatrix *pMat, ClipVert *pVerts)
{
	int i;

	for(i=0; i < 4; i++)
		MatVMul_InPlace_H(pMat, &pVerts[i].m_vPos);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawModelShadows   [0x10029f20]
//
//	PURPOSE:	Draws the shadow of the current model: the shadow texture
//				as a quad on the first polygon below the model. The alpha
//				gets smaller with the distance.
//
//	NEAR:		902 instructions, retail 897. The calls are the same as
//				retail. The clip loop has other registers and stack slots.
// ----------------------------------------------------------------------- //

void d3d_DrawModelShadows(DMatrix *pMat)
{
	ClipVert clipBuf[SHADOW_CLIP_VERTS];
	ClipVert verts[4];
	ClipVert *pVerts, *pOut, *pV;
	int nVerts, i;
	WorldPoly *pPoly;
	DPlane plane, edgePlane;
	DVector vHit, vRight, vUp, vForward, vScale, vDown, vEdge;
	DMatrix mRot, mat;
	float quat[4];
	float fDist, fAlpha, fWidth, fHeight, fScale, w, h, u0, v0, u1, v1;
	DWORD oldClipFlags, oldAlphaBlend, oldSrcBlend, oldDestBlend, oldZWrite;
	DWORD fogColor;
	BYTE light[4];
	union
	{
		DWORD	color;
		BYTE	rgba[4];
	};
	SPolyVertex *pCur, *pPrev, *pEnd;
	RTexture *pTexture;

	if(!g_bCanDoShadows || !g_pRenderWorld)
		return;

	fDist = g_fModelDist < SHADOW_FADE_DIST ? g_fModelDist : SHADOW_FADE_DIST;
	fAlpha = (SHADOW_FADE_DIST - fDist) * 0.255f;
	fAlpha = fAlpha < SHADOW_MAX_ALPHA ? fAlpha : SHADOW_MAX_ALPHA;
	if(fAlpha >= 254.4)
		return;

	pPoly = NULL;
	if(!d3d_ModelLineTest(&g_100453d8->m_Pos, &plane, &g_vShadowDir, &pPoly, &vHit))
		return;

	oldClipFlags = g_ClipFlags;
	g_ClipFlags = 0x3f;

	// RETAIL BUG: with no shadow texture, g_ClipFlags does not get its old
	// value again.
	if(!g_pShadowTexture)
		return;

	if(!d3d_SetPolyTexture((SharedTexture*)g_pShadowTexture, g_CurTextureStage))
		return;

	if(g_CV_FogEnable)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, &oldAlphaBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_SRCBLEND, &oldSrcBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_DESTBLEND, &oldDestBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ZWRITEENABLE, &oldZWrite);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);

	// Move it a little above the floor.
	vHit.y += 0.1f;

	pTexture = g_pCurTexture[g_CurTextureStage];
	fWidth = (float)pTexture->m_pSelf->m_Width;
	fHeight = (float)pTexture->m_pSelf->m_Height;

	d3d_GetFogColor(&vHit, (BYTE*)&fogColor);

	w = fWidth;
	h = fHeight;
	GetTextureUVs(fWidth, fHeight, &u0, &v0, &u1, &v1);

	// Turn the quad to the floor.
	gr_BuildFrameOfReference(&plane.m_Normal, &g_vShadowUp, &vRight, &vUp, &vForward);
	Mat_SetBasisVectors(&mRot, &vRight, &vUp, &vForward);
	quat_ConvertFromMatrix(quat, mRot.m);

	fScale = (g_100453d8->m_MaxDims.x - g_100453d8->m_MinDims.x) / (w * 1.5f);
	VEC_SET(vScale, fScale, fScale, fScale);
	SetupTransform(&vHit, quat, &vScale, &mat);

	VEC_SET(vDown, 0.0f, 0.0f, -1.0f);
	d3d_MatVMul_InPlace_3x3(&mat, &vDown);

	d3d_GetLightGridColor(&g_pRenderWorld->m_LightTable, &vHit, light);
	rgba[2] = light[2];
	rgba[1] = light[1];
	rgba[0] = light[0];
	rgba[3] = (BYTE)fAlpha;

	SetShadowVert(&verts[g_ShadowVertOrder[0]], -w, h, 0.0f, u0, v0, color, fogColor);
	SetShadowVert(&verts[g_ShadowVertOrder[1]], w, h, 0.0f, u1, v0, color, fogColor);
	SetShadowVert(&verts[g_ShadowVertOrder[2]], w, -h, 0.0f, u1, v1, color, fogColor);
	SetShadowVert(&verts[g_ShadowVertOrder[3]], -w, -h, 0.0f, u0, v1, color, fogColor);

	d3d_XFormShadow(&mat, verts);

	pVerts = verts;
	nVerts = 4;

	// Clip the quad against the edges of the polygon.
	if(pPoly)
	{
		pOut = clipBuf;

		if(!g_pRenderWorld)
			goto Restore;

		// The view must be in front of the polygon.
		if(!(VEC_DOT(g_ViewParams.m_Pos, pPoly->m_pSurface->m_pPlane->m_Normal) -
			pPoly->m_pSurface->m_pPlane->m_Dist > 0.01f))
			goto Restore;

		pEnd = &pPoly->m_Vertices[pPoly->m_nVertices];
		pPrev = pEnd - 1;
		for(pCur=pPoly->m_Vertices; pCur != pEnd; )
		{
			VEC_SUB(vEdge, pCur->m_Vertex->m_Vec, pPrev->m_Vertex->m_Vec);
			VEC_CROSS(edgePlane.m_Normal, vEdge, pPoly->m_pSurface->m_pPlane->m_Normal);
			VEC_NORM(edgePlane.m_Normal);
			edgePlane.m_Dist = VEC_DOT(edgePlane.m_Normal, pCur->m_Vertex->m_Vec);

			if(!ClipPolyEdge(&edgePlane, &pVerts, &nVerts, &pOut))
				goto Restore;

			pPrev = pCur;
			++pCur;
		}
	}

	if(d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0))
	{
		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
			D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);
	}

Restore:
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, oldAlphaBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, oldSrcBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, oldDestBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, oldZWrite);

	if(g_CV_FogEnable)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, TRUE);

	g_ClipFlags = oldClipFlags;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawModelPart   [0x1002ac50]
//
//	PURPOSE:	Draws the triangles of the current model: with the env map
//				only (EnvMapAll), with the env map and then the skin
//				blended on it (an env map model), or with the skin. Then
//				the shadow and the box.
//
//	NEAR:		286 of 290 instructions. Retail does not expand
//				d3d_FindStageTexture in the third d3d_SetPolyTexture.
// ----------------------------------------------------------------------- //

void d3d_DrawModelPart(DMatrix *pMat)
{
	DWORD oldAlphaBlend;
	BOOL bFullbrite;

	if(g_CV_EnvMapAll && g_pStruct->m_pEnvMap)
	{
		if(g_100453d8->m_Unknown_0x19c)
			d3d_SetPolyTexture((SharedTexture*)g_100453d8->m_Unknown_0x19c, g_CurTextureStage);
		else
			d3d_SetPolyTexture((SharedTexture*)g_pStruct->m_pEnvMap, g_CurTextureStage);

		d3d_DrawModelTris(FALSE, TRUE, 0);
	}
	else if(g_bModelEnvMap)
	{
		if(g_100453d8->m_Unknown_0x19c)
			d3d_SetPolyTexture((SharedTexture*)g_100453d8->m_Unknown_0x19c, g_CurTextureStage);
		else
			d3d_SetPolyTexture((SharedTexture*)g_pStruct->m_pEnvMap, g_CurTextureStage);

		d3d_DrawModelTris(FALSE, TRUE, 0);

		if(!(g_100453d8->m_Flags2 & 0x40))
		{
			g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, &oldAlphaBlend);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);

			d3d_SetupModelTexture(g_fModelDist, &bFullbrite);
			d3d_DrawModelTris(FALSE, FALSE, g_CV_CoolFog);

			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FILLMODE, g_SavedFillMode);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, oldAlphaBlend);
		}
	}
	else
	{
		d3d_SetupModelTexture(g_fModelDist, &bFullbrite);
		d3d_DrawModelTris(bFullbrite, FALSE, g_CV_CoolFog);

		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FILLMODE, g_SavedFillMode);
	}

	if(g_ModelHookData.m_ObjectFlags & FLAG_SHADOW)
		d3d_DrawModelShadows(pMat);

	if(g_CV_ModelBoxes)
		d3d_DrawModelBox();

	if((g_ModelHookData.m_ObjectFlags & FLAG_REALLYCLOSE) && g_CV_ReallyClose)
		g_ViewParams.m_NearZ = 7.0f;
}


static inline void SetVert(ClipVert *pVert, DVector *pPt, DWORD color)
{
	pVert->m_Diffuse = color;
	VEC_COPY(pVert->m_vPos, *pPt);
}

// Draws a line between two points of the world.
static inline void ProjectV(ClipVert *pVert)
{
	d3d_ProjectVert(pVert, &g_ViewParams);
}

static inline void d3d_DrawLine(DVector *pPt1, DVector *pPt2, DWORD color)
{
	ClipVert verts[2];

	SetVert(&verts[0], pPt1, color);
	SetVert(&verts[1], pPt2, color);

	MatVMul_InPlace_H(&g_ViewParams.m_mWorldToCamera, &verts[0].m_vPos);
	MatVMul_InPlace_H(&g_ViewParams.m_mWorldToCamera, &verts[1].m_vPos);

	if(d3d_ClipLine(verts, 0x3f))
	{
		ProjectV(&verts[0]);
		ProjectV(&verts[1]);

		g_pD3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_TLVERTEX, verts, 2, D3DDP_DONOTCLIP);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawModelBox   [0x1002afd0]
//
//	PURPOSE:	Draws the box of the current model (ModelBoxes).
//
//	NEAR:		Only the order of the two color stores of a line is
//				different.
// ----------------------------------------------------------------------- //

void d3d_DrawModelBox()
{
	DVector corners[8];
	DVector vMin, vMax;
	int i;

	d3d_DisableStageTexture();

	VEC_SET(corners[0], g_100453d8->m_MinDims.x + g_100453d8->m_Pos.x, g_100453d8->m_MaxDims.y + g_100453d8->m_Pos.y, g_100453d8->m_MinDims.z + g_100453d8->m_Pos.z);
	VEC_SET(corners[1], g_100453d8->m_MaxDims.x + g_100453d8->m_Pos.x, g_100453d8->m_MaxDims.y + g_100453d8->m_Pos.y, g_100453d8->m_MinDims.z + g_100453d8->m_Pos.z);
	VEC_SET(corners[2], g_100453d8->m_MaxDims.x + g_100453d8->m_Pos.x, g_100453d8->m_MaxDims.y + g_100453d8->m_Pos.y, g_100453d8->m_MaxDims.z + g_100453d8->m_Pos.z);
	VEC_SET(corners[3], g_100453d8->m_MinDims.x + g_100453d8->m_Pos.x, g_100453d8->m_MaxDims.y + g_100453d8->m_Pos.y, g_100453d8->m_MaxDims.z + g_100453d8->m_Pos.z);

	VEC_SET(corners[4], g_100453d8->m_MinDims.x + g_100453d8->m_Pos.x, g_100453d8->m_MinDims.y + g_100453d8->m_Pos.y, g_100453d8->m_MinDims.z + g_100453d8->m_Pos.z);
	VEC_SET(corners[5], g_100453d8->m_MaxDims.x + g_100453d8->m_Pos.x, g_100453d8->m_MinDims.y + g_100453d8->m_Pos.y, g_100453d8->m_MinDims.z + g_100453d8->m_Pos.z);
	VEC_SET(corners[6], g_100453d8->m_MaxDims.x + g_100453d8->m_Pos.x, g_100453d8->m_MinDims.y + g_100453d8->m_Pos.y, g_100453d8->m_MaxDims.z + g_100453d8->m_Pos.z);
	VEC_SET(corners[7], g_100453d8->m_MinDims.x + g_100453d8->m_Pos.x, g_100453d8->m_MinDims.y + g_100453d8->m_Pos.y, g_100453d8->m_MaxDims.z + g_100453d8->m_Pos.z);

	for(i=0; i < 4; i++)
	{
		d3d_DrawLine(&corners[i+4], &corners[((i+1)%4)+4], 0xFFFFFFFF);
		d3d_DrawLine(&corners[i], &corners[(i+1)%4], 0xFFFFFFFF);
		d3d_DrawLine(&corners[i], &corners[i+4], 0xFFFFFFFF);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupModelTexture   [0x1002b470] (name ours)
//
//	PURPOSE:	Puts the skin of the model on the texture stage, or no
//				texture. Then sets the fill mode and gives the fullbrite
//				flag. The distance is not used.
// ----------------------------------------------------------------------- //

void d3d_SetupModelTexture(float fDist, BOOL *pbFullbrite)
{
	DWORD bAlphaBlend;
	BOOL bFullbrite;

	g_ModelPanU = g_ModelPanV = 0.0f;

	if(g_100453d8->m_Unknown_0x128 && g_CV_TextureModels && (g_ModelHookData.m_Flags & MHF_USETEXTURE))
	{
		if(d3d_SetPolyTexture((SharedTexture*)g_100453d8->m_Unknown_0x128, g_CurTextureStage))
		{
			g_ModelPanU = g_Unknown10167050 * g_TextureScale[0][0];
			g_ModelPanV = g_Unknown10167050 * g_TextureScale[0][1];
		}
		else
		{
			d3d_DisableStageTexture();
		}
	}
	else
	{
		d3d_DisableStageTexture();
	}

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_FILLMODE, &g_SavedFillMode);
	if(g_ModelHookData.m_ObjectFlags & FLAG_MODELWIREFRAME)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FILLMODE, D3DFILL_WIREFRAME);

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, &bAlphaBlend);

	bFullbrite = FALSE;
	if(g_bModelFullbrites && g_CV_ModelFullbrite && g_pCurTexture[g_CurTextureStage] &&
		g_pCurTexture[g_CurTextureStage]->m_pSelf->m_bFullbrite && !bAlphaBlend)
	{
		bFullbrite = TRUE;
		if(g_CV_ShowFullbriteModels)
		{
			bFullbrite = FALSE;
			d3d_DisableStageTexture();
		}
	}

	*pbFullbrite = bFullbrite;
}
