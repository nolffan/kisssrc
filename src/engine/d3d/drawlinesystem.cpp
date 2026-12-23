// drawlinesystem.cpp -- line systems.
//
// A line system is a list of LSLine. In KISS a line is a line between the
// points 0 and 1, or (LINEFLAG_QUAD) a textured quad of its four points.
// The module functions are 0x100277c0 (the visible set), 0x10027890 (the
// draw of a set) and 0x100279b0 (one line system).
//
// Functions (retail address, name):
//   0x100277c0  d3d_ProcessLineSystem
//   0x10027890  d3d_DrawLineSystems
//   0x100279b0  d3d_DrawLineSystem (static)
//   0x10029040  d3d_ClipLine (inline, out of line)
//   0x10029dc0  MatVMul_H (inline, out of line)
//   0x10029e40  DVector::Mag (inline, out of line)
//   0x10029e70  d3d_ProjectVerts (inline, out of line)

// Includes...

#include "r_types.h"
#include "visibleset.h"

#define FLAG_SATURATE			(1<<4)		// KISS
#define FLAG_REALLYCLOSE		(1<<6)
#include "d3d_state.h"
#include "common_stuff.h"


#include "common_draw.h"
#include "d3d_clip.h"
#include "objtransform.h"
#include "texbind.h"

// The engine types (src/engine/inc/de_objects.h), as the renderer uses
// them.


// StdLith struct_bank.h.


// A link of an object queue (0x10 bytes, from g_ObjectLinkBank).

extern StructBank	g_ObjectLinkBank;			// 0x10045a98 (common_init.cpp (?))

// The SDK's matrix_ops.h: MatMul is 0x100093b0 (d3d_matrix.cpp), and
// MatVMul_H is not inlined in d3d_DrawLineSystem (0x1001cbb0 is its copy).

void	d3d_UnsetTexture();						// 0x1001c7c0 (d3d_draw.cpp)


// Defines...

#define MAX_LINE_VERTS			60

// The flags of a line (LSLine +0x00). The names are ours.
#define LINEFLAG_QUAD			(1<<0)	// a textured quad, not a line
#define LINEFLAG_FACECAMERA		(1<<1)	// turn the quad to the camera
#define LINEFLAG_TRIANGLE		(1<<2)	// draw only the first triangle
#define LINEFLAG_OBJECTSPACE	(1<<3)	// use the transform of the object
#define LINEFLAG_CONNECT		(1<<4)	// start at the end of the last quad

#define SYSFLAG_ONETEXTURE		(1<<1)	// all the lines use the sprite of the system


// Structures...

// The fields of a SpriteTracker that the renderer uses (0x14 bytes).
struct LineSpriteTracker
{
	DWORD			m_Unknown_0x0[2];	// +0x00
	SharedTexture	**m_ppFrame;		// +0x08 the frame; its first field is the texture
	DWORD			m_Unknown_0xc[2];	// +0x0c
};


// Globals...

DLink		g_LineSystemQueue;					// 0x10046680


// Inlines...

// Projects vertices to the screen. 0x10029e70. Retail does not use the
// third parameter. NEAR: the order of the two products of x.
inline void d3d_ProjectVerts(ClipVert *pVerts, int nVerts, DWORD unused)
{
	while(nVerts)
	{
		pVerts->m_fRHW = 1.0f / pVerts->m_vPos.z;
		pVerts->m_vPos.x = (pVerts->m_vPos.z*g_ViewParams.m_fProjXZ + pVerts->m_vPos.x*g_ViewParams.m_fProjX) * pVerts->m_fRHW;
		pVerts->m_vPos.y = (pVerts->m_vPos.y*g_ViewParams.m_fProjY + pVerts->m_vPos.z*g_ViewParams.m_fProjYZ) * pVerts->m_fRHW;
		pVerts->m_vPos.z = (pVerts->m_vPos.z*g_ViewParams.m_fProjZ + g_ViewParams.m_fProjZW) * pVerts->m_fRHW;
		pVerts++;
		nVerts--;
	}
}

// The texture coordinates of a vertex.
inline void d3d_SetVertUV(ClipVert *pVert, float u, float v)
{
	pVert->m_fU = u;
	pVert->m_fV = v;
}

#define LINE_DRAWFLAGS	(D3DDP_DONOTCLIP | D3DDP_DONOTLIGHT | D3DDP_DONOTUPDATEEXTENTS)

// Clips a triangle and draws it.
inline void d3d_DrawLineTri(ClipVert *pTri)
{
	ClipVert *pVerts, *pOut;
	BYTE cNear, cLeft, cTop, cRight, cBottom, cFar, cPlane;
	int nVerts;

	pOut = g_pClipScratch;
	pVerts = pTri;
	nVerts = 3;
	if(!ClipNear(&cNear, &pVerts, &nVerts, &pOut))
		return;
	if(!ClipLeft(&cLeft, &pVerts, &nVerts, &pOut))
		return;
	if(!ClipTop(&cTop, &pVerts, &nVerts, &pOut))
		return;
	if(!ClipRight(&cRight, &pVerts, &nVerts, &pOut))
		return;
	if(!ClipBottom(&cBottom, &pVerts, &nVerts, &pOut))
		return;
	if(!ClipFar(&cFar, &pVerts, &nVerts, &pOut))
		return;
	if(g_ViewParams.m_bClipPlane == 1)
	{
		if(!ClipPlane(&cPlane, &pVerts, &nVerts, &pOut))
			return;
	}

	d3d_ProjectVerts(pVerts, nVerts, 0);
	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts, LINE_DRAWFLAGS);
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
//	ROUTINE:	d3d_DrawLineSystem   [0x100279b0]
//
//	PURPOSE:	Draws all the lines of a line system.
//
//	NEAR:		the same steps and calls as retail. Retail also expands the
//				last two MatVMul_H of the second triangle (here they are
//				calls). The operand order of MatMul and MatVMul_H, and some
//				registers, are different.
// ----------------------------------------------------------------------- //

static void d3d_DrawLineSystem(ViewParams *pParams, LTObject *pObject)
{
	LineSystem *pSystem = (LineSystem*)pObject;
	DMatrix mSystem, mFull, *pMat;
	DVector vQuad[4], vLast[2];
	ClipVert verts[MAX_LINE_VERTS];
	LSLine *pLine;
	float alphaScale;
	bool bFirst;

	if(g_bReallyClose == 1)
	{
		g_ClipFlags |= 1;
		pParams->m_NearZ = 0.01f;
	}

	d3d_SetupTransform(&pSystem->m_Pos, (float*)&pSystem->m_Rotation, &pSystem->m_Scale, &mSystem);
	MatMul(&mFull, &pParams->m_mWorldToCamera, &mSystem);

	alphaScale = (float)pSystem->m_ColorA;
	bFirst = true;

	for(pLine=pSystem->m_LineHead.m_pNext; pLine != &pSystem->m_LineHead; )
	{
		pMat = &pParams->m_mWorldToCamera;
		if(pLine->m_Unknown_0x00 & LINEFLAG_OBJECTSPACE)
			pMat = &mFull;

		if(pLine->m_Unknown_0x00 & LINEFLAG_QUAD)
		{
			ClipVert verts2[MAX_LINE_VERTS];
			SharedTexture **ppFrame;

			if(pSystem->m_Flags & SYSFLAG_ONETEXTURE)
				ppFrame = ((LineSpriteTracker*)&pSystem->m_SpriteTracker)->m_ppFrame;
			else
				ppFrame = ((LineSpriteTracker*)&pLine->m_SpriteTracker)->m_ppFrame;

			if(ppFrame)
			{
				if(!d3d_SetPolyTexture(*ppFrame, g_CurTextureStage))
					d3d_DisableStageTexture();
			}
			else
				d3d_DisableStageTexture();

			if(pLine->m_Unknown_0x00 & LINEFLAG_FACECAMERA)
			{
				DVector vHalf0, vHalf1, vCenter0, vCenter1, vDir, vView, vWide, vWide0, vWide1;
				float radius0, radius1;

				vHalf0 = (pLine->m_Points[1].m_Pos - pLine->m_Points[0].m_Pos) * 0.5f;
				vHalf1 = (pLine->m_Points[3].m_Pos - pLine->m_Points[2].m_Pos) * 0.5f;
				radius0 = vHalf0.Mag();
				radius1 = vHalf1.Mag();
				vCenter0 = pLine->m_Points[0].m_Pos + vHalf0;
				vCenter1 = pLine->m_Points[2].m_Pos + vHalf1;

				vDir = vCenter1 - vCenter0;
				vView = g_pSceneDesc->m_Pos - vCenter0;
				VEC_CROSS(vWide, vView, vDir);	// vDir x vView
				vWide.Norm();

				vWide0 = vWide * radius0;
				vWide1 = vWide * radius1;

				if((pLine->m_Unknown_0x00 & LINEFLAG_CONNECT) && !bFirst)
				{
					vQuad[0] = vLast[0];
					vQuad[1] = vLast[1];
				}
				else
				{
					vQuad[0] = vCenter0 + vWide0;
					vQuad[1] = vCenter0 - vWide0;
				}

				vQuad[2] = vCenter1 + vWide1;
				vQuad[3] = vCenter1 - vWide1;
			}
			else
			{
				if((pLine->m_Unknown_0x00 & LINEFLAG_CONNECT) && !bFirst)
				{
					vQuad[0] = vLast[0];
					vQuad[1] = vLast[1];
				}
				else
				{
					vQuad[0] = pLine->m_Points[0].m_Pos;
					vQuad[1] = pLine->m_Points[1].m_Pos;
				}

				vQuad[2] = pLine->m_Points[2].m_Pos;
				vQuad[3] = pLine->m_Points[3].m_Pos;
			}

			verts[0].m_fRHW = MatVMul_H(&verts[0].m_vPos, pMat, &vQuad[0]);
			verts[0].m_Color[2] = (BYTE)RoundF(pLine->m_Points[0].r * 255.0f);
			verts[0].m_Color[1] = (BYTE)RoundF(pLine->m_Points[0].g * 255.0f);
			verts[0].m_Color[0] = (BYTE)RoundF(pLine->m_Points[0].b * 255.0f);
			verts[0].m_Color[3] = (BYTE)RoundF(pLine->m_Points[0].a * alphaScale);
			d3d_SetVertUV(&verts[0], pLine->m_Points[0].m_Unknown_0x0c.x, pLine->m_Points[0].m_Unknown_0x0c.y);

			verts[1].m_fRHW = MatVMul_H(&verts[1].m_vPos, pMat, &vQuad[1]);
			verts[1].m_Color[2] = (BYTE)RoundF(pLine->m_Points[1].r * 255.0f);
			verts[1].m_Color[1] = (BYTE)RoundF(pLine->m_Points[1].g * 255.0f);
			verts[1].m_Color[0] = (BYTE)RoundF(pLine->m_Points[1].b * 255.0f);
			verts[1].m_Color[3] = (BYTE)RoundF(pLine->m_Points[1].a * alphaScale);
			d3d_SetVertUV(&verts[1], pLine->m_Points[1].m_Unknown_0x0c.x, pLine->m_Points[1].m_Unknown_0x0c.y);

			verts[2].m_fRHW = MatVMul_H(&verts[2].m_vPos, pMat, &vQuad[3]);
			verts[2].m_Color[2] = (BYTE)RoundF(pLine->m_Points[3].r * 255.0f);
			verts[2].m_Color[1] = (BYTE)RoundF(pLine->m_Points[3].g * 255.0f);
			verts[2].m_Color[0] = (BYTE)RoundF(pLine->m_Points[3].b * 255.0f);
			verts[2].m_Color[3] = (BYTE)RoundF(pLine->m_Points[3].a * alphaScale);
			d3d_SetVertUV(&verts[2], pLine->m_Points[3].m_Unknown_0x0c.x, pLine->m_Points[3].m_Unknown_0x0c.y);


			d3d_DrawLineTri(verts);

			if(!(pLine->m_Unknown_0x00 & LINEFLAG_TRIANGLE))
			{
				verts2[0].m_fRHW = MatVMul_H(&verts2[0].m_vPos, pMat, &vQuad[3]);
				verts2[0].m_Color[2] = (BYTE)RoundF(pLine->m_Points[3].r * 255.0f);
				verts2[0].m_Color[1] = (BYTE)RoundF(pLine->m_Points[3].g * 255.0f);
				verts2[0].m_Color[0] = (BYTE)RoundF(pLine->m_Points[3].b * 255.0f);
				verts2[0].m_Color[3] = (BYTE)RoundF(pLine->m_Points[3].a * alphaScale);
				d3d_SetVertUV(&verts2[0], pLine->m_Points[3].m_Unknown_0x0c.x, pLine->m_Points[3].m_Unknown_0x0c.y);

				verts2[1].m_fRHW = MatVMul_H(&verts2[1].m_vPos, pMat, &vQuad[2]);
				verts2[1].m_Color[2] = (BYTE)RoundF(pLine->m_Points[2].r * 255.0f);
				verts2[1].m_Color[1] = (BYTE)RoundF(pLine->m_Points[2].g * 255.0f);
				verts2[1].m_Color[0] = (BYTE)RoundF(pLine->m_Points[2].b * 255.0f);
				verts2[1].m_Color[3] = (BYTE)RoundF(pLine->m_Points[2].a * alphaScale);
				d3d_SetVertUV(&verts2[1], pLine->m_Points[2].m_Unknown_0x0c.x, pLine->m_Points[2].m_Unknown_0x0c.y);

				verts2[2].m_fRHW = MatVMul_H(&verts2[2].m_vPos, pMat, &vQuad[0]);
				verts2[2].m_Color[2] = (BYTE)RoundF(pLine->m_Points[0].r * 255.0f);
				verts2[2].m_Color[1] = (BYTE)RoundF(pLine->m_Points[0].g * 255.0f);
				verts2[2].m_Color[0] = (BYTE)RoundF(pLine->m_Points[0].b * 255.0f);
				verts2[2].m_Color[3] = (BYTE)RoundF(pLine->m_Points[0].a * alphaScale);
				d3d_SetVertUV(&verts2[2], pLine->m_Points[0].m_Unknown_0x0c.x, pLine->m_Points[0].m_Unknown_0x0c.y);


				d3d_DrawLineTri(verts2);
			}
		}
		else
		{
			d3d_UnsetTexture();

			verts[0].m_fRHW = MatVMul_H(&verts[0].m_vPos, pMat, &pLine->m_Points[0].m_Pos);
			verts[0].m_Color[2] = (BYTE)RoundF(pLine->m_Points[0].r * 255.0f);
			verts[0].m_Color[1] = (BYTE)RoundF(pLine->m_Points[0].g * 255.0f);
			verts[0].m_Color[0] = (BYTE)RoundF(pLine->m_Points[0].b * 255.0f);
			verts[0].m_Color[3] = (BYTE)RoundF(pLine->m_Points[0].a * alphaScale);

			verts[1].m_fRHW = MatVMul_H(&verts[1].m_vPos, pMat, &pLine->m_Points[1].m_Pos);
			verts[1].m_Color[2] = (BYTE)RoundF(pLine->m_Points[1].r * 255.0f);
			verts[1].m_Color[1] = (BYTE)RoundF(pLine->m_Points[1].g * 255.0f);
			verts[1].m_Color[0] = (BYTE)RoundF(pLine->m_Points[1].b * 255.0f);
			verts[1].m_Color[3] = (BYTE)RoundF(pLine->m_Points[1].a * alphaScale);


			if(d3d_ClipLine(verts, 0x3f))
			{
				d3d_ProjectVerts(verts, 2, 0);
				g_pD3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_TLVERTEX, verts, 2, LINE_DRAWFLAGS);
			}
		}

		// RETAIL BUG: a plain line does not set vQuad. A quad with
		// LINEFLAG_CONNECT after a plain line starts at old points.
		pLine = pLine->m_pNext;
		if(pLine->m_Unknown_0x00 & LINEFLAG_CONNECT)
		{
			vLast[0] = vQuad[2];
			vLast[1] = vQuad[3];
			bFirst = false;
		}
	}
}
