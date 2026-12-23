// drawlight.cpp -- light objects.
//
// d3d.ren 0x1001ac60 .. 0x1001b120: 1 function, 1216 bytes.
//
// Light objects: d3d_ProcessLight (the object module table, type 4).
// It puts a dynamic light in the light list for the models, and it walks
// the world BSP to find the polygons that the light touches.
//
// Evidence: The module table entry. The float pool is 0x1004bc70 ..
// 0x1004bc7f (0, 100000, -100000, 0.01). The next pool (0x1004bc80)
// holds the constants of 0x1001b120 and of 0x1001b430 (the line system
// draw), so 0x1001b120 .. 0x1001b2b0 is in drawlinesystem.cpp, not here
// (SPLIT.md gave 0x1001ac60 .. 0x1001b2b0 to this file).
//
// Related source: PH drawlight.cpp
//
// Functions (retail address, size, name):
//   0x1001ac60  1216  d3d_ProcessLight (module table type 4)

//
// Compiler flags: /Ot (per-file flags in d3d.dsp). The status of
// each function is in its ROUTINE comment (NEAR), or it is identical.

// Includes...

#include "r_types.h"
#include "visibleset.h"
#include "d3d_state.h"
#include "counter.h"


#include "common_draw.h"

// The engine types (src/engine/inc/de_objects.h, de_world.h), as the
// renderer uses them.


// The frame information of the engine (?). The light code adds its
// time to *m_pTicks_Lighting.

// A dynamic light that touches a polygon (8 bytes, g_LightLinkBank).

// A polygon that has dynamic lights (8 bytes, g_LitPolyBank).

// StdLith struct_bank.h.


// The time counter of a block (PH drawobjects.cpp).


// Defines...

#define MAX_DYNAMIC_LIGHTS		40
#define LIGHT_NODESTACK_SIZE	1000


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProcessLight   [0x10027410]
// ----------------------------------------------------------------------- //

void d3d_ProcessLight(LTObject *pObject)
{
	d3d_GetVisibleSet()->m_Lights.Add(pObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawLight   [0x10027460]
//
//	PURPOSE:	Adds a visible light to the dynamic light list (for the
//				models), and finds the world polygons that it lights.
// ----------------------------------------------------------------------- //

static void d3d_DrawLight(ViewParams *pParams, LTObject *pObject)
{
	CountAdder cntAdd(g_pSceneDesc->m_pTicks_Lighting);
	DVector vMax, vMin;
	Node *nodeStack[LIGHT_NODESTACK_SIZE];
	Node **pStackPos;
	Node *pNode;
	WorldPoly *pPoly;
	DPlane *pPlane;
	DVector *pVec;
	SPolyVertex *pVert;
	LitPolyLink *pPolyLink;
	LightLink *pLightLink;
	float radius, x, y, z;
	float dist;
	DWORD nVerts;

	if(!(pObject->m_Flags & FLAG_ONLYLIGHTWORLD) && g_nDynamicLights < MAX_DYNAMIC_LIGHTS)
	{
		g_DynamicLights[g_nDynamicLights++] = pObject;
	}

	if(!g_pWorldBsp)
		return;

	pStackPos = nodeStack;
	pNode = g_pWorldBsp->m_RootNode;
	for(;;)
	{
		while(pNode->m_Flags & (NF_IN|NF_OUT))
		{
			if(pStackPos == nodeStack)
				return;

			pNode = *(--pStackPos);
		}

		pPlane = pNode->m_pPlane;
		dist = pPlane->m_Normal.x*pObject->m_Pos.x + pPlane->m_Normal.y*pObject->m_Pos.y + pPlane->m_Normal.z*pObject->m_Pos.z - pPlane->m_Dist;
		radius = ((DynamicLight*)pObject)->m_LightRadius;
		x = pObject->m_Pos.x;
		y = pObject->m_Pos.y;
		z = pObject->m_Pos.z;

		if(dist < -((DynamicLight*)pObject)->m_LightRadius)
		{
			pNode = pNode->m_Sides[0];
			continue;
		}

		if(dist > radius)
		{
			pNode = pNode->m_Sides[1];
			continue;
		}

		// The light touches the node's plane: test the box of the polygon.
		pPoly = pNode->m_pPoly;
		vMin.x = vMin.y = vMin.z = 100000.0f;
		vMax.x = vMax.y = vMax.z = -100000.0f;

		pVert = pPoly->m_Vertices;
		nVerts = pPoly->m_nVertices;
		while(nVerts--)
		{
			pVec = &pVert->m_Vertex->m_Vec;

			if(vMin.x > pVec->x) vMin.x = pVec->x;
			if(vMin.y > pVec->y) vMin.y = pVec->y;
			if(vMin.z > pVec->z) vMin.z = pVec->z;
			if(pVec->x > vMax.x) vMax.x = pVec->x;
			if(pVec->y > vMax.y) vMax.y = pVec->y;
			if(pVec->z > vMax.z) vMax.z = pVec->z;

			pVert++;
		}

		if(x - vMax.x <= radius && y - vMax.y <= radius && z - vMax.z <= radius &&
			vMin.x - x <= radius && vMin.y - y <= radius && vMin.z - z <= radius &&
			!((pObject->m_Flags & FLAG_DONTLIGHTBACKFACING) && dist < 0.01f))
		{
			// Put the polygon in the lit polygon list (once).
			if(!pPoly->m_pLights)
			{
				if(pPolyLink = (LitPolyLink*)sb_Allocate(&g_LitPolyBank))
				{
					pPolyLink->m_pPoly = pPoly;
					pPolyLink->m_pNext = g_LitPolys;
					g_LitPolys = pPolyLink;
				}
			}

			if(pLightLink = (LightLink*)sb_Allocate(&g_LightLinkBank))
			{
				pLightLink->m_pLight = pObject;
				pLightLink->m_pNext = pPoly->m_pLights;
				pPoly->m_pLights = pLightLink;
			}
		}
		else
		{
			g_nLightPolysRejected++;
		}

		*pStackPos++ = pNode->m_Sides[1];
		pNode = pNode->m_Sides[0];
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProcessLights   [0x10027790]
//
//	PURPOSE:	Finds what the visible lights light.
// ----------------------------------------------------------------------- //

void d3d_ProcessLights()
{
	if(g_CV_DynamicLight)
		d3d_GetVisibleSet()->m_Lights.Draw(&g_ViewParams, d3d_DrawLight);
}
