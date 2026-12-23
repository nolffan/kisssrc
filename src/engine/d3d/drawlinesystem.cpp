// drawlinesystem.cpp -- line systems.
//
// d3d.ren 0x1001b120 .. 0x1001cc50: 8 functions, 6960 bytes.
//
// Line systems: the module functions (the module table type 8:
// 0x1001b2b0, 0x1001b2c0), the queue draw 0x1001b330 and the draw of one
// line system 0x1001b430 (transform, clip, project, draw as a line list).
// Before them: the vertex projection 0x1001b120, the array constructor
// of TLVertex 0x1001b190 and the clip lerp 0x1001b1a0. After them: the
// SDK's MatVMul_H (0x1001cbb0, out of line).
//
// Evidence: The float pool 0x1004bc80 .. 0x1004bcb3 holds the constants
// of 0x1001b120 (0x1004bca0), 0x1001b430 (0x1004bca8, 0x1004bcac) and
// 0x1001cbb0 (0x1004bcb0). drawlight.cpp's pool (0x1004bc70) and
// drawmodelshadows.cpp's pool (0x1004bcc0) are on each side. Thus this
// file starts at 0x1001b120 (not at 0x1001b2b0) and ends at 0x1001cc50
// (not at 0x1001cbb0): SPLIT.md gave 0x1001b120 .. 0x1001b2b0 to
// drawlight.cpp and 0x1001cbb0 to drawmodelshadows.cpp. The queue head
// .bss 0x10046680 is used only here. 0x1001b430 has no stack entry: it
// is static (its caller gives the line system in eax).
//
// The file is compiled with /Ot (or /O2): with /O1 alone, icl gives
// argument pushes where retail stores to the stack (see SPLIT.md).
//
// Related source: PH drawlight.cpp (d3d_DrawLineSystem), PH d3d_clip.h
//
// Functions (retail address, size, name):
//   0x1001b120   112  d3d_ProjectTLVert
//   0x1001b190    16  TLVertex array constructor (icl, COMDAT)
//   0x1001b1a0   272  LerpClipVert (inline, out of line)
//   0x1001b2b0    16  d3d_LineSystemPreFrame (module table type 8)
//   0x1001b2c0   112  d3d_ProcessLineSystem (module table type 8)
//   0x1001b330   256  d3d_DrawLineSystems
//   0x1001b430  6016  d3d_DrawLineSystem (static)
//   0x1001cbb0   160  MatVMul_H (the SDK's matrix_ops.h, out of line)

//
// Compiler flags: /Qip /Ot (per-file flags in d3d.dsp). The status of
// each function is in its ROUTINE comment (NEAR), or it is identical.

// Includes...

#include "r_types.h"
#include "visibleset.h"

#define FLAG_SATURATE			(1<<4)		// KISS
#define FLAG_REALLYCLOSE		(1<<6)
#include "d3d_state.h"
#include "common_stuff.h"


#include "common_draw.h"

// The engine types (src/engine/inc/de_objects.h), as the renderer uses
// them.


// StdLith struct_bank.h.


// A link of an object queue (0x10 bytes, from g_ObjectLinkBank).

extern StructBank	g_ObjectLinkBank;			// 0x10045a98 (common_init.cpp (?))

// The SDK's matrix_ops.h: MatMul is 0x100093b0 (d3d_matrix.cpp), and
// MatVMul_H is not inlined in d3d_DrawLineSystem (0x1001cbb0 is its copy).

// 0x10007b20 (drawpsys_tri.cpp): the transform of an object. pRot is a DRotation.
void	d3d_SetupTransform(DVector *pPos, float *pRot, DVector *pScale, DMatrix *pMat);


// Defines...

#define MAX_LINESYSTEM_VERTS	2


// Structures...

// A transformed and lit vertex (D3DFVF_TLVERTEX, 0x20 bytes). It has a
// constructor: icl makes an array constructor for it (0x1001b190).
struct TLVertex
{
	TLVertex() {}

	DVector		m_Vec;				// +0x00
	float		rhw;				// +0x0c
	BYTE		m_Color[4];			// +0x10 (b, g, r, a)
	DWORD		m_Specular;			// +0x14
	float		tu, tv;				// +0x18
};


// Globals...

DLink		g_LineSystemQueue;					// 0x10046680


// Inlines...

// Rounds to the nearest integer in the FPU's mode.
inline long RoundFloatToLong(float f)
{
	long nVal;

	__asm
	{
		fld f
		fistp nVal
	}

	return nVal;
}

// ----------------------------------------------------------------------- //
//	ROUTINE:	LerpClipVert   [0x1001b1a0] (out of line)
//
//	PURPOSE:	Interpolates the texture coordinates and the color of a
//				clipped vertex.
// ----------------------------------------------------------------------- //

inline long d3d_RoundFloatToLong(float val)
{
	long ret;

	__asm
	{
		fld		val
		fistp	ret
	}

	return(ret);
}

inline void LerpClipVert(TLVertex *pA, TLVertex *pB, TLVertex *pDest, float t)
{
	pDest->tu = (pB->tu - pA->tu) * t + pA->tu;
	pDest->tv = (pB->tv - pA->tv) * t + pA->tv;
	{
		DWORD a = pA->m_Color[2], b = pB->m_Color[2];
		pDest->m_Color[2] = d3d_RoundFloatToLong(a + (int)(b - a) * t);
	}
	{
		DWORD a = pA->m_Color[1], b = pB->m_Color[1];
		pDest->m_Color[1] = d3d_RoundFloatToLong(a + (int)(b - a) * t);
	}
	{
		DWORD a = pA->m_Color[0], b = pB->m_Color[0];
		pDest->m_Color[0] = d3d_RoundFloatToLong(a + (int)(b - a) * t);
	}
	{
		DWORD a = pA->m_Color[3], b = pB->m_Color[3];
		pDest->m_Color[3] = d3d_RoundFloatToLong(a + (int)(b - a) * t);
	}
}

// Projects a camera space vertex to the screen with g_ViewParams (as
// d3d_ProjectTLVert, which retail does not call here).
inline void d3d_ProjectLineVert(TLVertex *pVert)
{
	pVert->rhw = 1.0f / pVert->m_Vec.z;
	pVert->m_Vec.x = (pVert->m_Vec.x*g_ViewParams.m_fProjX + pVert->m_Vec.z*g_ViewParams.m_fProjXZ) * pVert->rhw;
	pVert->m_Vec.y = (pVert->m_Vec.y*g_ViewParams.m_fProjY + pVert->m_Vec.z*g_ViewParams.m_fProjYZ) * pVert->rhw;
	pVert->m_Vec.z = (pVert->m_Vec.z*g_ViewParams.m_fProjZ + g_ViewParams.m_fProjZW) * pVert->rhw;
}

// The planes of the view frustum (camera space, 90 degree planes).
#define CLIP_NEAR		(1<<0)
#define CLIP_FAR		(1<<1)
#define CLIP_LEFT		(1<<2)
#define CLIP_TOP		(1<<3)
#define CLIP_RIGHT		(1<<4)
#define CLIP_BOTTOM		(1<<5)
#define CLIP_ALL		(CLIP_NEAR|CLIP_FAR|CLIP_LEFT|CLIP_TOP|CLIP_RIGHT|CLIP_BOTTOM)

// Clips a line (two vertices in camera space) against the planes in
// flags (the same clipper as drawmodelshadows.cpp 0x1001cd10). Returns
// FALSE if the line is outside.
inline BOOL d3d_ClipLine(TLVertex *pVerts, DWORD flags)
{
	float t;

	if(flags & CLIP_NEAR)
	{
		if(g_ViewParams.m_NearZ <= pVerts[0].m_Vec.z)
		{
			if(g_ViewParams.m_NearZ > pVerts[1].m_Vec.z)
			{
				t = (g_ViewParams.m_NearZ - pVerts[0].m_Vec.z) / (pVerts[1].m_Vec.z - pVerts[0].m_Vec.z);
				pVerts[1].m_Vec.y = (pVerts[1].m_Vec.y - pVerts[0].m_Vec.y) * t + pVerts[0].m_Vec.y;
				pVerts[1].m_Vec.x = (pVerts[1].m_Vec.x - pVerts[0].m_Vec.x) * t + pVerts[0].m_Vec.x;
				pVerts[1].m_Vec.z = g_ViewParams.m_NearZ;
				LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[1], t);
			}
		}
		else
		{
			if(g_ViewParams.m_NearZ > pVerts[1].m_Vec.z)
				return(FALSE);

			t = (g_ViewParams.m_NearZ - pVerts[0].m_Vec.z) / (pVerts[1].m_Vec.z - pVerts[0].m_Vec.z);
			pVerts[0].m_Vec.y = (pVerts[1].m_Vec.y - pVerts[0].m_Vec.y) * t + pVerts[0].m_Vec.y;
			pVerts[0].m_Vec.x = (pVerts[1].m_Vec.x - pVerts[0].m_Vec.x) * t + pVerts[0].m_Vec.x;
			pVerts[0].m_Vec.z = g_ViewParams.m_NearZ;
			LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[0], t);
		}
	}

	if(flags & CLIP_LEFT)
	{
		if(-pVerts[0].m_Vec.z < pVerts[0].m_Vec.x)
		{
			if(-pVerts[1].m_Vec.z >= pVerts[1].m_Vec.x)
			{
				t = -(pVerts[0].m_Vec.z + pVerts[0].m_Vec.x) / (pVerts[1].m_Vec.x - pVerts[0].m_Vec.x + pVerts[1].m_Vec.z - pVerts[0].m_Vec.z);
				pVerts[1].m_Vec.z = (pVerts[1].m_Vec.z - pVerts[0].m_Vec.z) * t + pVerts[0].m_Vec.z;
				pVerts[1].m_Vec.x = -pVerts[1].m_Vec.z;
				pVerts[1].m_Vec.y = (pVerts[1].m_Vec.y - pVerts[0].m_Vec.y) * t + pVerts[0].m_Vec.y;
				LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[1], t);
			}
		}
		else
		{
			if(-pVerts[1].m_Vec.z >= pVerts[1].m_Vec.x)
				return(FALSE);

			t = -(pVerts[0].m_Vec.z + pVerts[0].m_Vec.x) / (pVerts[1].m_Vec.x - pVerts[0].m_Vec.x + pVerts[1].m_Vec.z - pVerts[0].m_Vec.z);
			pVerts[0].m_Vec.z = (pVerts[1].m_Vec.z - pVerts[0].m_Vec.z) * t + pVerts[0].m_Vec.z;
			pVerts[0].m_Vec.x = -pVerts[0].m_Vec.z;
			pVerts[0].m_Vec.y = (pVerts[1].m_Vec.y - pVerts[0].m_Vec.y) * t + pVerts[0].m_Vec.y;
			LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[0], t);
		}
	}

	if(flags & CLIP_TOP)
	{
		if(pVerts[0].m_Vec.z > pVerts[0].m_Vec.y)
		{
			if(pVerts[1].m_Vec.z <= pVerts[1].m_Vec.y)
			{
				t = -(pVerts[0].m_Vec.y - pVerts[0].m_Vec.z) / (pVerts[1].m_Vec.y - pVerts[0].m_Vec.y - pVerts[1].m_Vec.z + pVerts[0].m_Vec.z);
				pVerts[1].m_Vec.y = pVerts[1].m_Vec.z = (pVerts[1].m_Vec.z - pVerts[0].m_Vec.z) * t + pVerts[0].m_Vec.z;
				pVerts[1].m_Vec.x = (pVerts[1].m_Vec.x - pVerts[0].m_Vec.x) * t + pVerts[0].m_Vec.x;
				LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[1], t);
			}
		}
		else
		{
			if(pVerts[1].m_Vec.z <= pVerts[1].m_Vec.y)
				return(FALSE);

			t = -(pVerts[0].m_Vec.y - pVerts[0].m_Vec.z) / (pVerts[1].m_Vec.y - pVerts[0].m_Vec.y - pVerts[1].m_Vec.z + pVerts[0].m_Vec.z);
			pVerts[0].m_Vec.y = pVerts[0].m_Vec.z = (pVerts[1].m_Vec.z - pVerts[0].m_Vec.z) * t + pVerts[0].m_Vec.z;
			pVerts[0].m_Vec.x = (pVerts[1].m_Vec.x - pVerts[0].m_Vec.x) * t + pVerts[0].m_Vec.x;
			LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[0], t);
		}
	}

	if(flags & CLIP_RIGHT)
	{
		if(pVerts[0].m_Vec.z > pVerts[0].m_Vec.x)
		{
			if(pVerts[1].m_Vec.z <= pVerts[1].m_Vec.x)
			{
				t = -(pVerts[0].m_Vec.x - pVerts[0].m_Vec.z) / (pVerts[1].m_Vec.x - pVerts[0].m_Vec.x - pVerts[1].m_Vec.z + pVerts[0].m_Vec.z);
				pVerts[1].m_Vec.x = pVerts[1].m_Vec.z = (pVerts[1].m_Vec.z - pVerts[0].m_Vec.z) * t + pVerts[0].m_Vec.z;
				pVerts[1].m_Vec.y = (pVerts[1].m_Vec.y - pVerts[0].m_Vec.y) * t + pVerts[0].m_Vec.y;
				LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[1], t);
			}
		}
		else
		{
			if(pVerts[1].m_Vec.z <= pVerts[1].m_Vec.x)
				return(FALSE);

			t = -(pVerts[0].m_Vec.x - pVerts[0].m_Vec.z) / (pVerts[1].m_Vec.x - pVerts[0].m_Vec.x - pVerts[1].m_Vec.z + pVerts[0].m_Vec.z);
			pVerts[0].m_Vec.x = pVerts[0].m_Vec.z = (pVerts[1].m_Vec.z - pVerts[0].m_Vec.z) * t + pVerts[0].m_Vec.z;
			pVerts[0].m_Vec.y = (pVerts[1].m_Vec.y - pVerts[0].m_Vec.y) * t + pVerts[0].m_Vec.y;
			LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[0], t);
		}
	}

	if(flags & CLIP_BOTTOM)
	{
		if(-pVerts[0].m_Vec.z < pVerts[0].m_Vec.y)
		{
			if(-pVerts[1].m_Vec.z >= pVerts[1].m_Vec.y)
			{
				t = -(pVerts[0].m_Vec.z + pVerts[0].m_Vec.y) / (pVerts[1].m_Vec.y - pVerts[0].m_Vec.y + pVerts[1].m_Vec.z - pVerts[0].m_Vec.z);
				pVerts[1].m_Vec.z = (pVerts[1].m_Vec.z - pVerts[0].m_Vec.z) * t + pVerts[0].m_Vec.z;
				pVerts[1].m_Vec.y = -pVerts[1].m_Vec.z;
				pVerts[1].m_Vec.x = (pVerts[1].m_Vec.x - pVerts[0].m_Vec.x) * t + pVerts[0].m_Vec.x;
				LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[1], t);
			}
		}
		else
		{
			if(-pVerts[1].m_Vec.z >= pVerts[1].m_Vec.y)
				return(FALSE);

			t = -(pVerts[0].m_Vec.z + pVerts[0].m_Vec.y) / (pVerts[1].m_Vec.y - pVerts[0].m_Vec.y + pVerts[1].m_Vec.z - pVerts[0].m_Vec.z);
			pVerts[0].m_Vec.z = (pVerts[1].m_Vec.z - pVerts[0].m_Vec.z) * t + pVerts[0].m_Vec.z;
			pVerts[0].m_Vec.y = -pVerts[0].m_Vec.z;
			pVerts[0].m_Vec.x = (pVerts[1].m_Vec.x - pVerts[0].m_Vec.x) * t + pVerts[0].m_Vec.x;
			LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[0], t);
		}
	}

	if(flags & CLIP_FAR)
	{
		if(g_ViewParams.m_FarZ2 >= pVerts[0].m_Vec.z)
		{
			if(g_ViewParams.m_FarZ2 < pVerts[1].m_Vec.z)
			{
				t = (g_ViewParams.m_FarZ2 - pVerts[0].m_Vec.z) / (pVerts[1].m_Vec.z - pVerts[0].m_Vec.z);
				pVerts[1].m_Vec.y = (pVerts[1].m_Vec.y - pVerts[0].m_Vec.y) * t + pVerts[0].m_Vec.y;
				pVerts[1].m_Vec.x = (pVerts[1].m_Vec.x - pVerts[0].m_Vec.x) * t + pVerts[0].m_Vec.x;
				pVerts[1].m_Vec.z = g_ViewParams.m_FarZ2;
				LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[1], t);
			}
		}
		else
		{
			if(g_ViewParams.m_FarZ2 < pVerts[1].m_Vec.z)
				return(FALSE);

			t = (g_ViewParams.m_FarZ2 - pVerts[0].m_Vec.z) / (pVerts[1].m_Vec.z - pVerts[0].m_Vec.z);
			pVerts[0].m_Vec.y = (pVerts[1].m_Vec.y - pVerts[0].m_Vec.y) * t + pVerts[0].m_Vec.y;
			pVerts[0].m_Vec.x = (pVerts[1].m_Vec.x - pVerts[0].m_Vec.x) * t + pVerts[0].m_Vec.x;
			pVerts[0].m_Vec.z = g_ViewParams.m_FarZ2;
			LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[0], t);
		}
	}

	return(TRUE);
}


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProjectTLVert   [0x1001b120]
//
//	PURPOSE:	Projects a camera space vertex to the screen.
// ----------------------------------------------------------------------- //

void d3d_ProjectTLVert(TLVertex *pVert, ViewParams *pParams)
{
	pVert->rhw = 1.0f / pVert->m_Vec.z;
	pVert->m_Vec.x = (pVert->m_Vec.x*pParams->m_fProjX + pVert->m_Vec.z*pParams->m_fProjXZ) * pVert->rhw;
	pVert->m_Vec.y = (pVert->m_Vec.y*pParams->m_fProjY + pVert->m_Vec.z*pParams->m_fProjYZ) * pVert->rhw;
	pVert->m_Vec.z = (pVert->m_Vec.z*pParams->m_fProjZ + pParams->m_fProjZW) * pVert->rhw;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProcessLineSystem   [0x100277c0]
//
//	PURPOSE:	Puts a visible line system in a set.
// ----------------------------------------------------------------------- //

void d3d_ProcessLineSystem(LTObject *pObject)
{
	if(pObject->m_Flags & FLAG_REALLYCLOSE)
	{
		if(pObject->m_Flags & FLAG_SATURATE)
			d3d_GetVisibleSet()->m_CloseSaturationLineSystems.Add(pObject);
		else
			d3d_GetVisibleSet()->m_CloseLineSystems.Add(pObject);
	}
	else
	{
		if(pObject->m_Flags & FLAG_SATURATE)
			d3d_GetVisibleSet()->m_SaturationLineSystems.Add(pObject);
		else
			d3d_GetVisibleSet()->m_LineSystems.Add(pObject);
	}
}


static void d3d_DrawLineSystem(ViewParams *pParams, LTObject *pObject);

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawLineSystems   [0x10027890]
// ----------------------------------------------------------------------- //

void d3d_DrawLineSystems(DBOOL bSaturate)
{
	BaseObjectSet *pSet;
	VisibleSet *pVisibleSet;

	if(!g_CV_DrawLineSystems)
		return;

	pVisibleSet = d3d_GetVisibleSet();
	if(bSaturate == 1)
		pSet = g_bReallyClose == 1 ? &pVisibleSet->m_CloseSaturationLineSystems : &pVisibleSet->m_SaturationLineSystems;
	else
		pSet = g_bReallyClose == 1 ? &pVisibleSet->m_CloseLineSystems : &pVisibleSet->m_LineSystems;

	if(!pSet->m_nObjects)
		return;

	if(g_pCurTexture[g_CurTextureStage])
	{
		g_pD3DDevice->SetTexture(0, NULL);
		g_pCurTexture[g_CurTextureStage] = NULL;
	}

	if(bSaturate == 1 && g_D3DCaps.m_bSaturate == 1)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
	else
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);

	if(g_CV_FogEnable)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);

	pSet->Draw(&g_ViewParams, d3d_DrawLineSystem);

	if(g_CV_FogEnable)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, TRUE);

	if(bSaturate == 1 && g_D3DCaps.m_bSaturate == 1)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawLineSystem   [0x1001b430]
//
//	PURPOSE:	Draws all the lines of a line system.
//
//	NEAR:		6016 bytes in retail, 5680 here (/Qip /Ot). The clipper is
//				inline (as in retail: only the 5 LerpClipVert calls stay).
//				With the d3d_RoundFloatToLong form of LerpClipVert (which
//				makes LerpClipVert identical) icl puts more of the lerp
//				code inline here; the block form gave 6064 bytes.
//				The float compares load the operands in the opposite
//				order (retail "fld b; fld a; fcom st(1)", here "fld a;
//				fld b; fxch; fcom [b]"), and the color lerps use other
//				registers. No source change that was tried removes this.
// ----------------------------------------------------------------------- //

static void d3d_DrawLineSystem(ViewParams *pParams, LTObject *pObject)
{
	LineSystem *pSystem = (LineSystem*)pObject;
	TLVertex verts[MAX_LINESYSTEM_VERTS];
	DMatrix mSystem, mFull;
	LSLine *pLine;
	float alphaScale;

	d3d_SetupTransform(&pSystem->m_Pos, (float*)&pSystem->m_Rotation, &pSystem->m_Scale, &mSystem);
	MatMul(&mFull, &g_ViewParams.m_mWorldToCamera, &mSystem);

	alphaScale = (float)pSystem->m_ColorA;

	for(pLine=pSystem->m_LineHead.m_pNext; pLine != &pSystem->m_LineHead; pLine=pLine->m_pNext)
	{
		verts[0].rhw = MatVMul_H(&verts[0].m_Vec, &mFull, &pLine->m_Points[0].m_Pos);
		verts[0].m_Color[2] = (BYTE)RoundFloatToLong(pLine->m_Points[0].r * 255.0f);
		verts[0].m_Color[1] = (BYTE)RoundFloatToLong(pLine->m_Points[0].g * 255.0f);
		verts[0].m_Color[0] = (BYTE)RoundFloatToLong(pLine->m_Points[0].b * 255.0f);
		verts[0].m_Color[3] = (BYTE)RoundFloatToLong(pLine->m_Points[0].a * alphaScale);

		verts[1].rhw = MatVMul_H(&verts[1].m_Vec, &mFull, &pLine->m_Points[1].m_Pos);
		verts[1].m_Color[2] = (BYTE)RoundFloatToLong(pLine->m_Points[1].r * 255.0f);
		verts[1].m_Color[1] = (BYTE)RoundFloatToLong(pLine->m_Points[1].g * 255.0f);
		verts[1].m_Color[0] = (BYTE)RoundFloatToLong(pLine->m_Points[1].b * 255.0f);
		verts[1].m_Color[3] = (BYTE)RoundFloatToLong(pLine->m_Points[1].a * alphaScale);

		if(!d3d_ClipLine(verts, CLIP_ALL))
			continue;

		d3d_ProjectLineVert(&verts[0]);
		d3d_ProjectLineVert(&verts[1]);

		g_pD3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_TLVERTEX, verts, 2,
			D3DDP_DONOTCLIP | D3DDP_DONOTLIGHT | D3DDP_DONOTUPDATEEXTENTS);
	}
}
