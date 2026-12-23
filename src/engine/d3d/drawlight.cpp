// drawlight.cpp -- light objects.
//
// The light objects. The code puts a dynamic light in the light list for
// the models, and it walks the world BSP to find the polygons that the
// light touches.
//
// Functions (retail address, name):
//   0x10027410  d3d_ProcessLight
//   0x10027460  d3d_DrawLight (static)
//   0x10027790  d3d_ProcessLights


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
#define LIGHT_NODESTACK_SIZE	1024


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
//
//	NEAR:		the same instructions. Our frame is 4 bytes larger, and the
//				order of two products of the plane distance is different.
// ----------------------------------------------------------------------- //

static void d3d_DrawLight(ViewParams *pParams, LTObject *pObject)
{
	CountAdder cntAdd(g_pSceneDesc->m_pTicks_Lighting);
	DynamicLight *pLight = (DynamicLight*)pObject;
	DVector vMax, vMin;
	Node *nodeStack[LIGHT_NODESTACK_SIZE];
	Node **pStackPos;
	Node *pNode;
	WorldPoly *pPoly;
	DVector *pVec;
	SPolyVertex *pVert;
	LitPolyLink *pPolyLink;
	LightLink *pLightLink;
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

		dist = VEC_DOT(pNode->m_pPlane->m_Normal, pLight->m_Pos) - pNode->m_pPlane->m_Dist;

		if(dist < -pLight->m_LightRadius)
		{
			pNode = pNode->m_Sides[0];
			continue;
		}

		if(dist > pLight->m_LightRadius)
		{
			pNode = pNode->m_Sides[1];
			continue;
		}

		// The light touches the node's plane: test the box of the polygon.
		pPoly = pNode->m_pPoly;
		vMin.x = 100000.0f;
		vMin.y = 100000.0f;
		vMin.z = 100000.0f;
		vMax.x = -100000.0f;
		vMax.y = -100000.0f;
		vMax.z = -100000.0f;

		pVert = pPoly->m_Vertices;
		nVerts = pPoly->m_nVertices;
		while(nVerts--)
		{
			pVec = &pVert->m_Vertex->m_Vec;

			if(pVec->x < vMin.x) vMin.x = pVec->x;
			if(pVec->y < vMin.y) vMin.y = pVec->y;
			if(pVec->z < vMin.z) vMin.z = pVec->z;
			if(pVec->x > vMax.x) vMax.x = pVec->x;
			if(pVec->y > vMax.y) vMax.y = pVec->y;
			if(pVec->z > vMax.z) vMax.z = pVec->z;

			pVert++;
		}

		if(pLight->m_Pos.x - vMax.x <= pLight->m_LightRadius &&
			pLight->m_Pos.y - vMax.y <= pLight->m_LightRadius &&
			pLight->m_Pos.z - vMax.z <= pLight->m_LightRadius &&
			vMin.x - pLight->m_Pos.x <= pLight->m_LightRadius &&
			vMin.y - pLight->m_Pos.y <= pLight->m_LightRadius &&
			vMin.z - pLight->m_Pos.z <= pLight->m_LightRadius &&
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
