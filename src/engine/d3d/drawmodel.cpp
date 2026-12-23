// drawmodel.cpp -- draws one model.
//
// KISS: d3d.ren 0x1000ede0 .. 0x10011780: 24 functions.
//
// Related source: Shogo's d3d.ren 0x10009f30 .. 0x1000c8f0, PH drawmodel.cpp
//
// New in KISS: node flags for the environment map, the model color from
// dynamic lights (modellight.cpp), the lights of each node with
// deformation, the instance environment map, and one draw offset for each
// instance.
//
// Functions (retail address, size, name):
//   0x1000edf0    31  the initializer of g_ModelLightAdd
//   0x1000ee20   142  d3d_EnvMapVert (callback)
//   0x1000eeb0   154  d3d_EnvMapVertScrollUV (callback)
//   0x1000ef50   148  d3d_EnvMapVertScrollU (callback)
//   0x1000eff0   148  d3d_EnvMapVertScrollV (callback)
//   0x1000f0a0  1233  d3d_TransformModelVertsFlags
//   0x1000f580   797  d3d_TransformModelVerts
//   0x1000f8a0   125  d3d_TransformVert (callback)
//   0x1000f920   448  d3d_DrawModel
//   0x1000fae0  3913  d3d_DrawModelInstance
//   0x10010af0  1323  d3d_GetLightGridColor
//   0x10011020    17  d3d_WarbleStart (callback)
//   0x10011040   200  d3d_WarbleTransformVert (callback)
//   0x10011110   377  d3d_ApplyCloudShadow
//   0x10011290   228  d3d_ModelLineTest
//   0x10011380   287  d3d_InitModelLightDirs
//   0x100114a0   187  d3d_RebuildWarbleTable
//   0x10011560   356  d3d_InitModels
//   0x100116d0   177  d3d_TermModels


#define MAX(a, b)	((a) > (b) ? (a) : (b))

// Includes...

#include "r_types.h"
#include <windows.h>
#include <math.h>
#include <string.h>

#pragma intrinsic(memset)
#include "counter.h"


// The world's light grid (one sample of 4 bytes per cell: b, g, r, a).
struct LightGridSample
{
	unsigned char	m_b;
	unsigned char	m_g;
	unsigned char	m_r;
	unsigned char	m_a;
};


#define MHF_USETEXTURE	1


#include "common_draw.h"
#include "intersect_line.h"
#include "geomroutines.h"
#include "drawmodel.h"


extern DWORD g_ModelLightTableMaxX;								// 0x10045c64 (common_stuff) cloud map mask x
extern DWORD g_ModelLightTableMaxY;								// 0x10045c68 (common_stuff) cloud map mask y
extern DWORD g_ModelLightTableWidth;							// 0x10045c6c (common_stuff) cloud map pitch
extern BYTE *g_pModelLightTable;								// 0x10045c74 (common_stuff) cloud map data

extern BYTE		g_10045510;										// 0x10045510 (common_draw) the fog value at the eye

void*	dalloc(unsigned long size);										// 0x10010150 (common_stuff.h: includes the SDK DVector)
void	dfree(void *ptr);												// 0x100101e0
void d3d_ReleaseModelVB();										// 0x10007530 (drawmodel_tri)
void d3d_DrawModelPart(DMatrix *pMat);							// 0x1002ac50 (drawmodelshadows)

// common_stuff.cpp's inline: rounds with the FPU (no _ftol).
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


// Globals...

// .data
extern DVector	g_ModelLightAdd;
ModelHookData g_ModelHookData = {NULL, 0, 0, &g_ModelLightAdd};	// 0x100410c0 (m_LightAdd: retail .data holds &g_ModelLightAdd)

// .bss (in the reverse order of the addresses)
DVector			g_vModelPos;									// 0x1011fa88 the position of the model with its draw offset (name ours)
float			g_EnvMapScrollU;								// 0x10167048 the offset of the environment map that moves (names ours; the frame code 0x1001d51c adds to them)
float			g_EnvMapScrollV;								// 0x1016704c
float			g_fTexelOffset = 0.5f;								// 0x10167050 (.bss; the device init sets it)

extern "C"
{
	float		g_100454f8;										// 0x100454f8 env map offset U (B sets it)
	float		g_100454f4;										// 0x100454f4 env map offset V
	float		g_100454f0;										// 0x100454f0 env map scale U
	float		g_100454ec;										// 0x100454ec env map scale V
}
float			g_ModelWarbleTable[32];								// 0x1004546c
float			g_WarbleDelta[32];								// 0x100453ec
float			g_fWarbleSpeed;									// 0x100453e8
float			g_fWarbleScale;									// 0x100453e4
long			g_iWarble;										// 0x100453e0
extern "C"
{
	Model				*g_100453dc;							// 0x100453dc
	ModelInstance		*g_100453d8;							// 0x100453d8
	LTAnimTracker	*g_100453d4;							// 0x100453d4
	long				g_100453d0;								// 0x100453d0
}
float			g_fModelDist;									// 0x100453cc
long			g_bModelEnvMap;									// 0x100453c8
float			g_fModelRadius;									// 0x100453c4
extern "C"
{
	long				g_100453c0;								// 0x100453c0
	long				g_100453bc;								// 0x100453bc
}
DLink			g_OpaqueModels;									// 0x1011fad8
DLink			g_TranslucentModels;							// 0x1011f950
DLink			g_ModelList3;									// 0x1011f880 (name ours; KISS: new, no code uses it)
DLink			g_ModelList4;									// 0x1011f980 (name ours; KISS: new, no code uses it)
DVector			g_ModelLightDirs[5];							// 0x10045368 .. 0x100453a3
extern "C"
{
	void				*g_10045364;							// 0x10045364
}
DWORD	g_n10045360;									// 0x10045360
extern "C"
{
	void				*g_1004535c;							// 0x1004535c
	void				*g_10045358;							// 0x10045358
	TLVertex			*g_10045354;							// 0x10045354
}
DWORD	g_n10045350;	// 0x10045350 (not static: retail reloads the vertex count after the store)
unsigned char	g_ModelColor[4];								// 0x1004534c
ModelNodeXForm	*g_pNodeXForms2;								// 0x10045348
ModelNodeXForm	*g_pNodeXForms;									// 0x10045344
long			*g_NodeNormals[3];								// 0x10045338
extern "C"
{
	TLVertex			**g_10045334;							// 0x10045334
}
DWORD	g_n10045330;									// 0x10045330
unsigned char	g_ModelAlpha;									// 0x1004532c
DVector			g_ModelLightAdd(0.0f, 0.0f, 0.0f);				// 0x10045320
DVector			g_ModelAmbient;									// 0x10045314
static long		g_10045310;										// 0x10045310 (no code uses it)
static DMatrix	*g_pNodeXFormsCur;								// 0x1004530c (the node transforms for the normals)
static DMatrix		*g_pNodeMats;									// 0x10045308
static DWORD			g_nNodeMats;									// 0x10045304
static DWORD			g_nNodeXForms;									// 0x10045300


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_EnvMapVert   [0x1000ee20]
//
//	PURPOSE:	The texture coordinates of the environment map, from the
//				normal. The variants below move them.
// ----------------------------------------------------------------------- //

inline void __fastcall d3d_EnvMapVert(ModelVert *pSrc, TLVertex *pDest)
{
	ModelNodeXForm *pNode;
	float nx, ny, nz, u, v;

	pNode = &g_pNodeXForms[pSrc->m_iNode];
	nz = (float)pSrc->m_Normal[2];
	ny = (float)pSrc->m_Normal[1];
	nx = (float)pSrc->m_Normal[0];

	u = g_100454f8 + (pNode->m[0]*nx + pNode->m[1]*ny + pNode->m[2]*nz) * g_100454f0;
	v = g_100454f4 + (pNode->m[4]*nx + pNode->m[5]*ny + pNode->m[6]*nz) * g_100454ec;
	pDest->tu = u;
	pDest->tv = v;
}


// 0x1000eeb0
void __fastcall d3d_EnvMapVertScrollUV(ModelVert *pSrc, TLVertex *pDest)
{
	ModelNodeXForm *pNode;
	float nx, ny, nz, u, v;

	pNode = &g_pNodeXForms[pSrc->m_iNode];
	nz = (float)pSrc->m_Normal[2];
	ny = (float)pSrc->m_Normal[1];
	nx = (float)pSrc->m_Normal[0];

	u = g_100454f8 + (pNode->m[0]*nx + pNode->m[1]*ny + pNode->m[2]*nz) * g_100454f0 + g_EnvMapScrollU;
	v = g_100454f4 + (pNode->m[4]*nx + pNode->m[5]*ny + pNode->m[6]*nz) * g_100454ec + g_EnvMapScrollV;
	pDest->tu = u;
	pDest->tv = v;
}


// 0x1000ef50
void __fastcall d3d_EnvMapVertScrollU(ModelVert *pSrc, TLVertex *pDest)
{
	ModelNodeXForm *pNode;
	float nx, ny, nz, u, v;

	pNode = &g_pNodeXForms[pSrc->m_iNode];
	nz = (float)pSrc->m_Normal[2];
	ny = (float)pSrc->m_Normal[1];
	nx = (float)pSrc->m_Normal[0];

	u = g_100454f8 + (pNode->m[0]*nx + pNode->m[1]*ny + pNode->m[2]*nz) * g_100454f0 + g_EnvMapScrollU;
	v = g_100454f4 + (pNode->m[4]*nx + pNode->m[5]*ny + pNode->m[6]*nz) * g_100454ec;
	pDest->tu = u;
	pDest->tv = v;
}


// 0x1000eff0
void __fastcall d3d_EnvMapVertScrollV(ModelVert *pSrc, TLVertex *pDest)
{
	ModelNodeXForm *pNode;
	float nx, ny, nz, u, v;

	pNode = &g_pNodeXForms[pSrc->m_iNode];
	nz = (float)pSrc->m_Normal[2];
	ny = (float)pSrc->m_Normal[1];
	nx = (float)pSrc->m_Normal[0];

	u = g_100454f8 + (pNode->m[0]*nx + pNode->m[1]*ny + pNode->m[2]*nz) * g_100454f0;
	v = g_100454f4 + (pNode->m[4]*nx + pNode->m[5]*ny + pNode->m[6]*nz) * g_100454ec + g_EnvMapScrollV;
	pDest->tu = u;
	pDest->tv = v;
}


// The empty callbacks. The linker folds them with the other empty functions
// (0x10006970).
static void d3d_NullPre()
{
}

static void __fastcall d3d_NullPost(ModelVert *pSrc, TLVertex *pDest)
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TransformModelVertsFlags   [0x1000f0a0]
//
//	PURPOSE:	d3d_TransformModelVerts for a model that has nodes with flags
//				(MODELFLAG_NODEFLAGS): the flags of the node select the
//				environment map callback.
// ----------------------------------------------------------------------- //

void d3d_TransformModelVertsFlags(PreFn fnPre, TransformFn fnTransform, PostFn fnPost)
{
	DWORD colors[32];
	unsigned char *pColor;
	ModelVert *pVert, *pStart, *pEnd;
	TLVertex *pTL, *pDest;
	TLVertex **ppVert, **ppLODEnd, **ppList, **ppStop;
	long *pNormal;
	DVector vColor, vStep;
	float u, v;
	WORD flags;
	DWORD i, iStart;

	d3d_SetupNodeTransforms(g_100453dc, trk_FromAnim(g_100453d4), trk_ToAnim(g_100453d4),
		g_100453d4->m_Prev.m_iFrame, g_100453d4->m_Cur.m_iFrame, g_100453d4->m_Percent);

	iStart = g_100453dc->m_VertexStartNum[g_100453d0];
	pEnd = &g_100453dc->m_Verts[g_100453dc->m_nNormalVerts];
	pStart = &g_100453dc->m_Verts[iStart];
	ppList = g_10045334;
	ppLODEnd = &g_10045334[g_100453dc->m_nNormalVerts];

	vStep.x = g_ModelAmbient.x * 0.0625f;
	vStep.y = g_ModelAmbient.y * 0.0625f;
	vStep.z = g_ModelAmbient.z * 0.0625f;
	vColor.x = g_ModelLightAdd.x;
	vColor.y = g_ModelLightAdd.y;
	vColor.z = g_ModelLightAdd.z;

	// Make the color ramp.
	pColor = (unsigned char*)colors;
	for (i=0; i < 16; i++)
	{
		pColor[2] = (unsigned char)RoundFloatToLong(vColor.x);
		pColor[1] = (unsigned char)RoundFloatToLong(vColor.y);
		pColor[0] = (unsigned char)RoundFloatToLong(vColor.z);
		pColor[3] = g_ModelAlpha;
		vColor.x = vStep.x + vColor.x;
		vColor.y = vStep.y + vColor.y;
		vColor.z = vStep.z + vColor.z;
		pColor += 4;
	}

	fnPre();

	// Transform the vertices of the LOD.
	ppVert = &g_10045334[iStart];
	pTL = g_10045354;
	for (pVert=pStart; pVert < pEnd; pVert++)
	{
		*ppVert++ = pTL;
		fnTransform(pVert, pTL, (ModelNodeXForm*)&g_100453dc->m_Transforms[pVert->m_iNode]);
		pNormal = ((long (*)[3])g_NodeNormals[0])[pVert->m_iNode];
		pTL->color = colors[(pVert->m_Normal[0]*pNormal[0] + pVert->m_Normal[1]*pNormal[1] +
			pVert->m_Normal[2]*pNormal[2] + 0x20000) >> 14];
		v = pVert->m_v;
		u = pVert->m_u;
		pTL->tu = u;
		pTL->tv = v;

		flags = g_100453dc->m_FlatNodeList[pVert->m_iNode]->m_Flags;
		if (flags & (MNODE_ENVMAP | MNODE_ENVMAPONLY))
		{
			if ((flags & (MNODE_SCROLLU | MNODE_SCROLLV)) == (MNODE_SCROLLU | MNODE_SCROLLV))
				d3d_EnvMapVertScrollUV(pVert, pTL);
			else if (flags & MNODE_SCROLLU)
				d3d_EnvMapVertScrollU(pVert, pTL);
			else if (flags & MNODE_SCROLLV)
				d3d_EnvMapVertScrollV(pVert, pTL);
			else
				d3d_EnvMapVert(pVert, pTL);
		}
		else
		{
			fnPost(pVert, pTL);
		}
		pTL++;
	}

	// The extra vertices start as their own vertices.
	pTL = &g_10045354[g_100453dc->m_nNormalVerts - iStart];
	ppStop = &ppLODEnd[g_100453d0];
	for (ppVert=ppLODEnd; ppVert < ppStop; ppVert++)
	{
		*ppVert = pTL;
		pTL++;
	}

	// Go back over them: transform the ones that are used, and give
	// each one to its two parents.
	pTL = &g_10045354[g_100453dc->m_nNormalVerts - iStart + g_100453d0] - 1;
	pDest = pTL;
	ppVert = &ppLODEnd[g_100453d0 - 1];
	for (pVert=&pEnd[g_100453d0 - 1]; pVert >= pEnd; pVert--)
	{
		if (*ppVert == pTL)
		{
			fnTransform(pVert, pDest, (ModelNodeXForm*)&g_100453dc->m_Transforms[pVert->m_iNode]);
			pNormal = ((long (*)[3])g_NodeNormals[0])[pVert->m_iNode];
			pTL->color = colors[(pVert->m_Normal[0]*pNormal[0] + pVert->m_Normal[1]*pNormal[1] +
				pVert->m_Normal[2]*pNormal[2] + 0x20000) >> 14];
			v = pVert->m_v;
			u = pVert->m_u;
			pTL->tu = u;
			pTL->tv = v;

			// RETAIL BUG: this is not the test that the first loop of
			// d3d_TransformModelVertsFlags has (0x18, and both scroll flags).
			flags = g_100453dc->m_FlatNodeList[pVert->m_iNode]->m_Flags;
			if (flags & MNODE_ENVMAPONLY)
			{
				if (flags & MNODE_REMOVABLE)
					d3d_EnvMapVertScrollUV(pVert, pTL);
				else if (flags & MNODE_SCROLLU)
					d3d_EnvMapVertScrollU(pVert, pTL);
				else if (flags & MNODE_SCROLLV)
					d3d_EnvMapVertScrollV(pVert, pTL);
				else
					d3d_EnvMapVert(pVert, pTL);
			}
			else
			{
				fnPost(pVert, pTL);
			}
		}

		ppList[pVert->m_Replacements[0]] = *ppVert;
		ppList[pVert->m_Replacements[1]] = *ppVert;
		ppVert--;
		pTL--;
		pDest--;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TransformModelVerts   [0x1000f580]
//
//	PURPOSE:	Transforms and lights the vertices of the current LOD.
//				fnPre is called once, fnTransform and fnPost for each
//				vertex.
// ----------------------------------------------------------------------- //

void d3d_TransformModelVerts(PreFn fnPre, TransformFn fnTransform, PostFn fnPost)
{
	DWORD colors[32];
	unsigned char *pColor;
	ModelVert *pVert, *pStart, *pEnd;
	TLVertex *pTL, *pDest;
	TLVertex **ppVert, **ppLODEnd, **ppList, **ppStop;
	long *pNormal;
	DVector vColor, vStep;
	float u, v;
	DWORD i, iStart;

	d3d_SetupNodeTransforms(g_100453dc, trk_FromAnim(g_100453d4), trk_ToAnim(g_100453d4),
		g_100453d4->m_Prev.m_iFrame, g_100453d4->m_Cur.m_iFrame, g_100453d4->m_Percent);

	iStart = g_100453dc->m_VertexStartNum[g_100453d0];
	pEnd = &g_100453dc->m_Verts[g_100453dc->m_nNormalVerts];
	pStart = &g_100453dc->m_Verts[iStart];
	ppList = g_10045334;
	ppLODEnd = &g_10045334[g_100453dc->m_nNormalVerts];

	vStep.x = g_ModelAmbient.x * 0.0625f;
	vStep.y = g_ModelAmbient.y * 0.0625f;
	vStep.z = g_ModelAmbient.z * 0.0625f;
	vColor.x = g_ModelLightAdd.x;
	vColor.y = g_ModelLightAdd.y;
	vColor.z = g_ModelLightAdd.z;

	// Make the color ramp.
	pColor = (unsigned char*)colors;
	for (i=0; i < 16; i++)
	{
		pColor[2] = (unsigned char)RoundFloatToLong(vColor.x);
		pColor[1] = (unsigned char)RoundFloatToLong(vColor.y);
		pColor[0] = (unsigned char)RoundFloatToLong(vColor.z);
		pColor[3] = g_ModelAlpha;
		vColor.x = vStep.x + vColor.x;
		vColor.y = vStep.y + vColor.y;
		vColor.z = vStep.z + vColor.z;
		pColor += 4;
	}

	fnPre();

	// Transform the vertices of the LOD.
	ppVert = &g_10045334[iStart];
	pTL = g_10045354;
	for (pVert=pStart; pVert < pEnd; pVert++)
	{
		*ppVert++ = pTL;
		fnTransform(pVert, pTL, (ModelNodeXForm*)&g_100453dc->m_Transforms[pVert->m_iNode]);
		pNormal = ((long (*)[3])g_NodeNormals[0])[pVert->m_iNode];
		pTL->color = colors[(pVert->m_Normal[0]*pNormal[0] + pVert->m_Normal[1]*pNormal[1] +
			pVert->m_Normal[2]*pNormal[2] + 0x20000) >> 14];
		v = pVert->m_v;
		u = pVert->m_u;
		pTL->tu = u;
		pTL->tv = v;
		fnPost(pVert, pTL);
		pTL++;
	}

	// The extra vertices start as their own vertices.
	pTL = &g_10045354[g_100453dc->m_nNormalVerts - iStart];
	ppStop = &ppLODEnd[g_100453d0];
	for (ppVert=ppLODEnd; ppVert < ppStop; ppVert++)
	{
		*ppVert = pTL;
		pTL++;
	}

	// Go back over them: transform the ones that are used, and give
	// each one to its two parents.
	pTL = &g_10045354[g_100453dc->m_nNormalVerts - iStart + g_100453d0] - 1;
	pDest = pTL;
	ppVert = &ppLODEnd[g_100453d0 - 1];
	for (pVert=&pEnd[g_100453d0 - 1]; pVert >= pEnd; pVert--)
	{
		if (*ppVert == pTL)
		{
			fnTransform(pVert, pDest, (ModelNodeXForm*)&g_100453dc->m_Transforms[pVert->m_iNode]);
			pNormal = ((long (*)[3])g_NodeNormals[0])[pVert->m_iNode];
			pTL->color = colors[(pVert->m_Normal[0]*pNormal[0] + pVert->m_Normal[1]*pNormal[1] +
				pVert->m_Normal[2]*pNormal[2] + 0x20000) >> 14];
			v = pVert->m_v;
			u = pVert->m_u;
			pTL->tu = u;
			pTL->tv = v;
			fnPost(pVert, pTL);
		}

		ppList[pVert->m_Replacements[0]] = *ppVert;
		ppList[pVert->m_Replacements[1]] = *ppVert;
		ppVert--;
		pTL--;
		pDest--;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TransformVert   [0x1000f8a0]
//
//	PURPOSE:	The default transform callback: transforms and projects.
// ----------------------------------------------------------------------- //

void __fastcall d3d_TransformVert(ModelVert *pSrc, TLVertex *pDest, ModelNodeXForm *pNode)
{
	float *m = pNode->m;
	float w;

	w = 1.0f / (m[12]*pSrc->m_Vec.x + m[13]*pSrc->m_Vec.y + m[14]*pSrc->m_Vec.z + m[15]);
	pDest->sx = (m[0]*pSrc->m_Vec.x + m[1]*pSrc->m_Vec.y + m[2]*pSrc->m_Vec.z + m[3]) * w;
	pDest->sy = (m[4]*pSrc->m_Vec.x + m[5]*pSrc->m_Vec.y + m[6]*pSrc->m_Vec.z + m[7]) * w;
	pDest->sz = (m[8]*pSrc->m_Vec.x + m[9]*pSrc->m_Vec.y + m[10]*pSrc->m_Vec.z + m[11]) * w;
	pDest->rhw = w;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawModel   [0x1000f920]
//
//	PURPOSE:	Draws a model if it touches the view.
// ----------------------------------------------------------------------- //

void d3d_DrawModelInstance(ModelInstance *pInstance);

// Tests the model sphere against the view planes. Returns FALSE when it is
// outside. Clears the bit of each plane that the sphere is fully in front of.
static inline int d3d_ClipModel(DPlane *pPlane)
{
	float dist;
	int i;

	g_ClipFlags = 0x3f;
	for (i=0; i < 6; i++)
	{
		dist = VEC_DOT(pPlane->m_Normal, g_vModelPos) - pPlane->m_Dist;

		if (dist < -g_fModelRadius)
			return(0);

		if (dist > g_fModelRadius)
			g_ClipFlags &= ~(1 << i);

		pPlane++;
	}

	return(1);
}

void d3d_DrawModel(ViewParams *pParams, LTObject *pObject)
{
	ModelInstance *pInstance = (ModelInstance*)pObject;
	CBaseCounter cnt(0);
	ModelAnim *pFrom, *pTo;
	DPlane *pPlane;
	Model *pModel;
	DWORD nTicks;

	if (g_CV_DrawModels && pInstance->m_AnimTracker.m_pModel &&
		pInstance->m_AnimTracker.m_Cur.m_iAnim < pInstance->m_AnimTracker.m_pModel->m_Anims.GetSize() &&
		pInstance->m_AnimTracker.m_Prev.m_iAnim < pInstance->m_AnimTracker.m_pModel->m_Anims.GetSize())
	{
		VEC_ADD(g_vModelPos, pInstance->m_Pos, pInstance->m_Unknown_0x1a0);

		pModel = pInstance->m_AnimTracker.m_pModel;
		pFrom = pModel->m_Anims[pInstance->m_AnimTracker.m_Prev.m_iAnim];
		pTo = pModel->m_Anims[pInstance->m_AnimTracker.m_Cur.m_iAnim];
		g_fModelRadius = MAX(pFrom->m_Radius, pTo->m_Radius) *
			MAX(pInstance->m_Scale.x, MAX(pInstance->m_Scale.y, pInstance->m_Scale.z));

		if ((pInstance->m_Flags & 0x40) && g_CV_ReallyClose)
			pPlane = g_ViewParams.m_ReallyClosePlanes;
		else
			pPlane = g_ViewParams.m_ClipPlanes;

		if (d3d_ClipModel(pPlane))
		{
			cnt_StartCounter(&cnt);
			d3d_DrawModelInstance(pInstance);
			nTicks = cnt_EndCounter(&cnt);
			*g_pSceneDesc->m_pTicks_Render_Models += nTicks;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_InitModelBuffers   [in 0x1000fae0]
//
//	PURPOSE:	Makes the work buffers big enough for the current model.
// ----------------------------------------------------------------------- //

static inline int d3d_InitModelBuffers()
{
	DWORD i, nNodes;

	if (g_100453dc->m_nDWordNodes > g_n10045360)
	{
		dfree(g_10045364);
		g_10045364 = dalloc(g_100453dc->m_nDWordNodes * 4);
		if (!g_10045364)
		{
			g_n10045360 = 0;
			return(0);
		}
		g_n10045360 = g_100453dc->m_nDWordNodes;
	}

	if (g_100453dc->m_nVerts > g_n10045350)
	{
		dfree(g_10045354);
		g_10045354 = (TLVertex*)dalloc(g_100453dc->m_nVerts * sizeof(TLVertex));
		if (!g_10045354)
		{
			g_n10045350 = 0;
			return(0);
		}
		g_n10045350 = g_100453dc->m_nVerts;
	}

	if (g_100453dc->m_nVerts > g_n10045330)
	{
		dfree(g_10045334);
		g_10045334 = (TLVertex**)dalloc(g_100453dc->m_nVerts * sizeof(TLVertex*));
		if (!g_10045334)
		{
			g_n10045330 = 0;
			return(0);
		}
		g_n10045330 = g_100453dc->m_nVerts;
	}

	nNodes = g_100453dc->m_nTransforms;
	if (nNodes > g_nNodeXForms)
	{
		dfree(g_pNodeXForms);
		g_pNodeXForms = (ModelNodeXForm*)dalloc(g_100453dc->m_nTransforms * sizeof(ModelNodeXForm));
		if (!g_pNodeXForms)
		{
			g_nNodeXForms = 0;
			return(0);
		}
		nNodes = g_100453dc->m_nTransforms;
		g_nNodeXForms = nNodes;
	}

	if (nNodes > g_nNodeMats)
	{
		dfree(g_pNodeXForms2);
		dfree(g_pNodeMats);
		g_pNodeMats = (DMatrix*)dalloc(g_100453dc->m_nTransforms * sizeof(DMatrix));
		g_pNodeXForms2 = (ModelNodeXForm*)dalloc(g_100453dc->m_nTransforms * sizeof(ModelNodeXForm));
		if (!g_pNodeMats || !g_pNodeXForms2)
		{
			g_nNodeMats = 0;
			return(0);
		}

		g_nNodeMats = g_100453dc->m_nTransforms;
		for (i=0; i < 3; i++)
		{
			dfree(g_NodeNormals[i]);
			g_NodeNormals[i] = (long*)dalloc(g_100453dc->m_nTransforms * 12);
			if (!g_NodeNormals[i])
				return(0);
		}
	}

	return(1);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_CallModelHook   [in 0x1000fae0]
// ----------------------------------------------------------------------- //

static inline void d3d_CallModelHook()
{
	ModelInstance *pInstance;
	SceneDesc *pDesc;

	pInstance = g_100453d8;
	pDesc = g_pSceneDesc;
	g_ModelHookData.m_ObjectFlags = pInstance->m_Flags;
	g_ModelHookData.m_hObject = pInstance;
	g_ModelHookData.m_Flags = MHF_USETEXTURE;
	if (pDesc->m_ModelHookFn)
		pDesc->m_ModelHookFn(&g_ModelHookData, pDesc->m_ModelHookUser);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_LightModel   [in 0x1000fae0]
//
//	PURPOSE:	Finds the light add and the ambient light of the model.
// ----------------------------------------------------------------------- //

#define CLAMP255(v) \
	(v) = ((v) < 0.0f) ? 0.0f : (((v) > 255.0f) ? 255.0f : (v));

void d3d_ApplyCloudShadow();

static inline void d3d_LightModel()
{
	ModelInstance *pInstance;
	DVector vDynamic, vMax;
	unsigned char color[4];

	pInstance = g_100453d8;
	g_ModelAlpha = pInstance->m_ColorA;

	if (g_100453bc)
	{
		g_ModelLightAdd.z = 0.0f;
		g_ModelLightAdd.y = 0.0f;
		g_ModelLightAdd.x = 0.0f;
	}
	else
	{
		g_ModelLightAdd.x = (float)(DWORD)pInstance->m_ColorR;
		g_ModelLightAdd.y = (float)(DWORD)pInstance->m_ColorG;
		g_ModelLightAdd.z = (float)(DWORD)pInstance->m_ColorB;
	}

	g_ModelLightAdd.x += g_pSceneDesc->m_ModelAdd.x;
	g_ModelLightAdd.y += g_pSceneDesc->m_ModelAdd.y;
	g_ModelLightAdd.z += g_pSceneDesc->m_ModelAdd.z;

	if (pInstance->m_Flags & 0x200)
	{
		g_ModelLightAdd.x *= g_vLightScale.x;
		g_ModelLightAdd.y *= g_vLightScale.y;
		g_ModelLightAdd.z *= g_vLightScale.z;
		CLAMP255(g_ModelLightAdd.x);
		CLAMP255(g_ModelLightAdd.y);
		CLAMP255(g_ModelLightAdd.z);

		d3d_CallModelHook();

		g_ModelAmbient.x = (255.0f - g_ModelLightAdd.x) * g_vLightScale.x;
		g_ModelAmbient.y = (255.0f - g_ModelLightAdd.y) * g_vLightScale.y;
		g_ModelAmbient.z = (255.0f - g_ModelLightAdd.z) * g_vLightScale.z;
	}
	else
	{
		d3d_GetDynamicLightColor((LTObject*)pInstance, &vDynamic);
		g_ModelLightAdd.x = (g_ModelLightAdd.x + vDynamic.x) * g_vLightScale.x;
		g_ModelLightAdd.y = (g_ModelLightAdd.y + vDynamic.y) * g_vLightScale.y;
		g_ModelLightAdd.z = (g_ModelLightAdd.z + vDynamic.z) * g_vLightScale.z;
		CLAMP255(g_ModelLightAdd.x);
		CLAMP255(g_ModelLightAdd.y);
		CLAMP255(g_ModelLightAdd.z);

		d3d_CallModelHook();

		vMax.x = 255.0f - g_ModelLightAdd.x;
		vMax.y = 255.0f - g_ModelLightAdd.y;
		vMax.z = 255.0f - g_ModelLightAdd.z;

		// The dynamic lights of modellight.cpp have the light grid color.
		if (!(g_100453d8->m_Flags & 8))
		{
			if (g_pRenderWorld)
			{
				d3d_GetLightGridColor((LightTable*)&g_pRenderWorld->m_LightTable, &g_vModelPos, color);
				g_ModelAmbient.x = (float)(DWORD)color[2];
				g_ModelAmbient.y = (float)(DWORD)color[1];
				g_ModelAmbient.z = (float)(DWORD)color[0];
			}
			else
			{
				g_ModelAmbient.z = 0.0f;
				g_ModelAmbient.y = 0.0f;
				g_ModelAmbient.x = 0.0f;
			}
		}

		g_ModelAmbient.x = (g_ModelAmbient.x + g_pSceneDesc->m_ModelDirAdd.x) * g_vLightScale.x;
		g_ModelAmbient.y = (g_ModelAmbient.y + g_pSceneDesc->m_ModelDirAdd.y) * g_vLightScale.y;
		g_ModelAmbient.z = (g_ModelAmbient.z + g_pSceneDesc->m_ModelDirAdd.z) * g_vLightScale.z;

		if (g_ModelAmbient.x > vMax.x)
			g_ModelAmbient.x = vMax.x;
		if (g_ModelAmbient.y > vMax.y)
			g_ModelAmbient.y = vMax.y;
		if (g_ModelAmbient.z > vMax.z)
			g_ModelAmbient.z = vMax.z;

		d3d_ApplyCloudShadow();
	}
}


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


// Fills nCount DWORDs at pDest with val.
static inline void d3d_FillDWords(void *pDest, DWORD val, DWORD nCount)
{
	__asm
	{
		mov		ecx, nCount
		mov		edi, pDest
		mov		eax, val
		repnz stosd
	}
}


void d3d_WarbleStart();
void __fastcall d3d_WarbleTransformVert(ModelVert *pSrc, TLVertex *pDest, ModelNodeXForm *pNode);

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawModelInstance   [0x1000fae0]
//
//	PURPOSE:	Draws one model instance: selects the LOD, lights the
//				model, makes the node transforms and the node light
//				normals, transforms the vertices and draws the triangles.
// ----------------------------------------------------------------------- //

void d3d_DrawModelInstance(ModelInstance *pInstance)
{
	DMatrix mTransform, mView, mNodes;
	DVector vDist, vLight, vNormal;
	ModelAnim *pFromAnim, *pToAnim;
	DMatrix *pXForm;
	long *pNormal;
	unsigned char *pPiece;
	float fMinDist, fMaxDist, fLODStep, fMag, fInv;
	BYTE nAlpha, nFog;
	DWORD i;

	g_100453d4 = &pInstance->m_AnimTracker;
	g_100453dc = pInstance->m_AnimTracker.m_pModel;
	g_100453d8 = pInstance;

	if ((g_CV_EnvMapAll || (pInstance->m_Flags & 0x20)) && g_CV_EnvMapEnable &&
		(g_pStruct->m_pEnvMap || pInstance->m_Unknown_0x19c))
		g_bModelEnvMap = 1;
	else
		g_bModelEnvMap = 0;

	if (!g_CV_DrawGuns && (pInstance->m_Flags & 0x40))
		return;

	pFromAnim = trk_FromAnim(g_100453d4);
	pToAnim = trk_ToAnim(g_100453d4);

	// Select the LOD from the distance to the eye.
	vDist.x = g_vModelPos.x - g_ViewParams.m_Pos.x;
	vDist.y = g_vModelPos.y - g_ViewParams.m_Pos.y;
	vDist.z = g_vModelPos.z - g_ViewParams.m_Pos.z;
	g_fModelDist = VEC_MAG(vDist);

	fMinDist = g_100453dc->m_LODStartDist * g_CV_LodScale;
	fMaxDist = g_CV_LodScale * g_100453dc->m_LODMaxDist;
	fLODStep = g_CV_LodScale * g_100453dc->m_LODIncrement;

	if (g_CV_TintModels && (pInstance->m_Flags & 4) && pInstance->m_ColorA == 0xff)
		g_100453bc = 1;
	else
		g_100453bc = 0;

	if (fMinDist > g_fModelDist)
	{
		g_100453d0 = 0;
	}
	else
	{
		if (g_fModelDist > fMaxDist)
			return;

		g_100453d0 = (long)((g_fModelDist - fMinDist) / fLODStep);
	}

	g_100453d0 += g_CV_LodOffset;
	if (g_100453d0 >= g_100453dc->m_nLODs)
		g_100453d0 = g_100453dc->m_nLODs - 1;
	if (g_100453d0 < 0)
		g_100453d0 = 0;

	if ((pInstance->m_Flags & 8) || g_fModelDist < g_100453dc->m_DrawIndexedDist)
		g_100453c0 = 0;
	else
		g_100453c0 = 1;

	d3d_LightModel();

	if (g_100453d0 * 2 >= (long)g_100453dc->m_nTris)
		return;

	if (!d3d_InitModelBuffers())
		return;

	if ((g_ModelHookData.m_ObjectFlags & 0x40) && g_CV_ReallyClose)
	{
		g_ClipFlags |= 1;
		g_ViewParams.m_NearZ = 0.01f;
	}

	// The model transform.
	SetupTransform(&g_vModelPos, (float*)&g_100453d8->m_Rotation, &g_100453d8->m_Scale, &mTransform);

	if (g_bModelEnvMap || (g_100453dc->m_Flags & MODELFLAG_NODEFLAGS))
	{
		d3d_SetupModelTransforms(g_100453dc, pFromAnim, pToAnim, g_100453d4->m_Prev.m_iFrame,
			g_100453d4->m_Cur.m_iFrame, g_100453d4->m_Percent, &mTransform, (DMatrix*)g_pNodeXForms, NULL);
	}

	if (g_CV_CoolFog)
	{
		d3d_GetFogColor(&g_vModelPos, g_ModelColor);
		nAlpha = g_ModelColor[3];
		nFog = g_10045510;
		if (nAlpha > nFog)
			g_ModelColor[3] = nAlpha - nFog;
		else
			g_ModelColor[3] = 0;
	}

	if (g_ClipFlags & 0x3f)
	{
		g_pNodeXFormsCur = (DMatrix*)g_100453dc->m_Transforms;
		MatMul(&mNodes, &g_ViewParams.m_mWorldToCamera, &mTransform);
	}
	else
	{
		MatMul(&mView, &g_ViewParams.m_mView, &mTransform);
		d3d_SetupModelTransforms(g_100453dc, pFromAnim, pToAnim, g_100453d4->m_Prev.m_iFrame,
			g_100453d4->m_Cur.m_iFrame, g_100453d4->m_Percent, &mView, g_pNodeMats, NULL);
		g_pNodeXFormsCur = g_pNodeMats;
		MatMul(&mNodes, &g_ViewParams.m_mFullTransform, &mTransform);
	}

	d3d_SetupModelTransforms(g_100453dc, pFromAnim, pToAnim, g_100453d4->m_Prev.m_iFrame,
		g_100453d4->m_Cur.m_iFrame, g_100453d4->m_Percent, &mNodes, (DMatrix*)g_100453dc->m_Transforms, g_ModelDefInfo);

	if (g_100453d8->m_Flags & 8)
	{
		d3d_SetupModelLights(&mTransform);
	}
	else
	{
		// The light direction in the space of each node (x 1024).
		vLight.x = -g_ModelLightDirs[3].x;
		vLight.y = -g_ModelLightDirs[3].y;
		vLight.z = -g_ModelLightDirs[3].z;
		MatVMul_InPlace_3x3(&g_ViewParams.m_mView, &vLight);

		pXForm = g_pNodeXFormsCur;
		pNormal = g_NodeNormals[0];
		for (i=g_100453dc->m_nTransforms; i != 0; i--)
		{
			MatVMul_Transposed3x3(&vNormal, pXForm, &vLight);

			fMag = VEC_MAG(vNormal);
			if (fMag < 0.0001f || fMag > 10000.0f)
			{
				vNormal.x = 1.0f;
				vNormal.y = 0.0f;
				vNormal.z = 0.0f;
			}
			else
			{
				fInv = 1.0f / fMag;
				vNormal.x *= fInv;
				vNormal.y *= fInv;
				vNormal.z *= fInv;
			}

			pNormal[0] = RoundFloatToLong(vNormal.x * 1024.0f);
			pNormal[1] = RoundFloatToLong(vNormal.y * 1024.0f);
			pNormal[2] = RoundFloatToLong(vNormal.z * 1024.0f);

			pXForm++;
			pNormal += 3;
		}
	}

	// Show all the pieces, then hide the pieces of the instance.
	d3d_FillDWords(g_10045364, 0x01010101, g_100453dc->m_nDWordNodes);
	if (g_100453d8->m_pHiddenNodes)
	{
		pPiece = g_100453d8->m_pHiddenNodes;
		while (*pPiece != 0xff)
		{
			((unsigned char*)g_10045364)[*pPiece] = 0;
			pPiece++;
		}
	}

	if (!g_CV_ModelWarble && !(g_100453d8->m_Flags2 & MODELFLAG2_WARBLE))
	{
		if (g_100453d8->m_Flags & 8)
		{
			if (g_bModelEnvMap == 1)
			{
				if (g_100453dc->m_Flags & MODELFLAG_NODEFLAGS)
				{
					if (g_100453d8->m_Flags2 & MODELFLAG2_ENVMAPSCROLL)
						d3d_TransformLitVertsFlags(d3d_NullPre, d3d_TransformVert, d3d_EnvMapVertScrollUV);
					else
						d3d_TransformLitVertsFlags(d3d_NullPre, d3d_TransformVert, d3d_EnvMapVert);
				}
				else
				{
					if (g_100453d8->m_Flags2 & MODELFLAG2_ENVMAPSCROLL)
						d3d_TransformLitVerts(d3d_NullPre, d3d_TransformVert, d3d_EnvMapVertScrollUV);
					else
						d3d_TransformLitVerts(d3d_NullPre, d3d_TransformVert, d3d_EnvMapVert);
				}
			}
			else
			{
				if (g_100453dc->m_Flags & MODELFLAG_NODEFLAGS)
					d3d_TransformLitVertsFlags(d3d_NullPre, d3d_TransformVert, d3d_NullPost);
				else
					d3d_TransformLitVerts(d3d_NullPre, d3d_TransformVert, d3d_NullPost);
			}
		}
		else
		{
			if (g_bModelEnvMap)
			{
				if (g_100453dc->m_Flags & MODELFLAG_NODEFLAGS)
				{
					if (g_100453d8->m_Flags2 & MODELFLAG2_ENVMAPSCROLL)
						d3d_TransformModelVertsFlags(d3d_NullPre, d3d_TransformVert, d3d_EnvMapVertScrollUV);
					else
						d3d_TransformModelVertsFlags(d3d_NullPre, d3d_TransformVert, d3d_EnvMapVert);
				}
				else
				{
					if (g_100453d8->m_Flags2 & MODELFLAG2_ENVMAPSCROLL)
						d3d_TransformModelVerts(d3d_NullPre, d3d_TransformVert, d3d_EnvMapVertScrollUV);
					else
						d3d_TransformModelVerts(d3d_NullPre, d3d_TransformVert, d3d_EnvMapVert);
				}
			}
			else
			{
				if (g_100453dc->m_Flags & MODELFLAG_NODEFLAGS)
					d3d_TransformModelVertsFlags(d3d_NullPre, d3d_TransformVert, d3d_NullPost);
				else
					d3d_TransformModelVerts(d3d_NullPre, d3d_TransformVert, d3d_NullPost);
			}
		}
	}
	else
	{
		if (g_bModelEnvMap == 1)
		{
			if (g_100453dc->m_Flags & MODELFLAG_NODEFLAGS)
			{
				if (g_100453d8->m_Flags2 & MODELFLAG2_ENVMAPSCROLL)
					d3d_TransformLitVertsFlags(d3d_WarbleStart, d3d_WarbleTransformVert, d3d_EnvMapVertScrollUV);
				else
					d3d_TransformLitVertsFlags(d3d_WarbleStart, d3d_WarbleTransformVert, d3d_EnvMapVert);
			}
			else
			{
				if (g_100453d8->m_Flags2 & MODELFLAG2_ENVMAPSCROLL)
					d3d_TransformLitVerts(d3d_WarbleStart, d3d_WarbleTransformVert, d3d_EnvMapVertScrollUV);
				else
					d3d_TransformLitVerts(d3d_WarbleStart, d3d_WarbleTransformVert, d3d_EnvMapVert);
			}
		}
		else
		{
			if (g_100453dc->m_Flags & MODELFLAG_NODEFLAGS)
				d3d_TransformLitVertsFlags(d3d_WarbleStart, d3d_WarbleTransformVert, d3d_NullPost);
			else
				d3d_TransformLitVerts(d3d_WarbleStart, d3d_WarbleTransformVert, d3d_NullPost);
		}
	}

	d3d_DrawModelPart(&mTransform);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetLightGridColor   [0x10010af0]
//
//	PURPOSE:	Gets the light of the world's light grid at a point: the
//				eight cells around it, blended along y, then x, then z.
//				pColor gets b, g, r (3 bytes).
// ----------------------------------------------------------------------- //

void d3d_GetLightGridColor(LightTable *pGrid, DVector *pPos, BYTE *pColor)
{
	int iCell[3];
	DVector v;
	DVector vSample[8];
	DVector vLeft, vRight, vNear, vFar;
	DVector vInv;
	DVector vColor;
	LightGridSample *pCell;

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

	v.x -= (float)floor(v.x);
	v.y -= (float)floor(v.y);
	v.z -= (float)floor(v.z);

	vInv.y = 1.0f - v.y;
	vInv.x = 1.0f - v.x;
	vInv.z = 1.0f - v.z;

	pCell = (LightGridSample*)pGrid->m_pData + (pGrid->m_ZStride * iCell[2] + pGrid->m_YStride * iCell[1] + iCell[0]);

	vSample[0].x = pCell[pGrid->m_YStride].m_r;
	vSample[0].y = pCell[pGrid->m_YStride].m_g;
	vSample[0].z = pCell[pGrid->m_YStride].m_b;
	vSample[1].x = pCell[pGrid->m_YStride + 1].m_r;
	vSample[1].y = pCell[pGrid->m_YStride + 1].m_g;
	vSample[1].z = pCell[pGrid->m_YStride + 1].m_b;
	vSample[2].x = pCell[0].m_r;
	vSample[2].y = pCell[0].m_g;
	vSample[2].z = pCell[0].m_b;
	vSample[3].x = pCell[1].m_r;
	vSample[3].y = pCell[1].m_g;
	vSample[3].z = pCell[1].m_b;

	pCell += pGrid->m_ZStride;

	vSample[4].x = pCell[pGrid->m_YStride].m_r;
	vSample[4].y = pCell[pGrid->m_YStride].m_g;
	vSample[4].z = pCell[pGrid->m_YStride].m_b;
	vSample[5].x = pCell[pGrid->m_YStride + 1].m_r;
	vSample[5].y = pCell[pGrid->m_YStride + 1].m_g;
	vSample[5].z = pCell[pGrid->m_YStride + 1].m_b;
	vSample[6].x = pCell[0].m_r;
	vSample[6].y = pCell[0].m_g;
	vSample[6].z = pCell[0].m_b;
	vSample[7].x = pCell[1].m_r;
	vSample[7].y = pCell[1].m_g;
	vSample[7].z = pCell[1].m_b;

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

	pColor[2] = (unsigned char)vColor.x;
	pColor[1] = (unsigned char)vColor.y;
	pColor[0] = (unsigned char)vColor.z;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_WarbleStart   [0x10011020]
// ----------------------------------------------------------------------- //

void d3d_WarbleStart()
{
	g_iWarble = (long)g_fWarbleSpeed;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_WarbleTransformVert   [0x10011040]
// ----------------------------------------------------------------------- //

void __fastcall d3d_WarbleTransformVert(ModelVert *pSrc, TLVertex *pDest, ModelNodeXForm *pNode)
{
	float *m = pNode->m;
	float w, scale;
	DVector v;

	scale = g_WarbleDelta[g_iWarble & 31] * g_fWarbleScale + g_ModelWarbleTable[g_iWarble & 31];
	g_iWarble++;

	v.x = pSrc->m_Vec.x * scale;
	v.y = pSrc->m_Vec.y * scale;
	v.z = pSrc->m_Vec.z * scale;

	w = 1.0f / (m[12]*v.x + m[13]*v.y + m[14]*v.z + m[15]);
	pDest->sx = (m[0]*v.x + m[1]*v.y + m[2]*v.z + m[3]) * w;
	pDest->sy = (m[4]*v.x + m[5]*v.y + m[6]*v.z + m[7]) * w;
	pDest->sz = (m[8]*v.x + m[9]*v.y + m[10]*v.z + m[11]) * w;
	pDest->rhw = w;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ApplyCloudShadow   [0x10011110]
//
//	PURPOSE:	Darkens the model ambient light with the cloud map when
//				the ground under the model shows the sky.
// ----------------------------------------------------------------------- //

void d3d_ApplyCloudShadow()
{
	DPlane plane;
	DVector vEnd, vHit;
	Node *pNode;
	float u, v, fScale;
	long x, y;

	if (g_CV_CloudMapLight && g_pModelLightTable && g_pWorldBsp)
	{
		vEnd.x = g_vModelPos.x;
		vEnd.y = g_vModelPos.y - 200.0f;
		vEnd.z = g_vModelPos.z;

		pNode = i_IntersectLine(g_pWorldBsp->m_RootNode, &g_vModelPos, &vEnd, &vHit, &plane, NULL, TRUE);
		if (pNode && pNode->m_pPoly && pNode->m_pPoly->m_pSurface &&
			(pNode->m_pPoly->m_pSurface->m_Flags & 0x8000))
		{
			u = (1.0f / g_pGlobalPan->m_ScaleX) * (g_vModelPos.x + g_pGlobalPan->m_OffsetX);
			v = (1.0f / g_pGlobalPan->m_ScaleZ) * (g_vModelPos.z + g_pGlobalPan->m_OffsetZ);
			fScale = (g_vModelPos.y - vHit.y) * 0.0025f;

			x = (long)u & g_ModelLightTableMaxX;
			y = (long)v & g_ModelLightTableMaxY;
			fScale += (float)g_pModelLightTable[x + y*g_ModelLightTableWidth] * (1.0f / 255.0f);

			fScale = (fScale < 0.2f) ? 0.2f : ((fScale > 1.0f) ? 1.0f : fScale);

			g_ModelAmbient.x *= fScale;
			g_ModelAmbient.y *= fScale;
			g_ModelAmbient.z *= fScale;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ModelLineTest   [0x10011290]
//
//	PURPOSE:	Casts a line 3000 units down from pPos into the world.
//				Returns TRUE when it hits a polygon, with the plane, the
//				polygon and the point. The direction is not used.
// ----------------------------------------------------------------------- //

int d3d_ModelLineTest(DVector *pPos, DPlane *pPlane, DVector *pDir, WorldPoly **ppPoly, DVector *pHit)
{
	DVector vEnd;
	LineQuery query;

	if (g_fModelDist <= 1500.0f)
	{
		VEC_SET(vEnd, pPos->x, pPos->y - 3000.0f, pPos->z);

		if (g_pWorldBsp)
		{
			query.m_pP0 = pPos;
			query.m_pP1 = &vEnd;
			query.m_pIntersectPt = pHit;
			query.m_pCallback = NULL;
			query.m_ClipToFlags = 1;
			if (i_IntersectLineNode(g_pWorldBsp->m_RootNode, &query))
			{
				*ppPoly = g_pWorldBsp->m_Nodes[query.m_pNodeHit - g_pWorldBsp->m_Nodes].m_pPoly;
				pPlane->m_Normal.x = query.m_pNodeHit->m_pPlane->m_Normal.x;
				pPlane->m_Normal.y = query.m_pNodeHit->m_pPlane->m_Normal.y;
				pPlane->m_Normal.z = query.m_pNodeHit->m_pPlane->m_Normal.z;
				pPlane->m_Dist = query.m_pNodeHit->m_pPlane->m_Dist;
				return(1);
			}
		}
	}

	return(0);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_InitModelLightDirs   [0x10011380]
// ----------------------------------------------------------------------- //

void d3d_InitModelLightDirs()
{
	g_OpaqueModels.m_pPrev = g_OpaqueModels.m_pNext = &g_OpaqueModels;
	g_TranslucentModels.m_pPrev = g_TranslucentModels.m_pNext = &g_TranslucentModels;
	g_ModelList3.m_pPrev = g_ModelList3.m_pNext = &g_ModelList3;
	g_ModelList4.m_pPrev = g_ModelList4.m_pNext = &g_ModelList4;

	VEC_SET(g_ModelLightDirs[3], 0.0f, -2.0f, -1.0f);
	VEC_NORM(g_ModelLightDirs[3]);

	VEC_SET(g_ModelLightDirs[4], 0.0f, -2.0f, 0.0f);
	VEC_NORM(g_ModelLightDirs[4]);

	VEC_SET(g_ModelLightDirs[0], 0.0f, -1.0f, -1.0f);
	VEC_SET(g_ModelLightDirs[1], -2.0f, -2.0f, -2.0f);
	VEC_SET(g_ModelLightDirs[2], 2.0f, -2.0f, -1.0f);
	VEC_NORM(g_ModelLightDirs[0]);
	VEC_NORM(g_ModelLightDirs[1]);
	VEC_NORM(g_ModelLightDirs[2]);

	g_OpaqueModels.m_pPrev = g_OpaqueModels.m_pNext = &g_OpaqueModels;
	g_TranslucentModels.m_pPrev = g_TranslucentModels.m_pNext = &g_TranslucentModels;
	g_ModelList3.m_pPrev = g_ModelList3.m_pNext = &g_ModelList3;
	g_ModelList4.m_pPrev = g_ModelList4.m_pNext = &g_ModelList4;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_RebuildWarbleTable   [0x100114a0]
// ----------------------------------------------------------------------- //

static inline void RebuildWarbleTable()
{
	int i;
	float fAngle, fSin, k;

	for (i=0; i < 32; i++)
	{
		fAngle = (float)i * (1.0f / 32.0f);
		fSin = (float)sin(fAngle * 6.2831855f);
		// RETAIL BUG: the clamped scale sets the wave size, but the
		// unclamped scale is added as the base.
		k = (1.0f - (g_CV_WarbleScale < 0.0f ? 0.0f : (g_CV_WarbleScale > 1.0f ? 1.0f : g_CV_WarbleScale))) * 0.5f;
		g_ModelWarbleTable[i] = fSin * k + (g_CV_WarbleScale + k);
	}

	for (i=0; i < 32; i++)
		g_WarbleDelta[i] = g_ModelWarbleTable[(i+1) & 31] - g_ModelWarbleTable[i];
}

void d3d_RebuildWarbleTable()
{
	RebuildWarbleTable();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_InitModels   [0x10011560]
//
//	The loop that clears g_NodeNormals gives the retail "push edi;
//	rep stosd; pop eax" (icl changes the loop into a block fill).
// ----------------------------------------------------------------------- //

void d3d_InitModels()
{
	int i;

	for (i=0; i < 3; i++)
		g_NodeNormals[i] = NULL;

	RebuildWarbleTable();

	g_fWarbleScale = 0.0f;
	g_OpaqueModels.m_pPrev = g_OpaqueModels.m_pNext = &g_OpaqueModels;
	g_fWarbleSpeed = 0.0f;
	g_TranslucentModels.m_pPrev = g_TranslucentModels.m_pNext = &g_TranslucentModels;
	g_ModelList3.m_pPrev = g_ModelList3.m_pNext = &g_ModelList3;
	g_1004535c = NULL;
	g_10045358 = NULL;
	g_10045364 = NULL;
	g_n10045360 = 0;
	g_10045334 = NULL;
	g_n10045330 = 0;
	g_10045354 = NULL;
	g_n10045350 = 0;
	g_pNodeXForms = NULL;
	g_nNodeXForms = 0;
	g_pNodeXForms2 = NULL;
	g_pNodeMats = NULL;
	g_ModelList4.m_pPrev = g_ModelList4.m_pNext = &g_ModelList4;
}
// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TermModels   [0x100116d0]
// ----------------------------------------------------------------------- //

void d3d_TermModels()
{
	int i;

	for (i=0; i < 3; i++)
	{
		if (g_NodeNormals[i])
		{
			dfree(g_NodeNormals[i]);
			g_NodeNormals[i] = NULL;
		}
	}

	dfree(g_1004535c);
	g_1004535c = NULL;
	dfree(g_10045364);
	g_10045364 = NULL;
	dfree(g_10045334);
	g_10045334 = NULL;
	dfree(g_10045354);
	g_10045354 = NULL;
	dfree(g_pNodeXForms);
	g_pNodeXForms = NULL;
	g_nNodeXForms = 0;
	dfree(g_pNodeXForms2);
	g_pNodeXForms2 = NULL;
	dfree(g_pNodeMats);
	g_pNodeMats = NULL;

	d3d_ReleaseModelVB();
}
