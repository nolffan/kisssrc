// drawlinesystem.cpp -- line systems.
//
// d3d.ren 0x1001b120 .. 0x1001cc50: 8 functions, 6960 bytes.
//
// Line systems: the module functions (the module table type 8:
// 0x1001b2b0, 0x1001b2c0), the queue draw 0x1001b330 and the draw of one
// line system 0x1001b430 (transform, clip, project, draw as a line list).
// Before them: the vertex projection 0x1001b120, the array constructor
// of ClipVert 0x1001b190 and the clip lerp 0x1001b1a0. After them: the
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
//   0x1001b190    16  ClipVert array constructor (icl, COMDAT)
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
#include "d3d_clip.h"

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

// Globals...

DLink		g_LineSystemQueue;					// 0x10046680


// Inlines...

// Projects a camera space vertex to the screen with g_ViewParams (as
// d3d_ProjectTLVert, which retail does not call here).
inline void d3d_ProjectLineVert(ClipVert *pVert)
{
	pVert->m_fRHW = 1.0f / pVert->m_vPos.z;
	pVert->m_vPos.x = (pVert->m_vPos.x*g_ViewParams.m_fProjX + pVert->m_vPos.z*g_ViewParams.m_fProjXZ) * pVert->m_fRHW;
	pVert->m_vPos.y = (pVert->m_vPos.y*g_ViewParams.m_fProjY + pVert->m_vPos.z*g_ViewParams.m_fProjYZ) * pVert->m_fRHW;
	pVert->m_vPos.z = (pVert->m_vPos.z*g_ViewParams.m_fProjZ + g_ViewParams.m_fProjZW) * pVert->m_fRHW;
}

// Functions...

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
//				With the d3d_RoundF form of LerpClipVert (which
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
	ClipVert verts[MAX_LINESYSTEM_VERTS];
	DMatrix mSystem, mFull;
	LSLine *pLine;
	float alphaScale;

	d3d_SetupTransform(&pSystem->m_Pos, (float*)&pSystem->m_Rotation, &pSystem->m_Scale, &mSystem);
	MatMul(&mFull, &g_ViewParams.m_mWorldToCamera, &mSystem);

	alphaScale = (float)pSystem->m_ColorA;

	for(pLine=pSystem->m_LineHead.m_pNext; pLine != &pSystem->m_LineHead; pLine=pLine->m_pNext)
	{
		verts[0].m_fRHW = MatVMul_H(&verts[0].m_vPos, &mFull, &pLine->m_Points[0].m_Pos);
		verts[0].m_Color[2] = (BYTE)RoundF(pLine->m_Points[0].r * 255.0f);
		verts[0].m_Color[1] = (BYTE)RoundF(pLine->m_Points[0].g * 255.0f);
		verts[0].m_Color[0] = (BYTE)RoundF(pLine->m_Points[0].b * 255.0f);
		verts[0].m_Color[3] = (BYTE)RoundF(pLine->m_Points[0].a * alphaScale);

		verts[1].m_fRHW = MatVMul_H(&verts[1].m_vPos, &mFull, &pLine->m_Points[1].m_Pos);
		verts[1].m_Color[2] = (BYTE)RoundF(pLine->m_Points[1].r * 255.0f);
		verts[1].m_Color[1] = (BYTE)RoundF(pLine->m_Points[1].g * 255.0f);
		verts[1].m_Color[0] = (BYTE)RoundF(pLine->m_Points[1].b * 255.0f);
		verts[1].m_Color[3] = (BYTE)RoundF(pLine->m_Points[1].a * alphaScale);

		if(!d3d_ClipLine(verts, 0x3f))
			continue;

		d3d_ProjectLineVert(&verts[0]);
		d3d_ProjectLineVert(&verts[1]);

		g_pD3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_TLVERTEX, verts, 2,
			D3DDP_DONOTCLIP | D3DDP_DONOTLIGHT | D3DDP_DONOTUPDATEEXTENTS);
	}
}
