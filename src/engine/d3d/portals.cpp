// portals.cpp -- the portals: polygons that show another view of the world.
//
// d3d.ren (KISS) 0x100119a0 .. 0x10013cb0.
//
// The world walk and the world models put the portal polygons in
// g_PortalMgr (or in the visible set). PortalMgr::Draw makes a mirrored view
// for each of them, and draws the scene again for each view.


// Includes...

#include "common_stuff.h"
#include "common_draw.h"
#include "portals.h"
#include "d3d_clip.h"
#include "texbind.h"
#include "visibleset.h"
#include "geomroutines.h"
#include <math.h>
#include <stdlib.h>


// ----------------------------------------------------------------------- //
// Defines.
// ----------------------------------------------------------------------- //

#define PORTAL_PI			3.14159265358979f
#define PORTAL_2PI			(2.0f * PORTAL_PI)
#define PORTAL_NEARZ		7.0f

#define PORTAL_DRAWFLAGS	(D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT)


void	d3d_DrawScene(SceneDesc *pDesc);				// 0x1001c270 (d3d_draw.cpp)
void	d3d_ResetWorldStages();							// 0x1001bcd0 (d3d_draw.cpp)


// Globals...

PortalMgr	g_PortalMgr;			// 0x1011faf8

// The lit polygons of the frame, during the portal views (names ours).
static long			g_nSavedLitPolies;			// 0x1011fbd0
static LitPolyLink	*g_pSavedLitPolys;			// 0x1011fbdc


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	PortalMgr::PortalMgr   [0x100119a0]
// ----------------------------------------------------------------------- //

PortalMgr::PortalMgr()
{
	int i;

	m_nPortals = 0;
	m_bAddPortals = TRUE;
	m_bLitPoliesSaved = FALSE;
	memset(m_Portals, 0, sizeof(m_Portals));
	m_nMaxPortals = 0;

	for (i=0; i < MAX_PORTALS; i++)
	{
		m_Portals[i] = new Portal;
		if (!m_Portals[i])
			break;

		m_nMaxPortals++;
	}

	m_fPanU = 0.0f;
	m_fPanV = 0.0f;
	m_fPulse1 = 0.0f;
	m_fPulse2 = 0.0f;
	m_fStretchY = 0.0f;
	m_Alpha1 = 0;
	m_Alpha2 = 0;
	m_fAngleA8 = 0.0f;
	m_UnknownAC = 1.0f;
	m_fSwingTime = 0.0f;
	m_fSwingAccel = 0.0f;
	m_fSwing = 0.0f;
	m_fSwingSpeed = 0.0f;
	m_fRotate = 0.0f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	PortalMgr::~PortalMgr   [0x10011ad0]
// ----------------------------------------------------------------------- //

PortalMgr::~PortalMgr()
{
	int i;

	for (i=0; i < m_nMaxPortals; i++)
	{
		if (m_Portals[i])
			delete m_Portals[i];
	}
}


// ----------------------------------------------------------------------- //
// Inline helpers of PortalMgr::Draw (names ours). With them, the compiler
// calls DMatrix::SetTranslation and DMatrix::operator* as retail does.
// ----------------------------------------------------------------------- //

// A random number from 0 to 1.
inline float d3d_Random()
{
	return(rand() * (1.0f / 32767.0f));
}

inline float d3d_VecDot(DVector *pA, DVector *pB)
{
	return(VEC_DOT(*pA, *pB));
}

// The reflection in a plane through the origin.
inline void d3d_SetupReflection(DMatrix *pMat, DVector *pNormal)
{
	MAT_SET(*pMat,
		1.0f - 2.0f * (pNormal->x * pNormal->x), -2.0f * (pNormal->y * pNormal->x), -2.0f * (pNormal->z * pNormal->x), 0.0f,
		-2.0f * (pNormal->y * pNormal->x), 1.0f - 2.0f * (pNormal->y * pNormal->y), -2.0f * (pNormal->y * pNormal->z), 0.0f,
		-2.0f * (pNormal->z * pNormal->x), -2.0f * (pNormal->y * pNormal->z), 1.0f - 2.0f * (pNormal->z * pNormal->z), 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	PortalMgr::Draw   [0x10011b10]
//
//	PURPOSE:	Draws the view of each visible portal, from the nearest to
//				the farthest. A view is the scene in a mirror, or the scene
//				turned about the normal of the polygon.
//
// NEAR: the flow is the same. Retail calls more of the small matrix and
// vector functions, and its registers and stack slots differ.
// ----------------------------------------------------------------------- //

void PortalMgr::Draw(SceneDesc *pDesc)
{
	Portal *pPortal;
	D3DRenderContext *pContext;
	int gap, i, j;

	g_pfnDrawMirrors = NULL;
	m_bLitPoliesSaved = FALSE;

	if (m_nPortals == 0 || m_nMaxPortals == 0 || g_ViewParams.m_bDrawHidden == 1)
		return;

	// Sort them by distance, the nearest one first.
	gap = m_nPortals / 2;
	while (gap > 0)
	{
		for (i=gap; i < m_nPortals; i++)
		{
			float fDist;

			pPortal = m_Portals[i];
			for (j=i; j >= gap; j -= gap)
			{
				fDist = pPortal->GetDist();
				if (!(m_Portals[j - gap]->GetDist() > fDist))
					break;

				m_Portals[j] = m_Portals[j - gap];
			}

			m_Portals[j] = pPortal;
		}

		if (gap == 2)
			gap = 1;
		else
			gap = (int)(gap * (1.0f / 2.2f));
	}

	// The animations.
	m_fPanU += g_pSceneDesc->m_FrameTime * 0.25f;
	if (m_fPanU > 1.0f)
		m_fPanU = 0.0f;

	m_fPanV += g_pSceneDesc->m_FrameTime * 0.25f;
	if (m_fPanV > 1.0f)
		m_fPanV = 0.0f;

	m_fPulse1 += g_pSceneDesc->m_FrameTime * (PORTAL_PI / 2.0f);
	if (m_fPulse1 > PORTAL_PI)
		m_fPulse1 -= PORTAL_PI;
	m_fPulse1Sin = (float)sin(m_fPulse1);
	m_Alpha1 = (BYTE)(m_fPulse1Sin * 255.0f);

	m_fPulse2 += g_pSceneDesc->m_FrameTime * (PORTAL_PI / 9.2f);
	if (m_fPulse2 > PORTAL_PI)
		m_fPulse2 -= PORTAL_PI;
	m_fPulse2Sin = (float)sin(m_fPulse2);
	m_Alpha2 = (BYTE)(m_fPulse2Sin * 255.0f);

	m_fStretchY += g_pSceneDesc->m_FrameTime * (PORTAL_PI * 0.665f);
	if (m_fStretchY > PORTAL_2PI)
		m_fStretchY -= PORTAL_2PI;
	m_fStretchYSin = (float)sin(m_fStretchY);

	m_fAngleA8 += g_pSceneDesc->m_FrameTime * (PORTAL_PI * 1.3f);
	if (m_fAngleA8 > PORTAL_2PI)
		m_fAngleA8 -= PORTAL_2PI;
	m_fAngleA8Cos = (float)cos(m_fAngleA8);

	m_fRotate += g_pSceneDesc->m_FrameTime * (PORTAL_PI / 8.0f);

	m_fSwingTime -= g_pSceneDesc->m_FrameTime;
	if (m_fSwingTime <= 0.0f)
	{
		float fSign;

		m_fSwingTime = d3d_Random() * 2.5f + 0.5f;

		if (m_fSwingSpeed > PORTAL_PI)
			fSign = -1.0f;
		else if (m_fSwingSpeed < -PORTAL_PI)
			fSign = 1.0f;
		else
			fSign = (rand() < 16383.5f) ? -1.0f : 1.0f;

		m_fSwingAccel = d3d_Random() * fSign * PORTAL_PI;
	}

	m_fSwingSpeed += g_pSceneDesc->m_FrameTime * m_fSwingAccel;
	m_fSwing += m_fSwingSpeed * g_pSceneDesc->m_FrameTime;
	if (m_fSwing > PORTAL_2PI)
		m_fSwing -= PORTAL_2PI;
	if (m_fSwing < 0.0f)
		m_fSwing += PORTAL_2PI;

	pContext = pDesc->m_pRenderContext;

	for (i=0; i < m_nPortals; i++)
	{
		DVector vPoint, vNormal, vEye, vCenter, vInvNormal, vRight, vUp, vForward, vTrans;
		DMatrix mPortal, mCamera, mReflect, mToOrigin, mFromOrigin, mMirror, mView, mTemp;
		ViewParams savedParams;
		ViewBox viewBox;
		VisibleSet *pVisibleSet;
		Surface *pSurface;
		DPlane *pPlane;
		DMatrix *pTransform;
		float fPlaneDist;
		float fMinX, fMinY, fMinZ, fMaxX, fMaxY, fMaxZ;
		DWORD oldFlags;
		long oldLightMap;
		int bStates;

		pPortal = m_Portals[i];
		pSurface = pPortal->m_pPoly->m_pSurface;

		if ((pSurface->m_iPortalView & 0x7FFF) != PORTAL_MIRROR)
		{
			pPortal->m_bVisible = FALSE;
			continue;
		}

		if (pSurface->m_Flags & 4)
		{
			pPortal->m_bVisible = FALSE;
			continue;
		}

		// Skip it if the eye is behind it.
		pPlane = pSurface->m_pPlane;
		pTransform = pPortal->m_pTransform;
		vPoint = pPlane->m_Normal * pPlane->m_Dist;
		d3d_MatVMul_3x3(&vNormal, pTransform, &pPlane->m_Normal);
		MatVMul_InPlace_H(pTransform, &vPoint);
		fPlaneDist = d3d_VecDot(&vPoint, &vNormal);

		vEye = g_ViewParams.m_Pos;
		if (d3d_VecDot(&vNormal, &vEye) - fPlaneDist < 0.0f)
		{
			pPortal->m_bVisible = FALSE;
			continue;
		}

		pPortal->m_bVisible = TRUE;
		pPortal->GetCenter(&vCenter);

		// Retail makes this matrix and does not use it.
		vInvNormal = -pPortal->m_pPoly->m_pSurface->m_pPlane->m_Normal;
		mPortal.SetTranslation(vCenter);
		gr_BuildFrameOfReference(&vInvNormal, NULL, &vRight, &vUp, &vForward);
		mPortal.SetBasisVectors3x3(&vRight, &vUp, &vForward);

		// The camera, turned about the normal.
		mCamera.SetBasisVectors(&g_ViewParams.m_vRight, &g_ViewParams.m_vUp, &g_ViewParams.m_vForward);

		if (pPortal->m_Flags & PORTALFLAG_ROTATE)
		{
			DMatrix mRot, mResult;

			Mat_SetupRot(&mRot, &vNormal, m_fRotate);
			MatMul(&mResult, &mRot, &mCamera);
			mCamera = mResult;
		}
		else if (pPortal->m_Flags & PORTALFLAG_CRAZYSPIN)
		{
			DMatrix mRot, mResult;

			Mat_SetupRot(&mRot, &vNormal, m_fSwing);
			MatMul(&mResult, &mRot, &mCamera);
			mCamera = mResult;
		}
		else if (pPortal->m_Flags & PORTALFLAG_UPSIDEDOWN)
		{
			DMatrix mRot, mResult;

			Mat_SetupRot(&mRot, &vNormal, PORTAL_PI);
			MatMul(&mResult, &mRot, &mCamera);
			mCamera = mResult;
		}

		mCamera.SetTranslation(g_ViewParams.m_Pos);

		// The reflection in the plane of the polygon.
		vTrans = vNormal * fPlaneDist;

		d3d_SetupReflection(&mReflect, &vNormal);

		mToOrigin.Identity();
		mToOrigin.SetTranslation(-vTrans);
		mFromOrigin.Identity();
		mFromOrigin.SetTranslation(vTrans);

		mMirror = mFromOrigin * mReflect * mToOrigin;
		MatMul(&mTemp, &mMirror, &mCamera);
		mView = mTemp;

		// Put the polygon in the depth buffer.
		d3d_NextFrameCode(pContext);
		g_CurFrameCode = pContext->m_FrameCode;
		g_CurObjectFrameCode = g_pStruct->GetNextFrameCode();
		g_ClipFlags = 0x3F;

		SetStates();
		pPortal->Project();
		UnsetStates();

		if (pPortal->m_nVerts <= 0)
		{
			pPortal->m_bVisible = FALSE;
			continue;
		}

		// The nearer portals hide this one.
		bStates = 0;
		for (j=0; j < i; j++)
		{
			Portal *pOther = m_Portals[j];

			if (pOther->m_bVisible == TRUE)
			{
				if (!bStates)
				{
					SetStates();
					g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS);
					bStates = 1;
				}

				pOther->DrawFlat(0xFF0000);
			}
		}

		if (bStates == 1)
		{
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
			UnsetStates();
		}

		// The rectangle of the polygon on the screen.
		fMinX = 100000.0f;
		fMinY = 100000.0f;
		fMinZ = 100000.0f;
		fMaxX = -100000.0f;
		fMaxY = -100000.0f;
		fMaxZ = -100000.0f;
		for (j=0; j < pPortal->m_nVerts; j++)
		{
			fMinX = MIN(fMinX, pPortal->m_Verts[j].m_vPos.x);
			fMinY = MIN(fMinY, pPortal->m_Verts[j].m_vPos.y);
			fMinZ = MIN(fMinZ, pPortal->m_Verts[j].m_vPos.z);
			fMaxX = MAX(fMaxX, pPortal->m_Verts[j].m_vPos.x);
			fMaxY = MAX(fMaxY, pPortal->m_Verts[j].m_vPos.y);
			fMaxZ = MAX(fMaxZ, pPortal->m_Verts[j].m_vPos.z);
		}

		// Draw the view.
		savedParams = g_ViewParams;

		if (pPortal->m_Flags & PORTALFLAG_FOVWARBLE)
		{
			float fScaleX, fScaleY;

			fScaleY = m_fStretchYSin * 0.25f + 0.9f;
			fScaleX = m_fPulse1Sin * 0.5f + 0.75f;
			d3d_InitViewBox(&viewBox, PORTAL_NEARZ, pDesc->m_FarZ, &g_ViewParams, fMinX, fMinY, fMaxX, fMaxY);
			d3d_InitViewParams(&g_ViewParams, &viewBox, fMinX, fMinY, fMaxX, fMaxY, &mView, DVector(fScaleX, fScaleY, 1.0f));
		}
		else
		{
			d3d_InitViewBox(&viewBox, PORTAL_NEARZ, pDesc->m_FarZ, &g_ViewParams, fMinX, fMinY, fMaxX, fMaxY);
			d3d_InitViewParams(&g_ViewParams, &viewBox, fMinX, fMinY, fMaxX, fMaxY, &mView, DVector(1.0f, 1.0f, 1.0f));
		}

		g_ViewParams.SetMirror(pDesc == NULL);
		g_ViewParams.m_bDrawHidden = TRUE;

		pVisibleSet = d3d_GetVisibleSet();
		oldFlags = pVisibleSet->m_Flags & VSFLAG_REBUILD;
		pVisibleSet->m_Flags &= ~VSFLAG_REBUILD;

		oldLightMap = g_CV_LightMap;
		if (!g_CV_PortalLightMap)
			g_CV_LightMap = 0;

		if (pPortal->m_Flags & PORTALFLAG_WARBLE)
			g_ViewParams.m_bUnknown46C = TRUE;

		d3d_DrawScene(pDesc);

		g_CV_LightMap = oldLightMap;
		pVisibleSet->m_Flags |= oldFlags;
		g_ViewParams = savedParams;

		if (pPortal->m_Flags & PORTALFLAG_OVERLAY)
		{
			d3d_ResetWorldStages();
			pPortal->DrawTexture();
		}
		else if (pPortal->m_Flags & PORTALFLAG_ENVMAP)
		{
			d3d_ResetWorldStages();
			pPortal->DrawEnvMap();
		}
	}

	// The depth buffer has the depths of the views. Clear it, and put the
	// depths of the polygons in it.
	{
		D3DRECT rect;
		int bStates;

		rect.x1 = g_pSceneDesc->m_Rect.left;
		rect.y1 = g_pSceneDesc->m_Rect.top;
		rect.x2 = g_pSceneDesc->m_Rect.right;
		rect.y2 = g_pSceneDesc->m_Rect.bottom;
		g_pD3DViewport->Clear2(1, &rect, D3DCLEAR_ZBUFFER, 0, 1.0f, 0);

		bStates = 0;
		for (i=m_nPortals-1; i >= 0; i--)
		{
			pPortal = m_Portals[i];
			if (pPortal->m_bVisible == TRUE)
			{
				if (!bStates)
				{
					SetStates();
					g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS);
					bStates = 1;
				}

				pPortal->DrawZ();
			}
		}

		if (bStates == 1)
		{
			UnsetStates();
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	Portal::Project   [0x10013210]
//
//	PURPOSE:	Transforms and clips the polygon to the screen, and draws it
//				in the depth buffer with a depth of 1.
//
// NEAR: our copy expands d3d_XFormVert and d3d_ProjectVert, and retail
// calls them.
// ----------------------------------------------------------------------- //

void Portal::Project()
{
	SPolyVertex *pPolyVert;
	ClipVert *pVerts;
	int nVerts, i;

	d3d_DisableStageTexture();

	if (g_CV_FixTJunc)
	{
		nVerts = m_pPoly->m_nExtraVertices;
		pPolyVert = &m_pPoly->m_Vertices[m_pPoly->m_nVertices];
	}
	else
	{
		nVerts = m_pPoly->m_nVertices;
		pPolyVert = m_pPoly->m_Vertices;
	}

	pVerts = m_Verts;
	for (i=0; i < nVerts; i++)
	{
		MatVMul_H(&pVerts->m_vPos, m_pTransform, &pPolyVert->m_Vertex->m_Vec);
		pVerts->m_Diffuse = 0xFF00FF;
		pVerts->m_fU = pPolyVert->m_U;
		pVerts->m_fV = pPolyVert->m_V;
		pVerts++;
		pPolyVert++;
	}

	pVerts = m_Verts;
	if (!d3d_XFormClip(&pVerts, &nVerts, &g_ViewParams, 0))
	{
		m_nVerts = 0;
		return;
	}

	for (i=0; i < nVerts; i++)
	{
		m_Depths[i] = pVerts[i].m_vPos.z;
		pVerts[i].m_vPos.z = 1.0f;
	}

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS);
	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts, PORTAL_DRAWFLAGS);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
	g_nWorldPoliesDrawn++;

	if (pVerts != m_Verts)
	{
		for (i=0; i < nVerts; i++)
		{
			pVerts->m_vPos.z = m_Depths[i];
			m_Verts[i] = *pVerts;
			pVerts++;
		}
	}
	else
	{
		for (i=0; i < nVerts; i++)
		{
			pVerts->m_vPos.z = m_Depths[i];
			pVerts++;
		}
	}

	m_nVerts = nVerts;
	for (i=0; i < m_nVerts; i++)
	{
		m_FlatVerts[i] = m_Verts[i];
		m_FlatVerts[i].m_vPos.z = 0.0f;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	Portal::DrawZ   [0x10013540]
//
//	PURPOSE:	Draws the polygon in the depth buffer.
// ----------------------------------------------------------------------- //

void Portal::DrawZ()
{
	int i;

	if (m_nVerts > 0)
	{
		d3d_DisableStageTexture();

		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_ZERO);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);

		for (i=0; i < m_nVerts; i++)
			m_Verts[i].m_Diffuse = 0xFF;

		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, m_Verts, m_nVerts, PORTAL_DRAWFLAGS);
		g_nWorldPoliesDrawn++;
	}
}


// The states of the texture over the view.
#define SET_PORTAL_TEXTURE_STATES()\
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_NOTEQUAL);\
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);\
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);\
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);


// ----------------------------------------------------------------------- //
//	ROUTINE:	Portal::DrawTexture   [0x100135f0]
//
//	PURPOSE:	Draws the texture of the polygon over the view.
//
// NEAR: the flow is the same. The inline expansion of the texture bind and
// the registers differ.
// ----------------------------------------------------------------------- //

void Portal::DrawTexture()
{
	ClipVert verts[MAX_PORTAL_VERTS + 7];
	float u, v;
	int i;

	if (m_nVerts > 0)
	{
		if (!d3d_SetPolyTexture(m_pPoly->m_pSurface->m_pTexture, g_CurTextureStage))
			return;

		SET_PORTAL_TEXTURE_STATES();

		for (i=0; i < m_nVerts; i++)
		{
			verts[i].m_vPos.x = m_FlatVerts[i].m_vPos.x;
			verts[i].m_vPos.y = m_FlatVerts[i].m_vPos.y;
			verts[i].m_vPos.z = m_FlatVerts[i].m_vPos.z;
			verts[i].m_fRHW = m_FlatVerts[i].m_fRHW;
			verts[i].m_Diffuse = 0xFFFFFFFF;
			verts[i].m_Specular = m_FlatVerts[i].m_Specular;

			if (m_Flags & PORTALFLAG_PULSATE)
				verts[i].m_Color[3] = g_PortalMgr.m_Alpha1;
			else if (m_Flags & PORTALFLAG_PULSATESLOW)
				verts[i].m_Color[3] = g_PortalMgr.m_Alpha2;

			u = m_FlatVerts[i].m_fU * g_TextureScale[0][0];
			v = m_FlatVerts[i].m_fV * g_TextureScale[0][1];

			if (m_Flags & PORTALFLAG_SCROLLX)
			{
				u += g_PortalMgr.m_fPanU;
				if (u > 0.5f)
					u -= 0.5f;
			}

			if (m_Flags & PORTALFLAG_SCROLLY)
			{
				v += g_PortalMgr.m_fPanV;
				if (v > 0.5f)
					v -= 0.5f;
			}

			verts[i].m_fU = u;
			verts[i].m_fV = v;
		}

		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, verts, m_nVerts, PORTAL_DRAWFLAGS);
		g_nWorldPoliesDrawn++;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	Portal::DrawEnvMap   [0x10013810]
//
//	PURPOSE:	Draws the texture of the polygon over the view, as an
//				environment map.
//
// NEAR: the flow is the same. The order of the FPU operations and the
// registers differ.
// ----------------------------------------------------------------------- //

void Portal::DrawEnvMap()
{
	ClipVert verts[MAX_PORTAL_VERTS + 7];
	DVector *pNormal;
	float u, v;
	int i;

	if (m_nVerts > 0)
	{
		if (!d3d_SetPolyTexture(m_pPoly->m_pSurface->m_pTexture, g_CurTextureStage))
			return;

		SET_PORTAL_TEXTURE_STATES();

		pNormal = &m_pPoly->m_pSurface->m_pPlane->m_Normal;

		for (i=0; i < m_nVerts; i++)
		{
			DVector vDir, vReflect;
			float m;

			verts[i].m_vPos.x = m_FlatVerts[i].m_vPos.x;
			verts[i].m_vPos.y = m_FlatVerts[i].m_vPos.y;
			verts[i].m_vPos.z = m_FlatVerts[i].m_vPos.z;
			verts[i].m_fRHW = m_FlatVerts[i].m_fRHW;
			verts[i].m_Diffuse = 0x7FFFFFFF;
			verts[i].m_Specular = m_FlatVerts[i].m_Specular;

			if (m_Flags & PORTALFLAG_PULSATE)
				verts[i].m_Color[3] = g_PortalMgr.m_Alpha1;
			else if (m_Flags & PORTALFLAG_PULSATESLOW)
				verts[i].m_Color[3] = g_PortalMgr.m_Alpha2;

			// RETAIL BUG: m_FlatVerts is on the screen, but the eye and the
			// normal are in the world. The reflection also multiplies the
			// components, and does not use the dot product.
			VEC_SUB(vDir, m_FlatVerts[i].m_vPos, g_ViewParams.m_Pos);
			VEC_NORM(vDir);
			vReflect = vDir - (*pNormal * *pNormal * 2.0f) * vDir;
			vReflect.z += 1.0f;
			m = 2.0f * VEC_MAG(vReflect);

			u = (float)(vReflect.x / m + 0.5);
			v = (float)(vReflect.y / m + 0.5);

			if (m_Flags & PORTALFLAG_SCROLLX)
			{
				u += g_PortalMgr.m_fPanU;
				if (u > 0.5f)
					u -= 0.5f;
			}

			if (m_Flags & PORTALFLAG_SCROLLY)
			{
				v += g_PortalMgr.m_fPanV;
				if (v > 0.5f)
					v -= 0.5f;
			}

			verts[i].m_fU = u;
			verts[i].m_fV = v;
		}

		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, verts, m_nVerts, PORTAL_DRAWFLAGS);
		g_nWorldPoliesDrawn++;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	PortalMgr::RestoreLitPolies   [0x10013be0]
//
//	NOTE:		Nothing in retail sets m_bLitPoliesSaved to TRUE.
// ----------------------------------------------------------------------- //

void PortalMgr::RestoreLitPolies()
{
	if (m_bLitPoliesSaved == TRUE)
	{
		g_LitPolys = g_pSavedLitPolys;
		g_nLitPolies = g_nSavedLitPolies;
	}

	m_bLitPoliesSaved = FALSE;
}
