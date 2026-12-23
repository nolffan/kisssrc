// common_draw.cpp -- the common frame code of d3d.ren.
//
// d3d.ren 0x1000ce00 .. 0x1000f6c0: 12 functions, 10432 bytes.
//
// Common frame code: the perspective and sky setup, the world struct
// banks (0x1000d130 .. 0x1000d220), the frame init 0x1000d230 (calls
// ReadConsoleVariables), the view setup 0x1000daf0 and the frustum setup
// 0x1000f590.
//
// Evidence: Register entry 0x1000d0e4 is called from 0x1000daf0:
// 0x1000d0e0 .. 0x1000daf0 is one TU. The initializer 0x1000d1c0 is NOT
// the last function (see the contradictions in SPLIT.md). The pool at
// 0x1004a190 .. 0x1004a23f is in function order. The .bss of this file
// is 0x10045510 .. 0x10045a8f.
//
// Related source: PH common_draw.cpp
//
// Functions (retail address, size, name):
//   0x1000ce00   160  d3d_SetupPerspectiveMatrix (static, register arguments)
//   0x1000cea0   224  d3d_SetupSkyStuff
//   0x1000cf80   352  d3d_NodeFilter (?)
//   0x1000d0e0    80  d3d_SetupProjectionTerms (register entry 0x1000d0e4)
//   0x1000d130    96  d3d_FreeWorldBankList (?)
//   0x1000d190    48  d3d_TermWorldBanks (?)
//   0x1000d1c0    16  dynamic initializer (the DVector globals)
//   0x1000d1d0    80  d3d_InitWorldBanks (?)
//   0x1000d220    16  d3d_ClearWorldBankList (?)
//   0x1000d230  2240  d3d_InitFrame
//   0x1000daf0  6816  d3d_InitViewParams (no optimization: #pragma optimize)
//   0x1000f590   304  d3d_InitFrustum
//
// Compiler flags: /O1 /Qip. The two functions before this file
// (0x1000c8f0, 0x1000ca20) are in objlight.cpp, which has /O2 /Qip.


// Includes...

#include "r_types.h"
#include <windows.h>
#include <math.h>
#include <string.h>
#include "geomroutines.h"


// StdLith struct_bank.h.


// A plane (basetypes_de.h DPlane).


// The view box: the centre of projection and the view window around it
// (the SDK's ViewBoxDef).


// The clip planes, in their order in the view.


// The view state shared by the draw modules (0x3cc bytes; g_ViewParams).


// A visibility node (?) with a box.
struct VisNode
{
	BYTE		m_Pad00[0x0c];
	DVector		m_vCenter;			// +0x0c
	DVector		m_vHalfDims;		// +0x18
};


#define VEC_MAGSQR(v) ((v).x*(v).x + (v).y*(v).y + (v).z*(v).z)
#define VEC_MAG(v) ((float)sqrt(VEC_MAGSQR(v)))
#define VEC_SET(v, vx, vy, vz) \
	{\
		(v).x = (float)(vx); (v).y = (float)(vy); (v).z = (float)(vz);\
	}
#define VEC_ADD(d, v1, v2) \
	{\
	(d).x = (v1).x + (v2).x;\
	(d).y = (v1).y + (v2).y;\
	(d).z = (v1).z + (v2).z;\
	}
#define VEC_DOT(v1, v2) ( (v1).x*(v2).x + (v1).y*(v2).y + (v1).z*(v2).z )

// A float overload of sqrt (the engine headers; modelanim.cpp has the
// same overloads of acos and sin). VEC_MAG with this overload gives the
// two copies of the argument (two inline levels: this function and
// sqrtf of math.h) in the unoptimized d3d_InitViewParams.
__inline float sqrt(float x) {return sqrtf(x);}

#define VEC_NORM(v) \
	{\
		float __temp_normalizer_____;\
		__temp_normalizer_____ = 1.0f / VEC_MAG(v);\
		(v).x *= __temp_normalizer_____;\
		(v).y *= __temp_normalizer_____;\
		(v).z *= __temp_normalizer_____;\
	}

#define MAT_SET(dest, \
	e00, e01, e02, e03,\
	e10, e11, e12, e13,\
	e20, e21, e22, e23,\
	e30, e31, e32, e33)\
	{\
	(dest).m[0][0] = e00; (dest).m[0][1] = e01; (dest).m[0][2] = e02; (dest).m[0][3] = e03;\
	(dest).m[1][0] = e10; (dest).m[1][1] = e11; (dest).m[1][2] = e12; (dest).m[1][3] = e13;\
	(dest).m[2][0] = e20; (dest).m[2][1] = e21; (dest).m[2][2] = e22; (dest).m[2][3] = e23;\
	(dest).m[3][0] = e30; (dest).m[3][1] = e31; (dest).m[3][2] = e32; (dest).m[3][3] = e33;\
	}


#define MAT_COPY(dest, src) \
	{\
	(dest).m[0][0] = (src).m[0][0];\
	(dest).m[0][1] = (src).m[0][1];\
	(dest).m[0][2] = (src).m[0][2];\
	(dest).m[0][3] = (src).m[0][3];\
	(dest).m[1][0] = (src).m[1][0];\
	(dest).m[1][1] = (src).m[1][1];\
	(dest).m[1][2] = (src).m[1][2];\
	(dest).m[1][3] = (src).m[1][3];\
	(dest).m[2][0] = (src).m[2][0];\
	(dest).m[2][1] = (src).m[2][1];\
	(dest).m[2][2] = (src).m[2][2];\
	(dest).m[2][3] = (src).m[2][3];\
	(dest).m[3][0] = (src).m[3][0];\
	(dest).m[3][1] = (src).m[3][1];\
	(dest).m[3][2] = (src).m[3][2];\
	(dest).m[3][3] = (src).m[3][3];\
	}


// A rotation (the SDK's DRotation: a quaternion).


// A light table link (the leaf object lists).


// A world model (?): the first field is its BSP.

// The main world data, with the light table (the fog grid).


// Round to the nearest in the FPU mode (LithTech's RoundFloatToInt).
__inline long RoundFloatToInt(float val)
{
	long ret;

	__asm
	{
		fld		val
		fistp	ret
	}

	return(ret);
}


void			ReadConsoleVariables();		// 0x1001ab80 (common_stuff.cpp)
extern DWORD	g_nFramesDrawn;				// 0x101667d8 (common_stuff.cpp)

// .data 0x100441b0: the light table of the world can give the fog value.
// No code writes it (name ours).
DWORD			g_bEyeFog = 1;				// 0x100441b0

void d3d_InitFrustum(ViewParams *pParams,
	float xFov, float yFov, float nearZ, float farZ,
	float screenMinX, float screenMinY, float screenMaxX, float screenMaxY,
	DMatrix *pMat);


// Globals... (.bss is in the reverse order of definition: the highest
// address is defined first). common_draw.h declares the globals that the
// other files use. The names g_<address> are the globals that only this
// file uses, and that have no certain meaning.

#include "common_draw.h"


// .data 0x100410d0 .. 0x100410ef: 32 bytes with initial values (0, 1,
// 800.0f, 0, 1, 0, 0, 0). No code uses them. soft.ren has the same block
// in its common_draw.cpp (0x100370c0). The names and types are not known.
DWORD			g_Unused100410d0[8] = {0, 1, 0x44480000, 0, 1, 0, 0, 0};	// 0x100410d0

LitPolyLink		*g_LitPolys;			// 0x10045a8c (drawlight.cpp)
long			g_nLitPolies;			// 0x10045a88
StructBank		g_LightLinkBank;		// 0x10045a6c
StructBank		g_LitPolyBank;			// 0x10045a50
StructBank		g_WorldBank12;			// 0x10045a34

PanInfo			*g_pGlobalPan;			// 0x10045a30: g_pStruct + 0xe0
D3DRenderContext		*g_pMainWorld;			// 0x10045a2c: the world object of the scene
SceneDesc		*g_pSceneDesc;			// 0x10045a28: the scene of the frame
WorldBsp		*g_pWorldBsp;			// 0x10045a24: the BSP of the main world
MainWorld		*g_pRenderWorld;		// 0x10045a20: the main world data (the light table)
WORD			g_CurFrameCode;			// 0x10045a1c: the frame code of the world
WORD			g_CurObjectFrameCode;	// 0x10045a18: SceneDesc +0x6c

// (The globals 0x10045a0c .. 0x10045510 are defined after the bank
// functions, see there.)
extern "C"
{
	extern DVector	g_10045a0c;			// 0x10045a0c: SceneDesc +0x38
	extern DVector	g_10045a00;			// 0x10045a00: SceneDesc +0x44
	extern DVector	g_100459e8;			// 0x100459e8: g_vLightScale * 255
	extern float	g_100459e4, g_100459e0, g_100459dc;		// 0x100459dc: g_vLightScale / 255
	extern DWORD	g_100459c8;
}
extern BYTE		g_10045510;				// 0x10045510: the fog value at the eye


// Functions...


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_MatVMul_3x3   [0x10010a30]   (name ours)
//
//	PURPOSE:	MatVMul_3x3 of matrix_ops.h with a real body. Retail calls
//				it from the portals, the mirrors, the models and the sprites.
//				The file that has it in retail is not known.
// ----------------------------------------------------------------------- //

void d3d_MatVMul_3x3(DVector *pDest, DMatrix *pMat, DVector *pSrc)
{
	pDest->x = pMat->m[0][0]*pSrc->x + pMat->m[0][1]*pSrc->y + pMat->m[0][2]*pSrc->z;
	pDest->y = pMat->m[1][0]*pSrc->x + pMat->m[1][1]*pSrc->y + pMat->m[1][2]*pSrc->z;
	pDest->z = pMat->m[2][0]*pSrc->x + pMat->m[2][1]*pSrc->y + pMat->m[2][2]*pSrc->z;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	WarbleTable::Update   [0x10016360]
//
//	PURPOSE:	Makes the tables again if the scale is different, then
//				moves the offset with the frame time.
// ----------------------------------------------------------------------- //

#define WARBLE_ANGLE	(6.28318530717958f / 256.0f)

void WarbleTable::Update(SceneDesc *pDesc)
{
	float fAngle, fTime;
	int i;

	if(!m_bInitted)
	{
		m_iOffset = 0;
		m_fOffset = 0.0f;

		fAngle = 0.0f;
		for(i=0; i < 256; i++)
		{
			m_Sin[i] = (float)sin(fAngle) * g_CV_WorldWarbleScale;
			m_Cos[i] = (float)cos(fAngle) * g_CV_WorldWarbleScale;
			fAngle += WARBLE_ANGLE;
		}

		m_bInitted = TRUE;
		m_LastScale = g_CV_WorldWarbleScale;
	}
	else if(m_LastScale != g_CV_WorldWarbleScale)
	{
		fAngle = 0.0f;
		for(i=0; i < 256; i++)
		{
			m_Sin[i] = (float)sin(fAngle) * g_CV_WorldWarbleScale;
			m_Cos[i] = (float)cos(fAngle) * g_CV_WorldWarbleScale;
			fAngle += WARBLE_ANGLE;
		}

		m_LastScale = g_CV_WorldWarbleScale;
	}

	fTime = pDesc->m_FrameTime;
	if(fTime < -0.5f || fTime > 0.5f)
		fTime = 0.5f;

	m_fOffset += (256.0f / (360.0f / g_CV_WorldWarbleSpeed)) * fTime;
	if(m_fOffset >= 256.0f)
		m_fOffset -= 256.0f;

	m_iOffset = (int)m_fOffset;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	WarbleTable::Reset   [0x100164a0]
// ----------------------------------------------------------------------- //

void WarbleTable::Reset()
{
	m_bInitted = FALSE;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupPerspectiveMatrix   [0x1000ce00]
//
//	PURPOSE:	A perspective projection with the given clip depths.
//				(A static function: icl passes its arguments in eax, st(0)
//				and on the stack.)
//
//	NEAR:		Same size. Retail keeps nearZ as a double (fstpl, fsubl,
//				fmull) and has a dead fldl/fstp.
// Also tried: -farZ * nearZ without parentheses, -(farZ * nearZ), w and h
// as floats.
// ----------------------------------------------------------------------- //

void d3d_SetupPerspectiveMatrix(DMatrix *pMatrix, float nearZ, float farZ)
{
	double fov, w;

	fov = (float)(3.14159265358979 / 4.0);
	w = cos(fov) / sin(fov);

	MAT_SET(*pMatrix,
		(float)w, 0.0f, 0.0f, 0.0f,
		0.0f, (float)w, 0.0f, 0.0f,
		0.0f, 0.0f, farZ / (farZ - nearZ), (-nearZ * farZ) / (farZ - nearZ),
		0.0f, 0.0f, 1.0f, 0.0f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupSkyStuff   [0x1000cea0]
//
//	PURPOSE:	Finds the sky view position: the place of the camera in
//				the world box, mapped into the sky box.
//
//	NEAR:		Same size (224 bytes), 50 against 52 instructions; the
//				x87 order is different.
// ----------------------------------------------------------------------- //

void d3d_SetupSkyStuff()
{
	DVector vPercent, vPos;

	if(g_pSceneDesc->m_DrawMode == 1)
	{
		vPercent.x = (g_ViewParams.m_Pos.x - g_pWorldBsp->m_MinBox.x) / (g_pWorldBsp->m_MaxBox.x - g_pWorldBsp->m_MinBox.x);
		vPercent.y = (g_ViewParams.m_Pos.y - g_pWorldBsp->m_MinBox.y) / (g_pWorldBsp->m_MaxBox.y - g_pWorldBsp->m_MinBox.y);
		vPercent.z = (g_ViewParams.m_Pos.z - g_pWorldBsp->m_MinBox.z) / (g_pWorldBsp->m_MaxBox.z - g_pWorldBsp->m_MinBox.z);
	}
	else
	{
		vPercent.x = vPercent.y = vPercent.z = 0.5f;
	}

	vPos.x = g_pSceneDesc->m_SkyDef.m_ViewMin.x + (g_pSceneDesc->m_SkyDef.m_ViewMax.x - g_pSceneDesc->m_SkyDef.m_ViewMin.x) * vPercent.x;
	vPos.y = g_pSceneDesc->m_SkyDef.m_ViewMin.y + (g_pSceneDesc->m_SkyDef.m_ViewMax.y - g_pSceneDesc->m_SkyDef.m_ViewMin.y) * vPercent.y;
	vPos.z = g_pSceneDesc->m_SkyDef.m_ViewMin.z + (g_pSceneDesc->m_SkyDef.m_ViewMax.z - g_pSceneDesc->m_SkyDef.m_ViewMin.z) * vPercent.z;
	g_ViewParams.m_SkyViewPos = vPos;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_NodeFilter   [0x1000cf80]
//
//	PURPOSE:	Returns TRUE if a part of the box of the node is in front of
//				all the clip planes.
//
//	NEAR:		352 against 356 bytes. Retail does "fld corner; fmul st(1)"
//				in the dot product, we do "fld st(0); fmul corner".
// Also tried: corner * normal, the Dot member both ways.
// ----------------------------------------------------------------------- //

int d3d_NodeFilter(VisNode *pNode)
{
	DVector vCorners[8], *pCorners;
	DPlane *pPlane;
	int iPlane, i;

	pCorners = vCorners;

	pCorners[0].x = pNode->m_vCenter.x + pNode->m_vHalfDims.x; pCorners[0].y = pNode->m_vCenter.y + pNode->m_vHalfDims.y; pCorners[0].z = pNode->m_vCenter.z + pNode->m_vHalfDims.z;
	pCorners[1].x = pNode->m_vCenter.x + pNode->m_vHalfDims.x; pCorners[1].y = pNode->m_vCenter.y - pNode->m_vHalfDims.y; pCorners[1].z = pNode->m_vCenter.z + pNode->m_vHalfDims.z;
	pCorners[2].x = pNode->m_vCenter.x - pNode->m_vHalfDims.x; pCorners[2].y = pNode->m_vCenter.y + pNode->m_vHalfDims.y; pCorners[2].z = pNode->m_vCenter.z + pNode->m_vHalfDims.z;
	pCorners[3].x = pNode->m_vCenter.x - pNode->m_vHalfDims.x; pCorners[3].y = pNode->m_vCenter.y - pNode->m_vHalfDims.y; pCorners[3].z = pNode->m_vCenter.z + pNode->m_vHalfDims.z;
	pCorners[4].x = pNode->m_vCenter.x + pNode->m_vHalfDims.x; pCorners[4].y = pNode->m_vCenter.y + pNode->m_vHalfDims.y; pCorners[4].z = pNode->m_vCenter.z - pNode->m_vHalfDims.z;
	pCorners[5].x = pNode->m_vCenter.x + pNode->m_vHalfDims.x; pCorners[5].y = pNode->m_vCenter.y - pNode->m_vHalfDims.y; pCorners[5].z = pNode->m_vCenter.z - pNode->m_vHalfDims.z;
	pCorners[6].x = pNode->m_vCenter.x - pNode->m_vHalfDims.x; pCorners[6].y = pNode->m_vCenter.y + pNode->m_vHalfDims.y; pCorners[6].z = pNode->m_vCenter.z - pNode->m_vHalfDims.z;
	pCorners[7].x = pNode->m_vCenter.x - pNode->m_vHalfDims.x; pCorners[7].y = pNode->m_vCenter.y - pNode->m_vHalfDims.y; pCorners[7].z = pNode->m_vCenter.z - pNode->m_vHalfDims.z;

	for(iPlane=0; iPlane < 6; iPlane++)
	{
		pPlane = &g_ViewParams.m_ClipPlanes[iPlane];
		for(i=0; i < 8; i++)
		{
			if((pPlane->m_Normal.x*vCorners[i].x + pPlane->m_Normal.y*vCorners[i].y + pPlane->m_Normal.z*vCorners[i].z - pPlane->m_Dist) > 0.0f)
				goto NextPlane;
		}

		return(0);

	NextPlane:;
	}

	return(1);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupProjectionTerms   [0x1000d0e0]
//
//	PURPOSE:	Copies the terms of the device-times-projection matrix
//				that are not zero, for the vertex transforms.
// ----------------------------------------------------------------------- //

void d3d_SetupProjectionTerms(ViewParams *pParams)
{
	pParams->m_fProjX = pParams->m_DeviceTimesProjection.m[0][0];
	pParams->m_fProjXZ = pParams->m_DeviceTimesProjection.m[0][2];
	pParams->m_fProjY = pParams->m_DeviceTimesProjection.m[1][1];
	pParams->m_fProjYZ = pParams->m_DeviceTimesProjection.m[1][2];
	pParams->m_fProjZ = pParams->m_DeviceTimesProjection.m[2][2];
	pParams->m_fProjZW = pParams->m_DeviceTimesProjection.m[2][3];
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FreeWorldBankList   [0x1000d130]
// ----------------------------------------------------------------------- //

void d3d_FreeWorldBankList()
{
	LitPolyLink *pLitPoly, *pNextPoly;
	LightLink *pLink, *pNextLink;

	g_nLitPolies = 0;
	pLitPoly = g_LitPolys;
	while(pLitPoly)
	{
		g_nLitPolies++;

		pLink = pLitPoly->m_pPoly->m_pLights;
		while(pLink)
		{
			pNextLink = pLink->m_pNext;
			sb_Free(&g_LightLinkBank, pLink);
			pLink = pNextLink;
		}

		pLitPoly->m_pPoly->m_pLights = NULL;
		pNextPoly = pLitPoly->m_pNext;
		sb_Free(&g_LitPolyBank, pLitPoly);
		pLitPoly = pNextPoly;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TermWorldBanks   [0x1000d190]
// ----------------------------------------------------------------------- //

void d3d_TermWorldBanks()
{
	sb_Term(&g_LightLinkBank);
	sb_Term(&g_LitPolyBank);
	sb_Term(&g_WorldBank12);
}


// The globals after the banks. The DVector constructor gives the dynamic
// initializer at 0x1000d1c0 here, between the bank functions.

extern "C"
{
	DVector			g_10045a0c;			// 0x10045a0c: SceneDesc +0x38
	DVector			g_10045a00;			// 0x10045a00: SceneDesc +0x44
}
DVector			g_vLightScale;			// 0x100459f4: SceneDesc +0x50
extern "C"
{
	DVector			g_100459e8;
	float			g_100459e4, g_100459e0, g_100459dc;
}
DWORD			g_LMColor;				// 0x100459d8
BYTE			g_CurObjectAlpha;		// 0x100459d4
DWORD			g_nWorldPoliesDrawn;	// 0x100459d0
DWORD			g_nWorldPoliesProcessed;	// 0x100459cc
extern "C"
{
	DWORD			g_100459c8;
}
DWORD			g_nModelTrisDrawn;		// 0x100459c4
DWORD			g_nParticlesDrawn;		// 0x100459c0
DWORD			g_nLightTests;			// 0x100459bc
DWORD			g_nClipTests;			// 0x100459b8
DWORD			g_nLeavesVisible;		// 0x100459b4
DWORD			g_nLeafPolies;			// 0x10166634
DWORD			g_nSkyPortals;			// 0x100459b0
DWORD			g_nSkyPolies;			// 0x100459ac
DWORD			g_nTrianglesDrawn;		// 0x100459a8
float			g_fFillArea;			// 0x100459a4: the triangle area drawn
DWORD			g_nTextureUploadSaves;	// 0x100459a0
DWORD			g_nLitPoliesUploaded;	// 0x1004599c
LTObject		*g_DynamicLights[40];	// 0x100458fc
DWORD			g_nDynamicLights;		// 0x100458f8
DWORD			g_nTextureBinds;		// 0x100458f4
DWORD			g_nTextureUploads;		// 0x100458f0
DWORD			g_nLightPolysRejected;	// 0x100458ec
Leaf			*g_pViewLeaf;			// 0x100458e8: the leaf of the eye
ViewParams		g_ViewParams;			// 0x1004551c
ClipVert		*g_pClipScratch;		// 0x10045518: the second argument of d3d_InitFrame
WarbleTable		g_WarbleTable;			// 0x101658d0
DWORD			g_ClipFlags;			// 0x10045514: the clip flags
BYTE			g_10045510;				// 0x10045510: the fog value at the eye


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_InitWorldBanks   [0x1000d1d0]
// ----------------------------------------------------------------------- //

void d3d_InitWorldBanks()
{
	sb_Init2(&g_LightLinkBank, 8, 64, 64);
	sb_Init2(&g_LitPolyBank, 8, 64, 64);
	sb_Init2(&g_WorldBank12, 12, 512, 2048);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ClearWorldBankList   [0x1000d220]
// ----------------------------------------------------------------------- //

void d3d_ClearWorldBankList()
{
	g_LitPolys = NULL;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_NextFrameCode   [0x10016800]
//
//	PURPOSE:	Gives the world its next frame code. (Name ours.)
// ----------------------------------------------------------------------- //

void d3d_NextFrameCode(D3DRenderContext *pContext)
{
	DWORD i;

	if(pContext->m_FrameCode == 0xFFFF)
	{
		pContext->m_FrameCode = 1;

		d3d_ResetBspFrameCodes(g_pRenderWorld->m_pWorldBsp);
		for(i=0; i < g_pRenderWorld->m_nWorldModels; i++)
			d3d_ResetBspFrameCodes(g_pRenderWorld->m_WorldModels[i]->m_pOriginalBsp);
	}

	pContext->m_FrameCode++;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ResetBspFrameCodes   [0x10016860]
//
//	PURPOSE:	Sets the frame codes of a BSP to zero, when the frame code
//				of the world goes past 0xFFFF. (Name ours.) Retail sets the
//				codes of the leaves two times.
// ----------------------------------------------------------------------- //

void d3d_ResetBspFrameCodes(WorldBsp *pBsp)
{
	DWORD i;
	DLink *pCur, *pListHead;

	for(i=0; i < pBsp->m_nLeafs; i++)
		pBsp->m_Leafs[i].m_FrameCode = 0;

	for(i=0; i < pBsp->m_nObjNodes; i++)
	{
		pListHead = &pBsp->m_ObjNodes[i].m_Objects;
		for(pCur=pListHead->m_pNext; pCur != pListHead; pCur=pCur->m_pNext)
			((LTObject*)pCur->m_pData)->m_FrameCode = 0;
	}

	for(i=0; i < pBsp->m_nPoints; i++)
		pBsp->m_Points[i].m_FrameCode = 0;

	for(i=0; i < pBsp->m_nPolies; i++)
		pBsp->m_Polies[i]->m_FrameCode = 0;

	for(i=0; i < pBsp->m_nLeafs; i++)
		pBsp->m_Leafs[i].m_FrameCode = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_InitViewBox   [0x10016a30]
//
//	PURPOSE:	Makes the view box for a rectangle on the screen: the part
//				of the window of pParams that the rectangle covers.
// ----------------------------------------------------------------------- //

void d3d_InitViewBox(ViewBox *pBox, float nearZ, float farZ, ViewParams *pParams,
	float minX, float minY, float maxX, float maxY)
{
	float left, top, right, bottom, width, height;
	float boxLeft, boxTop, boxWidth, boxHeight;

	pBox->m_NearZ = nearZ;
	pBox->m_FarZ = farZ;

	boxLeft = pParams->m_ViewBox.m_COP.x - pParams->m_ViewBox.m_WindowSize[0];
	boxTop = -pParams->m_ViewBox.m_COP.y - pParams->m_ViewBox.m_WindowSize[1];
	right = pParams->m_ViewBox.m_COP.x + pParams->m_ViewBox.m_WindowSize[0];
	bottom = pParams->m_ViewBox.m_WindowSize[1] - pParams->m_ViewBox.m_COP.y;
	boxWidth = right - boxLeft;
	boxHeight = bottom - boxTop;

	width = (float)(pParams->m_Right - pParams->m_Left);
	height = (float)(pParams->m_Bottom - pParams->m_Top);

	left = (minX - (float)pParams->m_Left) / width * boxWidth + boxLeft;
	top = -((minY - (float)pParams->m_Top) / height * boxHeight + boxTop);
	right = (maxX - (float)pParams->m_Left) / width * boxWidth + boxLeft;
	bottom = -((maxY - (float)pParams->m_Top) / height * boxHeight + boxTop);

	pBox->m_COP.x = (right - left) * 0.5f + left;
	pBox->m_COP.y = (bottom - top) * 0.5f + top;
	pBox->m_COP.z = 1.0f;
	pBox->m_WindowSize[0] = (right - left) * 0.5f;
	pBox->m_WindowSize[1] = (bottom - top) * -0.5f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_InitFrame   [0x1000d230]
//
//	PURPOSE:	Sets up the frame: the console variables, the world
//				pointers, the frame codes, the fog value, the colors, the
//				frame counters, the leaf of the eye and the view.
//
//	NEAR:		The fog block (the light table sample) has a different
//				x87 order and different stack slots.
// ----------------------------------------------------------------------- //

int d3d_InitFrame(SceneDesc *pDesc, ClipVert *pScratch)
{
	WORD fpuControl;
	D3DRenderContext *pWorld;
	DWORD i;
	LightTable *pTable;
	DVector vLocal, vInv;
	int iPos[3];
	float c000, c100, c010, c110, c001, c101, c011, c111, val;
	BYTE *pData;
	Node *pNode;
	void *pLeaf;
	DPlane *pPlane;
	DMatrix mCamera;
	float xFov, yFov, farZ, left, top, right, bottom;

	// Use 24 bit precision in the FPU.
	__asm
	{
		fstcw fpuControl
		and fpuControl, 0FCFFh
		fldcw fpuControl
	}

	ReadConsoleVariables();
	g_nFramesDrawn++;
	g_pClipScratch = pScratch;
	g_pSceneDesc = pDesc;
	g_pGlobalPan = (PanInfo*)g_pStruct->m_GlobalPans;

	pWorld = pDesc->m_pRenderContext;
	if(pDesc->m_DrawMode == 1)
	{
		if(!pWorld)
			return(0);

		g_pRenderWorld = pWorld->m_pWorld;
		g_pMainWorld = pWorld;
		g_pWorldBsp = g_pRenderWorld->m_pWorldBsp;
		g_CurFrameCode = pWorld->m_FrameCode;
		if(pWorld->m_FrameCode == 0xFFFF)
		{
			pWorld->m_FrameCode = 1;

			d3d_ResetBspFrameCodes(g_pRenderWorld->m_pWorldBsp);
			for(i=0; i < g_pRenderWorld->m_nWorldModels; i++)
				d3d_ResetBspFrameCodes(g_pRenderWorld->m_WorldModels[i]->m_pOriginalBsp);
		}

		pWorld->m_FrameCode++;
	}
	else
	{
		g_pWorldBsp = NULL;
		g_pRenderWorld = NULL;
		g_pMainWorld = NULL;
	}

	g_CurObjectFrameCode = pDesc->m_FrameCode;

	// The fog value at the eye.
	if(g_CV_CoolFog && g_bEyeFog)
	{
		pTable = &g_pRenderWorld->m_LightTable;

		vLocal.x = pDesc->m_Pos.x - pTable->m_Origin.x;
		vLocal.y = pDesc->m_Pos.y - pTable->m_Origin.y;
		vLocal.z = pDesc->m_Pos.z - pTable->m_Origin.z;
		vLocal.x *= 0.0025f;
		vLocal.y *= 0.0025f;
		vLocal.z *= 0.0025f;

		iPos[0] = (int)vLocal.x;
		iPos[1] = (int)vLocal.y;
		iPos[2] = (int)vLocal.z;

		vLocal.x = vLocal.x - (float)floor(vLocal.x);
		vLocal.y = vLocal.y - (float)floor(vLocal.y);
		vLocal.z = vLocal.z - (float)floor(vLocal.z);
		vInv.x = 1.0f - vLocal.x;
		vInv.y = 1.0f - vLocal.y;
		vInv.z = 1.0f - vLocal.z;

		pData = &pTable->m_pData[iPos[2]*pTable->m_ZStride + iPos[1]*pTable->m_YStride + iPos[0]];

		c000 = pData[0];
		c100 = pData[1];
		c010 = pData[pTable->m_YStride];
		c110 = pData[pTable->m_YStride + 1];
		c001 = pData[pTable->m_ZStride];
		c101 = pData[pTable->m_ZStride + 1];
		c011 = pData[pTable->m_ZStride + pTable->m_YStride];
		c111 = pData[pTable->m_ZStride + pTable->m_YStride + 1];

		val = ((c000*vInv.x + c100*vLocal.x)*vInv.y + (c010*vInv.x + c110*vLocal.x)*vLocal.y)*vInv.z +
			((c001*vInv.x + c101*vLocal.x)*vInv.y + (c011*vInv.x + c111*vLocal.x)*vLocal.y)*vLocal.z;

		// Retail reads the byte into al and uses all of eax (the
		// compiler does not clear the high bits).
		g_10045510 = (BYTE)((255 - (BYTE)(int)val) / 4);
	}

	g_ClipFlags = 0x3f;

	g_10045a0c = pDesc->m_GlobalLightDirAdd;
	g_10045a00 = pDesc->m_GlobalLightAdd;
	g_vLightScale = pDesc->m_GlobalLightScale;
	g_100459e8.x = g_vLightScale.x * 255.0f;
	g_100459e8.y = g_vLightScale.y * 255.0f;
	g_100459e8.z = g_vLightScale.z * 255.0f;
	g_100459dc = g_vLightScale.x * (1.0f / 255.0f);
	g_100459e0 = g_vLightScale.y * (1.0f / 255.0f);
	g_100459e4 = g_vLightScale.z * (1.0f / 255.0f);

	((BYTE*)&g_LMColor)[2] = (BYTE)RoundFloatToInt(g_vLightScale.x * 255.0f);
	((BYTE*)&g_LMColor)[1] = (BYTE)RoundFloatToInt(g_vLightScale.y * 255.0f);
	((BYTE*)&g_LMColor)[0] = (BYTE)RoundFloatToInt(g_vLightScale.z * 255.0f);
	((BYTE*)&g_LMColor)[3] = 0xff;
	g_CurObjectAlpha = 0xff;

	// The counters of the frame.
	g_nWorldPoliesProcessed = 0;
	g_nWorldPoliesDrawn = 0;
	g_nParticlesDrawn = 0;
	g_nModelTrisDrawn = 0;
	g_100459c8 = 0;
	g_nLightTests = 0;
	g_nClipTests = 0;
	g_nLightPolysRejected = 0;
	g_nSkyPortals = 0;
	g_nSkyPolies = 0;
	g_nDynamicLights = 0;
	g_nTrianglesDrawn = 0;
	g_nTextureUploads = 0;
	g_nTextureBinds = 0;
	g_fFillArea = 0;
	g_nLitPoliesUploaded = 0;
	g_nTextureUploadSaves = 0;
	g_nLeavesVisible = 0;
	g_nLeafPolies = 0;

	g_ViewParams.m_bClipPlane = FALSE;
	g_ViewParams.m_bUnknown46C = (g_CV_WarbleWorld != 0);

	// The leaf of the eye.
	if(!g_pWorldBsp)
	{
		g_pViewLeaf = NULL;
	}
	else if(!g_CV_LockPVS)
	{
		pNode = g_pWorldBsp->m_RootNode;
		pLeaf = NULL;
		while(!(pNode->m_Flags & 3))
		{
			if(pNode->m_pLeaf)
				pLeaf = pNode->m_pLeaf;

			pPlane = pNode->m_pPlane;
			pNode = pNode->m_Sides[(VEC_DOT(pDesc->m_Pos, pPlane->m_Normal) - pPlane->m_Dist) >= -0.0001f];
		}

		g_pViewLeaf = (Leaf*)pLeaf;
	}

	xFov = pDesc->m_xFov;
	yFov = pDesc->m_yFov;
	farZ = pDesc->m_FarZ;
	left = (float)pDesc->m_Rect.left;
	top = (float)pDesc->m_Rect.top;
	right = (float)pDesc->m_Rect.right - 0.1f;
	bottom = (float)pDesc->m_Rect.bottom - 0.1f;

	quat_ConvertToMatrix((float*)&pDesc->m_Rotation, mCamera.m);
	mCamera.SetTranslation(pDesc->m_Pos);

	d3d_InitFrustum(&g_ViewParams, xFov, yFov, 7.0f, farZ,
		left, top, right, bottom, &mCamera);
	return(1);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_InitViewParams   [0x1000daf0]
//
//	PURPOSE:	Sets up the view: the screen rectangle, the world-to-camera,
//				projection and device transforms, the far corners of the
//				frustum and its clip planes in camera and world space.
//
//	NOTE:		RETAIL BUG: the projection uses the far Z of g_ViewParams,
//				not the far Z of the view in pParams. A view that is not
//				g_ViewParams gets the far plane of the last frame.
//
//	The view box uses the SDK names (m_COP, m_WindowSize): an operand
//	with an array index changes the operand order of the unoptimized
//	code. The order of the operands in FovXScale, xFarZ, rightX and
//	topY is thus necessary.
// ----------------------------------------------------------------------- //

#pragma optimize("", off)
int d3d_InitViewParams(ViewParams *pParams, ViewBox *pViewBox,
	float screenMinX, float screenMinY, float screenMaxX, float screenMaxY,
	DMatrix *pMat, DVector vScale)
{
	DVector *pPos;
	DVector forwardVec, zPlanePos;
	DMatrix mRotation, mBackTranslate, mTempWorld, mScale, mShear, mFOVScale;
	DMatrix mProjection, mDevice;
	float xFarZ, yFarZ;
	DWORD i;
	float leftX, rightX, topY, bottomY, normalZ;
	DMatrix mBackTransform;

	pParams->m_bDrawHidden = FALSE;
	pParams->m_mWorldEnvMap.Identity();
	pParams->m_mInvView = *pMat;

	memcpy(&pParams->m_ViewBox, pViewBox, sizeof(pParams->m_ViewBox));
	pMat->GetTranslation(&pParams->m_Pos);

	pParams->m_FarZ = pViewBox->m_FarZ;
	if(pParams->m_FarZ < 3.0f)
		pParams->m_FarZ = 3.0f;
	if(pParams->m_FarZ > MAX_FARZ)
		pParams->m_FarZ = MAX_FARZ;
	pParams->m_NearZ = pViewBox->m_NearZ;
	pParams->m_FarZ2 = pParams->m_FarZ;

	pParams->m_Left = RoundFloatToInt(screenMinX);
	pParams->m_Top = RoundFloatToInt(screenMinY);
	pParams->m_Right = RoundFloatToInt(screenMaxX);
	pParams->m_Bottom = RoundFloatToInt(screenMaxY);

	pParams->m_fScreenMinX = (float)pParams->m_Left;
	pParams->m_fScreenMinY = (float)pParams->m_Top;
	pParams->m_fScreenMaxX = (float)pParams->m_Right - 1.0f;
	pParams->m_fScreenMaxY = (float)pParams->m_Bottom - 1.0f;

	pParams->m_ClipMinX = RoundFloatToInt(pParams->m_fScreenMinX);
	pParams->m_ClipMaxX = RoundFloatToInt(pParams->m_fScreenMaxX);
	pParams->m_ClipMinY = RoundFloatToInt(pParams->m_fScreenMinY);
	pParams->m_ClipMaxY = RoundFloatToInt(pParams->m_fScreenMaxY);

	// The rotation and the translation into camera space.
	mRotation = *pMat;
	mRotation.m[0][3] = 0.0f;
	mRotation.m[1][3] = 0.0f;
	mRotation.m[2][3] = 0.0f;
	pPos = &pParams->m_Pos;
	mRotation.GetBasisVectors(&pParams->m_vRight, &pParams->m_vUp, &pParams->m_vForward);

	MatTranspose3x3(&mRotation);
	MAT_SET(mBackTranslate,
		1.0f, 0.0f, 0.0f, -pPos->x,
		0.0f, 1.0f, 0.0f, -pPos->y,
		0.0f, 0.0f, 1.0f, -pPos->z,
		0.0f, 0.0f, 0.0f, 1.0f);
	MatMul(&mTempWorld, &mRotation, &mBackTranslate);

	MAT_SET(mScale,
		vScale.x, 0.0f, 0.0f, 0.0f,
		0.0f, vScale.y, 0.0f, 0.0f,
		0.0f, 0.0f, vScale.z, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);
	MatMul(&pParams->m_mView, &mScale, &mTempWorld);

	// Shear so the centre of projection is on the z axis.
	MAT_SET(mShear,
		1.0f, 0.0f, -pViewBox->m_COP.x / pViewBox->m_COP.z, 0.0f,
		0.0f, 1.0f, -pViewBox->m_COP.y / pViewBox->m_COP.z, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);

	// The sides of the frustum to unit slopes.
	pParams->m_fFovXScale = pViewBox->m_COP.z / pViewBox->m_WindowSize[0];
	pParams->m_fFovYScale = pViewBox->m_COP.z / pViewBox->m_WindowSize[1];

	MAT_SET(mFOVScale,
		pParams->m_fFovXScale, 0.0f, 0.0f, 0.0f,
		0.0f, pParams->m_fFovYScale, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);

	MatMul(&mProjection, &mFOVScale, &mShear);
	MatMul(&pParams->m_mWorldToCamera, &mProjection, &pParams->m_mView);

	d3d_SetupPerspectiveMatrix(&pParams->m_mProjection, pViewBox->m_NearZ, g_ViewParams.m_FarZ);

	// Projection space to the screen.
	pParams->m_fScreenWidth = screenMaxX - screenMinX;
	pParams->m_fScreenHeight = screenMaxY - screenMinY;
	pParams->m_fHalfWidth = pParams->m_fScreenWidth * 0.5f;
	pParams->m_fHalfHeight = pParams->m_fScreenHeight * 0.5f;
	pParams->m_fInvHalfWidth = 1.0f / pParams->m_fHalfWidth;
	pParams->m_fInvHalfHeight = 1.0f / pParams->m_fHalfHeight;
	pParams->m_fCenterX = screenMinX + pParams->m_fHalfWidth;
	pParams->m_fCenterY = screenMinY + pParams->m_fHalfHeight;
	pParams->m_fScaleX = pParams->m_fHalfWidth * pParams->m_fFovXScale;
	pParams->m_fScaleY = pParams->m_fHalfHeight * pParams->m_fFovYScale;
	pParams->m_fInvScaleX = 1.0f / pParams->m_fScaleX;
	pParams->m_fInvScaleY = 1.0f / pParams->m_fScaleY;
	pParams->m_fScaleXY = pParams->m_fScaleX * pParams->m_fScaleY;

	Mat_Identity(&mDevice);
	mDevice.m[0][0] = pParams->m_fHalfWidth - 0.0001f;
	mDevice.m[0][3] = pParams->m_fCenterX;
	mDevice.m[1][1] = -(pParams->m_fHalfHeight - 0.0001f);
	mDevice.m[1][3] = pParams->m_fCenterY;

	MatMul(&pParams->m_DeviceTimesProjection, &mDevice, &pParams->m_mProjection);
	MatMul(&pParams->m_mFullTransform, &pParams->m_DeviceTimesProjection, &pParams->m_mWorldToCamera);
	d3d_SetupProjectionTerms(pParams);

	// The far corners of the frustum in camera space, then in world space.
	xFarZ = (pParams->m_FarZ * pViewBox->m_WindowSize[0]) / pViewBox->m_COP.z;
	yFarZ = (pParams->m_FarZ * pViewBox->m_WindowSize[1]) / pViewBox->m_COP.z;

	VEC_SET(pParams->m_ViewPoints[0], 0.0f, 0.0f, 0.0f);
	VEC_SET(pParams->m_ViewPoints[1], -xFarZ, yFarZ, pParams->m_FarZ);
	VEC_SET(pParams->m_ViewPoints[2], xFarZ, yFarZ, pParams->m_FarZ);
	VEC_SET(pParams->m_ViewPoints[3], -xFarZ, -yFarZ, pParams->m_FarZ);
	VEC_SET(pParams->m_ViewPoints[4], xFarZ, -yFarZ, pParams->m_FarZ);

	for(i=0; i < 5; i++)
	{
		MatVMul_InPlace_Transposed3x3(&pParams->m_mView, &pParams->m_ViewPoints[i]);
		VEC_ADD(pParams->m_ViewPoints[i], pParams->m_ViewPoints[i], *pPos);
	}

	// The clip planes in camera space.
	leftX = pViewBox->m_COP.x - pViewBox->m_WindowSize[0];
	rightX = pViewBox->m_COP.x + pViewBox->m_WindowSize[0];
	topY = pViewBox->m_COP.y + pViewBox->m_WindowSize[1];
	bottomY = pViewBox->m_COP.y - pViewBox->m_WindowSize[1];
	normalZ = pViewBox->m_COP.z;

	VEC_SET(pParams->m_CSClipPlanes[CPLANE_NEAR_INDEX].m_Normal, 0.0f, 0.0f, 1.0f);
	pParams->m_CSClipPlanes[CPLANE_NEAR_INDEX].m_Dist = 1.0f;

	VEC_SET(pParams->m_CSClipPlanes[CPLANE_FAR_INDEX].m_Normal, 0.0f, 0.0f, -1.0f);
	pParams->m_CSClipPlanes[CPLANE_FAR_INDEX].m_Dist = -pParams->m_FarZ;

	VEC_SET(pParams->m_CSClipPlanes[CPLANE_LEFT_INDEX].m_Normal, normalZ, 0.0f, -leftX);
	VEC_SET(pParams->m_CSClipPlanes[CPLANE_RIGHT_INDEX].m_Normal, -normalZ, 0.0f, rightX);
	VEC_SET(pParams->m_CSClipPlanes[CPLANE_TOP_INDEX].m_Normal, 0.0f, -normalZ, topY);
	VEC_SET(pParams->m_CSClipPlanes[CPLANE_BOTTOM_INDEX].m_Normal, 0.0f, normalZ, -bottomY);

	VEC_NORM(pParams->m_CSClipPlanes[CPLANE_LEFT_INDEX].m_Normal);
	VEC_NORM(pParams->m_CSClipPlanes[CPLANE_TOP_INDEX].m_Normal);
	VEC_NORM(pParams->m_CSClipPlanes[CPLANE_RIGHT_INDEX].m_Normal);
	VEC_NORM(pParams->m_CSClipPlanes[CPLANE_BOTTOM_INDEX].m_Normal);

	pParams->m_CSClipPlanes[CPLANE_TOP_INDEX].m_Dist = pParams->m_CSClipPlanes[CPLANE_BOTTOM_INDEX].m_Dist = 0.0f;
	pParams->m_CSClipPlanes[CPLANE_LEFT_INDEX].m_Dist = pParams->m_CSClipPlanes[CPLANE_RIGHT_INDEX].m_Dist = 0.0f;

	// The clip planes in world space.
	MAT_COPY(mBackTransform, pParams->m_mView);
	MatTranspose3x3(&mBackTransform);
	for(i=0; i < NUM_CLIPPLANES; i++)
	{
		if(i != CPLANE_NEAR_INDEX && i != CPLANE_FAR_INDEX)
		{
			MatVMul_3x3(&pParams->m_ClipPlanes[i].m_Normal, &mBackTransform, &pParams->m_CSClipPlanes[i].m_Normal);
			pParams->m_ClipPlanes[i].m_Dist = VEC_DOT(pParams->m_ClipPlanes[i].m_Normal, *pPos);
		}
	}

	// The z planes go through the near and far points in front of the eye.
	forwardVec.x = mRotation.m[2][0];
	forwardVec.y = mRotation.m[2][1];
	forwardVec.z = mRotation.m[2][2];

	zPlanePos.x = forwardVec.x * pViewBox->m_NearZ;
	zPlanePos.y = forwardVec.y * pViewBox->m_NearZ;
	zPlanePos.z = forwardVec.z * pViewBox->m_NearZ;
	zPlanePos.x += pPos->x;
	zPlanePos.y += pPos->y;
	zPlanePos.z += pPos->z;
	MatVMul_3x3(&pParams->m_ClipPlanes[CPLANE_NEAR_INDEX].m_Normal,
		&mBackTransform, &pParams->m_CSClipPlanes[CPLANE_NEAR_INDEX].m_Normal);
	pParams->m_ClipPlanes[CPLANE_NEAR_INDEX].m_Dist =
		VEC_DOT(pParams->m_ClipPlanes[CPLANE_NEAR_INDEX].m_Normal, zPlanePos);

	zPlanePos.x = forwardVec.x * pParams->m_FarZ;
	zPlanePos.y = forwardVec.y * pParams->m_FarZ;
	zPlanePos.z = forwardVec.z * pParams->m_FarZ;
	zPlanePos.x += pPos->x;
	zPlanePos.y += pPos->y;
	zPlanePos.z += pPos->z;
	MatVMul_3x3(&pParams->m_ClipPlanes[CPLANE_FAR_INDEX].m_Normal,
		&mBackTransform, &pParams->m_CSClipPlanes[CPLANE_FAR_INDEX].m_Normal);
	pParams->m_ClipPlanes[CPLANE_FAR_INDEX].m_Dist =
		VEC_DOT(pParams->m_ClipPlanes[CPLANE_FAR_INDEX].m_Normal, zPlanePos);

	// The really close planes: the near plane is nearer.
	memcpy(pParams->m_ReallyClosePlanes, pParams->m_ClipPlanes, sizeof(pParams->m_ReallyClosePlanes));
	zPlanePos.x = forwardVec.x * 0.01f;
	zPlanePos.y = forwardVec.y * 0.01f;
	zPlanePos.z = forwardVec.z * 0.01f;
	zPlanePos.x += pPos->x;
	zPlanePos.y += pPos->y;
	zPlanePos.z += pPos->z;
	pParams->m_ReallyClosePlanes[CPLANE_NEAR_INDEX].m_Dist =
		VEC_DOT(pParams->m_ClipPlanes[CPLANE_NEAR_INDEX].m_Normal, zPlanePos);

	d3d_SetupSkyStuff();
	return(1);
}
#pragma optimize("", on)


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_InitFrustum   [0x1000f590]
//
//	PURPOSE:	Makes a view box from the fields of view and sets up the
//				view.
//
//	The constructor of vScale gives the order of the 1.0 stores. The
//	cast to float before the division gives the float 1.0 constant
//	(fdivrs).
// ----------------------------------------------------------------------- //

void d3d_InitFrustum(ViewParams *pParams,
	float xFov, float yFov, float nearZ, float farZ,
	float screenMinX, float screenMinY, float screenMaxX, float screenMaxY,
	DMatrix *pMat)
{
	ViewBox box;
	float xTemp, yTemp;

	box.m_NearZ = nearZ;
	box.m_FarZ = farZ;

	xTemp = 1.5707963f - xFov * 0.5f;
	yTemp = 1.5707963f - yFov * 0.5f;

	box.m_WindowSize[0] = 1.0f / (float)(sin(xTemp) / cos(xTemp));
	box.m_WindowSize[1] = 1.0f / (float)(sin(yTemp) / cos(yTemp));

	box.m_COP.x = 0.0f;
	box.m_COP.y = 0.0f;
	box.m_COP.z = 1.0f;

	d3d_InitViewParams(pParams, &box, screenMinX, screenMinY, screenMaxX, screenMaxY,
		pMat, DVector(1.0f, 1.0f, 1.0f));
}
