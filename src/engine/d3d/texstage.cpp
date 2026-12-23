// texstage.cpp -- the object transform and the texture stages.
//
// d3d.ren 0x10007a20 .. 0x10007dc0: 4 functions, 928 bytes.
//
// The object transform (quat_ConvertToMatrix, d3d_SetupTransform) and the
// texture stage code (d3d_SetTextureDirect, d3d_SetTextureStage).
//
// Evidence: This is not the file of the particle system draw
// (drawpsys_tri.cpp, 0x10007dc0). That file has /Qip: its static batch
// drawer 0x10008ce0 has only a register entry. With /Qip in one file, a
// call to a function of the same file goes to its register entry. But
// d3d_DrawParticleSystem calls d3d_SetupTransform (0x10007f2c) and
// d3d_SetTextureStage (0x10007e11) at their stack entries, and these
// functions have no register entry. Thus they are in another file, which
// has no /Qip. They are identical with /O2 (not with /O1): /O2 gives the
// code of d3d_SetupTransform and d3d_SetTextureDirect. The .data1 pool of
// this file is 0x1004a070 .. 0x1004a08f.
//
// Related source: PH drawmodel_clip.cpp (d3d_SetTexture,
// d3d_SetTextureDirect), NOLF ltquatbase.cpp (quat_ConvertToMatrix),
// the SDK's dlink.h.
//
// Functions (retail address, size, name):
//   0x10007a20   256  quat_ConvertToMatrix
//   0x10007b20   320  d3d_SetupTransform
//   0x10007c60   176  d3d_SetTextureDirect
//   0x10007d10   176  d3d_SetTextureStage


// Includes...

#include "r_types.h"
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>


// The engine's texture (only the render data is used here).


#include "common_draw.h"

// A texture in video memory (d3d_state.h, range B).

// The engine's RenderStruct (render.h): only +0x40 here.

extern LPDIRECT3DDEVICE3	g_pD3DDevice;				// 0x100461f8 (d3d_init.cpp)
extern RTexture				*g_pCurTexture[2];			// 0x10046520 (d3d_texture.cpp)
extern float				g_TextureScale[2][2];		// 0x10046510 (d3d_texture.cpp)
extern DLink				g_TextureList;				// 0x10041958 (d3d_texture.cpp)

RTexture*	d3d_SetTexture(SharedTexture *pTexture, DWORD stage, DWORD flags);	// 0x10023f30 (d3d_texture.cpp)
																	// makes the RTexture of a texture


// Functions...


// ----------------------------------------------------------------------- //
//	ROUTINE:	quat_ConvertToMatrix   [0x10007a20]
//
//	NEAR: the same size. The x87 order of the three "1.0f - (a + b)"
//		terms is not the same: retail keeps one sum on the stack as a
//		double (fldl) and subtracts it later.
// ----------------------------------------------------------------------- //

void quat_ConvertToMatrix(float *pQuat, float mat[4][4])
{
	float s, xs, ys, zs, wx, wy, wz, xx, xy, xz, yy, yz, zz;

	s = 2.0f / ((pQuat[0] * pQuat[0]) + (pQuat[1] * pQuat[1]) +
		(pQuat[2] * pQuat[2]) + (pQuat[3] * pQuat[3]));

	xs = pQuat[0] * s;
	ys = pQuat[1] * s;
	zs = pQuat[2] * s;

	wx = pQuat[3] * xs;
	wy = pQuat[3] * ys;
	wz = pQuat[3] * zs;

	xx = pQuat[0] * xs;
	xy = pQuat[0] * ys;
	xz = pQuat[0] * zs;

	yy = pQuat[1] * ys;
	yz = pQuat[1] * zs;

	zz = pQuat[2] * zs;

	mat[0][0] = 1.0f - (yy + zz);
	mat[0][1] = xy - wz;
	mat[0][2] = xz + wy;

	mat[1][0] = xy + wz;
	mat[1][1] = 1.0f - (xx + zz);
	mat[1][2] = yz - wx;

	mat[2][0] = xz - wy;
	mat[2][1] = yz + wx;
	mat[2][2] = 1.0f - (xx + yy);

	mat[0][3] = mat[1][3] = mat[2][3] = mat[3][0] = mat[3][1] = mat[3][2] = 0.0f;
	mat[3][3] = 1.0f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupTransform   [0x10007b20]
//
//	PURPOSE:	Makes the transform of an object from its position, rotation
//				and scale. A rotation value out of range becomes 0 (w: 1).
// ----------------------------------------------------------------------- //

void d3d_SetupTransform(DVector *pPos, float *pRot, DVector *pScale, DMatrix *pMat)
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


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetTextureDirect   [0x10007c60]
//
//	PURPOSE:	Puts a texture on its stage. The first use in a frame moves
//				it to the end of the texture list (most recently used) and
//				counts its memory.
// ----------------------------------------------------------------------- //

void d3d_SetTextureDirect(RTexture *pTexture)
{
	DWORD iStage;
	float fInvWidth, fInvHeight;

	g_pCurTexture[pTexture->m_Stage] = pTexture;

	if(pTexture->m_FrameCode != g_CurFrameCode)
	{
		dl_Remove(&pTexture->m_Link);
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


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetTextureStage   [0x10007d10]
//
//	PURPOSE:	Binds a texture to a stage: its copy for that stage, made
//				(and chained to the others) if there is none yet.
//
//	NEAR: the same size. Ours keeps pCur in ecx and copies it to eax for
//		the call; retail keeps it in eax. Tried: a for loop in the search,
//		the order of the locals.
// ----------------------------------------------------------------------- //

int d3d_SetTextureStage(SharedTexture *pTexture, DWORD iStage)
{
	RTexture *pRenderData, *pCur;

	pRenderData = pTexture->m_pRenderData;

	if(pRenderData && (pCur = d3d_FindStageTexture(pRenderData, iStage)))
	{
		if(pCur == g_pCurTexture[iStage])
			return(TRUE);
	}
	else if(pRenderData)
	{
		pCur = d3d_SetTexture(pTexture, iStage, TRUE);
		if(!pCur)
			return(FALSE);

		pCur->m_pNext = pRenderData->m_pNext;
		pRenderData->m_pNext = pCur;
	}
	else
	{
		pCur = d3d_SetTexture(pTexture, iStage, FALSE);
		if(!pCur)
			return(FALSE);
	}

	d3d_SetTextureDirect(pCur);
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetDetailTextureStage   [KISS 0x1000c6b0] (name ours)
//
//	PURPOSE:	Texture stage 1 multiplies its texture with stage 0.
// ----------------------------------------------------------------------- //

void d3d_SetDetailTextureStage()
{
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_UnsetDetailTextureStage   [KISS 0x1000c6d0] (name ours)
// ----------------------------------------------------------------------- //

void d3d_UnsetDetailTextureStage()
{
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
}
