// drawmodel_tri.cpp -- the draw and the clip of the triangles of a model.
//
// d3d.ren (KISS) 0x10001000 .. 0x1000a390. Compiler: VC6 (8447), /O2.
//
// There are three draw functions: for a model that is really close to the
// view (the weapon of the player), for a model that must be clipped, and
// for a model that is fully visible (its vertices are already projected).
// KISS has each one two times. The second set is for a model with nodes
// that have an environment map (MNODE_ENVMAP): it puts the triangles into
// two lists, and draws the list of the environment map first.
//
// The clippers are in d3d_clip.h. This object gives the copies that the
// linker keeps (0x10009250 to 0x10009fd0).
//
// Functions (KISS address, size, name; the names are from Shogo's
// reconstruction or ours):
//   0x10001000   382  ScaleModelColors
//   0x10001180  3065  DrawModelTrisNoClipEnv
//   0x10001d80  9187  DrawModelTrisClipEnv
//   0x100042f0  9199  DrawModelTrisReallyCloseEnv
//   0x10006710   553  d3d_DrawModelTris
//   0x10006940    30  SetUV_FromPair (__fastcall callback)
//   0x10006960    15  SetUV_FromVert (__fastcall callback)
//   0x10006970     1  NullVertFn (__fastcall callback)
//   0x10006980    36  d3d_ReleaseModelVB
//   0x100069b0  4308  DrawModelTrisReallyClose
//   0x10007a90  4268  DrawModelTrisClip
//   0x10008b40  1796  DrawModelTrisNoClip (with DrawModelIndexed inline)
//   0x1000a280   264  ProjectVertPushed (inline)


#include "r_types.h"
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>

#include "common_draw.h"
#include "d3d_clip.h"
#include "texbind.h"


// The model draw state (drawmodel.cpp).
extern "C" ClipVert			**g_10045334;	// the transformed vertex of each model vertex
extern "C" ClipVert			*g_10045354;	// the transformed vertices
extern "C" DWORD			g_10045358;		// the size of the index buffer (in indices)
extern "C" WORD				*g_1004535c;	// the index buffer
extern "C" unsigned char	*g_10045364;	// a flag for each node: draw its triangles
extern "C" long				g_100453bc;		// draw a second (added light) pass
extern "C" long				g_100453c0;		// use DrawIndexedPrimitive
extern "C" long				g_100453d0;		// the LOD
extern "C" ModelInstance	*g_100453d8;	// the model instance
extern "C" Model			*g_100453dc;	// the model

extern ModelHookData	g_ModelHookData;	// 0x10044118 (drawmodel.cpp)

#define MHF_USETEXTURE		1


#define CLR(p, i)	((p)->m_Color[i])


// The vertex callbacks of the triangle draw functions.
typedef void (__fastcall *SetUVFn)(ClipVert *pDest, ClipVert *pSrc, UVPair *pUV);
typedef void (__fastcall *VertFn)(ClipVert *pDest, ClipVert *pSrc);

void	__fastcall SetUV_FromPair(ClipVert *pDest, ClipVert *pSrc, UVPair *pUV);
void	__fastcall SetUV_FromVert(ClipVert *pDest, ClipVert *pSrc, UVPair *pUV);
static void	__fastcall NullVertFn(ClipVert *pDest, ClipVert *pSrc);
void	DrawModelTrisReallyClose(int bFullbright, SetUVFn fnUV, SetUVFn fnUV2, VertFn fnVert, ClipVert *pScratch);
void	DrawModelTrisClip(int bFullbright, SetUVFn fnUV, SetUVFn fnUV2, VertFn fnVert, ClipVert *pScratch);
void	DrawModelTrisNoClip(int bFullbright, SetUVFn fnUV, SetUVFn fnUV2, VertFn fnVert, ClipVert *pScratch);


// A triangle in the list of the env-mapped triangles or of the others.
struct ModelTriRef
{
	ClipVert	*m_pVerts[3];		// +0x00
	UVPair		*m_pUVs[3];			// +0x0c
};

#define MAX_MODELTRIREFS	12288
#define MODEL_BATCH_VERTS	1500


// Globals...

// The pan of the model texture. The drawers add it to u and v.
float					g_ModelPanU;		// 0x1011f7c0
float					g_ModelPanV;		// 0x1011f7c4
LPDIRECT3DVERTEXBUFFER	g_pModelVB;			// 0x1011f7c8
DWORD					g_nModelVBVerts;	// 0x1011f7cc

static ModelTriRef		g_EnvTris[MAX_MODELTRIREFS];		// 0x100d77c0
// Retail has 0x48000 bytes here that no code uses.
static ModelTriRef		g_UnusedTris[MAX_MODELTRIREFS];		// 0x1008f7c0
static ModelTriRef		g_NormalTris[MAX_MODELTRIREFS];		// 0x100477c0


// The tests "the vertex is on the inner side of the plane" (view space).
#define INSIDE_NEAR(v)		((v)->m_vPos.z >= g_ViewParams.m_NearZ)
#define INSIDE_LEFT(v)		(-(v)->m_vPos.z < (v)->m_vPos.x)
#define INSIDE_TOP(v)		((v)->m_vPos.y < (v)->m_vPos.z)
#define INSIDE_RIGHT(v)		((v)->m_vPos.x < (v)->m_vPos.z)
#define INSIDE_BOTTOM(v)	(-(v)->m_vPos.z < (v)->m_vPos.y)
#define INSIDE_FAR(v)		((v)->m_vPos.z <= g_ViewParams.m_FarZ2)

#define CLASSIFY_PLANE(pV0, pV1, pV2, PLANE, INSIDE, REST, LINE) \
	if (g_ClipFlags & (PLANE)) \
	{ \
		n = INSIDE(pV0) + INSIDE(pV1) + INSIDE(pV2); \
		if (n == 0) \
		{ \
			nClass = 1; \
			goto LINE##Done; \
		} \
		if (n != 3) \
		{ \
			nClip = g_ClipFlags & (REST); \
			nClass = 2; \
			goto LINE##Done; \
		} \
	}

// Classifies a view space triangle against the planes in g_ClipFlags.
// nClass: 0 when the triangle is fully inside, 1 when it is fully outside
// one plane, and 2 when it crosses a plane. For 2, nClip gets that plane
// and the planes that are not tested yet.
#define CLASSIFY_TRI(pV0, pV1, pV2, LINE) \
	CLASSIFY_PLANE(pV0, pV1, pV2, CPLANE_NEAR, INSIDE_NEAR, \
		CPLANE_NEAR|CPLANE_FAR|CPLANE_LEFT|CPLANE_TOP|CPLANE_RIGHT|CPLANE_BOTTOM, LINE) \
	CLASSIFY_PLANE(pV0, pV1, pV2, CPLANE_LEFT, INSIDE_LEFT, \
		CPLANE_FAR|CPLANE_LEFT|CPLANE_TOP|CPLANE_RIGHT|CPLANE_BOTTOM, LINE) \
	CLASSIFY_PLANE(pV0, pV1, pV2, CPLANE_TOP, INSIDE_TOP, \
		CPLANE_FAR|CPLANE_TOP|CPLANE_RIGHT|CPLANE_BOTTOM, LINE) \
	CLASSIFY_PLANE(pV0, pV1, pV2, CPLANE_RIGHT, INSIDE_RIGHT, \
		CPLANE_FAR|CPLANE_RIGHT|CPLANE_BOTTOM, LINE) \
	CLASSIFY_PLANE(pV0, pV1, pV2, CPLANE_BOTTOM, INSIDE_BOTTOM, \
		CPLANE_FAR|CPLANE_BOTTOM, LINE) \
	CLASSIFY_PLANE(pV0, pV1, pV2, CPLANE_FAR, INSIDE_FAR, \
		CPLANE_FAR, LINE) \
	nClass = 0; \
LINE##Done:

// The facing of a view space triangle after the divide by z. A mirror
// (ViewParams +0x44c) turns it over. It uses the locals fRHW[3], v0, v1,
// v2 and fFacing of the caller.
#define TRI_FACING(pV0, pV1, pV2) \
	fRHW[0] = 1.0f / (pV0)->m_vPos.z; \
	fRHW[1] = 1.0f / (pV1)->m_vPos.z; \
	fRHW[2] = 1.0f / (pV2)->m_vPos.z; \
	v0.x = (pV0)->m_vPos.x * fRHW[0]; \
	v0.y = (pV0)->m_vPos.y * fRHW[0]; \
	v1.x = (pV1)->m_vPos.x * fRHW[1] - v0.x; \
	v1.y = (pV1)->m_vPos.y * fRHW[1] - v0.y; \
	v2.x = (pV2)->m_vPos.x * fRHW[2] - v0.x; \
	v2.y = (pV2)->m_vPos.y * fRHW[2] - v0.y; \
	fFacing = v2.x * v1.y - v2.y * v1.x; \
	if (g_ViewParams.m_Unknown44C) \
		fFacing = -fFacing;


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	GetColorShift
// ----------------------------------------------------------------------- //

inline BYTE GetColorShift(BYTE color)
{
	if (color >= 253)
		return(0);
	else if (color >= 126)
		return(1);
	else if (color >= 62)
		return(2);
	else if (color >= 30)
		return(3);
	else
		return(7);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScaleModelColors   [0x10001000]
//
//	PURPOSE:	Changes the color of the vertices for the added light pass:
//				scales it with the color of the instance. For an instance
//				with the flag 8 it subtracts the inverse of the color.
// ----------------------------------------------------------------------- //

void ScaleModelColors(ClipVert *pVerts, DWORD nVerts)
{
	ClipVert *pVert;
	DWORD i;

	if (g_100453d8->m_Flags & 8)
	{
		float fSubR, fSubG, fSubB;
		long color;

		fSubR = (float)(255 - g_100453d8->m_ColorR);
		fSubG = (float)(255 - g_100453d8->m_ColorG);
		fSubB = (float)(255 - g_100453d8->m_ColorB);

		pVert = pVerts;
		for (i=nVerts; i; i--)
		{
			color = (long)((float)CLR(pVert, 2) - fSubR);
			if (color < 0)
				color = 0;
			CLR(pVert, 2) = (BYTE)color;

			color = (long)((float)CLR(pVert, 1) - fSubG);
			if (color < 0)
				color = 0;
			CLR(pVert, 1) = (BYTE)color;

			color = (long)((float)CLR(pVert, 0) - fSubB);
			if (color < 0)
				color = 0;
			CLR(pVert, 0) = (BYTE)color;

			pVert++;
		}
	}
	else
	{
		BYTE shiftR, shiftG, shiftB;

		shiftR = GetColorShift(g_100453d8->m_ColorR);
		shiftG = GetColorShift(g_100453d8->m_ColorG);
		shiftB = GetColorShift(g_100453d8->m_ColorB);

		pVert = pVerts;
		for (i=nVerts; i; i--)
		{
			CLR(pVert, 2) >>= shiftR;
			CLR(pVert, 1) >>= shiftG;
			CLR(pVert, 0) >>= shiftB;
			pVert++;
		}
	}
}


// The draw of a batch of model triangles: the base pass, and the light
// pass or the fullbright pass.
#define DRAW_MODEL_BATCH(pVerts, nVerts) \
	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, (pVerts), (nVerts), \
		D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT)

inline void DrawModelBatch(ClipVert *pVerts, long nVerts, int bFullbright)
{
	g_nModelTrisDrawn += nVerts / 3;
	DRAW_MODEL_BATCH(pVerts, nVerts);

	if (bFullbright)
	{
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMAPBLEND, D3DTBLEND_DECAL);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
		if (g_CV_FogEnable)
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);

		DRAW_MODEL_BATCH(pVerts, nVerts);

		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMAPBLEND, D3DTBLEND_MODULATEALPHA);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
		if (g_CV_FogEnable)
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, TRUE);
	}
	else if (g_100453bc)
	{
		ScaleModelColors(pVerts, nVerts);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
		DRAW_MODEL_BATCH(pVerts, nVerts);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
	}
}


#define MPROJ	g_ViewParams.m_DeviceTimesProjection.m

// Projects a view space position. x and y come from the position, z and
// rhw from the position pushed back by fPushZ (the models that are really
// close to the view, such as the weapon of the player). The last
// parameter is not used. 0x1000a280.
inline void ProjectVertPushed(ClipVert *pOut, DVector *pIn, float fPushZ, DWORD unused)
{
	DVector vPos;
	float rhw, fZ;

	rhw = 1.0f / (MPROJ[3][0]*pIn->x + MPROJ[3][1]*pIn->y + MPROJ[3][2]*pIn->z + MPROJ[3][3]);
	vPos.x = (MPROJ[0][0]*pIn->x + MPROJ[0][1]*pIn->y + MPROJ[0][2]*pIn->z + MPROJ[0][3]) * rhw;
	vPos.y = (MPROJ[1][0]*pIn->x + MPROJ[1][1]*pIn->y + MPROJ[1][2]*pIn->z + MPROJ[1][3]) * rhw;
	fZ = fPushZ + pIn->z;
	rhw = 1.0f / (MPROJ[3][0]*pIn->x + MPROJ[3][1]*pIn->y + MPROJ[3][2]*fZ + MPROJ[3][3]);
	vPos.z = (MPROJ[2][0]*pIn->x + MPROJ[2][1]*pIn->y + MPROJ[2][2]*fZ + MPROJ[2][3]) * rhw;
	pOut->m_fRHW = rhw;
	VEC_COPY(pOut->m_vPos, vPos);
}

// Projects a view space vertex into a draw vertex.
inline void ProjectVert(ClipVert *pOut, DVector *pIn)
{
	pOut->m_fRHW = MatVMul_H(&pOut->m_vPos, &g_ViewParams.m_DeviceTimesProjection, pIn);
}

inline void ProjectVertInPlace(ClipVert *p)
{
	p->m_fRHW = MatVMul_InPlace_H(&g_ViewParams.m_DeviceTimesProjection, &p->m_vPos);
}

// The z push of the models that are really close to the view.
#define REALLYCLOSE_ZPUSH	7.0f

inline void ProjectVertClose(ClipVert *pOut, DVector *pIn)
{
	ProjectVertPushed(pOut, pIn, REALLYCLOSE_ZPUSH, 0);
}

// The texture coordinates of the environment map are in the vertex.
inline void CopyVertUV(ClipVert *pDest, ClipVert *pSrc)
{
	float u, v;

	u = pSrc->m_fU;
	v = pSrc->m_fV;
	pDest->m_fU = u;
	pDest->m_fV = v;
}


// Copies a model vertex that is already projected to the draw buffer.
#define COPY_MODEL_VERT(pDst, pSrc) \
	(pDst)->m_vPos.x = (pSrc)->m_vPos.x; \
	(pDst)->m_vPos.y = (pSrc)->m_vPos.y; \
	(pDst)->m_vPos.z = (pSrc)->m_vPos.z; \
	(pDst)->m_fRHW = (pSrc)->m_fRHW; \
	(pDst)->m_Diffuse = (pSrc)->m_Diffuse;

// The texture coordinates of a vertex: from the callback, or from the
// vertex (the environment map).
#define UV_CALLBACK(pDst, pSrc, pTexUV)	fnUV((pDst), (pSrc), (pTexUV));
#define UV_VERT(pDst, pSrc, pTexUV)		CopyVertUV((pDst), (pSrc));


// Draws the triangle pV0, pV1, pV2 into the batch: tests it against the
// planes, and clips and projects it.
#define PROJECT_OUT(pDst, pSrc)			ProjectVert((pDst), &(pSrc)->m_vPos)
#define PROJECT_OUT_CLOSE(pDst, pSrc)	ProjectVertClose((pDst), &(pSrc)->m_vPos)

#define DRAW_PROJECTED_VERT(PROJECT, SETUV, pSrc, pTexUV) \
	pSource = pSrc; \
	PROJECT(pOut, pSource); \
	pOut->m_Diffuse = pSource->m_Diffuse; \
	SETUV(pOut, pSource, pTexUV) \
	fnVert(pOut, pSource); \
	pOut++;

#define SETUP_CLIP_VERT(SETUV, pDst, pSrc, pTexUV) \
	pSource = pSrc; \
	(pDst)->m_vPos = pSource->m_vPos; \
	(pDst)->m_Diffuse = pSource->m_Diffuse; \
	SETUV((pDst), pSource, (pTexUV)) \
	fnVert((pDst), pSource);

#define DRAW_CLIPPED_TRI(LINE, PROJECT, PROJECT_CLIPPED, SETUV, pV0, pV1, pV2, pUV0, pUV1, pUV2) \
	CLASSIFY_TRI(pV0, pV1, pV2, LINE) \
	\
	if (nClass == 0) \
	{ \
		TRI_FACING(pV0, pV1, pV2) \
		if (fFacing > 0.0f) \
		{ \
			DRAW_PROJECTED_VERT(PROJECT, SETUV, pV0, pUV0) \
			DRAW_PROJECTED_VERT(PROJECT, SETUV, pV1, pUV1) \
			DRAW_PROJECTED_VERT(PROJECT, SETUV, pV2, pUV2) \
	\
			if (pOut == &verts[MODEL_BATCH_VERTS]) \
			{ \
				DrawModelBatch(verts, MODEL_BATCH_VERTS, bFullbright); \
				pOut = verts; \
			} \
		} \
	} \
	else if (nClass == 2) \
	{ \
		SETUP_CLIP_VERT(SETUV, &pOut[0], pV0, pUV0) \
		SETUP_CLIP_VERT(SETUV, &pOut[1], pV1, pUV1) \
		SETUP_CLIP_VERT(SETUV, &pOut[2], pV2, pUV2) \
		pVerts = pOut; \
		nVerts = 3; \
	\
		if (ClipPoly(nClip, &pVerts, &nVerts)) \
		{ \
			TRI_FACING(&pVerts[0], &pVerts[1], &pVerts[2]) \
			if (fFacing > 0.0f) \
			{ \
				pVertsEnd = pVerts + nVerts; \
				for (p = pVerts; p < pVertsEnd; p++) \
				{ \
					PROJECT_CLIPPED \
				} \
	\
				if (pOut + (nVerts - 2) * 3 >= &verts[MODEL_BATCH_VERTS]) \
				{ \
					DrawModelBatch(verts, pOut - verts, bFullbright); \
					pOut = verts; \
				} \
	\
				nVerts--; \
				for (j = 1; j < nVerts; ) \
				{ \
					*pOut++ = pVerts[0]; \
					*pOut++ = pVerts[j]; \
					j++; \
					*pOut++ = pVerts[j]; \
				} \
			} \
		} \
	}

#define PROJECT_CLIPPED_CLOSE \
	VEC_COPY(vPos, p->m_vPos); \
	ProjectVertClose(p, &vPos);

#define PROJECT_CLIPPED \
	ProjectVertInPlace(p);


// Binds the environment map: the one of the instance, or the one of the
// world. No texture when there is none, or when it cannot be loaded.
#define BIND_MODEL_ENVMAP(DISABLE) \
	if (g_100453d8->m_Unknown_0x19c) \
	{ \
		if (!d3d_SetPolyTexture((SharedTexture*)g_100453d8->m_Unknown_0x19c, g_CurTextureStage)) \
			DISABLE \
	} \
	else if (g_pStruct->m_pEnvMap) \
	{ \
		if (!d3d_SetPolyTexture((SharedTexture*)g_pStruct->m_pEnvMap, g_CurTextureStage)) \
			DISABLE \
	} \
	else \
		DISABLE

// Binds the skin of the instance.
#define BIND_MODEL_SKIN(DISABLE) \
	if (g_100453d8->m_Unknown_0x128 && g_CV_TextureModels && (g_ModelHookData.m_Flags & MHF_USETEXTURE)) \
	{ \
		if (!d3d_SetPolyTexture((SharedTexture*)g_100453d8->m_Unknown_0x128, g_CurTextureStage)) \
			DISABLE \
	} \
	else \
		DISABLE

#define DISABLE_STAGE	d3d_DisableStageTexture();

// d3d_DisableStageTexture as a macro, which does not use the size limit
// of the inline functions.
// RETAIL BUG: this clears stage 0, not g_CurTextureStage.
#define DISABLE_STAGE_MACRO \
	{ \
		if (g_pCurTexture[g_CurTextureStage]) \
		{ \
			g_pD3DDevice->SetTexture(0, NULL); \
			g_pCurTexture[g_CurTextureStage] = NULL; \
		} \
	}


#define ADD_TRIREF(pRef, n) \
	(pRef)->m_pVerts[0] = pV0; \
	(pRef)->m_pVerts[1] = pV1; \
	(pRef)->m_pVerts[2] = pV2; \
	(pRef)->m_pUVs[0] = &pUV[0]; \
	(pRef)->m_pUVs[1] = &pUV[1]; \
	(pRef)->m_pUVs[2] = &pUV[2]; \
	(n)++; \
	(pRef)++;

#define ADD_TRIREF_A(pRef, n) \
	(pRef)->m_pVerts[0] = pTriVerts[0]; \
	(pRef)->m_pVerts[1] = pTriVerts[1]; \
	(pRef)->m_pVerts[2] = pTriVerts[2]; \
	(pRef)->m_pUVs[0] = &pUV[0]; \
	(pRef)->m_pUVs[1] = &pUV[1]; \
	(pRef)->m_pUVs[2] = &pUV[2]; \
	(n)++; \
	(pRef)++;


// ----------------------------------------------------------------------- //
//	ROUTINE:	DrawModelTrisNoClipEnv   [0x10001180]
//
//	PURPOSE:	Draws a model with env-mapped nodes, without clipping: first
//				the triangles with the environment map, then the others.
//				(Name ours.)
// ----------------------------------------------------------------------- //

void DrawModelTrisNoClipEnv(int bFullbright, SetUVFn fnUV, SetUVFn fnUV2, VertFn fnVert, ClipVert *pScratch)
{
	ClipVert verts[MODEL_BATCH_VERTS];
	ClipVert *pV0, *pV1, *pV2, *pOut;
	ModelTriRef *pRef, *pEnvRef, *pNormalRef;
	ModelTri *pTri;
	UVPair *pUV;
	long nTris, nEnv, nNormal, i;
	float fFacing;

	pEnvRef = g_EnvTris;
	pNormalRef = g_NormalTris;
	pUV = g_100453dc->m_TriUVs[g_100453d0 * 2].m_UVs;
	pTri = &g_100453dc->m_Tris[g_100453d0 * 2];
	nTris = g_100453dc->m_nTris - (g_100453d0 << 1);
	nEnv = 0;
	nNormal = 0;
	while (nTris--)
	{
		if (g_10045364[pTri->m_iNode])
		{
			pV0 = g_10045334[pTri->m_Indices[0]];
			pV1 = g_10045334[pTri->m_Indices[1]];
			pV2 = g_10045334[pTri->m_Indices[2]];

			fFacing = (pV2->m_vPos.y - pV0->m_vPos.y) * (pV1->m_vPos.x - pV0->m_vPos.x) -
				(pV1->m_vPos.y - pV0->m_vPos.y) * (pV2->m_vPos.x - pV0->m_vPos.x);
			if (g_ViewParams.m_Unknown44C)
				fFacing = -fFacing;

			if (fFacing > 0.1f)
			{
				if (g_100453dc->m_FlatNodeList[pTri->m_iNode]->m_Flags & (MNODE_ENVMAP|MNODE_ENVMAPONLY))
				{
					ADD_TRIREF(pEnvRef, nEnv)
				}
				else
				{
					ADD_TRIREF(pNormalRef, nNormal)
				}
			}
		}

		pUV += 3;
		pTri++;
	}

	if (nEnv > 0)
	{
		BIND_MODEL_ENVMAP(DISABLE_STAGE_MACRO)

		pOut = verts;
		pRef = g_EnvTris;
		for (i=nEnv; i; i--)
		{
			COPY_MODEL_VERT(&pOut[0], pRef->m_pVerts[0])
			UV_VERT(&pOut[0], pRef->m_pVerts[0], pRef->m_pUVs[0])
			fnVert(&pOut[0], pRef->m_pVerts[0]);

			COPY_MODEL_VERT(&pOut[1], pRef->m_pVerts[1])
			UV_VERT(&pOut[1], pRef->m_pVerts[1], pRef->m_pUVs[1])
			fnVert(&pOut[1], pRef->m_pVerts[1]);

			COPY_MODEL_VERT(&pOut[2], pRef->m_pVerts[2])
			UV_VERT(&pOut[2], pRef->m_pVerts[2], pRef->m_pUVs[2])
			fnVert(&pOut[2], pRef->m_pVerts[2]);

			pOut += 3;
			if (pOut == &verts[MODEL_BATCH_VERTS])
			{
				DrawModelBatch(verts, MODEL_BATCH_VERTS, bFullbright);
				pOut = verts;
			}

			pRef++;
		}

		if (pOut != verts)
			DrawModelBatch(verts, pOut - verts, bFullbright);
	}

	if (nNormal > 0)
	{
		BIND_MODEL_SKIN(DISABLE_STAGE_MACRO)

		pOut = verts;
		pRef = g_NormalTris;
		for (i=nNormal; i; i--)
		{
			pV0 = pRef->m_pVerts[0];
			COPY_MODEL_VERT(&pOut[0], pV0)
			UV_CALLBACK(&pOut[0], pV0, pRef->m_pUVs[0])
			fnVert(&pOut[0], pV0);

			pV0 = pRef->m_pVerts[1];
			COPY_MODEL_VERT(&pOut[1], pV0)
			UV_CALLBACK(&pOut[1], pV0, pRef->m_pUVs[1])
			fnVert(&pOut[1], pV0);

			pV0 = pRef->m_pVerts[2];
			COPY_MODEL_VERT(&pOut[2], pV0)
			UV_CALLBACK(&pOut[2], pV0, pRef->m_pUVs[2])
			fnVert(&pOut[2], pV0);

			pOut += 3;
			if (pOut == &verts[MODEL_BATCH_VERTS])
			{
				DrawModelBatch(verts, pOut - verts, bFullbright);
				pOut = verts;
			}

			pRef++;
		}

		if (pOut != verts)
			DrawModelBatch(verts, pOut - verts, bFullbright);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	DrawModelTrisClipEnv   [0x10001d80]
//
//	PURPOSE:	Draws a model with env-mapped nodes and
//				clips it: first the triangles with the environment map, then
//				the others. (Name ours.)
//
//	NEAR:		registers, stack slots and the order of the terms in the matrix
//				products.
// ----------------------------------------------------------------------- //

void DrawModelTrisClipEnv(int bFullbright, SetUVFn fnUV, SetUVFn fnUV2, VertFn fnVert, ClipVert *pScratch)
{
	ClipVert verts[MODEL_BATCH_VERTS];
	ClipVert *pTriVerts[3];
	ClipVert *pOut, *pVerts, *p, *pVertsEnd;
	ModelTriRef *pRef, *pEnvRef, *pNormalRef;
	ModelTri *pTri;
	UVPair *pUV;
	ClipVert *pSource;
	DWORD nClip;
	int nVerts, j;
	long nTris, nEnv, nNormal, i;
	long n;
	char nClass;
	float fRHW[3], fFacing;
	DVector v0, v1, v2;

	pEnvRef = g_EnvTris;
	pNormalRef = g_NormalTris;
	pUV = g_100453dc->m_TriUVs[g_100453d0 * 2].m_UVs;
	pTri = &g_100453dc->m_Tris[g_100453d0 * 2];
	nTris = g_100453dc->m_nTris - (g_100453d0 << 1);
	nEnv = 0;
	nNormal = 0;
	while (nTris--)
	{
		if (g_10045364[pTri->m_iNode])
		{
			pTriVerts[0] = g_10045334[pTri->m_Indices[0]];
			pTriVerts[1] = g_10045334[pTri->m_Indices[1]];
			pTriVerts[2] = g_10045334[pTri->m_Indices[2]];

			if (g_100453dc->m_FlatNodeList[pTri->m_iNode]->m_Flags & (MNODE_ENVMAP|MNODE_ENVMAPONLY))
			{
				ADD_TRIREF_A(pEnvRef, nEnv)
			}
			else
			{
				ADD_TRIREF_A(pNormalRef, nNormal)
			}
		}

		pUV += 3;
		pTri++;
	}

	if (nEnv > 0)
	{
		BIND_MODEL_ENVMAP(DISABLE_STAGE)

		pOut = verts;
		pRef = g_EnvTris;
		for (i=nEnv; i > 0; i--)
		{
			DRAW_CLIPPED_TRI(Env, PROJECT_OUT, PROJECT_CLIPPED, UV_VERT, pRef->m_pVerts[0], pRef->m_pVerts[1], pRef->m_pVerts[2],
				pRef->m_pUVs[0], pRef->m_pUVs[1], pRef->m_pUVs[2])
			pRef++;
		}

		if (pOut != verts)
			DrawModelBatch(verts, pOut - verts, bFullbright);
	}

	if (nNormal > 0)
	{
		BIND_MODEL_SKIN(DISABLE_STAGE)

		pOut = verts;
		pRef = g_NormalTris;
		for (i=nNormal; i > 0; i--)
		{
			DRAW_CLIPPED_TRI(Tri, PROJECT_OUT, PROJECT_CLIPPED, UV_CALLBACK, pRef->m_pVerts[0], pRef->m_pVerts[1], pRef->m_pVerts[2],
				pRef->m_pUVs[0], pRef->m_pUVs[1], pRef->m_pUVs[2])
			pRef++;
		}

		if (pOut != verts)
			DrawModelBatch(verts, pOut - verts, bFullbright);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	DrawModelTrisReallyCloseEnv   [0x100042f0]
//
//	PURPOSE:	Draws a model with env-mapped nodes that is really close, and
//				clips it: first the triangles with the environment map, then
//				the others. (Name ours.)
//
//	NEAR:		registers, stack slots and the order of the terms in the matrix
//				products.
// ----------------------------------------------------------------------- //

void DrawModelTrisReallyCloseEnv(int bFullbright, SetUVFn fnUV, SetUVFn fnUV2, VertFn fnVert, ClipVert *pScratch)
{
	ClipVert verts[MODEL_BATCH_VERTS];
	ClipVert *pTriVerts[3];
	ClipVert *pOut, *pVerts, *p, *pVertsEnd;
	ModelTriRef *pRef, *pEnvRef, *pNormalRef;
	ModelTri *pTri;
	UVPair *pUV;
	ClipVert *pSource;
	DWORD nClip;
	int nVerts, j;
	long nTris, nEnv, nNormal, i;
	long n;
	char nClass;
	float fRHW[3], fFacing;
	DVector v0, v1, v2;
	DVector vPos;

	pEnvRef = g_EnvTris;
	pNormalRef = g_NormalTris;
	pUV = g_100453dc->m_TriUVs[g_100453d0 * 2].m_UVs;
	pTri = &g_100453dc->m_Tris[g_100453d0 * 2];
	nTris = g_100453dc->m_nTris - (g_100453d0 << 1);
	nEnv = 0;
	nNormal = 0;
	while (nTris--)
	{
		if (g_10045364[pTri->m_iNode])
		{
			pTriVerts[0] = g_10045334[pTri->m_Indices[0]];
			pTriVerts[1] = g_10045334[pTri->m_Indices[1]];
			pTriVerts[2] = g_10045334[pTri->m_Indices[2]];

			if (g_100453dc->m_FlatNodeList[pTri->m_iNode]->m_Flags & (MNODE_ENVMAP|MNODE_ENVMAPONLY))
			{
				ADD_TRIREF_A(pEnvRef, nEnv)
			}
			else
			{
				ADD_TRIREF_A(pNormalRef, nNormal)
			}
		}

		pUV += 3;
		pTri++;
	}

	if (nEnv > 0)
	{
		BIND_MODEL_ENVMAP(DISABLE_STAGE)

		pOut = verts;
		pRef = g_EnvTris;
		for (i=nEnv; i > 0; i--)
		{
			DRAW_CLIPPED_TRI(Env, PROJECT_OUT_CLOSE, PROJECT_CLIPPED_CLOSE, UV_VERT, pRef->m_pVerts[0], pRef->m_pVerts[1], pRef->m_pVerts[2],
				pRef->m_pUVs[0], pRef->m_pUVs[1], pRef->m_pUVs[2])
			pRef++;
		}

		if (pOut != verts)
			DrawModelBatch(verts, pOut - verts, bFullbright);
	}

	if (nNormal > 0)
	{
		BIND_MODEL_SKIN(DISABLE_STAGE)

		pOut = verts;
		pRef = g_NormalTris;
		for (i=nNormal; i > 0; i--)
		{
			DRAW_CLIPPED_TRI(Tri, PROJECT_OUT_CLOSE, PROJECT_CLIPPED_CLOSE, UV_CALLBACK, pRef->m_pVerts[0], pRef->m_pVerts[1], pRef->m_pVerts[2],
				pRef->m_pUVs[0], pRef->m_pUVs[1], pRef->m_pUVs[2])
			pRef++;
		}

		if (pOut != verts)
			DrawModelBatch(verts, pOut - verts, bFullbright);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawModelTris   [0x10006710]
//
//	PURPOSE:	Draws the triangles of the model with the draw function for
//				the current flags. bVertUV: the texture coordinates come from
//				the transformed vertices, not from the triangles.
// ----------------------------------------------------------------------- //

void d3d_DrawModelTris(int bFullbright, int bVertUV, long bCoolFog)
{
	ClipVert scratch;

	if (g_100453dc->m_Flags & MODELFLAG_NODEFLAGS)
	{
		if ((g_ModelHookData.m_ObjectFlags & FLAG_REALLYCLOSE) && g_CV_ReallyClose)
		{
			if (bVertUV)
				DrawModelTrisReallyCloseEnv(bFullbright, SetUV_FromVert, SetUV_FromVert, NullVertFn, &scratch);
			else
				DrawModelTrisReallyCloseEnv(bFullbright, SetUV_FromPair, SetUV_FromPair, NullVertFn, &scratch);
		}
		else if (g_ClipFlags & 0x3f)
		{
			if (bVertUV)
				DrawModelTrisClipEnv(bFullbright, SetUV_FromVert, SetUV_FromVert, NullVertFn, &scratch);
			else
				DrawModelTrisClipEnv(bFullbright, SetUV_FromPair, SetUV_FromPair, NullVertFn, &scratch);
		}
		else
		{
			if (bVertUV)
				DrawModelTrisNoClipEnv(bFullbright, SetUV_FromVert, SetUV_FromVert, NullVertFn, &scratch);
			else
				DrawModelTrisNoClipEnv(bFullbright, SetUV_FromPair, SetUV_FromPair, NullVertFn, &scratch);
		}
	}
	else
	{
		if ((g_ModelHookData.m_ObjectFlags & FLAG_REALLYCLOSE) && g_CV_ReallyClose)
		{
			if (bVertUV)
				DrawModelTrisReallyClose(bFullbright, SetUV_FromVert, SetUV_FromVert, NullVertFn, &scratch);
			else
				DrawModelTrisReallyClose(bFullbright, SetUV_FromPair, SetUV_FromPair, NullVertFn, &scratch);
		}
		else if (g_ClipFlags & 0x3f)
		{
			if (bVertUV)
				DrawModelTrisClip(bFullbright, SetUV_FromVert, SetUV_FromVert, NullVertFn, &scratch);
			else
				DrawModelTrisClip(bFullbright, SetUV_FromPair, SetUV_FromPair, NullVertFn, &scratch);
		}
		else
		{
			if (bVertUV)
				DrawModelTrisNoClip(bFullbright, SetUV_FromVert, SetUV_FromVert, NullVertFn, &scratch);
			else
				DrawModelTrisNoClip(bFullbright, SetUV_FromPair, SetUV_FromPair, NullVertFn, &scratch);
		}
	}
}


// ----------------------------------------------------------------------- //
//	The vertex callbacks: the texture coordinates from the triangle or from
//	the transformed vertex.
// ----------------------------------------------------------------------- //

// 0x10006940
void __fastcall SetUV_FromPair(ClipVert *pDest, ClipVert *pSrc, UVPair *pUV)
{
	float u, v;

	u = pUV->u + g_ModelPanU;
	v = pUV->v + g_ModelPanV;
	pDest->m_fU = u;
	pDest->m_fV = v;
}

// 0x10006960
void __fastcall SetUV_FromVert(ClipVert *pDest, ClipVert *pSrc, UVPair *pUV)
{
	float u, v;

	u = pSrc->m_fU;
	v = pSrc->m_fV;
	pDest->m_fU = u;
	pDest->m_fV = v;
}

// 0x10006970
static void __fastcall NullVertFn(ClipVert *pDest, ClipVert *pSrc)
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ReleaseModelVB   [0x10006980]
// ----------------------------------------------------------------------- //

void d3d_ReleaseModelVB()
{
	if (g_pModelVB)
	{
		g_pModelVB->Release();
		g_pModelVB = NULL;
	}

	g_nModelVBVerts = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	DrawModelTrisReallyClose   [0x100069b0]
//
//	PURPOSE:	Draws the visible front triangles of the model that is really
//				close to the view (FLAG_REALLYCLOSE, the weapon of the player),
//				and clips them against the planes in g_ClipFlags.
//				Their depth is pushed back by REALLYCLOSE_ZPUSH.
//
//	NEAR:		stack slots and the order of the terms in the matrix products.
// ----------------------------------------------------------------------- //

void DrawModelTrisReallyClose(int bFullbright, SetUVFn fnUV, SetUVFn fnUV2, VertFn fnVert, ClipVert *pScratch)
{
	ClipVert verts[MODEL_BATCH_VERTS];
	ClipVert *pV0, *pV1, *pV2;
	ClipVert *pOut, **ppVerts, *pVerts, *p, *pVertsEnd;
	ModelTri *pTri;
	UVPair *pUV;
	ClipVert *pSource;
	DWORD nClip;
	int nVerts, j;
	long nTris;
	long n;
	char nClass;
	float fRHW[3], fFacing;
	DVector v0, v1, v2;
	DVector vPos;

	ppVerts = g_10045334;
	pOut = verts;
	pUV = g_100453dc->m_TriUVs[g_100453d0 * 2].m_UVs;
	pTri = &g_100453dc->m_Tris[g_100453d0 * 2];
	nTris = g_100453dc->m_nTris - (g_100453d0 << 1);
	while (nTris--)
	{
		if (g_10045364[pTri->m_iNode])
		{
			pV0 = ppVerts[pTri->m_Indices[0]];
			pV1 = ppVerts[pTri->m_Indices[1]];
			pV2 = ppVerts[pTri->m_Indices[2]];

			DRAW_CLIPPED_TRI(Tri, PROJECT_OUT_CLOSE, PROJECT_CLIPPED_CLOSE, UV_CALLBACK, pV0, pV1, pV2, &pUV[0], &pUV[1], &pUV[2])
		}

		pUV += 3;
		pTri++;
	}

	if (pOut != verts)
		DrawModelBatch(verts, pOut - verts, bFullbright);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	DrawModelTrisClip   [0x10007a90]
//
//	PURPOSE:	Draws the visible front triangles of the model
//				and clips them against the planes in g_ClipFlags.
//
//	NEAR:		stack slots, and the order of the terms in two matrix products.
// ----------------------------------------------------------------------- //

void DrawModelTrisClip(int bFullbright, SetUVFn fnUV, SetUVFn fnUV2, VertFn fnVert, ClipVert *pScratch)
{
	ClipVert verts[MODEL_BATCH_VERTS];
	ClipVert *pV0, *pV1, *pV2;
	ClipVert *pOut, **ppVerts, *pVerts, *p, *pVertsEnd;
	ModelTri *pTri;
	UVPair *pUV;
	ClipVert *pSource;
	DWORD nClip;
	int nVerts, j;
	long nTris;
	long n;
	char nClass;
	float fRHW[3], fFacing;
	DVector v0, v1, v2;

	ppVerts = g_10045334;
	pOut = verts;
	pUV = g_100453dc->m_TriUVs[g_100453d0 * 2].m_UVs;
	pTri = &g_100453dc->m_Tris[g_100453d0 * 2];
	nTris = g_100453dc->m_nTris - (g_100453d0 << 1);
	while (nTris--)
	{
		if (g_10045364[pTri->m_iNode])
		{
			pV0 = ppVerts[pTri->m_Indices[0]];
			pV1 = ppVerts[pTri->m_Indices[1]];
			pV2 = ppVerts[pTri->m_Indices[2]];

			DRAW_CLIPPED_TRI(Tri, PROJECT_OUT, PROJECT_CLIPPED, UV_CALLBACK, pV0, pV1, pV2, &pUV[0], &pUV[1], &pUV[2])
		}

		pUV += 3;
		pTri++;
	}

	if (pOut != verts)
		DrawModelBatch(verts, pOut - verts, bFullbright);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	DrawModelIndexed
//
//	PURPOSE:	Draws the visible triangles of the model with one
//				DrawIndexedPrimitive. FALSE: no memory for the indices.
// ----------------------------------------------------------------------- //

#define DRAW_MODEL_INDEXED() \
	g_pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, pVerts, \
		(g_100453dc->m_nNormalVerts - g_100453dc->m_VertexStartNum[g_100453d0]) + g_100453d0, \
		g_1004535c, nIndices, D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT)

inline int DrawModelIndexed(int bFullbright)
{
	DWORD nIndices, nTris;
	ModelTri *pTri;
	WORD *pOut;
	ClipVert *pVerts, **ppVerts;
	unsigned char *pNodeFlags;

	nIndices = g_100453dc->m_nTris * 3;
	if (nIndices > g_10045358)
	{
		nIndices += 1000;

		dfree(g_1004535c);
		g_1004535c = (WORD*)dalloc(nIndices * sizeof(WORD));
		if (!g_1004535c)
		{
			g_10045358 = 0;
			return(FALSE);
		}

		g_10045358 = nIndices;
	}

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);

	pNodeFlags = g_10045364;
	pVerts = g_10045354;
	ppVerts = g_10045334;
	pOut = g_1004535c;
	pTri = &g_100453dc->m_Tris[g_100453d0 * 2];
	for (nTris=g_100453dc->m_nTris - (g_100453d0 << 1); nTris; nTris--)
	{
		if (pNodeFlags[pTri->m_iNode])
		{
			pOut[0] = (WORD)(ppVerts[pTri->m_Indices[0]] - pVerts);
			pOut[1] = (WORD)(ppVerts[pTri->m_Indices[1]] - pVerts);
			pOut[2] = (WORD)(ppVerts[pTri->m_Indices[2]] - pVerts);
			pOut += 3;
		}

		pTri++;
	}

	if (pOut != g_1004535c)
	{
		nIndices = pOut - g_1004535c;
		g_nModelTrisDrawn += (long)nIndices / 3;

		DRAW_MODEL_INDEXED();

		if (bFullbright)
		{
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMAPBLEND, D3DTBLEND_DECAL);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
			if (g_CV_FogEnable)
				g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);

			DRAW_MODEL_INDEXED();

			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMAPBLEND, D3DTBLEND_MODULATEALPHA);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
			if (g_CV_FogEnable)
				g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, TRUE);
		}
		else if (g_100453bc)
		{
			ScaleModelColors(pVerts, (g_100453dc->m_nNormalVerts - g_100453dc->m_VertexStartNum[g_100453d0]) + g_100453d0);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
			DRAW_MODEL_INDEXED();
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
		}
	}

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	DrawModelTrisNoClip   [0x10008b40]
//
//	PURPOSE:	Draws the visible front triangles of the model without
//				clipping. The vertices are already projected.
// ----------------------------------------------------------------------- //

void DrawModelTrisNoClip(int bFullbright, SetUVFn fnUV, SetUVFn fnUV2, VertFn fnVert, ClipVert *pScratch)
{
	ClipVert verts[MODEL_BATCH_VERTS];
	ClipVert *pV0, *pV1, *pV2, *pOut, **ppVerts;
	ModelTri *pTri;
	UVPair *pUV;
	long nTris;
	float fFacing;

	if (g_100453c0)
	{
		if (DrawModelIndexed(bFullbright))
			return;
	}

	ppVerts = g_10045334;
	pOut = verts;
	pUV = g_100453dc->m_TriUVs[g_100453d0 * 2].m_UVs;
	pTri = &g_100453dc->m_Tris[g_100453d0 * 2];
	nTris = g_100453dc->m_nTris - (g_100453d0 << 1);
	while (nTris--)
	{
		if (g_10045364[pTri->m_iNode])
		{
			pV0 = ppVerts[pTri->m_Indices[0]];
			pV1 = ppVerts[pTri->m_Indices[1]];
			pV2 = ppVerts[pTri->m_Indices[2]];

			fFacing = (pV2->m_vPos.y - pV0->m_vPos.y) * (pV1->m_vPos.x - pV0->m_vPos.x) -
				(pV1->m_vPos.y - pV0->m_vPos.y) * (pV2->m_vPos.x - pV0->m_vPos.x);
			if (g_ViewParams.m_Unknown44C)
				fFacing = -fFacing;

			if (fFacing > 0.1f)
			{
				COPY_MODEL_VERT(&pOut[0], pV0)
				UV_CALLBACK(&pOut[0], pV0, &pUV[0])
				fnVert(&pOut[0], pV0);

				COPY_MODEL_VERT(&pOut[1], pV1)
				UV_CALLBACK(&pOut[1], pV1, &pUV[1])
				fnVert(&pOut[1], pV1);

				COPY_MODEL_VERT(&pOut[2], pV2)
				UV_CALLBACK(&pOut[2], pV2, &pUV[2])
				fnVert(&pOut[2], pV2);

				pOut += 3;
				if (pOut == &verts[MODEL_BATCH_VERTS])
				{
					DrawModelBatch(verts, pOut - verts, bFullbright);
					pOut = verts;
				}
			}
		}

		pUV += 3;
		pTri++;
	}

	if (pOut != verts)
		DrawModelBatch(verts, pOut - verts, bFullbright);
}
