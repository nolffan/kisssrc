// drawlinesystem.cpp -- line systems.
//
// d3d.ren 0x100277c0 .. 0x10029edf: the set of a visible line system
// (0x100277c0), the draw of the sets (0x10027890) and the draw of one line
// system (0x100279b0). After them: the inline functions that this file uses
// first (0x10029040 to 0x10029edf).
//
// KISS: a line has four points, and it can have a sprite. LithTech 1.0
// draws a line only as a line.

// Includes...

#include <windows.h>
#include <stdio.h>
#include "r_types.h"
#include "visibleset.h"
#include "de_objects.h"
#include "geomroutines.h"
#include "sprite.h"

#define FLAG_SATURATE			(1<<4)		// KISS
#define FLAG_REALLYCLOSE		(1<<6)
#include "d3d_state.h"
#include "common_stuff.h"


#include "common_draw.h"
#include "d3d_clip.h"
#include "texbind.h"


// Defines...

#define MAX_LINE_VERTS		60				// (name ours)

// LSLine::m_Unknown_0x00 (names ours)
#define LINEFLAG_TEXTURED	(1<<0)			// a quad with a sprite, not a line
#define LINEFLAG_BEAM		(1<<1)			// the quad turns to the camera
#define LINEFLAG_TRIANGLE	(1<<2)			// only the first triangle
#define LINEFLAG_LOCAL		(1<<3)			// in the space of the line system
#define LINEFLAG_JOINED		(1<<4)			// starts at the end of the line before

// LTObject::m_Flags: the sprite of the system is for all the lines.
#define LINESYSFLAG_ONESPRITE	(1<<1)		// (name ours)


// Externs...

void	d3d_UnsetTexture();									// 0x1001c7c0


// Inlines...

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


inline void SetLineUV(ClipVert *pVert, float u, float v)
{
	pVert->m_fU = u;
	pVert->m_fV = v;
}

#define SetLineColor(pVert, pPoint, fAlpha) \
	(pVert)->m_Color[2] = (BYTE)RoundF((pPoint)->r * 255.0f); \
	(pVert)->m_Color[1] = (BYTE)RoundF((pPoint)->g * 255.0f); \
	(pVert)->m_Color[0] = (BYTE)RoundF((pPoint)->b * 255.0f); \
	(pVert)->m_Color[3] = (BYTE)RoundF((pPoint)->a * (fAlpha));

// A corner of the quad of a line. The texture coordinates are in x and y of
// the second vector of the point. These are macros: with inline functions,
// VC6 does not expand all that retail expands.
#define SetLineVert(pVert, pMat, pPos, pPoint, fAlpha) \
	(pVert)->m_fRHW = MatVMul_H(&(pVert)->m_vPos, pMat, pPos); \
	SetLineColor(pVert, pPoint, fAlpha); \
	SetLineUV(pVert, (pPoint)->m_Unknown_0x0c.x, (pPoint)->m_Unknown_0x0c.y);

// Projects vertices to the screen. 0x10029e70. The last parameter is not
// used.
void d3d_ProjectVerts(ClipVert *pVerts, int nVerts, DWORD unused);


// Clips the quad against all the planes. (name ours)
inline BOOL ClipLinePoly(ClipVert **ppVerts, int *pnVerts)
{
	ClipVert *pOut;
	BYTE cNear, cLeft, cTop, cRight, cBottom, cFar, cPlane;

	pOut = (ClipVert*)g_pClipScratch;
	if(!ClipNear(&cNear, ppVerts, pnVerts, &pOut))
		return(FALSE);
	if(!ClipLeft(&cLeft, ppVerts, pnVerts, &pOut))
		return(FALSE);
	if(!ClipTop(&cTop, ppVerts, pnVerts, &pOut))
		return(FALSE);
	if(!ClipRight(&cRight, ppVerts, pnVerts, &pOut))
		return(FALSE);
	if(!ClipBottom(&cBottom, ppVerts, pnVerts, &pOut))
		return(FALSE);
	if(!ClipFar(&cFar, ppVerts, pnVerts, &pOut))
		return(FALSE);
	if(g_ViewParams.m_bClipPlane == 1)
	{
		if(!ClipPlane(&cPlane, ppVerts, pnVerts, &pOut))
			return(FALSE);
	}
	return(TRUE);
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


void d3d_DrawLineSystem(ViewParams *pParams, LTObject *pObject);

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
//	PURPOSE:	Draws all the lines of a line system: a quad with a sprite, or
//				a line.
//
//	NEAR:		the operand order in the matrix products, and the place of the
//				pushes for the DVector constructors. The calls and the inline
//				expansions are the same as retail.
// ----------------------------------------------------------------------- //

void d3d_DrawLineSystem(ViewParams *pParams, LTObject *pObject)
{
	LineSystem *pSystem = (LineSystem*)pObject;
	ClipVert verts[MAX_LINE_VERTS], verts2[MAX_LINE_VERTS];
	ClipVert *pVerts;
	int nVerts;
	DMatrix mSystem, mFull;
	DMatrix *pMat;
	DVector vQuad[4], vEnd[2];
	SpriteEntry *pFrame;
	LSLine *pLine;
	float fAlpha;
	BYTE bFirst;

	if(g_bReallyClose == 1)
	{
		g_ClipFlags |= CPLANE_NEAR;
		pParams->m_NearZ = 0.01f;
	}

	SetupTransform(&pSystem->m_Pos, (float*)&pSystem->m_Rotation, &pSystem->m_Scale, &mSystem);
	MatMul(&mFull, &pParams->m_mWorldToCamera, &mSystem);

	fAlpha = (float)pSystem->m_ColorA;
	bFirst = 1;

	for(pLine=pSystem->m_LineHead.m_pNext; pLine != &pSystem->m_LineHead; )
	{
		if(!(pLine->m_Unknown_0x00 & LINEFLAG_LOCAL))
			pMat = &pParams->m_mWorldToCamera;
		else
			pMat = &mFull;

		if(pLine->m_Unknown_0x00 & LINEFLAG_TEXTURED)
		{
			if(pSystem->m_Flags & LINESYSFLAG_ONESPRITE)
				pFrame = ((SpriteTrackerFields*)&pSystem->m_SpriteTracker)->m_pCurFrame;
			else
				pFrame = ((SpriteTrackerFields*)&pLine->m_SpriteTracker)->m_pCurFrame;

			if(pFrame)
			{
				if(!d3d_SetPolyTexture(pFrame->m_pTex, g_CurTextureStage))
					d3d_DisableStageTexture();
			}
			else
			{
				d3d_DisableStageTexture();
			}

			if(pLine->m_Unknown_0x00 & LINEFLAG_BEAM)
			{
				DVector vHalf0, vHalf1, vMid0, vMid1, vDir, vToCamera, vSide, vSide0, vSide1;
				float fLen0, fLen1;

				vHalf0 = (pLine->m_Points[1].m_Pos - pLine->m_Points[0].m_Pos) * 0.5f;
				vHalf1 = (pLine->m_Points[3].m_Pos - pLine->m_Points[2].m_Pos) * 0.5f;
				fLen0 = VEC_MAG(vHalf0);
				fLen1 = VEC_MAG(vHalf1);
				vMid0 = pLine->m_Points[0].m_Pos + vHalf0;
				vMid1 = pLine->m_Points[2].m_Pos + vHalf1;
				vDir = vMid1 - vMid0;
				vToCamera = g_pSceneDesc->m_Pos - vMid0;
				VEC_CROSS(vSide, vDir, vToCamera);
				vSide.Norm();
				vSide0 = vSide * fLen0;
				vSide1 = vSide * fLen1;

				if((pLine->m_Unknown_0x00 & LINEFLAG_JOINED) && !bFirst)
				{
					vQuad[0] = vEnd[0];
					vQuad[1] = vEnd[1];
				}
				else
				{
					vQuad[0] = vMid0 + vSide0;
					vQuad[1] = vMid0 - vSide0;
				}
				vQuad[2] = vMid1 + vSide1;
				vQuad[3] = vMid1 - vSide1;
			}
			else
			{
				if((pLine->m_Unknown_0x00 & LINEFLAG_JOINED) && !bFirst)
				{
					vQuad[0] = vEnd[0];
					vQuad[1] = vEnd[1];
				}
				else
				{
					vQuad[0] = pLine->m_Points[0].m_Pos;
					vQuad[1] = pLine->m_Points[1].m_Pos;
				}
				vQuad[2] = pLine->m_Points[2].m_Pos;
				vQuad[3] = pLine->m_Points[3].m_Pos;
			}

			SetLineVert(&verts[0], pMat, &vQuad[0], &pLine->m_Points[0], fAlpha);
			SetLineVert(&verts[1], pMat, &vQuad[1], &pLine->m_Points[1], fAlpha);
			SetLineVert(&verts[2], pMat, &vQuad[3], &pLine->m_Points[3], fAlpha);
			pVerts = verts;
			nVerts = 3;
			if(ClipLinePoly(&pVerts, &nVerts))
			{
				d3d_ProjectVerts(pVerts, nVerts, 0);
				g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
					D3DDP_DONOTCLIP | D3DDP_DONOTLIGHT | D3DDP_DONOTUPDATEEXTENTS);
			}

			if(!(pLine->m_Unknown_0x00 & LINEFLAG_TRIANGLE))
			{
				SetLineVert(&verts2[0], pMat, &vQuad[3], &pLine->m_Points[3], fAlpha);
				SetLineVert(&verts2[1], pMat, &vQuad[2], &pLine->m_Points[2], fAlpha);
				SetLineVert(&verts2[2], pMat, &vQuad[0], &pLine->m_Points[0], fAlpha);
				pVerts = verts2;
				nVerts = 3;
				if(ClipLinePoly(&pVerts, &nVerts))
				{
					d3d_ProjectVerts(pVerts, nVerts, 0);
					g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
						D3DDP_DONOTCLIP | D3DDP_DONOTLIGHT | D3DDP_DONOTUPDATEEXTENTS);
				}
			}
		}
		else
		{
			d3d_UnsetTexture();

			verts[0].m_fRHW = MatVMul_H(&verts[0].m_vPos, pMat, &pLine->m_Points[0].m_Pos);
			SetLineColor(&verts[0], &pLine->m_Points[0], fAlpha);
			verts[1].m_fRHW = MatVMul_H(&verts[1].m_vPos, pMat, &pLine->m_Points[1].m_Pos);
			SetLineColor(&verts[1], &pLine->m_Points[1], fAlpha);

			if(d3d_ClipLine(verts, 0x3f))
			{
				d3d_ProjectVerts(verts, 2, 0);
				g_pD3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_TLVERTEX, verts, 2,
					D3DDP_DONOTCLIP | D3DDP_DONOTLIGHT | D3DDP_DONOTUPDATEEXTENTS);
			}
		}

		pLine = pLine->m_pNext;
		if(pLine->m_Unknown_0x00 & LINEFLAG_JOINED)
		{
			vEnd[0] = vQuad[2];
			vEnd[1] = vQuad[3];
			bFirst = 0;
		}
	}
}


// Projects vertices to the screen. 0x10029e70 (name ours). The last parameter
// is not used.
void d3d_ProjectVerts(ClipVert *pVerts, int nVerts, DWORD unused)
{
	while(nVerts)
	{
		nVerts--;
		d3d_ProjectVert(pVerts, &g_ViewParams);
		pVerts++;
	}
}
