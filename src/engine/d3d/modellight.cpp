// modellight.cpp -- the lights of the model that is drawn.
//
// d3d.ren 0x10013cc0 .. 0x10015315. KISS: new (file and names ours).
//
// KISS lights each vertex of a model with a maximum of four lights: the
// light grid of the world gives the first one, the dynamic lights give the
// others. Each light keeps its position and its direction in the space of
// each node of the model.
//
// Not written here: the functions that use the model structures.
//   0x10013e60, 0x10014430  the vertices of a model with these lights
//                           (called only by drawmodel.cpp)
//   0x10014d90              the lights and the node transforms of a model
//   0x10014fb0              the lights in the space of each node
//
// Functions (retail address, name):
//   0x10013cc0  the constructor of g_ModelLights (_$E). NEAR: ours expands
//               ModelLight::Free, and retail calls it.
//   0x10013d40  the destructor of g_ModelLights (_$E)
//   0x10013db0, 0x10013dd0  the constructors of two vectors (_$E)
//   0x10013e00  ModelLight::Free
//   0x10014a90  d3d_FindModelLights


// Includes...

#include "r_types.h"
#include <windows.h>
#include <math.h>
#include "d3d_state.h"
#include "common_stuff.h"
#include "common_draw.h"


// Defines...

#define MAX_MODEL_LIGHTS		4
#define MAX_LIGHT_NODES			32
#define GRID_LIGHT_RADIUS		512.0f
#define GRID_LIGHT_DIST			128.0f


// Structures...

// A light of the model (0x34 bytes).
class ModelLight
{
public:
				ModelLight()
				{
					m_pNodeDirs = NULL;
					m_pNodePos = NULL;
					m_pNodeRadiusSqr = NULL;
					m_pNodeScaleSqr = NULL;
					Init();
				}

				~ModelLight()		{Free();}

	void		Init()
	{
		Free();
		m_pNodeDirs = (DVector*)dalloc(MAX_LIGHT_NODES * sizeof(DVector));
		m_pNodePos = (DVector*)dalloc(MAX_LIGHT_NODES * sizeof(DVector));
		m_pNodeRadiusSqr = (float*)dalloc(MAX_LIGHT_NODES * sizeof(float));
		m_pNodeScaleSqr = (float*)dalloc(MAX_LIGHT_NODES * sizeof(float));
	}

	void		Free();

	float		m_fRadius;			// +0x00
	float		m_fRadiusSqr;		// +0x04
	LTObject	*m_pLight;			// +0x08 NULL: the light grid
	DVector		m_vPos;				// +0x0c
	DVector		m_vColor;			// +0x18 (0 to 1)
	DVector		*m_pNodeDirs;		// +0x24 the direction in each node's space
	DVector		*m_pNodePos;		// +0x28 the position in each node's space
	float		*m_pNodeRadiusSqr;	// +0x2c
	float		*m_pNodeScaleSqr;	// +0x30
};
typedef char __check_ModelLight[(sizeof(ModelLight) == 0x34) ? 1 : -1];

class ModelLightList
{
public:
				ModelLightList()	{m_nLights = 0;}

	// The light of the light grid.
	ModelLight*	AddGridLight()
	{
		m_Lights[m_nLights].m_pLight = NULL;
		m_Lights[m_nLights].m_fRadius = GRID_LIGHT_RADIUS;
		m_Lights[m_nLights].m_fRadiusSqr = GRID_LIGHT_RADIUS * GRID_LIGHT_RADIUS;
		return(&m_Lights[m_nLights++]);
	}

	ModelLight*	Add(DynamicLight *pLight)
	{
		m_Lights[m_nLights].m_pLight = pLight;
		m_Lights[m_nLights].m_fRadius = pLight->m_LightRadius * 2.0f;
		m_Lights[m_nLights].m_fRadiusSqr = m_Lights[m_nLights].m_fRadius * m_Lights[m_nLights].m_fRadius;
		return(&m_Lights[m_nLights++]);
	}

	ModelLight	m_Lights[MAX_MODEL_LIGHTS];	// +0x00
	int			m_nLights;					// +0xd0
};


// Globals...

ModelLightList	g_ModelLights;						// 0x101207b8

// These two are not used in the retail code.
DVector			g_vModelLight1(256.0f, 96.0f, 256.0f);				// 0x10120890
DVector			g_vModelLight2(0.6834f, 0.2563f, 0.6834f);	// 0x101208a0

void d3d_GetLightGridColor(LightTable *pGrid, DVector *pPos, BYTE *pColor);	// 0x10010af0 (drawmodel.cpp)


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	ModelLight::Free   [0x10013e00]
// ----------------------------------------------------------------------- //

void ModelLight::Free()
{
	if(m_pNodeDirs)
		dfree(m_pNodeDirs);
	m_pNodeDirs = NULL;

	if(m_pNodePos)
		dfree(m_pNodePos);
	m_pNodePos = NULL;

	if(m_pNodeRadiusSqr)
		dfree(m_pNodeRadiusSqr);
	m_pNodeRadiusSqr = NULL;

	if(m_pNodeScaleSqr)
		dfree(m_pNodeScaleSqr);
	m_pNodeScaleSqr = NULL;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FindModelLights   [0x10014a90]
//
//	PURPOSE:	Finds the lights of a model: the light grid (as a light
//				near the model, on the side of the viewer) and the dynamic
//				lights that touch it.
// ----------------------------------------------------------------------- //

void d3d_FindModelLights(LTObject *pObject)
{
	ModelLight *pLight;
	LTObject *pDynamic;
	BYTE color[4];
	DVector vDir;
	float fMag, dist, radiusSqr;
	DWORD i;

	if(!g_CV_LightModels)
		return;

	g_ModelLights.m_nLights = 0;

	if(g_pRenderWorld)
	{
		d3d_GetLightGridColor(&g_pRenderWorld->m_LightTable, &pObject->m_Pos, color);

		pLight = g_ModelLights.AddGridLight();

		VEC_SUB(vDir, g_ViewParams.m_Pos, pObject->m_Pos);
		fMag = 1.0f / VEC_MAG(vDir);
		vDir.x *= fMag;
		vDir.y *= fMag;
		vDir.z *= fMag;

		pLight->m_vPos.x = vDir.x * GRID_LIGHT_DIST;
		pLight->m_vPos.y = vDir.y * GRID_LIGHT_DIST;
		pLight->m_vPos.z = vDir.z * GRID_LIGHT_DIST;
		pLight->m_vPos.x += pObject->m_Pos.x;
		pLight->m_vPos.y += pObject->m_Pos.y;
		pLight->m_vPos.z += pObject->m_Pos.z;

		pLight->m_vColor.x = (float)color[2] * (1.0f / 255.0f);
		pLight->m_vColor.y = (float)color[1] * (1.0f / 255.0f);
		pLight->m_vColor.z = (float)color[0] * (1.0f / 255.0f);
		pLight->m_fRadius = GRID_LIGHT_RADIUS;
		pLight->m_fRadiusSqr = GRID_LIGHT_RADIUS * GRID_LIGHT_RADIUS;
	}

	radiusSqr = pObject->m_Radius * pObject->m_Radius;

	for(i=0; i < g_nDynamicLights; i++)
	{
		if(g_ModelLights.m_nLights >= MAX_MODEL_LIGHTS)
			break;

		pDynamic = g_DynamicLights[i];

		VEC_SUB(vDir, pDynamic->m_Pos, pObject->m_Pos);
		dist = VEC_MAG(vDir);
		if(dist * dist - radiusSqr <
			((DynamicLight*)pDynamic)->m_LightRadius * ((DynamicLight*)pDynamic)->m_LightRadius)
		{
			pLight = g_ModelLights.Add((DynamicLight*)pDynamic);
			if(pLight)
			{
				pLight->m_vPos.x = pDynamic->m_Pos.x;
				pLight->m_vPos.y = pDynamic->m_Pos.y;
				pLight->m_vPos.z = pDynamic->m_Pos.z;
				pLight->m_vColor.x = (float)pDynamic->m_ColorR * (1.0f / 255.0f);
				pLight->m_vColor.y = (float)pDynamic->m_ColorG * (1.0f / 255.0f);
				pLight->m_vColor.z = (float)pDynamic->m_ColorB * (1.0f / 255.0f);
				pLight->m_pLight = pDynamic;
			}
		}
	}
}
