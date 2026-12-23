// drawworldmodel.cpp -- world models (the BSP objects that move).
//
// d3d.ren 0x10027640 .. 0x10029e50: 7 functions, 10256 bytes.
//
// The world models: the module table types 2 and 9 (0x10027690,
// 0x100276c0) put each visible world model in one of two lists. The
// opaque list is drawn with the lightmap polygon drawers of d3d_draw
// (0x10028f40). The translucent list is drawn with gouraud polygons, lit
// by the dynamic lights, clipped and projected here (0x10027770,
// 0x100282f0).
//
// Evidence: The module table; .bss 0x100477b0 .. 0x100477c8 (the two
// lists) is used only here. 0x10027770 and 0x100282f0 have only a
// register entry (static functions under /Qip).
//
// Flags: this file needs "/Qip /O2" (not the /O1 of the .dsp). /O1 gives
// an ebp frame to the loops with double spills, calls _sqrt (retail has
// an inline fsqrt) and copies a DMatrix with "rep movs" (retail copies it
// with mov pairs). Without /Qip, 0x10027770 and 0x100282f0 get no
// register entry.
//
// Related source: PH drawworldmodel.cpp
//
// Functions (retail address, size, name):
//   0x10027640    80  d3d_GetPolyVertices
//   0x10027690    48  d3d_WorldModelPreFrame (module table type 2)
//   0x100276c0   176  d3d_ProcessWorldModel (module table types 2 and 9)
//   0x10027770  2944  d3d_DrawTranslucentWMList (static, register entry)
//   0x100282f0  3152  d3d_DrawGouraudWMTree (static, register entry)
//   0x10028f40  3824  d3d_DrawWorldModels (the csv row 0x10029bcc is a
//                     label in it)
//   0x10029e30    32  d3d_DrawTranslucentWorldModels


// Includes...

#include "r_types.h"
#include "visibleset.h"
#include "portals.h"
#include <math.h>
#include "d3d_state.h"


#include "common_draw.h"
#include "drawpoly.h"

// StdLith struct_bank.h.


// A dynamic light that touches a polygon (a singly linked list).


// A link of an object queue (0x10 bytes, from g_ObjectLinkBank).


// The view state (common_draw.cpp, 0x3c0 bytes).


// d3d_SetDrawMode (0x100119c0) and d3d_DrawWorldPolies (0x10011a40) are in d3d_state.h.
void	d3d_DrawPolyFlat(WorldPoly *pPoly);	// 0x10010e20 (d3d_draw.cpp)

// The six clippers (drawmodel_tri.cpp). The first argument is not used.
int		ClipNear(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut);	// 0x10005f20
int		ClipLeft(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut);	// 0x100061f0
int		ClipTop(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut);		// 0x100064c0
int		ClipRight(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut);	// 0x10006780
int		ClipBottom(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut);	// 0x10006a40
int		ClipFar(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut);		// 0x10006d10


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


// Globals... (static: .bss is in the order of definition)


// Functions...

static void d3d_DrawGouraudWMTree(LTObject *pObject, Node *pRoot, DWORD clipFlags);


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetPolyVertices   [0x10027640]
//
//	PURPOSE:	Gives the vertices of a polygon to draw: the T-junction
//				fixed vertices when FixTJunc is set.
// ----------------------------------------------------------------------- //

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
						pPortal->m_UnknownAC0 = 0;
						pPortal->m_UnknownAB0 = 0;
						pPortal->m_SurfaceFlags = pPoly->m_pSurface->m_Flags;
						pPortal->m_UnknownACC = pPoly->m_pSurface->m_Unknown_0x5a;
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
//	ROUTINE:	d3d_TransformClipProject
//
//	PURPOSE:	Transforms the vertices to the view, clips them and
//				projects them to the screen. It gives FALSE when nothing is
//				left. (Inline: 0x100282f0 has the only copy.)
// ----------------------------------------------------------------------- //

inline BOOL d3d_TransformClipProject(D3DTLVERTEX **ppVerts, DWORD *pnVerts, DWORD clipFlags)
{
	D3DTLVERTEX *pOut, *pVerts, *pBuf;
	DWORD i, nVerts, flags;
	float x, y, z, rhw;

	g_ClipFlags = clipFlags;

	// The transform.
	pOut = *ppVerts;
	for (i=*pnVerts; i; i--)
	{
		x = pOut->sx;
		y = pOut->sy;
		z = pOut->sz;
		pOut->sz = g_ViewParams.m_mWorldToCamera.m[2][0]*x + g_ViewParams.m_mWorldToCamera.m[2][1]*y + g_ViewParams.m_mWorldToCamera.m[2][2]*z + g_ViewParams.m_mWorldToCamera.m[2][3];
		pOut->sy = g_ViewParams.m_mWorldToCamera.m[1][0]*x + g_ViewParams.m_mWorldToCamera.m[1][1]*y + g_ViewParams.m_mWorldToCamera.m[1][2]*z + g_ViewParams.m_mWorldToCamera.m[1][3];
		pOut->sx = g_ViewParams.m_mWorldToCamera.m[0][0]*x + g_ViewParams.m_mWorldToCamera.m[0][1]*y + g_ViewParams.m_mWorldToCamera.m[0][2]*z + g_ViewParams.m_mWorldToCamera.m[0][3];
		pOut++;
	}

	// The clip.
	pBuf = (D3DTLVERTEX*)g_pClipScratch;
	pVerts = *ppVerts;
	nVerts = *pnVerts;
	flags = g_ClipFlags;
	if (flags & CLIP_NEAR)
	{
		DWORD unused;
		if (!ClipNear(&unused, (ClipVert**)&pVerts, (int*)&nVerts, (ClipVert**)&pBuf))
			return(FALSE);
	}
	if (flags & CLIP_LEFT)
	{
		DWORD unused;
		if (!ClipLeft(&unused, (ClipVert**)&pVerts, (int*)&nVerts, (ClipVert**)&pBuf))
			return(FALSE);
	}
	if (flags & CLIP_TOP)
	{
		DWORD unused;
		if (!ClipTop(&unused, (ClipVert**)&pVerts, (int*)&nVerts, (ClipVert**)&pBuf))
			return(FALSE);
	}
	if (flags & CLIP_RIGHT)
	{
		DWORD unused;
		if (!ClipRight(&unused, (ClipVert**)&pVerts, (int*)&nVerts, (ClipVert**)&pBuf))
			return(FALSE);
	}
	if (flags & CLIP_BOTTOM)
	{
		DWORD unused;
		if (!ClipBottom(&unused, (ClipVert**)&pVerts, (int*)&nVerts, (ClipVert**)&pBuf))
			return(FALSE);
	}
	if (flags & CLIP_FAR)
	{
		DWORD unused;
		if (!ClipFar(&unused, (ClipVert**)&pVerts, (int*)&nVerts, (ClipVert**)&pBuf))
			return(FALSE);
	}

	*pnVerts = nVerts;
	*ppVerts = pVerts;

	// The projection.
	pOut = *ppVerts;
	for (i=*pnVerts; i; i--)
	{
		rhw = 1.0f / pOut->sz;
		pOut->rhw = rhw;
		pOut->sx = (pOut->sx*g_ViewParams.m_fProjX + pOut->sz*g_ViewParams.m_fProjXZ) * rhw;
		pOut->sy = (pOut->sy*g_ViewParams.m_fProjY + pOut->sz*g_ViewParams.m_fProjYZ) * rhw;
		pOut->sz = (pOut->sz*g_ViewParams.m_fProjZ + g_ViewParams.m_fProjZW) * rhw;
		pOut++;
	}

	return(TRUE);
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
		pData = (RTexture*)d3d_SetTexture(pTexture, stage, 0);
		if (!pData)
			return(FALSE);
	}
	else
	{
		pData = (RTexture*)d3d_SetTexture(pTexture, stage, 1);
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
//	ROUTINE:	d3d_DrawGouraudWMTree   [0x100282f0]
//
//	PURPOSE:	Draws the polygons of a world model BSP as gouraud
//				polygons: the vertex colors, the dynamic lights, the
//				transform, the clip and the projection.
//
// NEAR: 3056 of 3152 bytes. The flow is the same. The register and
// slot allocation differs: retail keeps pPoly, the light position and
// the light colors (as doubles) in stack slots, and its vertex loop
// counts down in ebp. The transform, clip and projection are an inline
// function with pointers to pVerts and nVerts (retail uses esi and edi
// for these pointers).
// ----------------------------------------------------------------------- //

static void d3d_DrawGouraudWMTree(LTObject *pObject, Node *pRoot, DWORD clipFlags)
{
	Node *stack[NODESTACK_SIZE], **pStack;
	Node *pNode;
	WorldPoly *pPoly;
	D3DTLVERTEX verts[MAX_WMPOLY_VERTS], *pVerts, *pOut;
	SPolyVertex *pSrc;
	DWORD nVerts, i;
	LightLink *pLightLink;
	LTObject *pLight;
	DPlane *pPlane;
	float dist, radius, distSqr, scale, oneOverRadius, radiusSqr;
	float lx, ly, lz, dx, dy, dz;
	float fR, fG, fB;
	DWORD r, g, b;
	long newR, newG, newB;

	g_ClipFlags = clipFlags;
	pStack = stack;
	pNode = pRoot;

	for (;;)
	{
		while (pNode->m_Flags & (NF_IN|NF_OUT))
		{
			if (pStack == stack)
				return;

			pNode = *--pStack;
		}

		pPoly = pNode->m_pPoly;
		if (pPoly && !(pPoly->m_pSurface->m_Flags & SURF_INVISIBLE))
		{
			// The vertices.
			pOut = verts;
			d3d_GetPolyVertices(pPoly, &pSrc, &nVerts);
			for (i=nVerts; i > 0; i--)
			{
				pOut->sx = pSrc->m_Vertex->m_Vec.x;
				pOut->sy = pSrc->m_Vertex->m_Vec.y;
				pOut->sz = pSrc->m_Vertex->m_Vec.z;
				((BYTE*)&pOut->color)[2] = g_LightTableR[pSrc->m_ColorR];
				((BYTE*)&pOut->color)[1] = g_LightTableG[pSrc->m_ColorG];
				((BYTE*)&pOut->color)[0] = g_LightTableB[pSrc->m_ColorB];
				((BYTE*)&pOut->color)[3] = pObject->m_ColorA;
				pOut->tu = pSrc->m_U;
				pOut->tv = pSrc->m_V;
				pOut++;
				pSrc++;
			}

			pVerts = verts;

			// The dynamic lights.
			for (pLightLink=pPoly->m_pLights; pLightLink; pLightLink=pLightLink->m_pNext)
			{
				pLight = pLightLink->m_pLight;
				lx = pLight->m_Pos.x;
				ly = pLight->m_Pos.y;
				lz = pLight->m_Pos.z;
				b = pLight->m_ColorB;
				g = pLight->m_ColorG;
				r = pLight->m_ColorR;
				g_nLightTests++;

				pPlane = pPoly->m_pSurface->m_pPlane;
				dist = pPlane->m_Normal.x*pLight->m_Pos.x + pPlane->m_Normal.y*pLight->m_Pos.y + pPlane->m_Normal.z*pLight->m_Pos.z - pPlane->m_Dist;
				fR = (float)r - (255.0f - (float)r);
				fG = (float)g - (255.0f - (float)g);
				fB = (float)b - (255.0f - (float)b);
				if (dist < 0.0f)
					dist = -dist;

				radius = ((DynamicLight*)pLight)->m_LightRadius;
				if (dist < radius)
				{
					oneOverRadius = 1.0f / radius;
					radiusSqr = radius * radius;

					// RETAIL BUG: this loop uses m_nVertices, not the vertex
					// count that d3d_GetPolyVertices gave. With FixTJunc the
					// two counts are different.
					pOut = verts;
					for (i=pPoly->m_nVertices; i; i--)
					{
						dx = pOut->sx - lx;
						dy = pOut->sy - ly;
						dz = pOut->sz - lz;
						distSqr = dz*dz + dy*dy + dx*dx;
						if (distSqr < radiusSqr)
						{
							scale = 1.0f - (float)sqrt(distSqr) * oneOverRadius;
							newR = ((BYTE*)&pOut->color)[2] + (long)(fR * scale);
							newG = ((BYTE*)&pOut->color)[1] + (long)(fG * scale);
							newB = ((BYTE*)&pOut->color)[0] + (long)(fB * scale);

							if (newR > 255) newR = 255; else if (newR < 0) newR = 0;
							if (newG > 255) newG = 255; else if (newG < 0) newG = 0;
							if (newB > 255) newB = 255; else if (newB < 0) newB = 0;

							((BYTE*)&pOut->color)[1] = (BYTE)newG;
							((BYTE*)&pOut->color)[0] = (BYTE)newB;
							((BYTE*)&pOut->color)[2] = (BYTE)newR;
						}

						pOut++;
					}
				}
			}

			// The transform, the clip and the projection.
			if (!d3d_TransformClipProject(&pVerts, &nVerts, clipFlags))
				goto NextNode;

			// The texture.
			if (!d3d_SetPolyTexture((SharedTexture*)pPoly->m_pSurface->m_pTexture))
			{
				d3d_DrawPolyFlat(pPoly);
				goto NextNode;
			}

			pOut = pVerts;
			i = nVerts;
			while (i--)
			{
				pOut->tv *= g_TextureScale[0][1];
				pOut->tu = g_TextureScale[0][0] * pOut->tu;
				pOut++;
			}

			g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
				D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);
		}

NextNode:
		if (!(pNode->m_Sides[0]->m_Flags & (NF_IN|NF_OUT)))
			*pStack++ = pNode->m_Sides[0];

		pNode = pNode->m_Sides[1];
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
