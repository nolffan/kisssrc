// drawobjects.cpp -- the object queues and the object module table.
//
// d3d.ren 0x10020a00 .. 0x10020d10: 7 functions, 784 bytes.
//
// The object queues and the object module table (.data 0x100419a0, 11 x 5
// functions by object type): the model queue 0x10020a00, 0x10020bd0,
// 0x10020c10, 0x10020cb0, 0x10020cd0.
//
// Evidence: The functions that index the module table. d3d-vtables.csv
// calls 0x10041a24 a vtable: it is this table.
//
// Related source: PH drawobjects.cpp
//
// Functions (retail address, size, name):
//   0x10020a00   160  d3d_ProcessModel (module table type 1)
//   0x10020aa0   192  d3d_DrawOpaqueModels
//   0x10020b60   112  d3d_DrawTranslucentModels
//   0x10020bd0    64  d3d_TermObjectModules
//   0x10020c10   160  d3d_DrawObjects
//   0x10020cb0    32  d3d_ObjectsPreFrame
//   0x10020cd0    64  d3d_InitObjectModules

//
// Compiler flags: /Ot (per-file flags in d3d.dsp). The status of
// each function is in its ROUTINE comment (NEAR), or it is identical.

// Includes...

#include "r_types.h"
#include "visibleset.h"
#include "common_draw.h"
#include "d3d_state.h"
#include "d3d_clip.h"
#include "texbind.h"
#include "surfsprites.h"


// StdLith struct_bank.h.


// A link of an object queue (0x10 bytes, from g_ObjectLinkBank).

void	d3d_DrawModel(ViewParams *pParams, LTObject *pObject);	// 0x1000f920 (drawmodel.cpp)
void	d3d_InitModels();						// 0x10011560 (drawmodel.cpp)
void	d3d_TermModels();						// 0x100116d0 (drawmodel.cpp)
void	d3d_InitModelLightDirs();				// 0x10011380 (drawmodel.cpp: the model PreFrame)
void	d3d_ProcessWorldModel(LTObject *pObject);	// 0x100305e0 (drawworldmodel.cpp)
void	d3d_ProcessSprite(LTObject *pObject);	// 0x1002fb90 (drawsprite.cpp)
void	d3d_ProcessLight(LTObject *pObject);	// 0x10027410 (drawlight.cpp)
void	d3d_ParticlePreFrame();					// 0x1002bf40 (drawparticles.cpp)
void	d3d_ProcessParticles(LTObject *pObject);	// 0x1002c020 (drawparticles.cpp)
void	d3d_PolyGridModuleInit();				// 0x1002d9c0 (drawpolygrid.cpp)
void	d3d_PolyGridModuleTerm();				// 0x1002d9e0 (drawpolygrid.cpp)
void	d3d_ProcessPolyGrid(LTObject *pObject);	// 0x1002d890 (drawpolygrid.cpp)
void	d3d_ProcessLineSystem(LTObject *pObject);	// 0x100277c0 (drawlinesystem.cpp)

void	d3d_CanvasPreFrame();					// 0x100267e0 (draw_canvas.cpp)
void	d3d_ProcessCanvas(LTObject *pObject);	// 0x100267f0 (draw_canvas.cpp)
void	d3d_DrawSolidCanvases();				// 0x100268d0 (draw_canvas.cpp)
void	d3d_DrawTranslucentCanvases();			// 0x10026980 (draw_canvas.cpp)
struct TLVertex;
void	d3d_ProjectTLVert(TLVertex *pVert, ViewParams *pParams);	// 0x1000db70 (drawlinesystem.cpp)
void	d3d_DrawWorldModels();					// 0x10030aa0 (drawworldmodel.cpp)
void	d3d_DrawPolyGrids();					// 0x1002d8e0 (drawpolygrid.cpp)
void	d3d_SetTranslucentStates();				// 0x1001ade0 (d3d_draw.cpp)
void	d3d_DrawParticleSystems();				// 0x1002c150 (drawparticles.cpp)
void	d3d_DrawTranslucentPolyGrids();			// 0x1002d990 (drawpolygrid.cpp)
void	d3d_DrawLineSystems(DBOOL bSaturate);	// 0x10027890 (drawlinesystem.cpp)
void	d3d_DrawTranslucentWorldModels();		// 0x10030ce0 (drawworldmodel.cpp)
void	d3d_DrawSprites();						// 0x1002fd00 (drawsprite.cpp)
void	d3d_UnsetTranslucentStates(int bZWrite);	// 0x1001ae20 (d3d_draw.cpp)


// Defines...

#define FLAG_REALLYCLOSE	(1<<6)
#define NUM_OBJECTTYPES		11		// KISS (1.0: 10)


// Structures...


// Globals...

void d3d_ProcessModel(LTObject *pObject);

// The pass with the really close objects (their own near plane).
DWORD g_bReallyClose;		// 0x1016672c

static void NullFn()
{
}

// 0x10046048: one entry for each object type.
ObjectHandler g_ObjectHandlers[NUM_OBJECTTYPES] =
{
	// OT_NORMAL
	NULL, NULL, 0, NULL, NULL,
	// OT_MODEL
	d3d_InitModels, d3d_TermModels, 0, d3d_InitModelLightDirs, d3d_ProcessModel,
	// OT_WORLDMODEL
	NULL, NULL, 0, NullFn, d3d_ProcessWorldModel,
	// OT_SPRITE
	NULL, NULL, 0, NullFn, d3d_ProcessSprite,
	// OT_LIGHT
	NULL, NULL, 0, NULL, d3d_ProcessLight,
	// OT_CAMERA
	NULL, NULL, 0, NULL, NULL,
	// OT_PARTICLESYSTEM
	NULL, NULL, 0, d3d_ParticlePreFrame, d3d_ProcessParticles,
	// OT_POLYGRID
	d3d_PolyGridModuleInit, d3d_PolyGridModuleTerm, 0, NullFn, d3d_ProcessPolyGrid,
	// OT_LINESYSTEM
	NULL, NULL, 0, NullFn, d3d_ProcessLineSystem,
	// OT_CONTAINER
	NULL, NULL, 0, NULL, d3d_ProcessWorldModel,
	// OT_CANVAS
	NULL, NULL, 0, d3d_CanvasPreFrame, d3d_ProcessCanvas
};


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProcessModel   [0x1002b6a0]
//
//	PURPOSE:	Puts a visible model in a set.
// ----------------------------------------------------------------------- //

void d3d_ProcessModel(LTObject *pObject)
{
	VisibleSet *pVisibleSet;

	if(!((ModelInstance*)pObject)->m_AnimTracker.m_pModel)
		return;

	pVisibleSet = d3d_GetVisibleSet();
	if(pObject->m_Flags & FLAG_REALLYCLOSE)
	{
		if(pObject->m_ColorA == 255)
			pVisibleSet->m_CloseModels.Add(pObject);
		else
			pVisibleSet->m_CloseTranslucentModels.Add(pObject);
	}
	else
	{
		if(pObject->m_ColorA == 255)
			pVisibleSet->m_SolidModels.Add(pObject);
		else
			pVisibleSet->m_TranslucentModels.Add(pObject);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawSolidModels   [0x1002b7d0]
// ----------------------------------------------------------------------- //

void d3d_DrawSolidModels()
{
	if(!g_CV_DrawModels)
		return;

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);

	if(g_bReallyClose == 1)
		d3d_GetVisibleSet()->m_CloseModels.Draw(&g_ViewParams, d3d_DrawModel);
	else
		d3d_GetVisibleSet()->m_SolidModels.Draw(&g_ViewParams, d3d_DrawModel);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawTranslucentModels   [0x1002b840]
// ----------------------------------------------------------------------- //

void d3d_DrawTranslucentModels()
{
	BaseObjectSet *pSet;
	LTObject **ppObject, *pObject;
	DWORD i;

	if(!g_CV_DrawModels)
		return;

	if(g_bReallyClose == 1)
		pSet = &d3d_GetVisibleSet()->m_CloseTranslucentModels;
	else
		pSet = &d3d_GetVisibleSet()->m_TranslucentModels;

	if(!pSet->m_nObjects)
		return;

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);

	ppObject = pSet->m_pObjects;
	for(i=0; i < pSet->m_nObjects; i++, ppObject++)
	{
		pObject = *ppObject;

		if(!(pObject->m_Flags & FLAG_VISIBLE))
		{
			if(g_ViewParams.m_bDrawHidden && !(pObject->m_Flags & 0x400))
				continue;
		}
		else
		{
			if(g_ViewParams.m_bDrawHidden && (pObject->m_Flags2 & 8))
				continue;
		}

		d3d_DrawModel(&g_ViewParams, pObject);
	}

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_InitObjectModules   [0x1002b920]
// ----------------------------------------------------------------------- //

void d3d_InitObjectModules()
{
	unsigned long i;

	for(i=0; i < NUM_OBJECTTYPES; i++)
	{
		if(g_ObjectHandlers[i].m_ModuleInit)
			g_ObjectHandlers[i].m_ModuleInit();

		g_ObjectHandlers[i].m_bModuleInitted = 1;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TermObjectModules   [0x1002b950]
// ----------------------------------------------------------------------- //

void d3d_TermObjectModules()
{
	unsigned long i;

	for(i=0; i < NUM_OBJECTTYPES; i++)
	{
		if(g_ObjectHandlers[i].m_ModuleTerm && g_ObjectHandlers[i].m_bModuleInitted)
		{
			g_ObjectHandlers[i].m_ModuleTerm();
		}

		g_ObjectHandlers[i].m_bModuleInitted = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ObjectsPreFrame   [0x1002b980]
// ----------------------------------------------------------------------- //

void d3d_ObjectsPreFrame()
{
	int i;

	for(i=0; i < NUM_OBJECTTYPES; i++)
	{
		if(g_ObjectHandlers[i].m_PreFrameFn)
			g_ObjectHandlers[i].m_PreFrameFn();
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawReallyCloseObjects   [0x1002b9a0]
//
//	PURPOSE:	Draws the really close objects, with a new Z buffer in the
//				rectangle of the scene.
// ----------------------------------------------------------------------- //

void d3d_DrawReallyCloseObjects()
{
	D3DRECT rect;

	rect.x1 = g_pSceneDesc->m_Rect.left;
	rect.y1 = g_pSceneDesc->m_Rect.top;
	rect.x2 = g_pSceneDesc->m_Rect.right;
	rect.y2 = g_pSceneDesc->m_Rect.bottom;
	g_pD3DViewport->Clear(1, &rect, D3DCLEAR_ZBUFFER);

	g_bReallyClose = 1;

	d3d_DrawSolidModels();

	g_pStruct->Unused30();
	d3d_DrawSolidCanvases();

	g_pStruct->Unused30();
	d3d_SetTranslucentStates();
	d3d_DrawLineSystems(FALSE);

	g_pStruct->Unused30();
	d3d_DrawLineSystems(TRUE);

	g_pStruct->Unused30();
	d3d_DrawTranslucentModels();

	g_pStruct->Unused30();
	d3d_DrawTranslucentCanvases();

	g_pStruct->Unused30();
	d3d_DrawSprites();
	d3d_UnsetTranslucentStates(1);

	g_bReallyClose = 0;
}


inline void d3d_SetVertUV(ClipVert *pVert, float u, float v)
{
	pVert->m_fU = u;
	pVert->m_fV = v;
}

inline void d3d_CopyVertColor(ClipVert *pDest, ClipVert *pSrc)
{
	pDest->m_Color[2] = pSrc->m_Color[2];
	pDest->m_Color[1] = pSrc->m_Color[1];
	pDest->m_Color[0] = pSrc->m_Color[0];
	pDest->m_Color[3] = pSrc->m_Color[3];
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawSurfSprites   [0x1002ba70]
//
//	PURPOSE:	Draws the surface sprites of the polygons that the frame
//				draws.
//
//	NEAR:		The code has the length of the retail code. Only the order
//				of the loads in two sums of the transform is different.
// ----------------------------------------------------------------------- //

void d3d_DrawSurfSprites()
{
	ClipVert verts[60], *pVerts, *pSrc, *pDest;
	SurfSprite *pSprite;
	int i, j, nVerts;

	for(i=0; i < (int)g_nVisibleSurfSprites; i++)
	{
		pSprite = g_VisibleSurfSprites[i];
		if(!d3d_SetPolyTexture(pSprite->m_pTexture, g_CurTextureStage))
			continue;

		nVerts = pSprite->m_nVerts;
		pSrc = pSprite->m_Verts;
		pDest = verts;
		for(j=nVerts; j > 0; j--)
		{
			pDest->m_fRHW = MatVMul_H(&pDest->m_vPos, &g_ViewParams.m_mWorldToCamera, &pSrc->m_vPos);
			d3d_CopyVertColor(pDest, pSrc);
			d3d_SetVertUV(pDest, pSrc->m_fU, pSrc->m_fV);
			pSrc++;
			pDest++;
		}

		pVerts = verts;
		if(!ClipPoly(0x3f, &pVerts, &nVerts))
			continue;

		pDest = pVerts;
		for(j=nVerts; j; j--)
		{
			d3d_ProjectTLVert((TLVertex*)pDest, &g_ViewParams);
			pDest++;
		}

		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
			D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawObjects   [0x1002bdc0]
//
//	PURPOSE:	Draws the objects of the visible set. The engine function at
//				RenderStruct 0x30 is called between the object types.
// ----------------------------------------------------------------------- //

void d3d_DrawObjects()
{
	d3d_CheckSurfSprites();

	g_pStruct->Unused30();
	d3d_DrawSolidModels();

	g_pStruct->Unused30();
	d3d_DrawWorldModels();

	g_pStruct->Unused30();
	d3d_DrawPolyGrids();

	g_pStruct->Unused30();
	d3d_DrawSolidCanvases();

	g_pStruct->Unused30();
	d3d_SetTranslucentStates();
	d3d_DrawSurfSprites();

	g_pStruct->Unused30();
	d3d_DrawTranslucentModels();

	g_pStruct->Unused30();
	d3d_DrawParticleSystems();

	g_pStruct->Unused30();
	d3d_DrawTranslucentPolyGrids();

	g_pStruct->Unused30();
	d3d_DrawLineSystems(FALSE);

	g_pStruct->Unused30();
	d3d_DrawLineSystems(TRUE);

	g_pStruct->Unused30();
	d3d_DrawTranslucentWorldModels();

	g_pStruct->Unused30();
	d3d_DrawTranslucentCanvases();

	g_pStruct->Unused30();
	d3d_DrawSprites();

	g_pStruct->Unused30();
	d3d_UnsetTranslucentStates(1);

	if(g_CV_ReallyClose && !g_ViewParams.m_bDrawHidden)
		d3d_DrawReallyCloseObjects();
}
