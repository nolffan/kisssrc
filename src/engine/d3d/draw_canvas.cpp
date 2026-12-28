// draw_canvas.cpp -- the canvases: objects that a function of the game
// draws (KISS; Shogo does not have them).
//
// Retail 0x10025980 to 0x10026d8d. The file name is the one of the later
// LithTech renderers.

// Includes...

#include "r_types.h"
#include "visibleset.h"
#include "d3d_state.h"
#include "d3d_clip.h"
#include "texbind.h"
#include "canvas_de.h"
#include "sprite.h"


// Defines...

#define FLAG_REALLYCLOSE	(1<<6)
#define FLAG_CANVAS_NOFOG	(1<<7)	// Name ours.
#define CF_SOLIDCANVAS		0x10	// LTObject +0x134. Name of the later engines.

#define REALLYCLOSE_NEARZ	0.01f
#define DEFAULT_NEARZ		7.0f

#define CANVAS_DRAWFLAGS	(D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT)


// Structures...

class CanvasDraw : public ICanvasDraw
{
public:
						CanvasDraw()
						{
							DWORD i;

							for(i=0; i < NUM_CANVASSTATES; i++)
								m_States[i] = 0;

							m_pCanvas = NULL;
						}

	virtual DRESULT		DrawPrimitive(CanvasVertex *pVerts, DDWORD nVerts, DDWORD flags);
	virtual DRESULT		DrawCameraPrimitive(CanvasVertex *pVerts, DDWORD nVerts, DDWORD flags);
	virtual DRESULT		SetState(DDWORD state, DDWORD value);
	virtual DRESULT		GetState(DDWORD state, DDWORD *pValue);
	virtual DRESULT		GetView(CanvasView **ppView);
	virtual DRESULT		GetTextureInfo(CanvasTextureInfo *pInfo);
	virtual DRESULT		SetTexture(HCANVASSPRITE hSprite);
	virtual DRESULT		SetDefaultTexture();
	virtual DRESULT		DisableTexture();

	void				InitView();
	void				SetSolidStates();
	void				SetTranslucentStates();

	void				RestoreStates()
	{
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, m_OldAlphaBlend);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, m_OldZEnable);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, m_OldZWrite);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, m_OldSrcBlend);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, m_OldDestBlend);
	}

	DWORD				m_OldAlphaBlend;			// +0x04
	DWORD				m_OldZEnable;				// +0x08
	DWORD				m_OldZWrite;				// +0x0c
	DWORD				m_OldSrcBlend;				// +0x10
	DWORD				m_OldDestBlend;				// +0x14
	DWORD				m_OldFogEnable;				// +0x18
	DWORD				m_States[NUM_CANVASSTATES];	// +0x1c
	CanvasView			m_View;						// +0x30
	DBOOL				m_bTranslucent;				// +0x8c
	CanvasInstance		*m_pCanvas;					// +0x90
};
typedef char __check_CanvasDraw[(sizeof(CanvasDraw) == 0x94) ? 1 : -1];


// Globals...

extern DWORD	g_bReallyClose;				// 0x1016672c (drawobjects.cpp)

static CanvasDraw	g_CanvasDraw;			// 0x1016a0d0


// Functions...

// The near plane and the clip planes of the canvas.
inline void d3d_SetCanvasClip()
{
	if(g_bReallyClose == 1)
	{
		g_ClipFlags |= CPLANE_NEAR;
		g_ViewParams.m_NearZ = REALLYCLOSE_NEARZ;
	}
	else
	{
		g_ClipFlags = 0x3f;
	}
}

inline void d3d_SetReallyCloseNear(float nearZ)
{
	g_ViewParams.m_NearZ = nearZ;
	g_ClipFlags |= CPLANE_NEAR;
}

inline void d3d_UnsetCanvasClip()
{
	if(g_bReallyClose == 1)
		d3d_SetReallyCloseNear(DEFAULT_NEARZ);
}

// Binds the current frame of a sprite.
inline DRESULT d3d_SetSpriteTexture(SpriteTracker *pSpriteTracker)
{
	SpriteTrackerFields *pTracker = (SpriteTrackerFields*)pSpriteTracker;
	SpriteAnim *pAnim = pTracker->m_pCurAnim;
	SpriteEntry *pFrame = pTracker->m_pCurFrame;

	if(pAnim && pFrame->m_pTex)
	{
		if(!d3d_SetPolyTexture(pFrame->m_pTex, g_CurTextureStage))
			return(DE_ERROR);

		return(DE_OK);
	}

	d3d_DisableStageTexture();
	return(DE_ERROR);
}

inline DWORD d3d_ConvertBlend(DWORD blend)
{
	DWORD ret = D3DBLEND_ONE;

	if(blend == CANVASBLEND_SRCALPHA)
		ret = D3DBLEND_SRCALPHA;
	else if(blend == CANVASBLEND_INVSRCALPHA)
		ret = D3DBLEND_INVSRCALPHA;
	else if(blend == CANVASBLEND_SRCCOLOR)
		ret = D3DBLEND_SRCCOLOR;
	else if(blend == CANVASBLEND_INVSRCCOLOR)
		ret = D3DBLEND_INVSRCCOLOR;
	else if(blend == CANVASBLEND_ZERO)
		ret = D3DBLEND_ZERO;

	return(ret);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CanvasDraw::InitView   [0x100259b0]
//
//	PURPOSE:	Copies the view of the frame for the game.
// ----------------------------------------------------------------------- //

void CanvasDraw::InitView()
{
	m_View.m_pInvView = &g_ViewParams.m_mInvView;
	m_View.m_pView = &g_ViewParams.m_mView;
	m_View.m_pProjection = &g_ViewParams.m_mProjection;
	m_View.m_pWorldToCamera = &g_ViewParams.m_mWorldToCamera;
	m_View.m_pDeviceTimesProjection = &g_ViewParams.m_DeviceTimesProjection;
	m_View.m_pUnknown14 = &g_ViewParams.m_mUnknown1DC;
	m_View.m_pFullTransform = &g_ViewParams.m_mFullTransform;
	m_View.m_Up.x = g_ViewParams.m_vUp.x;
	m_View.m_Up.y = g_ViewParams.m_vUp.y;
	m_View.m_Up.z = g_ViewParams.m_vUp.z;
	m_View.m_Right.x = g_ViewParams.m_vRight.x;
	m_View.m_Right.y = g_ViewParams.m_vRight.y;
	m_View.m_Right.z = g_ViewParams.m_vRight.z;
	m_View.m_Forward.x = g_ViewParams.m_vForward.x;
	m_View.m_Forward.y = g_ViewParams.m_vForward.y;
	m_View.m_Forward.z = g_ViewParams.m_vForward.z;
	m_View.m_Pos.x = g_ViewParams.m_Pos.x;
	m_View.m_Pos.y = g_ViewParams.m_Pos.y;
	m_View.m_Pos.z = g_ViewParams.m_Pos.z;
	m_View.m_Unknown4C = g_ViewParams.m_Unknown44C;
	m_View.m_bDrawHidden = (DBOOL)g_ViewParams.m_bDrawHidden;
	m_View.m_bUnknown51 = (DBOOL)g_ViewParams.m_bUnknown46C;
	m_View.m_FovXScale = g_ViewParams.m_fFovXScale;
	m_View.m_FovYScale = g_ViewParams.m_fFovYScale;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CanvasDraw::SetSolidStates   [0x10025a80]
//
//	PURPOSE:	Keeps the states of the device and sets the states of the
//				solid canvases.
// ----------------------------------------------------------------------- //

void CanvasDraw::SetSolidStates()
{
	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, &m_OldAlphaBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
	m_States[CANVASSTATE_ALPHABLEND] = FALSE;

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ZENABLE, &m_OldZEnable);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, TRUE);
	m_States[CANVASSTATE_ZREAD] = TRUE;

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ZWRITEENABLE, &m_OldZWrite);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
	m_States[CANVASSTATE_ZWRITE] = TRUE;

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_SRCBLEND, &m_OldSrcBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
	m_States[CANVASSTATE_SRCBLEND] = CANVASBLEND_SRCALPHA;

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_DESTBLEND, &m_OldDestBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
	m_States[CANVASSTATE_DESTBLEND] = CANVASBLEND_INVSRCALPHA;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CanvasDraw::SetTranslucentStates   [0x10025b50]
//
//	PURPOSE:	The same for the translucent canvases.
// ----------------------------------------------------------------------- //

void CanvasDraw::SetTranslucentStates()
{
	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, &m_OldAlphaBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
	m_States[CANVASSTATE_ALPHABLEND] = TRUE;

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ZENABLE, &m_OldZEnable);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, TRUE);
	m_States[CANVASSTATE_ZREAD] = TRUE;

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ZWRITEENABLE, &m_OldZWrite);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
	m_States[CANVASSTATE_ZWRITE] = FALSE;

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_SRCBLEND, &m_OldSrcBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
	m_States[CANVASSTATE_SRCBLEND] = CANVASBLEND_SRCALPHA;

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_DESTBLEND, &m_OldDestBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
	m_States[CANVASSTATE_DESTBLEND] = CANVASBLEND_INVSRCALPHA;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CanvasDraw::DrawPrimitive   [0x10025c20]
//
//	PURPOSE:	Draws a polygon with vertices in world space. It changes the
//				vertices.
//
//	NEAR:		The code has the length of the retail code. Only the order
//				of the loads in the sums of the transforms is different.
// ----------------------------------------------------------------------- //

DRESULT CanvasDraw::DrawPrimitive(CanvasVertex *pVerts, DDWORD nVerts, DDWORD flags)
{
	ClipVert *pClipped;
	int nClipped;

	pClipped = (ClipVert*)pVerts;
	nClipped = nVerts;
	if(nClipped < 3)
		return(DE_ERROR);

	d3d_SetCanvasClip();

	if(d3d_XFormClip(&pClipped, &nClipped, &g_ViewParams, 0))
	{
		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pClipped, nClipped,
			CANVAS_DRAWFLAGS);
	}

	if(g_bReallyClose == 1)
	{
		g_ViewParams.m_NearZ = DEFAULT_NEARZ;
		g_ClipFlags |= CPLANE_NEAR;
	}

	return(DE_OK);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CanvasDraw::DrawCameraPrimitive   [0x10025ef0]
//
//	PURPOSE:	Draws a polygon with vertices in camera space.
// ----------------------------------------------------------------------- //

DRESULT CanvasDraw::DrawCameraPrimitive(CanvasVertex *pVerts, DDWORD nVerts, DDWORD flags)
{
	ClipVert *pClipped, *pVert;
	int nClipped, i;
	float rhw;

	pClipped = (ClipVert*)pVerts;
	nClipped = nVerts;
	if(nClipped < 3)
		return(DE_ERROR);

	d3d_SetCanvasClip();

	if(ClipPoly(g_ClipFlags, &pClipped, &nClipped))
	{
		pVert = pClipped;
		for(i=nClipped; i; i--)
		{
			rhw = 1.0f / pVert->m_vPos.z;
			pVert->m_fRHW = rhw;
			pVert->m_vPos.x = (pVert->m_vPos.x*g_ViewParams.m_fProjX + pVert->m_vPos.z*g_ViewParams.m_fProjXZ) * rhw;
			pVert->m_vPos.y = (pVert->m_vPos.y*g_ViewParams.m_fProjY + pVert->m_vPos.z*g_ViewParams.m_fProjYZ) * rhw;
			pVert->m_vPos.z = (pVert->m_vPos.z*g_ViewParams.m_fProjZ + g_ViewParams.m_fProjZW) * rhw;
			pVert++;
		}

		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pClipped, nClipped,
			CANVAS_DRAWFLAGS);
	}

	d3d_UnsetCanvasClip();
	return(DE_OK);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CanvasDraw::SetState   [0x10026240]
// ----------------------------------------------------------------------- //

DRESULT CanvasDraw::SetState(DDWORD state, DDWORD value)
{
	if(state >= NUM_CANVASSTATES)
		return(DE_ERROR);

	switch(state)
	{
		case CANVASSTATE_ALPHABLEND:
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, value);
			break;

		case CANVASSTATE_ZREAD:
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, value);
			break;

		case CANVASSTATE_ZWRITE:
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, value);
			break;

		case CANVASSTATE_SRCBLEND:
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, d3d_ConvertBlend(value));
			break;

		case CANVASSTATE_DESTBLEND:
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, d3d_ConvertBlend(value));
			break;
	}

	m_States[state] = value;
	return(DE_OK);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CanvasDraw::GetState   [0x100263d0]
// ----------------------------------------------------------------------- //

DRESULT CanvasDraw::GetState(DDWORD state, DDWORD *pValue)
{
	if(state >= NUM_CANVASSTATES)
		return(DE_ERROR);

	*pValue = m_States[state];
	return(DE_OK);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CanvasDraw::GetView   [0x100263f0]
// ----------------------------------------------------------------------- //

DRESULT CanvasDraw::GetView(CanvasView **ppView)
{
	*ppView = &m_View;
	return(DE_OK);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CanvasDraw::GetTextureInfo   [0x10026400]
// ----------------------------------------------------------------------- //

DRESULT CanvasDraw::GetTextureInfo(CanvasTextureInfo *pInfo)
{
	if(g_pCurTexture[g_CurTextureStage] && g_pCurTexture[g_CurTextureStage]->m_pSelf)
	{
		pInfo->m_Stages[g_CurTextureStage].m_Width = g_pCurTexture[g_CurTextureStage]->m_pSelf->m_Width;
		pInfo->m_Stages[g_CurTextureStage].m_Height = g_pCurTexture[g_CurTextureStage]->m_pSelf->m_Height;
		pInfo->m_Stages[g_CurTextureStage].m_ScaleU = g_TextureScale[g_CurTextureStage][0];
		pInfo->m_Stages[g_CurTextureStage].m_ScaleV = g_TextureScale[g_CurTextureStage][1];
	}

	pInfo->m_iLightmapStage = g_b1PassLightmaps;
	pInfo->m_iStage = g_CurTextureStage;
	return(DE_OK);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CanvasDraw::SetTexture   [0x100264a0]
// ----------------------------------------------------------------------- //

DRESULT CanvasDraw::SetTexture(HCANVASSPRITE hSprite)
{
	if(!m_pCanvas)
		return(DE_ERROR);

	if(hSprite == CANVASSPRITE_NONE)
	{
		if(g_pCurTexture[g_CurTextureStage])
		{
			// RETAIL BUG: as d3d_DisableStageTexture.
#ifdef KISSSRC_MODERN
			g_pD3DDevice->SetTexture(g_CurTextureStage, NULL);
			g_pCurTexture[g_CurTextureStage] = NULL;
			return(DE_OK);
#else
			g_pD3DDevice->SetTexture(0, NULL);
			g_pCurTexture[g_CurTextureStage] = NULL;
			return(DE_OK);
#endif
		}

		return(DE_OK);
	}

	if(!hSprite)
	{
		if(d3d_SetSpriteTexture(&m_pCanvas->m_SpriteTracker) != DE_OK)
			return(DE_ERROR);

		return(DE_OK);
	}

	return(d3d_SetSpriteTexture(&((CanvasSprite*)hSprite)->m_SpriteTracker));
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CanvasDraw::SetDefaultTexture   [0x10026740]
// ----------------------------------------------------------------------- //

DRESULT CanvasDraw::SetDefaultTexture()
{
	return(SetTexture(NULL));
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CanvasDraw::DisableTexture   [0x10026750]
// ----------------------------------------------------------------------- //

DRESULT CanvasDraw::DisableTexture()
{
	return(SetTexture(CANVASSPRITE_NONE));
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawCanvas   [0x10026760]
//
//	PURPOSE:	Calls the function of a canvas.
// ----------------------------------------------------------------------- //

void d3d_DrawCanvas(ViewParams *pParams, LTObject *pObject)
{
	CanvasInstance *pCanvas = (CanvasInstance*)pObject;

	if(!pCanvas->m_CanvasFn)
		return;

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_FOGENABLE, &g_CanvasDraw.m_OldFogEnable);
	if((pCanvas->m_Flags & FLAG_CANVAS_NOFOG) && g_CanvasDraw.m_OldFogEnable)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);

	g_CanvasDraw.m_pCanvas = pCanvas;
	pCanvas->m_CanvasFn(&g_CanvasDraw, (HLOCALOBJ)pCanvas, pCanvas->m_pCanvasUser);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, g_CanvasDraw.m_OldFogEnable);
	g_CanvasDraw.m_pCanvas = NULL;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_CanvasPreFrame   [0x100267e0]
// ----------------------------------------------------------------------- //

void d3d_CanvasPreFrame()
{
	g_CanvasDraw.InitView();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProcessCanvas   [0x100267f0]
//
//	PURPOSE:	Puts a visible canvas in a set.
// ----------------------------------------------------------------------- //

void d3d_ProcessCanvas(LTObject *pObject)
{
	if(pObject->m_Flags & FLAG_REALLYCLOSE)
	{
		if(!(pObject->cd.m_ClientFlags & CF_SOLIDCANVAS))
			d3d_GetVisibleSet()->m_CloseTranslucentCanvases.Add(pObject);
		else
			d3d_GetVisibleSet()->m_CloseCanvases.Add(pObject);
	}
	else
	{
		if(!(pObject->cd.m_ClientFlags & CF_SOLIDCANVAS))
			d3d_GetVisibleSet()->m_TranslucentCanvases.Add(pObject);
		else
			d3d_GetVisibleSet()->m_SolidCanvases.Add(pObject);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawSolidCanvases   [0x100268d0]
// ----------------------------------------------------------------------- //

void d3d_DrawSolidCanvases()
{
	VisibleSet *pVisibleSet;
	BaseObjectSet *pSet;

	if(!g_CV_DrawCanvases)
		return;

	g_CanvasDraw.m_bTranslucent = FALSE;
	g_CanvasDraw.SetSolidStates();

	pVisibleSet = d3d_GetVisibleSet();
	// RETAIL BUG: the two sets are in the wrong order. The pass of the
	// really close objects draws the canvases that are not really close.
#ifdef KISSSRC_MODERN
	pSet = (g_bReallyClose == 1) ? &pVisibleSet->m_CloseCanvases : &pVisibleSet->m_SolidCanvases;
#else
	pSet = (g_bReallyClose == 1) ? &pVisibleSet->m_SolidCanvases : &pVisibleSet->m_CloseCanvases;
#endif
	pSet->Draw(&g_ViewParams, d3d_DrawCanvas);

	g_CanvasDraw.RestoreStates();
}


void d3d_SortCanvases(BaseObjectSet *pSet);

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawTranslucentCanvases   [0x10026980]
// ----------------------------------------------------------------------- //

void d3d_DrawTranslucentCanvases()
{
	VisibleSet *pVisibleSet;
	BaseObjectSet *pSet;

	if(!g_CV_DrawCanvases)
		return;

	pVisibleSet = d3d_GetVisibleSet();
	if(g_bReallyClose == 1)
	{
		d3d_SetReallyCloseNear(REALLYCLOSE_NEARZ);
		pSet = &pVisibleSet->m_CloseTranslucentCanvases;
	}
	else
	{
		pSet = &pVisibleSet->m_TranslucentCanvases;
	}

	if(!pSet->m_nObjects)
		return;

	g_CanvasDraw.m_bTranslucent = TRUE;
	g_CanvasDraw.SetTranslucentStates();
	d3d_SortCanvases(pSet);
	pSet->Draw(&g_ViewParams, d3d_DrawCanvas);
	g_CanvasDraw.RestoreStates();
}


// The sort of the canvases: a bucket for each range of the squared
// distance, as for the sprites (drawsprite.cpp).
#define NUM_CANVAS_BUCKETS		11
#define MAX_BUCKET_CANVASES		256

struct CanvasBucket
{
				CanvasBucket()	{m_nObjects = 0;}

	void		Add(LTObject *pObject)
	{
		if(m_nObjects < MAX_BUCKET_CANVASES)
			m_Objects[m_nObjects++] = pObject;
	}

	LTObject	*m_Objects[MAX_BUCKET_CANVASES];	// +0x000
	int			m_nObjects;							// +0x400
};

static CanvasBucket		g_CanvasBuckets[NUM_CANVAS_BUCKETS];	// 0x101674a0


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SortCanvases   [0x10026a90]
//
//	PURPOSE:	Sorts the canvases of a set by their distance (roughly).
// ----------------------------------------------------------------------- //

void d3d_SortCanvases(BaseObjectSet *pSet)
{
	DWORD i;
	int iBucket, iObject;
	LTObject *pObject;
	float dx, dy, dz, distSqr;

	for(iBucket=0; iBucket < NUM_CANVAS_BUCKETS; iBucket++)
		g_CanvasBuckets[iBucket].m_nObjects = 0;

	for(i=0; i < pSet->m_nObjects; i++)
	{
		pObject = pSet->m_pObjects[i];
		dx = pObject->m_Pos.x - g_ViewParams.m_Pos.x;
		dy = pObject->m_Pos.y - g_ViewParams.m_Pos.y;
		dz = pObject->m_Pos.z - g_ViewParams.m_Pos.z;
		distSqr = dx*dx + dy*dy + dz*dz;

		if(distSqr < 16384.0f)
		{
			if(distSqr < 1024.0f)
			{
				if(distSqr < 64.0f)
					g_CanvasBuckets[0].Add(pObject);
				else if(distSqr < 256.0f)
					g_CanvasBuckets[1].Add(pObject);
				else
					g_CanvasBuckets[2].Add(pObject);
			}
			else if(distSqr < 4096.0f)
				g_CanvasBuckets[3].Add(pObject);
			else
				g_CanvasBuckets[4].Add(pObject);
		}
		else if(distSqr < 1048576.0f)
		{
			if(distSqr < 65536.0f)
				g_CanvasBuckets[5].Add(pObject);
			else if(distSqr < 262144.0f)
				g_CanvasBuckets[6].Add(pObject);
			else
				g_CanvasBuckets[7].Add(pObject);
		}
		else if(distSqr < 4194304.0f)
			g_CanvasBuckets[8].Add(pObject);
		else if(distSqr < 16777216.0f)
			g_CanvasBuckets[9].Add(pObject);
		else
			g_CanvasBuckets[10].Add(pObject);
	}

	pSet->m_nObjects = 0;
	for(iBucket=0; iBucket < NUM_CANVAS_BUCKETS; iBucket++)
	{
		for(iObject=0; iObject < g_CanvasBuckets[iBucket].m_nObjects; iObject++)
			pSet->Add(g_CanvasBuckets[iBucket].m_Objects[iObject]);
	}
}
