// d3d_draw.cpp -- the world polygon draw, Clear and RenderScene.
//
// d3d.ren 0x100104b0 .. 0x100126a0: 23 functions, 8688 bytes.
//
// The small Direct3D helpers (the clipper, the texture-stage and
// translucency states, the TL vertex pool), the deferred and flat world
// polygons, the ShowFillInfo measure, the draw mode (which function draws
// each kind of world polygon), the light-add polygon, Clear (0x74),
// RenderScene (0x90), and the init and term of the draw banks.
//
// Evidence: Register entries 0x10010904, 0x10010e24, 0x100119c4,
// 0x10011a44 and 0x10011ab8: 0x10010e20 .. 0x10011520 and 0x100119c0 ..
// 0x10011c50 are one TU. The strings of RenderScene come before the new
// pool of 0x100126a0. One .data1 pool (0x1004aa00 .. 0x1004aa6f).
//
// The 5 functions 0x100104b0 .. 0x10010890 were a separate stand-in
// (d3d_common.cpp). They are in this file now: 0x10010890 grows the TL
// vertex pool (.bss 0x10046010, 0x10046018), and these globals are in
// the .bss of this file (0x10045c88 .. 0x1004602f), between the globals
// that only this file uses. The pool of this file is the only pool
// between common_stuff and d3d_skyobjects.
//
// Related source: PH d3d_draw.cpp, d3d_clip.h
//
// Functions (retail address, size, name):
//   0x100104b0   432  d3d_ClipPoly (the inline ClipPoly, not inlined)
//   0x10010660   320  d3d_SetTextureModulate
//   0x100107a0   144  d3d_SetTranslucentStates
//   0x10010830    96  d3d_UnsetTranslucentStates
//   0x10010890   112  d3d_GrowTLVertPool
//   0x10010900    96  d3d_DeferPoly (register entry 0x10010904)
//   0x10010960  1216  d3d_DrawPolyFillInfo (not in the function list)
//   0x10010e20  1424  d3d_DrawPolyFlat (register entry 0x10010e24)
//   0x100113b0    32  d3d_FreeDeferredPolies
//   0x100113d0   256  d3d_SetDrawFunctions (static: eax only)
//   0x100114d0    80  d3d_DisableTexture
//   0x10011520    80  d3d_DrawDeferredPolies
//   0x10011570   960  d3d_DrawLightAddPoly (static: eax only)
//   0x10011930   144  d3d_Clear (RenderStruct 0x74)
//   0x100119c0   128  d3d_SetDrawMode (register entry 0x100119c4)
//   0x10011a40   112  d3d_DrawWorldPolies (register entry 0x10011a44)
//   0x10011ab0   208  d3d_SetD3DMat (register entry 0x10011ab8)
//   0x10011b80   208  d3d_SetTransforms
//   0x10011c50  2400  d3d_RenderScene (RenderStruct 0x90)
//   0x100125b0    80  d3d_TermDraw
//   0x10012600    32  dynamic initializer (g_vLastLightScale)
//   0x10012620   128  d3d_InitDraw


// Includes...

#include "r_types.h"
#include <string.h>
#include "d3d_state.h"


// Types...


// The 32-byte TL vertex (D3DTLVERTEX, FVF 0x1c4) as the clippers see it.
// This file keeps its own copy of ClipVert (clipvert.h has the shared
// one). With clipvert.h (the SDK DVector, which has a constructor)
// d3d_DrawPolyFillInfo and d3d_DrawPolyFlat change. The layout is the
// same.


// The view of the frame (common_draw.cpp). Only the fields that this file
// uses.


// A surface of the world (the parts that this file uses).

#define SURF_DOUBLESIDED	0x80

// A world polygon (the parts that this file uses).

// A polygon that is drawn after the world (0x18 bytes, StructBank).

typedef void (*DrawPolyFn)(WorldPoly *pPoly);


// The scene description (the argument of RenderScene), as this file uses
// it.
#define DRAWMODE_OBJECTLIST		2


// The clip scratch buffer of a frame (0x2580 bytes on the stack).
// d3d_InitFrame keeps its address in g_pClipScratch.

// The queues of the texture pass (drawoverlays.cpp, lmsurfaces.cpp,
// lmworld.cpp) and of the gouraud pass (drawgouraud.cpp).

// The functions of each object type (drawobjects.cpp).
#define NUM_OBJECTTYPES		11		// KISS (1.0: 10)


// A vertex of the sky box (name ours).
struct SkyBoxVert
{
	float			x, y, z;
	float			u, v;
};

// One color of the palette of a texture (?).
struct TexColor
{
	BYTE			m_Unknown;
	BYTE			m_R;					// (?)
	BYTE			m_G;
	BYTE			m_B;
};

struct TexPalette
{
	BYTE			m_Unknown00[0x18];
	TexColor		m_Colors[256];			// 0x18
};


// The engine's texture data (RenderStruct GetTexture returns it), as this
// file uses it.

// RenderStruct GetTexture: the second argument is a pointer (the header
// gives DBOOL).
typedef TextureData* (*GetTextureFn)(void *pTexture, DBOOL *pbFlag);


#define CLEARSCREEN_SCREEN	1
#define CLEARSCREEN_RENDER	2


#include "common_draw.h"
#include "d3d_clip.h"
#include "texbind.h"
#include "portals.h"
#include "visibleset.h"
#include "surfsprites.h"
#include "geomroutines.h"

// common_draw.cpp


void	d3d_FreeWorldBankList();						// 0x1000d130 (common_draw.cpp) (?)
void	d3d_ClearWorldBankList();						// 0x1000d220 (common_draw.cpp) (?)

// drawmodel.cpp
extern "C" float	g_100454ec;					// 0x100454ec (env map scale V)
extern "C" float	g_100454f0;					// 0x100454f0 (env map scale U)
extern "C" float	g_100454f4;					// 0x100454f4 (env map offset V)
extern "C" float	g_100454f8;					// 0x100454f8 (env map offset U)
extern float		g_fWarbleSpeed;				// 0x100453e8 (the warble time)
extern float		g_fWarbleScale;				// 0x100453e4 (its fraction)
void	d3d_RebuildWarbleTable();							// 0x1000c610

// drawobjects.cpp
extern ObjectHandler	g_ObjectHandlers[NUM_OBJECTTYPES];	// 0x100419a0
void	d3d_DrawObjects();								// 0x10020c10
void	d3d_ObjectsPreFrame();							// 0x10020cb0
void	d3d_CanvasPreFrame();							// 0x100267e0 (draw_canvas.cpp)
void	d3d_ProcessLights();							// 0x10027790 (drawlight.cpp)
void	d3d_SetupSkyBox();
void	d3d_DrawSkyBox();
void	d3d_DrawLightmapGroups();						// 0x1000d460 (lmsurfaces.cpp)

BOOL	d3d_CanDrawPortals();							// 0x1001f590 (d3d_init.cpp)
void	d3d_DrawScene(SceneDesc *pDesc);
BOOL	d3d_DrawPolyFlat2(WorldPoly *pPoly, ClipVert **ppVerts, int *pnVerts, DMatrix *pTransform);
BOOL	d3d_DrawWarblePolyFlat(WorldPoly *pPoly, ClipVert **ppVerts, int *pnVerts, DMatrix *pTransform);
void	d3d_DrawWarblePoly(WorldPoly *pPoly);
void	d3d_QueueWarblePoly(WorldPoly *pPoly);
void	d3d_DeferPoly(WorldPoly *pPoly);
void	d3d_DrawPolyFillInfo(WorldPoly *pPoly);

// lightmap.cpp, tagnodes.cpp
void	lm_SetLightSaturate(float saturate);			// 0x1002abb0
void	d3d_DrawWorld(BOOL bDraw);						// 0x10036db0 (tagnodes.cpp)

// The math library.
extern "C" double floor(double x);						// 0x10033a10

void	d3d_InitWorldBanks();							// 0x1000d1d0 (common_draw.cpp) (?)
void	d3d_TermWorldBanks();							// 0x1000d190 (common_draw.cpp)


// The functions that the draw mode selects.
void	d3d_QueueGouraudPoly(WorldPoly *pPoly);			// 0x1001a0c0 (drawgouraud.cpp)
void	d3d_QueueTexturedPoly(WorldPoly *pPoly);		// 0x100217b0 (drawoverlays.cpp) (?)
void	d3d_QueueLightmapPoly(WorldPoly *pPoly);		// 0x1002bc20 (lmsurfaces.cpp) (?)
void	d3d_QueueLMPoly(WorldPoly *pPoly);		// 0x10030640 (drawlightmaps.cpp)

void	d3d_SetLightmapTextureStages();					// 0x10030700 (drawlightmaps.cpp)
void	d3d_ResetTextureStages();						// 0x10030800 (drawlightmaps.cpp)
void	Unknown58();									// 0x10032fa0 (worldtree.cpp, empty)
void	d3d_DrawOverlays();								// 0x10020d10 (drawoverlays.cpp) (?)
void	d3d_FlushLMTexGroups();							// 0x1002d440 (lmworld.cpp)
void	d3d_DrawMultiPassPolies();						// 0x10030070 (drawlightmaps.cpp)
void	d3d_SetGouraudBlend(int bAdditive);				// 0x1001ab70 (drawgouraud.cpp) (?)
void	d3d_FlushGouraudPolies();						// 0x1001abf0 (drawgouraud.cpp) (?)
void	d3d_UnsetGouraudBlend();						// 0x1001abc0 (drawgouraud.cpp) (?)


// Globals...
//
// .bss 0x10045c88 .. 0x1004602f. icl puts .bss in the reverse order of
// definition: the first global here has the highest address.

DVector			g_vLastLightScale(5.0f, 5.0f, 5.0f);	// 0x1004601c
ClipVert		*g_TLVertPool;							// 0x10166fe0
DBOOL			g_bDrawSkyBox;							// KISS 0x10166fac (RenderStruct 0xf8 sets it) name ours
DWORD			g_nTLVertPool14;						// 0x10046014 (?) (RenderScene sets it to 0)
DWORD			g_nTLVertPool;							// 0x10046010
StructBank		g_ClipVertBank;							// 0x10045ff4
StructBank		g_DeferredPolyBank;						// 0x10045fd8
StructBank		g_PolyGroupBank;						// 0x10045fbc
PolyGroup		*g_pPolyGroups;							// 0x10045fb8: the texture groups of the textured polygons
GouraudGroup	*g_pGouraudPolies;						// 0x10045fb4: the gouraud groups
DeferredPoly	*g_pDeferredPolies;						// 0x10045fb0
BYTE			g_LightTableB[256];						// 0x10045eb0 (?)
BYTE			g_LightTableG[256];						// 0x10045db0 (?)
BYTE			g_LightTableR[256];						// 0x10045cb0 (?)
DWORD			g_bDrawGouraudFullbrites;						// 0x10045cac (?)
DrawPolyFn		g_pfnDrawWarblePoly;					// KISS 0x10167004
DWORD			g_bDrawPortals;							// KISS 0x10167220
DeferredPoly	*g_pWarblePolies;						// KISS 0x10166fb0
DrawPolyFn		g_pfnDrawTexturedPoly;					// 0x10045ca8
DrawPolyFn		g_pfnDrawLightmapPoly;					// 0x10045ca4
DrawPolyFn		g_pfnDrawDeferredPoly;					// 0x10045ca0
DrawPolyFn		g_pfnDrawGouraudPoly;					// 0x10045c9c
DWORD			g_nFramesSinceClear;					// 0x10045c98
DWORD			g_DrawFlag94;							// 0x10045c94 (?)
DWORD			g_DrawFlag90;							// 0x10045c90 (?)
static SkyBoxVert	g_SkyBoxVerts[36];					// KISS 0x10166948
static ClipVert	g_LightAddVerts[4];						// KISS 0x10166c18
float			g_fEnvPanTimeX;							// KISS 0x10167048 (name ours)
float			g_fEnvPanTimeZ;							// KISS 0x1016704c (name ours)
void			(*g_pfnDrawMirrors)();					// KISS 0x1016a188 (name ours)
static DWORD	g_bUseStencil = 1;						// KISS 0x10045240 (name ours)


// Inlines...

// Fills a light table: entry i is i * scale (in 16.16 fixed point).
inline void d3d_BuildLightTable(BYTE *pTable, float scale)
{
	DWORD i, step, value;

	step = (DWORD)(scale * 65536.0f);
	value = 0;
	i = 256;
	while(i--)
	{
		*pTable++ = (BYTE)(value >> 16);
		value += step;
	}
}

// The difference of two numbers (not negative).
inline float FLOAT_DIFF(float a, float b)
{
	return((a > b) ? (a - b) : (b - a));
}

// Takes the texture off the current texture stage. 0x1001c7c0.
inline void d3d_UnsetTexture()
{
	if(g_pCurTexture[g_CurTextureStage])
	{
		g_pD3DDevice->SetTexture(0, NULL);
		g_pCurTexture[g_CurTextureStage] = NULL;
	}
}

// Draws the warble polygons of a list, and frees the list. 0x1001c800.
inline void d3d_DrawWarblePolies(DeferredPoly *pCur)
{
	DeferredPoly *pNext;

	while(pCur)
	{
		pNext = pCur->m_pNext;
		g_ClipFlags = pCur->m_ClipFlags;
		d3d_DrawWarblePoly(pCur->m_pPoly);
		sb_Free(&g_DeferredPolyBank, pCur);
		pCur = pNext;
	}
}

// Draws the flat polygons of a list, and frees the list. 0x1001c840.
inline void d3d_DrawDeferredPolies(DeferredPoly *pCur)
{
	DeferredPoly *pNext;
	ClipVert *pVerts;
	int nVerts;

	if(g_ViewParams.m_bUnknown46C == 1)
	{
		while(pCur)
		{
			pNext = pCur->m_pNext;
			g_ClipFlags = pCur->m_ClipFlags;
			d3d_DrawWarblePolyFlat(pCur->m_pPoly, &pVerts, &nVerts, &g_ViewParams.m_mWorldEnvMap);
			sb_Free(&g_DeferredPolyBank, pCur);
			pCur = pNext;
		}
	}
	else
	{
		while(pCur)
		{
			pNext = pCur->m_pNext;
			g_ClipFlags = pCur->m_ClipFlags;
			d3d_DrawPolyFlat2(pCur->m_pPoly, &pVerts, &nVerts, &g_ViewParams.m_mWorldEnvMap);
			sb_Free(&g_DeferredPolyBank, pCur);
			pCur = pNext;
		}
	}
}

// The vertices of a polygon: with FixTJunc, the ones that have the
// T-junction points too.
#define GET_POLY_VERTS(pPoly, pPolyVerts, nVerts)\
	if(g_CV_FixTJunc)\
	{\
		pPolyVerts = &(pPoly)->m_Vertices[(pPoly)->m_nVertices];\
		nVerts = (pPoly)->m_nExtraVertices;\
	}\
	else\
	{\
		pPolyVerts = (pPoly)->m_Vertices;\
		nVerts = (pPoly)->m_nVertices;\
	}

// Gives the surface sprites of a polygon to the draw code (drawobjects.cpp).
inline void d3d_QueueSurfSprites(WorldPoly *pPoly)
{
	SurfSprite *pSprite;

	if(pPoly->m_pData)
	{
		pSprite = ((SurfSpriteList*)pPoly->m_pData)->m_pHead;
		while(pSprite)
		{
			if((int)g_nVisibleSurfSprites < MAX_SURFSPRITES)
			{
				g_VisibleSurfSprites[g_nVisibleSurfSprites] = pSprite;
				g_nVisibleSurfSprites++;
			}

			pSprite = pSprite->m_pNext;
		}
	}
}

// Selects the function that draws each kind of world polygon. 0x1001c8e0.
inline void d3d_SetDrawFunctions(int mode)
{
	DrawPolyFn pFn;

	g_pfnDrawGouraudPoly = d3d_QueueGouraudPoly;
	g_pfnDrawDeferredPoly = d3d_DeferPoly;
	g_pfnDrawTexturedPoly = d3d_QueueTexturedPoly;
	g_pfnDrawWarblePoly = d3d_QueueWarblePoly;

	if(g_bForce1Pass)
	{
		pFn = (DrawPolyFn)d3d_QueueLMPoly;
		g_pfnDrawTexturedPoly = pFn;
		g_pfnDrawLightmapPoly = pFn;
	}
	else
	{
		g_pfnDrawLightmapPoly = d3d_QueueLightmapPoly;
	}

	if(g_CV_ShowFillInfo)
	{
		pFn = d3d_DrawPolyFillInfo;
		g_pfnDrawTexturedPoly = pFn;
		g_pfnDrawLightmapPoly = pFn;
		g_pfnDrawGouraudPoly = pFn;
		g_pfnDrawDeferredPoly = pFn;
	}
	else if(g_CV_DrawFlat)
	{
		pFn = d3d_DeferPoly;
		g_pfnDrawTexturedPoly = pFn;
		g_pfnDrawLightmapPoly = pFn;
		g_pfnDrawGouraudPoly = pFn;
		g_pfnDrawDeferredPoly = pFn;
	}
	else if(!g_CV_LightMap || !g_bLightmapCapable || !((DWORD*)g_pWorldBsp)[0x118/4])
	{
		pFn = d3d_QueueGouraudPoly;
		g_pfnDrawLightmapPoly = pFn;
		g_pfnDrawTexturedPoly = pFn;
	}

	if(mode == 1)
	{
		pFn = d3d_QueueGouraudPoly;
		g_pfnDrawLightmapPoly = pFn;
		g_pfnDrawTexturedPoly = pFn;
	}

	if(!*(void**)g_pGlobalPan)
		g_pfnDrawTexturedPoly = d3d_QueueGouraudPoly;
}


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ClipPoly   [0x100104b0]
//
//	PURPOSE:	ClipPoly for the other files (lmsurfaces).
// ----------------------------------------------------------------------- //

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetTextureModulate   [0x10010660]
//
//	PURPOSE:	Sets stage 0 to texture * diffuse (color and alpha).
// ----------------------------------------------------------------------- //

void d3d_SetTextureModulate()
{
	if(g_CV_UseDX6Commands)
	{
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
	}
	else
	{
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMAPBLEND, D3DTBLEND_MODULATEALPHA);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetSaturateStates   [0x1001ad60]
//
//	PURPOSE:	Adds the source color to the frame.
// ----------------------------------------------------------------------- //

void d3d_SetSaturateStates()
{
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_UnsetSaturateStates   [0x1001ada0]
// ----------------------------------------------------------------------- //

void d3d_UnsetSaturateStates(int bZWrite)
{
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
	if(bZWrite)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetTranslucentStates   [0x100107a0]
// ----------------------------------------------------------------------- //

void d3d_SetTranslucentStates()
{
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_UnsetTranslucentStates   [0x10010830]
//
// NEAR: retail gets the stack address for the call with "lea" before
// "add esp,-N". Ours gets it after the add, with "mov reg,N; add reg,esp".
// This is the same in all of d3d.ren (about 15 functions). No source form
// or icl option changes it.
// ----------------------------------------------------------------------- //

void d3d_UnsetTranslucentStates(int bZWrite)
{
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
	if(bZWrite)
	{
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GrowTLVertPool   [0x10010890]
//
//	PURPOSE:	Makes the TL vertex pool hold nWanted vertices.
// ----------------------------------------------------------------------- //

BOOL d3d_GrowTLVertPool(DWORD nWanted)
{
	ClipVert *pNew;

	pNew = (ClipVert*)dalloc(nWanted * sizeof(ClipVert));
	if(!pNew)
		return(FALSE);

	memcpy(pNew, g_TLVertPool, g_nTLVertPool * sizeof(ClipVert));
	if(g_TLVertPool)
		dfree(g_TLVertPool);

	g_TLVertPool = pNew;
	g_nTLVertPool = nWanted;
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_QueueWarblePoly   [0x1001aec0]
//
//	PURPOSE:	Puts a polygon on the list of the warble polygons.
// ----------------------------------------------------------------------- //

void d3d_QueueWarblePoly(WorldPoly *pPoly)
{
	DeferredPoly *pDeferred;

	pDeferred = (DeferredPoly*)sb_Allocate(&g_DeferredPolyBank);
	pDeferred->m_pPoly = pPoly;
	pDeferred->m_pNext = g_pWarblePolies;
	pDeferred->m_ClipFlags = g_ClipFlags;
	g_pWarblePolies = pDeferred;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DeferPoly   [0x10010900]
//
//	PURPOSE:	Puts a polygon on the deferred list (it is drawn flat
//				after the world).
// ----------------------------------------------------------------------- //

void d3d_DeferPoly(WorldPoly *pPoly)
{
	DeferredPoly *pDeferred;

	pDeferred = (DeferredPoly*)sb_Allocate(&g_DeferredPolyBank);
	pDeferred->m_pPoly = pPoly;
	pDeferred->m_pNext = g_pDeferredPolies;
	pDeferred->m_ClipFlags = g_ClipFlags;
	g_pDeferredPolies = pDeferred;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawPolyFillInfo   [0x10010960]
//
//	PURPOSE:	ShowFillInfo: adds the screen area of the polygon to
//				g_fFillArea and draws the polygon later.
// ----------------------------------------------------------------------- //

void d3d_DrawPolyFillInfo(WorldPoly *pPoly)
{
	ClipVert verts[30];
	ClipVert *pVerts;
	int nVerts;
	WORD i, iTri;
	float fArea;

	nVerts = pPoly->m_nVertices;
	pVerts = verts;
	for(i=0; i < pPoly->m_nVertices; i++)
	{
		verts[i].m_vPos.x = pPoly->m_Vertices[i].m_Vertex->m_Vec.x;
		verts[i].m_vPos.y = pPoly->m_Vertices[i].m_Vertex->m_Vec.y;
		verts[i].m_vPos.z = pPoly->m_Vertices[i].m_Vertex->m_Vec.z;
	}

	if(!d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0))
		return;

	fArea = 0.0f;
	for(iTri=0; iTri < nVerts-2; iTri++)
	{
		fArea += pVerts[iTri+1].m_vPos.y * pVerts[0].m_vPos.x - pVerts[iTri+1].m_vPos.x * pVerts[0].m_vPos.y
			+ pVerts[0].m_vPos.y * pVerts[iTri+2].m_vPos.x - pVerts[0].m_vPos.x * pVerts[iTri+2].m_vPos.y
			+ pVerts[iTri+1].m_vPos.x * pVerts[iTri+2].m_vPos.y - pVerts[iTri+1].m_vPos.y * pVerts[iTri+2].m_vPos.x;
	}

	if(pPoly->m_pSurface->m_Flags & SURF_DOUBLESIDED)
		fArea += fArea;

	g_fFillArea += fArea * 0.5f;
	d3d_DeferPoly(pPoly);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawWarblePoly   [0x1001b150]
//
//	PURPOSE:	Draws a polygon with its texture as an environment map.
// ----------------------------------------------------------------------- //

void d3d_DrawWarblePoly(WorldPoly *pPoly)
{
	ClipVert verts[40], worldVerts[40];
	ClipVert *pVerts;
	SPolyVertex *pPolyVerts, *pCur;
	DVector v1, v2, vNormal;
	int nVerts, i;

	d3d_SetPolyTexture(pPoly->m_pSurface->m_pTexture, g_CurTextureStage);

	GET_POLY_VERTS(pPoly, pPolyVerts, nVerts);

	pCur = pPolyVerts;
	for(i=0; i < nVerts; i++)
	{
		verts[i].m_vPos.x = pCur->m_Vertex->m_Vec.x;
		verts[i].m_vPos.y = pCur->m_Vertex->m_Vec.y;
		verts[i].m_vPos.z = pCur->m_Vertex->m_Vec.z;
		verts[i].m_Diffuse = 0xFFFFFFFF;
		pCur++;
	}

	g_nTrianglesDrawn += nVerts - 2;

	pCur = pPolyVerts;
	for(i=0; i < nVerts; i++)
	{
		worldVerts[i].m_vPos.x = pCur->m_Vertex->m_Vec.x;
		worldVerts[i].m_vPos.y = pCur->m_Vertex->m_Vec.y;
		worldVerts[i].m_vPos.z = pCur->m_Vertex->m_Vec.z;
		pCur++;
	}

	pVerts = worldVerts;
	for(i=nVerts; i; i--)
	{
		MatVMul_InPlace_H(&g_ViewParams.m_mFullTransform, &pVerts->m_vPos);
		pVerts++;
	}

	VEC_SUB(v1, worldVerts[0].m_vPos, worldVerts[1].m_vPos);
	VEC_SUB(v2, worldVerts[2].m_vPos, worldVerts[1].m_vPos);
	VEC_CROSS(vNormal, v1, v2);
	VEC_NORM(vNormal);

	for(i=0; i < nVerts; i++)
	{
		DVector vDir, vReflect;
		float m;

		// RETAIL BUG: worldVerts and the normal are on the screen, but the
		// eye is in the world. The reflection also multiplies the
		// components, and does not use the dot product.
		VEC_SUB(vDir, worldVerts[i].m_vPos, g_ViewParams.m_Pos);
		VEC_NORM(vDir);
		vReflect = vDir - (vNormal * vNormal * 2.0f) * vDir;
		vReflect.z += 1.0f;
		m = 2.0f * VEC_MAG(vReflect);

		verts[i].m_fU = (float)(vReflect.x / m + 0.5);
		verts[i].m_fV = (float)(vReflect.y / m + 0.5);
	}

	pVerts = verts;
	if(!d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0))
		return;

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
		D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
	g_nWorldPoliesDrawn++;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawWarblePolyFlat   [0x1001b820]
//
//	PURPOSE:	d3d_DrawPolyFlat2 for a view that warbles: the sine table
//				moves the vertices.
//
// NEAR: retail has a frame that is 4 bytes larger, and loads the offset of
// the table to a register.
// ----------------------------------------------------------------------- //

BOOL d3d_DrawWarblePolyFlat(WorldPoly *pPoly, ClipVert **ppVerts, int *pnVerts, DMatrix *pTransform)
{
	ClipVert verts[40];
	SPolyVertex *pPolyVerts;
	ClipVert *pOut;
	DVector vPos;
	DWORD color;
	BOOL bRet;
	int i, index;
	float fOffset;

	if(g_CV_ShowSplits)
		color = (DWORD)pPoly;
	else
		color = (DWORD)pPoly->m_pSurface;

	d3d_UnsetTexture();

	GET_POLY_VERTS(pPoly, pPolyVerts, *pnVerts);

	pOut = verts;
	for(i=*pnVerts; i > 0; i--)
	{
		vPos.x = pPolyVerts->m_Vertex->m_Vec.x;
		vPos.y = pPolyVerts->m_Vertex->m_Vec.y;
		vPos.z = pPolyVerts->m_Vertex->m_Vec.z;

		index = (int)vPos.y % 256;
		if(index < 0)
			index = -index;

		index += g_WarbleTable.m_iOffset;
		if(index >= 256)
			index -= 256;

		fOffset = g_WarbleTable.m_Sin[index];
		vPos.x += fOffset;
		vPos.y += fOffset;
		vPos.z += fOffset;

		MatVMul_H(&pOut->m_vPos, pTransform, &vPos);
		pOut->m_Diffuse = color;
		pOut++;
		pPolyVerts++;
	}

	g_nTrianglesDrawn += *pnVerts - 2;

	*ppVerts = verts;
	if(d3d_XFormClipPoly(ppVerts, pnVerts, &g_ViewParams, 0))
	{
		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, *ppVerts, *pnVerts,
			D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
		g_nWorldPoliesDrawn++;
		bRet = TRUE;
	}
	else
	{
		bRet = FALSE;
	}

	d3d_QueueSurfSprites(pPoly);
	return(bRet);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawPolyFlat2   [0x1001ba90]
//
//	PURPOSE:	Draws the polygon in one color (the address of its surface,
//				or of the polygon). It gives the screen vertices to the
//				caller. FALSE: the polygon is not in the view.
//
// RETAIL BUG: *ppVerts can point to the vertices of this function, which
// are not valid after the return.
// ----------------------------------------------------------------------- //

BOOL d3d_DrawPolyFlat2(WorldPoly *pPoly, ClipVert **ppVerts, int *pnVerts, DMatrix *pTransform)
{
#ifdef KISSSRC_MODERN
	static ClipVert verts[40];
#else
	ClipVert verts[40];
#endif
	SPolyVertex *pPolyVerts;
	ClipVert *pOut;
	DWORD color;
	BOOL bRet;
	int i;

	if(g_CV_ShowSplits)
		color = (DWORD)pPoly;
	else
		color = (DWORD)pPoly->m_pSurface;

	d3d_UnsetTexture();

	GET_POLY_VERTS(pPoly, pPolyVerts, *pnVerts);

	pOut = verts;
	for(i=*pnVerts; i > 0; i--)
	{
		MatVMul_H(&pOut->m_vPos, pTransform, &pPolyVerts->m_Vertex->m_Vec);
		pOut->m_Diffuse = color;
		pPolyVerts++;
		pOut++;
	}

	g_nTrianglesDrawn += *pnVerts - 2;

	*ppVerts = verts;
	if(d3d_XFormClipPoly(ppVerts, pnVerts, &g_ViewParams, 0))
	{
		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, *ppVerts, *pnVerts,
			D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
		g_nWorldPoliesDrawn++;
		bRet = TRUE;
	}
	else
	{
		bRet = FALSE;
	}

	d3d_QueueSurfSprites(pPoly);
	return(bRet);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawPolyFlat   [0x1001bc80]
//
//	PURPOSE:	Draws a polygon of the world in one color.
// ----------------------------------------------------------------------- //

void d3d_DrawPolyFlat(WorldPoly *pPoly)
{
	ClipVert *pVerts;
	int nVerts;

	d3d_DrawPolyFlat2(pPoly, &pVerts, &nVerts, &g_ViewParams.m_mWorldEnvMap);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FreeDeferredPolies   [0x1001bca0]
// ----------------------------------------------------------------------- //

void d3d_FreeDeferredPolies(DeferredPoly *pList)
{
	DeferredPoly *pNext;

	while(pList)
	{
		pNext = pList->m_pNext;
		sb_Free(&g_DeferredPolyBank, pList);
		pList = pNext;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ResetWorldStages   [0x1001bcd0]
//
//	PURPOSE:	Takes the lightmap states off the texture stages (name ours).
// ----------------------------------------------------------------------- //

void d3d_ResetWorldStages()
{
	if(g_bForce1Pass)
		d3d_ResetTextureStages();
	else
		Unknown58();
}

// Puts the lightmap states on the texture stages.
inline void d3d_SetWorldStages()
{
	if(g_bForce1Pass)
		d3d_SetLightmapTextureStages();
	else
		Unknown58();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_Clear   [0x1001bd00]
// ----------------------------------------------------------------------- //

#define FLOAT_TO_COLOR(r, g, b) \
	((((((0xFFFFFF00 | (int)((r) * 255.0f)) << 8) | (int)((g) * 255.0f)) << 8) | (int)((b) * 255.0f)))

void d3d_Clear(RECT *pRect, DWORD flags, DVector *pColor)
{
	D3DRECT rect;
	DWORD d3dFlags;
	DVector vBlack;

	if(!g_pD3DViewport)
		return;

	rect.x1 = pRect->left;
	rect.y1 = pRect->top;
	rect.x2 = pRect->right;
	rect.y2 = pRect->bottom;

	d3dFlags = 0;
	if(flags & CLEARSCREEN_RENDER)
		d3dFlags = D3DCLEAR_ZBUFFER;
	if(flags & CLEARSCREEN_SCREEN)
		d3dFlags |= D3DCLEAR_TARGET;

	vBlack.x = 0.0f;
	vBlack.y = 0.0f;
	vBlack.z = 0.0f;
	if(!pColor)
		pColor = &vBlack;

	g_pD3DViewport->Clear2(1, (D3DRECT*)&rect, d3dFlags,
		FLOAT_TO_COLOR(pColor->x, pColor->y, pColor->z), 1.0f, 0);
	g_nFramesSinceClear = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetDrawMode   [0x100119c0]
// ----------------------------------------------------------------------- //

void d3d_SetDrawMode(int mode)
{
	d3d_SetDrawFunctions(mode);

	if(mode == 1)
	{
		g_DrawFlag94 = 1;
		g_DrawFlag90 = 1;
	}
	else
	{
		g_DrawFlag90 = 0;
		g_DrawFlag94 = 1;
	}

	if(g_bGouraudFullbrites)
	{
		if(mode == 1)
			g_bDrawGouraudFullbrites = 0;
		else
			g_bDrawGouraudFullbrites = 1;
	}
	else
	{
		g_bDrawGouraudFullbrites = 0;
	}

	if(g_bForce1Pass)
		d3d_SetLightmapTextureStages();
	else
		Unknown58();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawWorldPolies   [0x1001bf30]
//
//	PURPOSE:	Draws the queued world polygons.
// ----------------------------------------------------------------------- //

void d3d_DrawWorldPolies(int bAdditive)
{
	if(g_bDrawSkyBox == 1)
	{
		d3d_SetupSkyBox();
		d3d_DrawSkyBox();
	}

	d3d_DrawWarblePolies(g_pWarblePolies);
	g_pWarblePolies = NULL;

	d3d_DrawLightmapGroups();
	d3d_DrawOverlays();

	if(g_bForce1Pass)
		d3d_DrawMultiPassPolies();
	else
		d3d_FlushLMTexGroups();

	d3d_ResetWorldStages();

	if(g_pGouraudPolies)
	{
		d3d_SetGouraudBlend(bAdditive);
		d3d_FlushGouraudPolies();
		d3d_UnsetGouraudBlend();
	}

	if(g_pDeferredPolies)
	{
		// (d3d_UnsetTexture: in d3d_DrawScene, retail expands it here, but
		// it does not expand the two list functions.)
		if(g_pCurTexture[g_CurTextureStage])
		{
			g_pD3DDevice->SetTexture(0, NULL);
			g_pCurTexture[g_CurTextureStage] = NULL;
		}
		d3d_DrawDeferredPolies(g_pDeferredPolies);
		g_pDeferredPolies = NULL;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetD3DMat   [0x10011ab0]
//
//	PURPOSE:	Gives a D3D matrix (transposed) from an engine matrix.
// ----------------------------------------------------------------------- //

void d3d_SetD3DMat(DMatrix *pSrc, D3DMATRIX *pDest)
{
	float m33 = pSrc->m[3][3];
	float m32 = pSrc->m[3][2];
	float m31 = pSrc->m[3][1];
	float m30 = pSrc->m[3][0];
	float m23 = pSrc->m[2][3];
	float m22 = pSrc->m[2][2];
	float m21 = pSrc->m[2][1];
	float m20 = pSrc->m[2][0];
	float m13 = pSrc->m[1][3];
	float m12 = pSrc->m[1][2];
	float m11 = pSrc->m[1][1];
	float m10 = pSrc->m[1][0];
	float m03 = pSrc->m[0][3];
	float m02 = pSrc->m[0][2];
	float m01 = pSrc->m[0][1];
	float m00 = pSrc->m[0][0];

	pDest->_11 = m00;
	pDest->_12 = m10;
	pDest->_13 = m20;
	pDest->_14 = m30;
	pDest->_21 = m01;
	pDest->_22 = m11;
	pDest->_23 = m21;
	pDest->_24 = m31;
	pDest->_31 = m02;
	pDest->_32 = m12;
	pDest->_33 = m22;
	pDest->_34 = m32;
	pDest->_41 = m03;
	pDest->_42 = m13;
	pDest->_43 = m23;
	pDest->_44 = m33;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetD3DMatValues   [0x1001c180]
//
//	PURPOSE:	Sets the 16 values of a D3D matrix (name ours).
// ----------------------------------------------------------------------- //

void d3d_SetD3DMatValues(D3DMATRIX *pMat, BOOL bTranspose,
	float m00, float m01, float m02, float m03,
	float m10, float m11, float m12, float m13,
	float m20, float m21, float m22, float m23,
	float m30, float m31, float m32, float m33)
{
	if(bTranspose)
	{
		pMat->_11 = m00; pMat->_12 = m10; pMat->_13 = m20; pMat->_14 = m30;
		pMat->_21 = m01; pMat->_22 = m11; pMat->_23 = m21; pMat->_24 = m31;
		pMat->_31 = m02; pMat->_32 = m12; pMat->_33 = m22; pMat->_34 = m32;
		pMat->_41 = m03; pMat->_42 = m13; pMat->_43 = m23; pMat->_44 = m33;
	}
	else
	{
		pMat->_11 = m00; pMat->_12 = m01; pMat->_13 = m02; pMat->_14 = m03;
		pMat->_21 = m10; pMat->_22 = m11; pMat->_23 = m12; pMat->_24 = m13;
		pMat->_31 = m20; pMat->_32 = m21; pMat->_33 = m22; pMat->_34 = m23;
		pMat->_41 = m30; pMat->_42 = m31; pMat->_43 = m32; pMat->_44 = m33;
	}
}


// Draws the world (and the portals, if this is not the view of a portal).
// Name ours.
inline void d3d_DrawSceneWorld(SceneDesc *pDesc)
{
	DWORD oldFlags;

	d3d_SetDrawMode(0);

	g_PortalMgr.m_bAddPortals = TRUE;
	if(!g_ViewParams.m_bDrawHidden)
		d3d_DrawWorld(FALSE);
	else
		d3d_DrawWorld(TRUE);
	g_PortalMgr.m_bAddPortals = TRUE;

	if(!g_ViewParams.m_bDrawHidden)
	{
		g_PortalMgr.Draw(pDesc);

		if(!g_ViewParams.m_bDrawHidden)
		{
			g_PortalMgr.RestoreLitPolies();

			if(!g_ViewParams.m_bDrawHidden)
			{
				// Draw the main view with the visible set that it has.
				d3d_CanvasPreFrame();
				oldFlags = d3d_GetVisibleSet()->m_Flags;
				d3d_GetVisibleSet()->m_Flags &= ~VSFLAG_REBUILD;
				d3d_ClearWorldBankList();
				d3d_DrawWorld(TRUE);
				d3d_GetVisibleSet()->m_Flags = oldFlags;
				d3d_SetWorldStages();
			}
		}
	}

	d3d_DrawWorldPolies(0);
}

// Adds a color to the whole view (name ours).
inline void d3d_DrawLightAddPoly(SceneDesc *pDesc)
{
	union
	{
		DWORD	dwColor;
		BYTE	bytes[4];
	} color;

	color.bytes[2] = (BYTE)(pDesc->m_CameraLightAdd.x * 255.0f);
	color.bytes[1] = (BYTE)(pDesc->m_CameraLightAdd.y * 255.0f);
	color.bytes[0] = (BYTE)(pDesc->m_CameraLightAdd.z * 255.0f);
	color.bytes[3] = 0xBF;

	g_LightAddVerts[0].m_vPos.x = (float)g_ViewParams.m_Left;
	g_LightAddVerts[0].m_vPos.y = (float)g_ViewParams.m_Top;
	g_LightAddVerts[0].m_Diffuse = color.dwColor;
	g_LightAddVerts[1].m_vPos.x = (float)g_ViewParams.m_Right;
	g_LightAddVerts[1].m_vPos.y = (float)g_ViewParams.m_Top;
	g_LightAddVerts[1].m_Diffuse = color.dwColor;
	g_LightAddVerts[2].m_vPos.x = (float)g_ViewParams.m_Right;
	g_LightAddVerts[2].m_vPos.y = (float)g_ViewParams.m_Bottom;
	g_LightAddVerts[2].m_Diffuse = color.dwColor;
	g_LightAddVerts[3].m_vPos.x = (float)g_ViewParams.m_Left;
	g_LightAddVerts[3].m_vPos.y = (float)g_ViewParams.m_Bottom;
	g_LightAddVerts[3].m_Diffuse = color.dwColor;

	d3d_UnsetTexture();

	if(g_CV_FogEnable)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, FALSE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_ONE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, g_LightAddVerts, 4, D3DDP_DONOTCLIP);

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, g_bZBufferEnable);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);

	if(g_CV_FogEnable)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, TRUE);
}

// Draws the objects of the visible set (name ours).
inline void d3d_DrawSceneObjects(CBaseCounter *pCounter)
{
	long oldFog;

	if(g_pSceneDesc->m_DrawMode == DRAWMODE_OBJECTLIST)
	{
		oldFog = g_CV_FogEnable;
		g_CV_FogEnable = 0;
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);
	}

	cnt_StartCounter(pCounter);
	d3d_DrawObjects();

	if(g_pSceneDesc->m_DrawMode == DRAWMODE_OBJECTLIST)
		g_CV_FogEnable = oldFog;

	if(g_CV_FogEnable)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, TRUE);

	*g_pSceneDesc->m_pTicks_Render_Objects += cnt_EndCounter(pCounter);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawScene   [0x1001c270]
//
//	PURPOSE:	Draws the scene for g_ViewParams. d3d_RenderScene calls it
//				for the frame, and the portals call it for each view.
// ----------------------------------------------------------------------- //

void d3d_DrawScene(SceneDesc *pDesc)
{
	CBaseCounter counter;
	D3DMATRIX mat;
	LTObject **ppObj, *pObj;
	int i, nObjects;

	d3d_SetD3DMatValues(&mat, FALSE,
		1.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 1.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);
	g_pD3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);

	d3d_SetD3DMat(&g_ViewParams.m_mWorldToCamera, &mat);
	g_pD3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &mat);

	d3d_SetD3DMat(&g_ViewParams.m_mProjection, &mat);
	g_pD3DDevice->SetTransform(D3DTRANSFORMSTATE_PROJECTION, &mat);

	d3d_ObjectsPreFrame();
	d3d_ClearWorldBankList();
	d3d_CanvasPreFrame();
	g_nVisibleSurfSprites = 0;

	if(!g_CV_DrawEnable)
		return;

	if(g_pSceneDesc->m_DrawMode == DRAWMODE_OBJECTLIST)
	{
		if(g_bDrawSkyBox == 1)
		{
			d3d_SetupSkyBox();
			d3d_DrawSkyBox();
		}

		g_PortalMgr.m_bAddPortals = TRUE;
		d3d_GetVisibleSet()->ClearSet();

		nObjects = g_pSceneDesc->m_ObjectListSize;
		ppObj = g_pSceneDesc->m_pObjectList;
		for(i=0; i < nObjects; i++)
		{
			pObj = ppObj[i];
			if(pObj && pObj->m_ObjectType >= 0 && pObj->m_ObjectType < NUM_OBJECTTYPES)
			{
				if(g_ObjectHandlers[pObj->m_ObjectType].m_ProcessObjectFn)
					g_ObjectHandlers[pObj->m_ObjectType].m_ProcessObjectFn(pObj);
			}
		}

		d3d_ProcessLights();
	}
	else
	{
		d3d_DrawSceneWorld(pDesc);
	}

	d3d_FreeWorldBankList();

	d3d_DrawSceneObjects(&counter);

	// Add a color to the whole view.
	if(g_CV_LightAddPoly && g_bLightAddPoly)
	{
		if(pDesc->m_CameraLightAdd.x >= 0.001f ||
			pDesc->m_CameraLightAdd.y >= 0.001f ||
			pDesc->m_CameraLightAdd.z >= 0.001f)
		{
			d3d_DrawLightAddPoly(pDesc);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetPolyBasis   [0x1001c9d0]
//
//	PURPOSE:	Gives the center of a polygon, and a matrix that has its
//				forward axis against the normal (name ours).
// ----------------------------------------------------------------------- //

void d3d_GetPolyBasis(DVector *pCenter, WorldPoly *pPoly, DMatrix *pMat)
{
	DVector vCenter, vNormal, vRight, vUp, vForward;
	DWORD i, nVerts;
	float fCount;

	pMat->Identity();

	vCenter.x = vCenter.y = vCenter.z = 0.0f;
	nVerts = pPoly->m_nVertices;
	for(i=0; i < nVerts; i++)
		vCenter += pPoly->m_Vertices[i].m_Vertex->m_Vec;

	fCount = (float)(int)nVerts;
	vCenter.x /= fCount;
	vCenter.y /= fCount;
	vCenter.z /= fCount;

	vNormal = -pPoly->m_pSurface->m_pPlane->m_Normal;

	pMat->m[0][3] = vCenter.x;
	pMat->m[1][3] = vCenter.y;
	pMat->m[2][3] = vCenter.z;

	gr_BuildFrameOfReference(&vNormal, NULL, &vRight, &vUp, &vForward);

	pMat->m[0][0] = vRight.x;
	pMat->m[1][0] = vRight.y;
	pMat->m[2][0] = vRight.z;
	pMat->m[0][1] = vUp.x;
	pMat->m[1][1] = vUp.y;
	pMat->m[2][1] = vUp.z;
	pMat->m[0][2] = vForward.x;
	pMat->m[1][2] = vForward.y;
	pMat->m[2][2] = vForward.z;

	*pCenter = vCenter;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawMirrors   [0x1001cb80]
//
//	PURPOSE:	Draws the views of the portal polygons of a visible set
//				with the stencil buffer (name ours).
//
//	NOTE:		Nothing in retail calls it: d3d_RenderScene puts its
//				address in g_pfnDrawMirrors, but no code calls that.
// ----------------------------------------------------------------------- //

void d3d_DrawMirrors(SceneDesc *pDesc, VisibleSet *pSet)
{
	ViewParams savedParams;
	ViewBox viewBox;
	D3DRenderContext *pContext;
	VisibleSet *pVisibleSet;
	PortalPoly *pPortal;
	Surface *pSurface;
	DPlane *pPlane;
	DMatrix *pTransform;
	DMatrix mPortal, mCamera, mReflect, mToOrigin, mFromOrigin, mMirror, mView, mTemp;
	DVector vPoint, vNormal, vEye, vCenter, vTrans;
	ClipVert *pVerts;
	int nVerts, i;
	DWORD iPortal, oldFlags;
	long oldLightMap;
	float fPlaneDist, fRHW, fZ;
	float fMinX, fMinY, fMinZ, fMaxX, fMaxY, fMaxZ;

	g_pfnDrawMirrors = NULL;

	if(pSet->m_nPortalPolies == 0)
		return;

	pContext = pDesc->m_pRenderContext;

	for(iPortal=0; iPortal < pSet->m_nPortalPolies; iPortal++)
	{
		pPortal = &pSet->m_PortalPolies[iPortal];
		pSurface = pPortal->m_pPoly->m_pSurface;

		if((pSurface->m_Unknown_0x58 & 0x7FFF) != PORTAL_VIEW)
			continue;

		if(pSurface->m_Flags & 4)
			continue;

		// Skip it if the eye is behind it.
		pPlane = pSurface->m_pPlane;
		pTransform = pPortal->m_pTransform;
		vPoint = pPlane->m_Normal * pPlane->m_Dist;
		d3d_MatVMul_3x3(&vNormal, pTransform, &pPlane->m_Normal);
		MatVMul_InPlace_H(pTransform, &vPoint);
		fPlaneDist = VEC_DOT(vPoint, vNormal);

		vEye = g_ViewParams.m_Pos;
		if(VEC_DOT(vNormal, vEye) - fPlaneDist < 0.0f)
			continue;

		// Retail makes this matrix and does not use it.
		d3d_GetPolyBasis(&vCenter, pPortal->m_pPoly, &mPortal);

		vTrans = vNormal * fPlaneDist;

		mCamera.SetBasisVectors(&g_ViewParams.m_vRight, &g_ViewParams.m_vUp, &g_ViewParams.m_vForward);
		mCamera.SetTranslation(g_ViewParams.m_Pos);

		// The reflection in the plane of the polygon.
		MAT_SET(mReflect,
			1.0f - 2.0f * (vNormal.x * vNormal.x), -2.0f * (vNormal.y * vNormal.x), -2.0f * (vNormal.z * vNormal.x), 0.0f,
			-2.0f * (vNormal.y * vNormal.x), 1.0f - 2.0f * (vNormal.y * vNormal.y), -2.0f * (vNormal.y * vNormal.z), 0.0f,
			-2.0f * (vNormal.z * vNormal.x), -2.0f * (vNormal.y * vNormal.z), 1.0f - 2.0f * (vNormal.z * vNormal.z), 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f);

		mToOrigin.Identity();
		mToOrigin.SetTranslation(-vTrans);
		mFromOrigin.Identity();
		mFromOrigin.SetTranslation(vTrans);

		mMirror = mFromOrigin * mReflect * mToOrigin;
		MatMul(&mTemp, &mMirror, &mCamera);
		mView = mTemp;

		d3d_NextFrameCode(pContext);
		g_CurFrameCode = pContext->m_FrameCode;
		g_CurObjectFrameCode = g_pStruct->GetNextFrameCode();

		// Put the polygon in the stencil buffer.
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_STENCILENABLE, TRUE);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_STENCILPASS, D3DSTENCILOP_REPLACE);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_STENCILFUNC, D3DCMP_ALWAYS);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_STENCILREF, 1);

		g_ClipFlags = 0x3F;
		if(d3d_DrawPolyFlat2(pPortal->m_pPoly, &pVerts, &nVerts, pPortal->m_pTransform))
		{
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_STENCILREF, 1);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_STENCILPASS, D3DSTENCILOP_KEEP);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_STENCILFUNC, D3DCMP_EQUAL);

			// Draw the polygon at the end of the view, to clear the depth
			// buffer. Get its rectangle on the screen.
			fMinX = 100000.0f;
			fMinY = 100000.0f;
			fMinZ = 100000.0f;
			fMaxX = -100000.0f;
			fMaxY = -100000.0f;
			fMaxZ = -100000.0f;

			fRHW = 1.0f / (g_ViewParams.m_FarZ - 1.0f);
			fZ = ((g_ViewParams.m_FarZ - 1.0f) * g_ViewParams.m_fProjZ + g_ViewParams.m_fProjZW) * fRHW;

			for(i=0; i < nVerts; i++)
			{
				pVerts[i].m_Color[2] = 0xFF;
				pVerts[i].m_Color[1] = 0;
				pVerts[i].m_Color[0] = 0;
				pVerts[i].m_fRHW = fRHW;
				pVerts[i].m_vPos.z = fZ;

				fMinX = MIN(fMinX, pVerts[i].m_vPos.x);
				fMinY = MIN(fMinY, pVerts[i].m_vPos.y);
				fMinZ = MIN(fMinZ, pVerts[i].m_vPos.z);
				fMaxX = MAX(fMaxX, pVerts[i].m_vPos.x);
				fMaxY = MAX(fMaxY, pVerts[i].m_vPos.y);
				fMaxZ = MAX(fMaxZ, pVerts[i].m_vPos.z);
			}

			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, TRUE);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS);
			g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
				D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);

			if(!g_bUseStencil || g_CV_ShowPortalBounds)
			{
				g_pD3DDevice->SetRenderState(D3DRENDERSTATE_STENCILENABLE, FALSE);
				g_pD3DDevice->SetRenderState(D3DRENDERSTATE_STENCILFUNC, D3DCMP_EQUAL);
			}

			// Draw the view.
			savedParams = g_ViewParams;

			d3d_InitViewBox(&viewBox, 7.0f, pDesc->m_FarZ, &g_ViewParams, fMinX, fMinY, fMaxX, fMaxY);
			d3d_InitViewParams(&g_ViewParams, &viewBox, fMinX, fMinY, fMaxX, fMaxY, &mView, DVector(1.0f, 1.0f, 1.0f));

			g_ViewParams.SetMirror(pDesc == NULL);
			g_ViewParams.m_bDrawHidden = TRUE;

			pVisibleSet = d3d_GetVisibleSet();
			oldFlags = pVisibleSet->m_Flags & VSFLAG_REBUILD;
			pVisibleSet->m_Flags &= ~VSFLAG_REBUILD;

			oldLightMap = g_CV_LightMap;
			if(!g_CV_PortalLightMap)
				g_CV_LightMap = 0;

			d3d_DrawScene(pDesc);

			g_CV_LightMap = oldLightMap;
			pVisibleSet->m_Flags |= oldFlags;
			g_ViewParams = savedParams;

			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS);
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
		}

		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_STENCILENABLE, FALSE);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawSceneMirrors   [0x1001d400]
//
//	PURPOSE:	The function that g_pfnDrawMirrors has (name ours).
// ----------------------------------------------------------------------- //

void d3d_DrawSceneMirrors()
{
	d3d_DrawMirrors(g_pSceneDesc, d3d_GetVisibleSet());
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_RenderScene   [0x1001d420]
//
//	PURPOSE:	Draws the scene of a frame (RenderStruct 0x90).
// ----------------------------------------------------------------------- //

int d3d_RenderScene(void *pContext)
{
	SceneDesc *pDesc = (SceneDesc*)pContext;
	ClipVert clipScratch[375];
	CBaseCounter counter;
	TextureData *pTex;
	TextureMipData *pMip;
	DBOOL bFlag;
	BYTE *pDest, *pDestLine, *pSrc, *pSrcLine;
	DWORD x, y;
	TexColor *pColor;
	float fFrameTime;

	if(!pDesc || !g_pFrontBuffer || !g_pD3DDevice || !g_pDirectDraw || !g_bIn3D)
		return(0);

	g_bSaturate = g_CV_Saturate;
	if((!g_bForce1Pass && !g_CV_FogEnable) || !g_D3DCaps.m_bTBlendModulate2X)
		g_bSaturate = FALSE;

	if(g_bInOptimized2D)
	{
		AddDebugMessage(0, "Error: tried to render 3D while in optimized 2D mode.");
		return(0);
	}

	g_bDrawPortals = (g_CV_DrawPortals && d3d_CanDrawPortals()) ? TRUE : FALSE;

	g_WarbleTable.Update(pDesc);

	fFrameTime = pDesc->m_FrameTime;
	if(fFrameTime < 0.0f)
		fFrameTime = 0.001f;
	else if(fFrameTime > 0.5f)
		fFrameTime = 0.5f;

	g_fEnvPanTimeX += fFrameTime;
	g_fEnvPanTimeZ += fFrameTime;

	// Restore the surfaces if they are lost.
	if(g_pFrontBuffer->IsLost() == DDERR_SURFACELOST)
	{
		if(g_pFrontBuffer->Restore() == DD_OK)
		{
			g_pBackBuffer->Restore();
			g_pZBuffer->Restore();
			d3d_FreeTextures();
		}
	}

	if(!g_bLightSaturateSet || g_CV_LightSaturate != g_LastLightSaturate)
	{
		lm_SetLightSaturate(g_CV_LightSaturate);
		g_bLightSaturateSet = TRUE;
		g_LastLightSaturate = g_CV_LightSaturate;
	}

	g_100454f8 = g_CV_EnvPanSpeed * pDesc->m_Pos.x + 0.5f;
	g_100454f4 = g_CV_EnvPanSpeed * pDesc->m_Pos.z + 0.5f;
	g_100454ec = g_100454f0 = (1.0f / 254.0f) / g_CV_EnvScale;

	if(d3d_InitFrame(pDesc, clipScratch))
	{
		// Make the model light table from the texture of the world.
		if(g_pModelLightTableTexture != *(void**)g_pGlobalPan)
		{
			g_pModelLightTableTexture = NULL;
			if(g_pModelLightTable)
			{
				dfree(g_pModelLightTable);
				g_pModelLightTable = NULL;
			}

			if(*(void**)g_pGlobalPan)
			{
				pTex = ((GetTextureFn)g_pStruct->GetTexture)(*(void**)g_pGlobalPan, &bFlag);
				if(pTex)
				{
					pMip = &pTex->m_Mips[0];
					g_pModelLightTable = (BYTE*)dalloc(pMip->m_Width * pMip->m_Height);
					if(g_pModelLightTable)
					{
						pDestLine = g_pModelLightTable;
						pSrcLine = pMip->m_Data;
						y = pMip->m_Height;
						while(y--)
						{
							pDest = pDestLine;
							pSrc = pSrcLine;
							x = pMip->m_Width;
							while(x--)
							{
								pColor = &((TexPalette*)pTex->m_pPalette)->m_Colors[*pSrc++];
								*pDest++ = (BYTE)(((int)pColor->m_R + pColor->m_G + pColor->m_B) / 3);
							}

							pDestLine += pMip->m_Width;
							pSrcLine += pMip->m_Pitch;
						}
					}

					g_ModelLightTableWidth = pMip->m_Width;
					g_ModelLightTableHeight = pMip->m_Height;
					g_ModelLightTableMaxX = pMip->m_Width - 1;
					g_ModelLightTableMaxY = pMip->m_Height - 1;
					g_pModelLightTableTexture = *(void**)g_pGlobalPan;
					g_pStruct->FreeTexture(*(void**)g_pGlobalPan);
				}
			}
		}

		// Make the light tables again if the light scale changed.
		if(FLOAT_DIFF(g_vLastLightScale.x, g_vLightScale.x) > 0.001f ||
			FLOAT_DIFF(g_vLastLightScale.y, g_vLightScale.y) > 0.001f ||
			FLOAT_DIFF(g_vLastLightScale.z, g_vLightScale.z) > 0.001f)
		{
			d3d_BuildLightTable(g_LightTableR, g_vLightScale.x);
			d3d_BuildLightTable(g_LightTableG, g_vLightScale.y);
			d3d_BuildLightTable(g_LightTableB, g_vLightScale.z);
			g_vLastLightScale = g_vLightScale;
		}

		g_pPolyGroups = NULL;
		g_pGouraudPolies = NULL;
		g_pDeferredPolies = NULL;
		g_pWarblePolies = NULL;
		g_nTLVertPool14 = 0;
		g_pStruct->m_nTrisDrawn = 0;
		g_pStruct->m_nPolysDrawn = 0;
		g_PortalMgr.m_nPortals = 0;

		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FILLMODE,
			g_CV_Wireframe ? D3DFILL_WIREFRAME : D3DFILL_SOLID);

		if(!g_CV_ShowPortalBounds)
		{
			g_pfnDrawMirrors = d3d_DrawSceneMirrors;
			d3d_DrawScene(pDesc);
			g_pfnDrawMirrors = NULL;
		}

		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FILLMODE, D3DFILL_SOLID);

		if(g_CV_ShowTextureCounts)
		{
			AddDebugMessage(0, "Texture changes: %d", g_nTextureBinds);
			AddDebugMessage(0, "Texture uploads: %d", g_nTextureUploads);
		}

		if(g_CV_ShowPolyCounts)
		{
			g_pStruct->ConsolePrint("World Polies Processed: %d", g_nWorldPoliesProcessed);
			g_pStruct->ConsolePrint("World Polies Drawn: %d", g_nWorldPoliesDrawn);
			g_pStruct->ConsolePrint("Num Light Tests: %d", g_nLightTests);
			g_pStruct->ConsolePrint("Num Lit Polies: %d (textured and uploaded: %d)", g_nLitPolies, g_nLitPoliesUploaded);
			g_pStruct->ConsolePrint("Model triangles drawn: %d", g_nModelTrisDrawn);
			g_pStruct->ConsolePrint("Particles drawn: %d", g_nParticlesDrawn);
			g_pStruct->ConsolePrint("Num Clip Tests: %d", g_nClipTests);
			g_pStruct->ConsolePrint("Visible Leaves: %d", g_nLeavesVisible);
			g_pStruct->ConsolePrint("Sky Portals: %d", g_nSkyPortals);
			g_pStruct->ConsolePrint("Sky Polies (fragments): %d", g_nSkyPolies);
			g_pStruct->ConsolePrint("Visible lights: %d, rejected: %d", g_nDynamicLights, g_nLightPolysRejected);
			g_pStruct->ConsolePrint("Texture upload saves: %d", g_nTextureUploadSaves);
			g_pStruct->ConsolePrint("Triangles: %d", g_nTrianglesDrawn);
		}

		if(g_CV_ShowFillInfo)
		{
			g_pStruct->ConsolePrint("Tri area drawn: %.3f", g_fFillArea);
			g_pStruct->ConsolePrint("Overdraw: %.3f", g_fFillArea /
				(float)((g_ViewParams.m_Right - g_ViewParams.m_Left) * (g_ViewParams.m_Bottom - g_ViewParams.m_Top)));
		}
	}

	// Make the warble table again if the scale changed.
	if(!g_bWarbleScaleSet || g_LastWarbleScale != g_CV_WarbleScale)
	{
		AddDebugMessage(9, "Rebuilding warble table");
		d3d_RebuildWarbleTable();
		g_bWarbleScaleSet = TRUE;
		g_LastWarbleScale = g_CV_WarbleScale;
	}

	g_fWarbleSpeed += g_CV_WarbleSpeed * g_pSceneDesc->m_FrameTime;
	g_fWarbleScale = (float)(g_fWarbleSpeed - floor(g_fWarbleSpeed));

	g_nFramesSinceClear++;
	return(0);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_InitDraw   [0x10012620]
// ----------------------------------------------------------------------- //

void d3d_InitDraw()
{
	d3d_InitWorldBanks();
	sb_Init(&g_ClipVertBank, 0x100, 0x10);
	sb_Init(&g_PolyGroupBank, 0xc, 0x64);
	sb_Init2(&g_DeferredPolyBank, sizeof(DeferredPoly), 0x80, 0x300);
	g_TLVertPool = NULL;
	g_bDrawSkyBox = FALSE;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TermDraw   [0x100125b0]
// ----------------------------------------------------------------------- //

void d3d_TermDraw()
{
	d3d_TermWorldBanks();
	sb_Term(&g_ClipVertBank);
	sb_Term(&g_PolyGroupBank);
	sb_Term(&g_DeferredPolyBank);

	if(g_TLVertPool)
	{
		dfree(g_TLVertPool);
		g_TLVertPool = NULL;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetSkyBoxVert   [0x1001dc60]
// ----------------------------------------------------------------------- //

SkyBoxVert* d3d_SetSkyBoxVert(SkyBoxVert *pVert, float x, float y, float z, float u, float v)
{
	pVert->x = x;
	pVert->y = y;
	pVert->z = z;
	pVert->u = u;
	pVert->v = v;
	return(pVert);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupSkyBox   [0x1001dc90]
//
//	PURPOSE:	Makes the 12 triangles of the sky box (name ours).
// ----------------------------------------------------------------------- //

void d3d_SetupSkyBox()
{
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[0], -2.0f, -1.25f, -2.0f, 0.0039f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[1], -2.0f, -1.25f, 2.0f, 0.0039f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[2], 2.0f, -1.25f, -2.0f, 0.9961f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[3], -2.0f, -1.25f, 2.0f, 0.0039f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[4], 2.0f, -1.25f, 2.0f, 0.9961f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[5], 2.0f, -1.25f, -2.0f, 0.9961f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[6], -2.0f, -1.25f, -2.0f, 0.0039f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[7], -2.0f, 1.25f, -2.0f, 0.0039f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[8], -2.0f, -1.25f, 2.0f, 0.9961f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[9], -2.0f, 1.25f, -2.0f, 0.0039f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[10], -2.0f, -1.25f, 2.0f, 0.9961f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[11], -2.0f, 1.25f, 2.0f, 0.9961f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[12], -2.0f, -1.25f, 2.0f, 0.0039f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[13], -2.0f, 1.25f, 2.0f, 0.0039f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[14], 2.0f, -1.25f, 2.0f, 0.9961f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[15], -2.0f, 1.25f, 2.0f, 0.0039f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[16], 2.0f, -1.25f, 2.0f, 0.9961f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[17], 2.0f, 1.25f, 2.0f, 0.9961f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[18], 2.0f, -1.25f, 2.0f, 0.0039f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[19], 2.0f, 1.25f, 2.0f, 0.0039f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[20], 2.0f, -1.25f, -2.0f, 0.9961f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[21], 2.0f, 1.25f, 2.0f, 0.0039f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[22], 2.0f, -1.25f, -2.0f, 0.9961f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[23], 2.0f, 1.25f, -2.0f, 0.9961f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[24], 2.0f, -1.25f, -2.0f, 0.0039f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[25], 2.0f, 1.25f, -2.0f, 0.0039f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[26], -2.0f, -1.25f, -2.0f, 0.9961f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[27], 2.0f, 1.25f, -2.0f, 0.0039f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[28], -2.0f, -1.25f, -2.0f, 0.9961f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[29], -2.0f, 1.25f, -2.0f, 0.9961f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[30], -2.0f, 1.25f, 2.0f, 0.0039f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[31], -2.0f, 1.25f, -2.0f, 0.0039f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[32], 2.0f, 1.25f, 2.0f, 0.9961f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[33], -2.0f, 1.25f, -2.0f, 0.0039f, 0.0039f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[34], 2.0f, 1.25f, 2.0f, 0.9961f, 0.9961f);
	d3d_SetSkyBoxVert(&g_SkyBoxVerts[35], 2.0f, 1.25f, -2.0f, 0.9961f, 0.0039f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawSkyBox   [0x1001e2d0]
//
//	PURPOSE:	Draws the sky box around the eye: two triangles for each
//				texture (name ours).
// ----------------------------------------------------------------------- //

void d3d_DrawSkyBox()
{
	ClipVert verts[3];
	ClipVert *pVerts, *pVert;
	SkyBoxVert *pSkyVert;
	DVector vPos;
	int nVerts, i, iTri, iTexture, nTris;

	d3d_UnsetTexture();

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, FALSE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, FALSE);
	if(g_CV_FogEnable)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);

	pSkyVert = g_SkyBoxVerts;
	iTexture = 0;
	nTris = 0;
	d3d_SetPolyTexture(g_SkyBoxTextures[iTexture], g_CurTextureStage);

	for(iTri=0; iTri < 12; iTri++)
	{
		for(i=0; i < 3; i++)
		{
			vPos.x = g_ViewParams.m_Pos.x + pSkyVert->x;
			vPos.y = g_ViewParams.m_Pos.y + pSkyVert->y;
			vPos.z = g_ViewParams.m_Pos.z + pSkyVert->z;
			verts[i].m_fRHW = MatVMul_H(&verts[i].m_vPos, &g_ViewParams.m_mWorldToCamera, &vPos);
			verts[i].m_fU = pSkyVert->u;
			verts[i].m_fV = pSkyVert->v;
			verts[i].m_Color[2] = 0xFF;
			verts[i].m_Color[1] = 0xFF;
			verts[i].m_Color[0] = 0xFF;
			verts[i].m_Color[3] = 0xFF;
			pSkyVert++;
		}

		pVerts = verts;
		nVerts = 3;
		if(ClipPoly(CPLANE_LEFT|CPLANE_TOP|CPLANE_RIGHT|CPLANE_BOTTOM, &pVerts, &nVerts))
		{
			pVert = pVerts;
			for(i=nVerts; i; i--)
			{
				d3d_ProjectVert(pVert, &g_ViewParams);
				pVert++;
			}

			g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
				D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
		}

		nTris++;
		if(nTris >= 2 && iTri < 11)
		{
			nTris = 0;
			iTexture++;
			d3d_SetPolyTexture(g_SkyBoxTextures[iTexture], g_CurTextureStage);
		}
	}

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, TRUE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, TRUE);
	if(g_CV_FogEnable)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, TRUE);
}
