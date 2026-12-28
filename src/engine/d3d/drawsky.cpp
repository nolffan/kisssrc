// drawsky.cpp -- the sky portals and the sky view.
//
// d3d.ren (KISS) 0x1002db00 .. 0x1002dfd0.
//
// The world walk puts each visible sky portal polygon in the visible set
// (VisibleSet::AddSkyPortalPoly). d3d_DrawSky finds the screen box of all
// the sky portals, makes the sky view for that box, and draws the sky
// objects (d3d_skyobjects.cpp) with it.

// Includes...

#include "r_types.h"
#include "d3d_state.h"


#include "common_draw.h"
#include "d3d_clip.h"
#include "visibleset.h"

// d3d_skyobjects.cpp
void	d3d_DrawSkyObjects();					// 0x1001eed0



// Defines...

#define CPLANE_ALL		0x3f

#define MAX_SKYPORTAL_VERTS		50
#ifdef KISSSRC_MODERN
#define MAX_SKYPORTAL_IN		(MAX_SKYPORTAL_VERTS - 6)	// each of the six planes can add a vertex
#endif
#define SKY_BOX_BIG				10000.0f
#define SKY_NEARZ				0.01f

#define SKY_MIN(a, b)	((a) < (b) ? (a) : (b))
#define SKY_MAX(a, b)	((a) > (b) ? (a) : (b))


// Globals...

ViewParams		g_SkyViewParams;				// 0x1016a208
float			g_SkyPortalMinX;				// 0x1016a204
float			g_SkyPortalMinY;				// 0x1016a200
float			g_SkyPortalMaxX;				// 0x1016a1fc
float			g_SkyPortalMaxY;				// 0x1016a1f8


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetSkyPortalBox   [0x1002db10]
//
//	PURPOSE:	Finds the screen box of all the sky portals of the visible
//				set. FALSE when the box is too small.
// ----------------------------------------------------------------------- //

BOOL d3d_GetSkyPortalBox()
{
	ClipVert verts[MAX_SKYPORTAL_VERTS];
	ClipVert *pVerts, *pVert, *pEnd;
	VisibleSet *pVisibleSet;
	int nVerts, i;
	DWORD iPoly;
	WorldPoly *pPoly;
	DVector vScreen;

	pVisibleSet = d3d_GetVisibleSet();

	g_SkyPortalMinX = g_SkyPortalMinY = SKY_BOX_BIG;
	g_SkyPortalMaxX = g_SkyPortalMaxY = -SKY_BOX_BIG;

	for(iPoly=0; iPoly < pVisibleSet->m_nSkyPortalPolies; iPoly++)
	{
		pPoly = pVisibleSet->m_SkyPortalPolies[iPoly];

#ifdef KISSSRC_MODERN
		// RETAIL BUG (M-B10): no test of the vertex count.
		for(i=0; i < pPoly->m_nVertices && i < MAX_SKYPORTAL_IN; i++)
#else
		for(i=0; i < pPoly->m_nVertices; i++)
#endif
		{
			MatVMul_H(&verts[i].m_vPos, &g_ViewParams.m_mWorldToCamera, &pPoly->m_Vertices[i].m_Vertex->m_Vec);
		}

		pVerts = verts;
#ifdef KISSSRC_MODERN
		nVerts = i;
#else
		nVerts = pPoly->m_nVertices;
#endif
		if(ClipPoly(CPLANE_ALL, &pVerts, &nVerts))
		{
			pEnd = &pVerts[nVerts];
			for(pVert=pVerts; pVert != pEnd; pVert++)
			{
				MatVMul_H(&vScreen, &g_ViewParams.m_DeviceTimesProjection, &pVert->m_vPos);
				g_SkyPortalMinX = SKY_MIN(g_SkyPortalMinX, vScreen.x);
				g_SkyPortalMinY = SKY_MIN(g_SkyPortalMinY, vScreen.y);
				g_SkyPortalMaxX = SKY_MAX(g_SkyPortalMaxX, vScreen.x);
				g_SkyPortalMaxY = SKY_MAX(g_SkyPortalMaxY, vScreen.y);
			}

			g_nSkyPortals++;
		}
	}

	return(g_SkyPortalMaxX - g_SkyPortalMinX > 0.9f && g_SkyPortalMaxY - g_SkyPortalMinY > 0.9f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawSky   [0x1002deb0]
//
//	PURPOSE:	Draws the sky objects in the screen box of the sky portals,
//				with the sky view.
// ----------------------------------------------------------------------- //

void d3d_DrawSky()
{
	ViewBox box;
	DMatrix mCamera;

	if(!g_CV_DrawSky || g_pSceneDesc->m_nSkyObjects <= 0)
		return;

	if(!d3d_GetSkyPortalBox())
		return;

	d3d_InitViewBox(&box, SKY_NEARZ, g_pSceneDesc->m_FarZ, &g_ViewParams,
		g_SkyPortalMinX, g_SkyPortalMinY, g_SkyPortalMaxX, g_SkyPortalMaxY);

	mCamera = g_ViewParams.m_mInvView;
	mCamera.SetTranslation(g_ViewParams.m_SkyViewPos);

	d3d_InitViewParams(&g_SkyViewParams, &box,
		g_SkyPortalMinX, g_SkyPortalMinY, g_SkyPortalMaxX, g_SkyPortalMaxY,
		&mCamera, DVector(g_CV_SkyScale, g_CV_SkyScale, g_CV_SkyScale));

	d3d_DrawSkyObjects();
}
