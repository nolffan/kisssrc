// d3d_skyobjects.cpp -- the objects of the sky (the sky world models, the
// sky sprites and the sky polygrids).
//
// d3d.ren (KISS) 0x1001ea40 .. 0x1001f0e0.
//
// The engine gives a list of the objects of the sky in the scene
// description (+0xa0, +0xa4). d3d_DrawSkyObjects draws them with the sky
// view and the sky fog. The sky world models are drawn here as gouraud
// polygons; the sprites and the polygrids are drawn with the functions of
// drawsprite and drawpolygrid.
//
// Related source: PH d3d_skyobjects.cpp


// Includes...

#include "r_types.h"
#include <math.h>
#include "d3d_state.h"


#include "common_draw.h"
#include "d3d_clip.h"
#include "texbind.h"


// A dynamic light that touches a polygon (a singly linked list).


// The view state (common_draw.cpp, 0x3cc bytes).

extern ViewParams	g_SkyViewParams;		// 0x10046730 (drawsky.cpp (?)) the sky view

void	d3d_LightPoly(WorldPoly *pPoly, ClipVert *pVerts, int nVerts);	// 0x1000a8d0 (drawoverlays.cpp)
void	d3d_SetTranslucentStates();				// 0x100107a0 (d3d_draw.cpp)
void	d3d_UnsetTranslucentStates(int bZWrite);	// 0x10010830 (d3d_draw.cpp)
void	d3d_DrawPolyGrid(ViewParams *pParams, LTObject *pObject);	// 0x1002c1f0 (drawpolygrid.cpp)
void	d3d_DrawSprite(ViewParams *pParams, LTObject *pObject);	// 0x100260a0 (drawsprite.cpp)

// Defines...


#define SURF_INVISIBLE		4
#define SURF_TRANSLUCENT	8

#define MAX_SKYPOLY_VERTS	40
#define SKY_NODESTACK_SIZE	500


// Functions...

// Transforms a vertex of the world to the screen. Name ours.
inline void d3d_ProjectWorldVert(ClipVert *pVert, ViewParams *pParams)
{
	pVert->m_fRHW = MatVMul_InPlace_H(&pParams->m_mFullTransform, &pVert->m_vPos);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_XFormClipPoly   [0x1001e6a0]
//
//	PURPOSE:	d3d_XFormClip (d3d_clip.h) for the callers that do not
//				expand it.
//
// NEAR: only the order of two FPU loads is different, in two places.
// ----------------------------------------------------------------------- //

BOOL d3d_XFormClipPoly(ClipVert **ppVerts, int *pnVerts, ViewParams *pParams, DWORD unused)
{
	ClipVert *pVert;
	float x, y, z, minZ;
	int i;

	minZ = 100000.0f;
	if(!g_ClipFlags)
	{
		pVert = *ppVerts;
		for(i=*pnVerts; i; i--)
		{
			d3d_ProjectWorldVert(pVert, pParams);
			z = 1.0f / pVert->m_fRHW;
			if(z < minZ)
				minZ = z;

			pVert++;
		}
	}
	else
	{
		pVert = *ppVerts;
		for(i=*pnVerts; i; i--)
		{
			x = pParams->m_mWorldToCamera.m[0][0]*pVert->m_vPos.x + pParams->m_mWorldToCamera.m[0][1]*pVert->m_vPos.y + pParams->m_mWorldToCamera.m[0][2]*pVert->m_vPos.z + pParams->m_mWorldToCamera.m[0][3];
			y = pParams->m_mWorldToCamera.m[1][0]*pVert->m_vPos.x + pParams->m_mWorldToCamera.m[1][1]*pVert->m_vPos.y + pParams->m_mWorldToCamera.m[1][2]*pVert->m_vPos.z + pParams->m_mWorldToCamera.m[1][3];
			pVert->m_vPos.z = pParams->m_mWorldToCamera.m[2][0]*pVert->m_vPos.x + pParams->m_mWorldToCamera.m[2][1]*pVert->m_vPos.y + pParams->m_mWorldToCamera.m[2][2]*pVert->m_vPos.z + pParams->m_mWorldToCamera.m[2][3];
			pVert->m_vPos.x = x;
			pVert->m_vPos.y = y;
			pVert++;
		}

		if(!ClipPoly(g_ClipFlags, ppVerts, pnVerts))
			return(FALSE);

		pVert = *ppVerts;
		for(i=*pnVerts; i; i--)
		{
			if(pVert->m_vPos.z < minZ)
				minZ = pVert->m_vPos.z;

			d3d_ProjectVert(pVert, pParams);
			pVert++;
		}
	}

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetSkyPolyVertices
//
//	PURPOSE:	Gives the vertices of a polygon to draw (an inline copy of
//				d3d_GetPolyVertices, drawworldmodel 0x10027640).
// ----------------------------------------------------------------------- //

inline void d3d_GetSkyPolyVertices(WorldPoly *pPoly, SPolyVertex **ppVerts, DWORD *pnVerts)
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
//	ROUTINE:	d3d_DisableSkyTexture
//
//	PURPOSE:	Takes the texture off the current texture stage.
// ----------------------------------------------------------------------- //

inline void d3d_DisableSkyTexture()
{
	if (g_pCurTexture[g_CurTextureStage])
	{
		g_pD3DDevice->SetTexture(0, NULL);
		g_pCurTexture[g_CurTextureStage] = NULL;
	}
}


inline void d3d_SetSkyUV(ClipVert *pVert, float u, float v)
{
	pVert->m_fU = u;
	pVert->m_fV = v;
}


inline float d3d_GetSkyU(ClipVert *pVert)
{
	return(pVert->m_fU);
}

inline float d3d_GetSkyV(ClipVert *pVert)
{
	return(pVert->m_fV);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawSkyPoly   [0x1001ea40]
//
//	PURPOSE:	Draws one polygon of a sky world model as a gouraud
//				polygon: the transform of the object, the dynamic lights,
//				the sky view, the clip and the projection.
//
// NEAR: 16 lines. The order of some FPU loads in the transform.
// ----------------------------------------------------------------------- //

void d3d_DrawSkyPoly(WorldPoly *pPoly, DMatrix *pTransform)
{
	ClipVert verts[MAX_SKYPOLY_VERTS], *pVerts, *pOut;
	DWORD nVerts, i;
	SPolyVertex *pSrc;

	// The vertices, in the space of the sky.
	d3d_GetSkyPolyVertices(pPoly, &pSrc, &nVerts);

	pOut = verts;
	for (i=nVerts; i > 0; i--)
	{
		MatVMul_H(&pOut->m_vPos, pTransform, &pSrc->m_Vertex->m_Vec);
		pOut->m_Color[2] = g_LightTableR[pSrc->m_ColorR];
		pOut->m_Color[1] = g_LightTableG[pSrc->m_ColorG];
		pOut->m_Color[0] = g_LightTableB[pSrc->m_ColorB];
		pOut->m_Color[3] = g_CurObjectAlpha;
		d3d_SetSkyUV(pOut, pSrc->m_U, pSrc->m_V);
		pOut++;
		pSrc++;
	}

	// The dynamic lights.
	d3d_LightPoly(pPoly, verts, nVerts);

	// The sky view.
	pOut = verts;
	for (i=nVerts; i; i--)
	{
		d3d_XFormVert(pOut, &g_SkyViewParams);
		pOut++;
	}

	// The clip (all the planes).
	pVerts = verts;
	if (!ClipPoly(0x3f, &pVerts, (int*)&nVerts))
		return;

	// The texture.
	if (!g_CV_ShowSkySplits && pPoly->m_pSurface->m_pTexture)
	{
		if (!d3d_SetPolyTexture(pPoly->m_pSurface->m_pTexture, g_CurTextureStage))
			d3d_DisableSkyTexture();
	}
	else
	{
		d3d_DisableSkyTexture();
	}

	// The projection.
	pOut = pVerts;
	for (i=nVerts; i; i--)
	{
		d3d_ProjectVert(pOut, &g_SkyViewParams);
		d3d_SetSkyUV(pOut, d3d_GetSkyU(pOut) * g_TextureScale[0][0], d3d_GetSkyV(pOut) * g_TextureScale[0][1]);
		pOut++;
	}

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
		D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_IsTranslucentBsp
//
//	PURPOSE:	Tells if a world model is translucent: the surface of its
//				first polygon tells it.
// ----------------------------------------------------------------------- //

inline BOOL d3d_IsTranslucentBsp(WorldBsp *pBsp)
{
	if (pBsp->m_nPolies > 0)
		return((pBsp->m_Polies[0]->m_pSurface->m_Flags & SURF_TRANSLUCENT) != 0);

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawSkyWorldModel   [0x1001ee00]
//
//	PURPOSE:	Draws the polygons of a sky world model from back to front
//				(name ours).
//
// NEAR: 8 lines. The order of two blocks: retail puts the code of the back
// side last.
// ----------------------------------------------------------------------- //

void d3d_DrawSkyWorldModel(WorldModelInstance *pInstance)
{
	Node *stack[SKY_NODESTACK_SIZE], **pStack;
	Node *pNode;
	WorldBsp *pBsp;
	int side;

	pBsp = pInstance->m_pWorldData->m_pWorldBsp;
	if (pBsp->m_nPolies <= 0)
		return;

	pStack = stack;
	pNode = pBsp->m_RootNode;
	for (;;)
	{
		while (pNode->m_Flags & (NF_IN|NF_OUT))
		{
			if (pStack == stack)
				return;

			pStack--;
			pNode = *pStack;
		}

		if (VEC_DOT(g_SkyViewParams.m_Pos, pNode->m_pPlane->m_Normal) - pNode->m_pPlane->m_Dist > 0.0f)
		{
			side = 1;
			if (!(pNode->m_pPoly->m_pSurface->m_Flags & SURF_INVISIBLE))
				d3d_DrawSkyPoly(pNode->m_pPoly, &pInstance->m_Transform);
		}
		else
		{
			side = 0;
		}

		*pStack = pNode->m_Sides[side];
		pStack++;
		pNode = pNode->m_Sides[!side];
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawSkyObjects   [0x1001eed0]
//
//	PURPOSE:	Draws the objects of the sky with the sky view, without
//				the Z buffer and with the sky fog.
// ----------------------------------------------------------------------- //

void d3d_DrawSkyObjects()
{
	DWORD oldColorOp;
	LTObject *pObj;
	BOOL bTranslucent;
	long i;

	bTranslucent = FALSE;

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, FALSE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGTABLESTART, *((DWORD*)&g_CV_SkyFogNearZ));
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGTABLEEND, *((DWORD*)&g_CV_SkyFogFarZ));
	g_pD3DDevice->GetTextureStageState(1, D3DTSS_COLOROP, &oldColorOp);
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);

	for (i=0; i < g_pSceneDesc->m_nSkyObjects; i++)
	{
		pObj = g_pSceneDesc->m_pSkyObjects[i];
		if (!(pObj->m_Flags & FLAG_VISIBLE))
			continue;

		if (pObj->m_ObjectType == OT_WORLDMODEL)
		{
			{
				if (d3d_IsTranslucentBsp(((WorldModelInstance*)pObj)->m_pWorldData->m_pOriginalBsp))
				{
					if (!bTranslucent)
					{
						d3d_SetTranslucentStates();
						bTranslucent = TRUE;
					}
				}
				else
				{
					if (bTranslucent)
					{
						g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
						g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
						d3d_UnsetTranslucentStates(FALSE);
						bTranslucent = FALSE;
					}
				}

				d3d_DrawSkyWorldModel((WorldModelInstance*)pObj);
			}
		}
		else if (pObj->m_ObjectType == OT_POLYGRID)
		{
			{
				if (pObj->m_ColorA != 255)
				{
					if (!bTranslucent)
					{
						d3d_SetTranslucentStates();
						bTranslucent = TRUE;
					}
				}
				else
				{
					if (bTranslucent)
					{
						d3d_UnsetTranslucentStates(FALSE);
						bTranslucent = FALSE;
					}
				}

				d3d_DrawPolyGrid(&g_SkyViewParams, pObj);
			}
		}
		else if (pObj->m_ObjectType == OT_SPRITE)
		{
			{
				if (!bTranslucent)
				{
					d3d_SetTranslucentStates();
					bTranslucent = TRUE;
				}

				d3d_DrawSprite(&g_SkyViewParams, pObj);
			}
		}
	}

	if (bTranslucent)
		d3d_UnsetTranslucentStates(FALSE);

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, g_bZBufferEnable);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGTABLESTART, *((DWORD*)&g_CV_FogNearZ));
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGTABLEEND, *((DWORD*)&g_CV_FogFarZ));
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, oldColorOp);
}
