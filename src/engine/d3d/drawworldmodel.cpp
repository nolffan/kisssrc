// drawworldmodel.cpp -- world models (the BSP objects that move).
//
// d3d.ren (KISS) 0x100305e0 .. 0x100310f0.
//
// The visibility pass gives each world model to d3d_ProcessWorldModel, which
// puts it in the visible set. The solid models use the polygon functions of
// the world (d3d_draw.cpp) with a view matrix for the model. The translucent
// models are drawn from back to front with gouraud polygons, lit by the
// dynamic lights.
//
// Related source: PH drawworldmodel.cpp


// Includes...

#include "r_types.h"
#include "visibleset.h"
#include "portals.h"
#include <math.h>
#include "d3d_state.h"


#include "common_draw.h"
#include "d3d_clip.h"
#include "drawpoly.h"
#include "texbind.h"


void	d3d_DrawPolyFlat(WorldPoly *pPoly);								// 0x1001bc80 (d3d_draw.cpp)
void	d3d_LightPoly(WorldPoly *pPoly, ClipVert *pVerts, int nVerts);	// 0x1000a8d0 (drawoverlays.cpp)

// Defines...


#define SURF_TRANSLUCENT	8

#define CLIP_NEAR			1
#define CLIP_FAR			2
#define CLIP_LEFT			4
#define CLIP_TOP			8
#define CLIP_RIGHT			0x10
#define CLIP_BOTTOM			0x20
#define CLIP_ALL			0x3f

#define NODESTACK_SIZE		1024

#define PLANE_DIST(pPlane, pt) \
	((pPlane)->m_Normal.x*(pt).x + (pPlane)->m_Normal.y*(pt).y + (pPlane)->m_Normal.z*(pt).z - (pPlane)->m_Dist)
#define MAX_WMPOLY_VERTS	40


// Functions...

static void d3d_DrawGouraudWMTree(LTObject *pObject, Node *pRoot, DWORD clipFlags);


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetWMPolyVertices   (name ours)
//
//	PURPOSE:	Gives the vertices of a polygon to draw: the T-junction
//				fixed vertices when FixTJunc is set.
// ----------------------------------------------------------------------- //

inline void d3d_GetWMPolyVertices(WorldPoly *pPoly, SPolyVertex **ppVerts, DWORD *pnVerts)
{
	if (g_CV_FixTJunc)
	{
		*ppVerts = &pPoly->m_Vertices[pPoly->m_nVertices];
		*pnVerts = pPoly->m_nExtraVertices;
	}
	else
	{
		*ppVerts = pPoly->m_Vertices;
		*pnVerts = pPoly->m_nVertices;
	}
}


// The same for lmsurfaces.cpp, which calls it. Retail has no copy of this
// function: remove it when lmsurfaces.cpp does not use it.
void d3d_GetPolyVertices(WorldPoly *pPoly, SPolyVertex **ppVerts, DWORD *pnVerts)
{
	if (g_CV_FixTJunc)
	{
		*ppVerts = &pPoly->m_Vertices[pPoly->m_nVertices];
		*pnVerts = pPoly->m_nExtraVertices;
	}
	else
	{
		*ppVerts = pPoly->m_Vertices;
		*pnVerts = pPoly->m_nVertices;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FindWorldModelPortals   [0x100307d0]
//
//	PURPOSE:	Adds the portals of a world model that face the eye to the
//				portal manager. Returns TRUE if the model has a polygon
//				that is not a portal.
// ----------------------------------------------------------------------- //

static BOOL d3d_FindWorldModelPortals(LTObject *pObject, WorldBsp *pBsp, DVector *pViewPos, DWORD clipFlags)
{
	Node *stack[NODESTACK_SIZE], **pStack;
	Node *pNode;
	WorldPoly *pPoly;
	Portal *pPortal;
	DBOOL bNormalPolies;

	bNormalPolies = FALSE;
	g_ClipFlags = clipFlags;
	pStack = stack;
	pNode = pBsp->m_RootNode;

	for (;;)
	{
		while (pNode->m_Flags & (NF_IN|NF_OUT))
		{
			if (pStack == stack)
				return(bNormalPolies);

			pNode = *--pStack;
		}

		if (PLANE_DIST(pNode->m_pPlane, *pViewPos) > 0.0001f)
		{
			pPoly = pNode->m_pPoly;
			if (pPoly)
			{
				if (g_bDrawPortals && pPoly->m_pSurface->m_Unknown_0x58 != PORTAL_NONE)
				{
					if (g_PortalMgr.m_bAddPortals && g_ViewParams.m_bDrawHidden != 1 &&
						g_PortalMgr.m_nPortals < g_PortalMgr.m_nMaxPortals)
					{
						pPortal = g_PortalMgr.m_Portals[g_PortalMgr.m_nPortals];
						pPortal->m_pPoly = pPoly;
						pPortal->m_pTransform = &((WorldModelInstance*)pObject)->m_Transform;
						pPortal->m_bDistSet = 0;
						pPortal->m_bCenterSet = 0;
						pPortal->m_SurfaceFlags = pPoly->m_pSurface->m_Flags;
						pPortal->m_Flags = pPoly->m_pSurface->m_Unknown_0x5a;
						g_PortalMgr.m_nPortals++;
					}
				}
				else
				{
					bNormalPolies = TRUE;
				}
			}
		}

		if (!(pNode->m_Sides[0]->m_Flags & (NF_IN|NF_OUT)))
			*pStack++ = pNode->m_Sides[0];

		pNode = pNode->m_Sides[1];
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProcessWorldModel   [0x100305e0]
//
//	PURPOSE:	Puts a visible world model in the visible set.
//				d3d_DrawWorldModels moves the translucent models to
//				their set.
// ----------------------------------------------------------------------- //

void d3d_ProcessWorldModel(LTObject *pObject)
{
	WorldModelInstance *pObj;
	DMatrix mSavedView, mSavedFull;
	DVector vCamPos;
	BOOL bDraw;

	pObj = (WorldModelInstance*)pObject;
	if (pObject->m_Flags2 & 4)
	{
		mSavedView = g_ViewParams.m_mWorldToCamera;
		mSavedFull = g_ViewParams.m_mFullTransform;
		MatMul(&g_ViewParams.m_mWorldToCamera, &mSavedView, &pObj->m_Transform);
		MatMul(&g_ViewParams.m_mFullTransform, &g_ViewParams.m_DeviceTimesProjection, &g_ViewParams.m_mWorldToCamera);

		// The camera position in the space of the world model.
		MatVMul_H(&vCamPos, &pObj->m_BackTransform, &g_ViewParams.m_Pos);

		bDraw = d3d_FindWorldModelPortals(pObject, pObj->m_pWorldData->m_pWorldBsp, &vCamPos, CLIP_ALL);

		g_ViewParams.m_mWorldToCamera = mSavedView;
		g_ViewParams.m_mFullTransform = mSavedFull;

		if (bDraw == TRUE)
			d3d_GetVisibleSet()->m_SolidWorldModels.Add(pObject);
	}
	else
	{
		d3d_GetVisibleSet()->m_SolidWorldModels.Add(pObject);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetPolyTexture
//
//	PURPOSE:	Binds a texture to the current texture stage. It gives
//				FALSE when the texture cannot be loaded. (Inline: 0x100282f0
//				has the only copy.)
// ----------------------------------------------------------------------- //

inline BOOL d3d_SetPolyTexture(SharedTexture *pTexture)
{
	DWORD stage;
	RTexture *pData, *pFirst;

	if (!pTexture)
	{
		if (g_pCurTexture[g_CurTextureStage])
		{
			// RETAIL BUG: this clears stage 0, not g_CurTextureStage.
			g_pD3DDevice->SetTexture(0, NULL);
			g_pCurTexture[g_CurTextureStage] = NULL;
		}

		return(TRUE);
	}

	stage = g_CurTextureStage;
	if (pTexture->m_pRenderData)
	{
		for (pData=pTexture->m_pRenderData; pData; pData=pData->m_pNext)
		{
			if (pData->m_Stage == (BYTE)stage)
				break;
		}

		if (pData)
		{
			if (pData == g_pCurTexture[stage])
				return(TRUE);

			goto Bind;
		}
	}

	pFirst = pTexture->m_pRenderData;
	if (!pFirst)
	{
		pData = d3d_SetTexture(pTexture, stage, 0);
		if (!pData)
			return(FALSE);
	}
	else
	{
		pData = d3d_SetTexture(pTexture, stage, 1);
		if (!pData)
			return(FALSE);

		pData->m_pNext = pFirst->m_pNext;
		pFirst->m_pNext = pData;
	}

Bind:
	g_pCurTexture[pData->m_Stage] = pData;
	if (pData->m_FrameCode != g_CurFrameCode)
	{
		dl_Remove(&pData->m_Link);
		dl_Insert(g_TextureList.m_pPrev, &pData->m_Link);
		g_pStruct->m_nTrisDrawn += pData->m_MemoryUse;
		pData->m_FrameCode = g_CurFrameCode;
	}

	g_pD3DDevice->SetTexture(pData->m_Stage, pData->m_pD3DTexture);
	g_nTextureBinds++;
	g_TextureScale[pData->m_Stage][0] = pData->m_fInvWidth;
	g_TextureScale[pData->m_Stage][1] = pData->m_fInvHeight;
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawTranslucentWorldModel   [0x10030d00]
// ----------------------------------------------------------------------- //

static void d3d_DrawTranslucentWorldModel(ViewParams *pParams, LTObject *pObject)
{
	WorldModelInstance *pObj;
	DMatrix mSavedView, mSavedFull;

	mSavedView = pParams->m_mWorldToCamera;
	mSavedFull = pParams->m_mFullTransform;
	pObj = (WorldModelInstance*)pObject;

	MatMul(&pParams->m_mWorldToCamera, &mSavedView, &pObj->m_Transform);
	MatMul(&pParams->m_mFullTransform, &pParams->m_DeviceTimesProjection, &pParams->m_mWorldToCamera);

	d3d_DrawGouraudWMTree(pObject, pObj->m_pWorldData->m_pWorldBsp->m_RootNode, CLIP_ALL);

	pParams->m_mWorldToCamera = mSavedView;
	pParams->m_mFullTransform = mSavedFull;
}


// ----------------------------------------------------------------------- //
// Small inline parts of the vertex copy (names ours).
// ----------------------------------------------------------------------- //

inline void d3d_SetWMVertPos(ClipVert *pVert, DVector *pPos)
{
	pVert->m_vPos.x = pPos->x;
	pVert->m_vPos.y = pPos->y;
	pVert->m_vPos.z = pPos->z;
}

inline void d3d_SetWMVertColor(ClipVert *pVert, SPolyVertex *pSrc)
{
	pVert->m_Color[2] = g_LightTableR[pSrc->m_ColorR];
	pVert->m_Color[1] = g_LightTableG[pSrc->m_ColorG];
	pVert->m_Color[0] = g_LightTableB[pSrc->m_ColorB];
	pVert->m_Color[3] = g_CurObjectAlpha;
}

inline void d3d_SetWMVertUV(ClipVert *pVert, float u, float v)
{
	pVert->m_fU = u;
	pVert->m_fV = v;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawGouraudWMTree   [0x10030db0]
//
//	PURPOSE:	Draws the polygons of a world model BSP as gouraud
//				polygons, with the dynamic lights. A polygon that is a
//				portal goes to the visible set.
//
// NEAR: the flow is the same. Retail calls d3d_FindStageTexture, and our
// copy is expanded. The registers and the stack slots differ.
// ----------------------------------------------------------------------- //

static void d3d_DrawGouraudWMTree(LTObject *pObject, Node *pRoot, DWORD clipFlags)
{
	Node *stack[NODESTACK_SIZE], **pStack;
	WorldPoly *pPoly;
	ClipVert verts[MAX_WMPOLY_VERTS], *pVerts, *pOut;
	SPolyVertex *pSrc;
	int nVerts, i;

	g_ClipFlags = clipFlags;
	pStack = stack;

	for (;;)
	{
		while (pRoot->m_Flags & (NF_IN|NF_OUT))
		{
			if (pStack == stack)
				return;

			pRoot = *--pStack;
		}

		pPoly = pRoot->m_pPoly;
		if (pPoly && !(pPoly->m_pSurface->m_Flags & SURF_INVISIBLE))
		{
			if (g_bDrawPortals && pPoly->m_pSurface->m_Unknown_0x58 != PORTAL_NONE)
			{
				d3d_GetVisibleSet()->AddPortalPoly(pPoly, &((WorldModelInstance*)pObject)->m_Transform);
				goto NextNode;
			}

			// The vertices.
			d3d_GetWMPolyVertices(pPoly, &pSrc, (DWORD*)&nVerts);

			pOut = verts;
			for (i=nVerts; (DWORD)i > 0; i--)
			{
				d3d_SetWMVertPos(pOut, &pSrc->m_Vertex->m_Vec);
				d3d_SetWMVertColor(pOut, pSrc);
				d3d_SetWMVertUV(pOut, pSrc->m_U, pSrc->m_V);
				pOut++;
				pSrc++;
			}

			// The dynamic lights.
			pVerts = verts;
			d3d_LightPoly(pPoly, verts, nVerts);

			g_ClipFlags = CLIP_ALL;
			if (!d3d_XFormClipPoly(&pVerts, &nVerts, &g_ViewParams, 0))
				goto NextNode;

			// The texture.
			if (pPoly->m_pSurface->m_pTexture)
			{
				if (!d3d_SetPolyTexture(pPoly->m_pSurface->m_pTexture, g_CurTextureStage))
				{
					d3d_DrawPolyFlat(pPoly);
					goto NextNode;
				}
			}
			else
			{
				d3d_DisableStageTexture();
			}

			pOut = pVerts;
			for (i=nVerts; i; i--)
			{
				d3d_SetWMVertUV(pOut, pOut->m_fU * g_TextureScale[0][0], pOut->m_fV * g_TextureScale[0][1]);
				pOut++;
			}

			g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
				D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);
		}

NextNode:
		if (!(pRoot->m_Sides[0]->m_Flags & (NF_IN|NF_OUT)))
			*pStack++ = pRoot->m_Sides[0];

		pRoot = pRoot->m_Sides[1];
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawWorldModelPolies   [0x10030900]
//
//	PURPOSE:	Gives the polygons of a world model that face the eye to
//				the draw functions.
// ----------------------------------------------------------------------- //

static void d3d_DrawWorldModelPolies(LTObject *pObject, WorldBsp *pBsp, DVector *pViewPos, DWORD clipFlags)
{
	Node *stack[NODESTACK_SIZE], **pStack;
	Node *pNode;
	WorldPoly *pPoly;

	g_ClipFlags = clipFlags;
	pStack = stack;
	pNode = pBsp->m_RootNode;

	for (;;)
	{
		while (pNode->m_Flags & (NF_IN|NF_OUT))
		{
			if (pStack == stack)
				return;

			pNode = *--pStack;
		}

		if (PLANE_DIST(pNode->m_pPlane, *pViewPos) > 0.0001f)
		{
			pPoly = pNode->m_pPoly;
			if (pPoly &&
				!((pPoly->m_pSurface->m_Flags & SURF_UNKNOWN400000) && g_ViewParams.m_bDrawHidden == 1) &&
				!(pPoly->m_pSurface->m_Flags & SURF_INVISIBLE))
			{
				if (g_bDrawPortals && pPoly->m_pSurface->m_Unknown_0x58 != PORTAL_NONE)
				{
					d3d_GetVisibleSet()->AddPortalPoly(pPoly, &((WorldModelInstance*)pObject)->m_Transform);
				}
				else
				{
					g_nWorldPoliesProcessed++;
					d3d_DrawWorldPoly(pPoly);
				}
			}
		}

		if (!(pNode->m_Sides[0]->m_Flags & (NF_IN|NF_OUT)))
			*pStack++ = pNode->m_Sides[0];

		pNode = pNode->m_Sides[1];
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawWorldModels   [0x10030aa0]
//
//	PURPOSE:	Draws the solid world models with the polygon functions of
//				the world. A model with a translucent surface goes to
//				the translucent set.
// ----------------------------------------------------------------------- //

void d3d_DrawWorldModels()
{
	VisibleSet *pVisibleSet;
	WorldModelInstance *pObj;
	WorldBsp *pBsp;
	DMatrix mSavedView, mSavedFull;
	DVector vCamPos;
	DWORD i;

	pVisibleSet = d3d_GetVisibleSet();
	pVisibleSet->m_TranslucentWorldModels.ClearSet();

	for (i=0; i < pVisibleSet->m_SolidWorldModels.m_nObjects; i++)
	{
		pObj = (WorldModelInstance*)pVisibleSet->m_SolidWorldModels.m_pObjects[i];

		if (!(pObj->m_Flags & FLAG_VISIBLE))
			continue;

		if (g_ViewParams.m_bDrawHidden && (pObj->m_Flags2 & 8))
			continue;

		pBsp = pObj->m_pWorldData->m_pOriginalBsp;
		if (pBsp->m_nPolies > 0 && (pBsp->m_Polies[0]->m_pSurface->m_Flags & SURF_TRANSLUCENT))
		{
			pVisibleSet->m_TranslucentWorldModels.Add(pObj);
			continue;
		}

		mSavedView = g_ViewParams.m_mWorldToCamera;
		mSavedFull = g_ViewParams.m_mFullTransform;
		MatMul(&g_ViewParams.m_mWorldToCamera, &mSavedView, &pObj->m_Transform);
		MatMul(&g_ViewParams.m_mFullTransform, &g_ViewParams.m_DeviceTimesProjection, &g_ViewParams.m_mWorldToCamera);

		d3d_SetDrawMode(0);

		// The camera position in the space of the world model.
		MatVMul_H(&vCamPos, &pObj->m_BackTransform, &g_ViewParams.m_Pos);

		d3d_DrawWorldModelPolies(pObj, pObj->m_pWorldData->m_pWorldBsp, &vCamPos, CLIP_ALL);
		d3d_DrawWorldPolies(0);

		g_ViewParams.m_mWorldToCamera = mSavedView;
		g_ViewParams.m_mFullTransform = mSavedFull;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawTranslucentWorldModels   [0x10030ce0]
// ----------------------------------------------------------------------- //

void d3d_DrawTranslucentWorldModels()
{
	d3d_GetVisibleSet()->m_TranslucentWorldModels.Draw(&g_ViewParams, d3d_DrawTranslucentWorldModel);
}
