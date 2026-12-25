// tagnodes.cpp -- the visible set and the visibility pass over the world.
//
// d3d.ren (KISS) 0x10035790 .. 0x100376d0.
//
// The visible set (visibleset.h) has the objects and the polygons that the
// frame draws. The visibility pass fills it. With a PVS it uses the walk of
// worldtree.cpp and the callbacks of this file; without one it walks the BSP
// against the view frustum. The console variable VisInterval lets a visible
// set be good for some frames. Then the polygons go to the draw functions.
//
// Related source: PH tagnodes.cpp


// Includes...

#include "r_types.h"
#include <windows.h>
#include <d3d.h>


#include "common_stuff.h"
#include "common_draw.h"
#include "drawpoly.h"
#include "visibleset.h"
#include "portals.h"


#define FLAG_UNKNOWN400		0x400
#define FLAG_UNKNOWN1000	0x1000

// The object type of the objects that are in the leaves.


#define SURF_SKY			0x10


// The object module table (drawobjects.cpp).

extern ObjectHandler	g_ObjectHandlers[];			// 0x100419a0 (drawobjects.cpp)

// The engine's RenderStruct (render.h): the first function gives
// the object of an attachment.


#define g_ViewPoints			g_ViewParams.m_ViewPoints
#define g_ClipPlanes			g_ViewParams.m_ClipPlanes
#define g_ClipPlanes2			g_ViewParams.m_ReallyClosePlanes
#define g_ViewPos				g_ViewParams.m_Pos


extern LPDIRECT3DDEVICE3	g_pD3DDevice;			// 0x100461f8 (d3d_init.cpp)
extern DWORD			g_CurTextureStage;			// 0x1004603c (d3d_init.cpp)
extern RTexture*		g_pCurTexture[2];			// 0x10046520 (d3d_texture.cpp)

void	d3d_ProcessLights();						// KISS 0x10027790 (drawlight.cpp)
void	d3d_DrawSky();								// 0x1002deb0 (drawsky.cpp)
void	d3d_DrawPolyFlat(WorldPoly *pPoly);			// 0x1001bc80 (d3d_draw.cpp)
void	d3d_DrawGouraudPoly(WorldPoly *pPoly);		// 0x1001a180 (drawgouraud.cpp)
struct VisNode;
int		d3d_NodeFilter(VisNode *pNode);				// 0x10016920 (common_draw.cpp)

// The world tree walk (worldtree.cpp).
#include "worldtree.h"

// A node of the object tree (worldtree.cpp): only its object list here.


// Globals...

VisibleSet				g_VisibleSet;			// 0x10176918

// Retail makes this array and does not use it.
CMoArray<WorldPoly*>	g_VisiblePolies(500);	// 0x10176d70

// The number of the visibility passes.
static DWORD			g_nVisPasses;			// 0x10176d7c

// The recursion of d3d_TagNodes keeps these out of its stack.
static DLink			*g_pTagHead;			// 0x10176914
static DLink			*g_pTagLink;			// 0x10176910
static LTObject			*g_pTagObject;			// 0x1017690c
static WorldPoly		*g_pTagPoly;			// 0x10176908


// Functions...

inline BOOL	d3d_AllInFront(DPlane *pPlane);
inline BOOL	d3d_AllBehind(DPlane *pPlane);
void	d3d_ProcessObjectCB(LTObject *pObject, void *pUser);
void	d3d_AddNodeObjects(ObjectTreeNode *pNode, LTObject ***pppList, int *pnObjects);
void	d3d_ProcessLeafCB(Leaf *pLeaf, void *pUser);
void	d3d_TagAndDrawWorld(BOOL bNoPVS, BOOL bDraw);


// ----------------------------------------------------------------------- //
//	ROUTINE:	BaseObjectSet::Draw   [0x10035980]
//
//	PURPOSE:	Gives the objects of the set to a draw function. The pass
//				with m_bDrawHidden draws a hidden object only if it has
//				the flag 0x400.
// ----------------------------------------------------------------------- //

void BaseObjectSet::Draw(ViewParams *pParams, DrawObjectFn fn)
{
	DWORD i;
	LTObject *pObject;

	for (i=0; i < m_nObjects; i++)
	{
		pObject = m_pObjects[i];

		if (!(pObject->m_Flags & FLAG_VISIBLE) ?
			(pParams->m_bDrawHidden && (pObject->m_Flags & FLAG_UNKNOWN400)) :
			(!pParams->m_bDrawHidden || !(pObject->m_Flags2 & 8)))
		{
			fn(pParams, pObject);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AllocSet::Init   [0x100359e0]
// ----------------------------------------------------------------------- //

BOOL AllocSet::Init(VisibleSet *pVisibleSet, char *pSetName, DWORD defaultMax)
{
	HRENDERVAR hVar;
	DWORD nMax;

	Term();

	if (!BaseObjectSet::Init(pVisibleSet, pSetName))
		return(FALSE);

	hVar = g_pStruct->GetParameter(pSetName);
	if (hVar)
		nMax = (DWORD)g_pStruct->GetParameterValueFloat(hVar);
	else
		nMax = defaultMax;

	m_pObjects = new LTObject*[nMax];
	if (!m_pObjects)
		return(FALSE);

	m_nMaxObjects = nMax;
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	VisibleSet::VisibleSet   [0x10035aa0]
// ----------------------------------------------------------------------- //

VisibleSet::VisibleSet()
{
	dl_TieOff(&m_Sets);
	m_Flags = VSFLAG_REBUILD;
	m_SolidPolies.SetCacheSize(512);
	m_SkyPortalPolies.SetCacheSize(32);
	ClearSet();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AllocSet::AllocSet   [0x10035ce0]
// ----------------------------------------------------------------------- //

AllocSet::AllocSet()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	VisibleSet::Init   [0x10035d00]
//
// NEAR: ours expands VisibleSet::Term, and retail calls it.
// ----------------------------------------------------------------------- //

BOOL VisibleSet::Init()
{
	BOOL bErr;

	bErr = FALSE;

	bErr |= !m_SolidModels.Init(this, "VS_MODELS", 256);
	bErr |= !m_TranslucentModels.Init(this, "VS_MODELS_TRANSLUCENT", 256);
	bErr |= !m_CloseModels.Init(this, "VS_MODELS_CLOSE", 256);
	bErr |= !m_CloseTranslucentModels.Init(this, "VS_MODELS_TRANSLUCENT_CLOSE", 256);
	bErr |= !m_TranslucentSprites.Init(this, "VS_SPRITES", 1024);
	bErr |= !m_NoZSprites.Init(this, "VS_SPRITES_NOZ", 1024);
	bErr |= !m_SaturationSprites.Init(this, "VS_SPRITES_SATURATION", 1024);
	bErr |= !m_CloseSprites.Init(this, "VS_SPRITES_CLOSE", 1024);
	bErr |= !m_CloseSaturationSprites.Init(this, "VS_SPRITES_CLOSE_SATURATION", 1024);
	bErr |= !m_CloseNoZSprites.Init(this, "VS_SPRITES_CLOSE_NOZ", 1024);
	bErr |= !m_NoZSaturationSprites.Init(this, "VS_SPRITES_NOZ_SATURATION", 1024);
	bErr |= !m_SolidWorldModels.Init(this, "VS_WORLDMODELS", 64);
	bErr |= !m_TranslucentWorldModels.Init(this, "VS_WORLDMODELS_TRANSLUCENT", 64);
	bErr |= !m_Lights.Init(this, "VS_LIGHTS", 40);
	bErr |= !m_SolidPolyGrids.Init(this, "VS_POLYGRIDS", 32);
	bErr |= !m_TranslucentPolyGrids.Init(this, "VS_POLYGRIDS_TRANSLUCENT", 32);
	bErr |= !m_LineSystems.Init(this, "VS_LINESYSTEMS", 1024);
	bErr |= !m_CloseLineSystems.Init(this, "VS_LINESYSTEMS_CLOSE", 1024);
	bErr |= !m_SaturationLineSystems.Init(this, "VS_LINESYSTEMS_SATURATION", 1024);
	bErr |= !m_CloseSaturationLineSystems.Init(this, "VS_LINESYSTEMS_CLOSE_SATURATION", 1024);
	bErr |= !m_ParticleSystems.Init(this, "VS_PARTICLESYSTEMS", 64);
	bErr |= !m_SolidCanvases.Init(this, "VS_CANVASES", 128);
	bErr |= !m_TranslucentCanvases.Init(this, "VS_CANVASES_TRANSLUCENT", 256);
	bErr |= !m_CloseCanvases.Init(this, "VS_CANVASES_CLOSE", 128);
	bErr |= !m_CloseTranslucentCanvases.Init(this, "VS_CANVASES_TRANSLUCENT_CLOSE", 256);

	if (bErr)
		Term();

	return(!bErr);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	VisibleSet::Term   [0x100362a0]
// ----------------------------------------------------------------------- //

void VisibleSet::Term()
{
	DLink *pCur, *pNext;

	for (pCur=m_Sets.m_pNext; pCur != &m_Sets; pCur=pNext)
	{
		pNext = pCur->m_pNext;
	}

	dl_TieOff(&m_Sets);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	VisibleSet::ClearSet   [0x100362c0]
// ----------------------------------------------------------------------- //

void VisibleSet::ClearSet()
{
	DLink *pCur;

	m_pViewLeaf = NULL;
	m_nSolidPolies = 0;
	m_nSkyPortalPolies = 0;
	m_nPortalPolies = 0;

	for (pCur=m_Sets.m_pNext; pCur != &m_Sets; pCur=pCur->m_pNext)
		((BaseObjectSet*)pCur->m_pData)->ClearSet();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ClipSphere
//
//	PURPOSE:	Tests a sphere against the view frustum. FALSE if it is
//				outside. *pClipFlags gets the planes that it touches.
//				Retail uses the planes of the really close view here.
// ----------------------------------------------------------------------- //

static __inline BOOL d3d_ClipSphere(DVector *pCenter, float radius, DWORD *pClipFlags)
{
	int i;
	DPlane *pPlane;
	float dist;

	*pClipFlags = 0x3f;
	pPlane = g_ClipPlanes2;
	for (i=0; i < 6; i++)
	{
		dist = pPlane->m_Normal.x*pCenter->x + pPlane->m_Normal.y*pCenter->y + pPlane->m_Normal.z*pCenter->z - pPlane->m_Dist;
		if (dist < -radius)
			return(FALSE);

		if (dist > radius)
			*pClipFlags &= ~(1 << i);

		pPlane++;
	}

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_PlaneDist
// ----------------------------------------------------------------------- //

#define d3d_PlaneDist(pPlane, pt) \
	((pt).x*(pPlane)->m_Normal.x + (pt).y*(pPlane)->m_Normal.y + (pt).z*(pPlane)->m_Normal.z - (pPlane)->m_Dist)


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ShouldProcessObject
//
//	PURPOSE:	Tells if the visibility pass gives an object to its object
//				module. If the visible set stays for some frames
//				(VisInterval), an object that is not visible goes in too.
// ----------------------------------------------------------------------- //

static __inline BOOL d3d_ShouldProcessObject(LTObject *pObject)
{
	return((g_CV_VisInterval != 0.0f || (pObject->m_Flags & FLAG_VISIBLE)) &&
		((pObject->m_Flags & FLAG_VISIBLE) || (pObject->m_Flags & FLAG_UNKNOWN400)) &&
		pObject->m_FrameCode != g_CurObjectFrameCode &&
		g_ObjectHandlers[pObject->m_ObjectType].m_ProcessObjectFn &&
		pObject->m_ObjectType != OT_POLYGRID &&
		!(pObject->m_Flags & FLAG_UNKNOWN1000));
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_QueuePoly
//
//	PURPOSE:	Puts a polygon in its queue.
// ----------------------------------------------------------------------- //

static __inline void d3d_QueuePoly(WorldPoly *pPoly)
{
	if (!(pPoly->m_pSurface->m_Flags & SURF_INVISIBLE))
	{
		if ((pPoly->m_pSurface->m_Flags & SURF_SKY) && !g_CV_DrawFlat)
			g_VisibleSet.AddSkyPortalPoly(pPoly);
		else if (pPoly->m_pSurface->m_Unknown_0x58 != PORTAL_NONE)
		{
			if (g_bDrawPortals)
				g_VisibleSet.AddPortalPoly(pPoly, &g_ViewParams.m_mWorldEnvMap);
			else
				g_VisibleSet.AddSolidPoly(pPoly);
		}
		else
			g_VisibleSet.AddSolidPoly(pPoly);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TagNodes   [0x100362f0]
//
//	PURPOSE:	Walks the BSP without a PVS: it gives the objects of each
//				node to the object modules and queues the polygons in
//				the view frustum.
//
// NEAR: ours expands d3d_ProcessObjectCB, and retail calls it.
// ----------------------------------------------------------------------- //

void d3d_TagNodes(Node *pNode)
{
	if (pNode->m_pObjNode)
	{
		g_pTagHead = &pNode->m_pObjNode->m_Objects;
		for (g_pTagLink=g_pTagHead->m_pPrev; g_pTagLink != g_pTagHead; g_pTagLink=g_pTagLink->m_pPrev)
		{
			g_pTagObject = (LTObject*)g_pTagLink->m_pData;
			if (g_pTagObject->sd)
				break;

			if (d3d_ShouldProcessObject(g_pTagObject))
			{
				g_pTagObject->m_FrameCode = g_CurObjectFrameCode;
				d3d_ProcessObjectCB(g_pTagObject, NULL);
			}
		}
	}

	if (pNode->m_Sides[0]->m_Flags & NF_UNKNOWN8)
	{
		if (!d3d_AllInFront(pNode->m_pPlane))
			d3d_TagNodes(pNode->m_Sides[0]);
	}

	if (d3d_PlaneDist(pNode->m_pPlane, g_ViewPos) > 0.001f && pNode->m_pPoly)
	{
		g_pTagPoly = pNode->m_pPoly;
		if (g_pTagPoly->m_FrameCode != g_CurFrameCode)
		{
			g_pTagPoly->m_FrameCode = g_CurFrameCode;
			if (d3d_ClipSphere(&g_pTagPoly->m_Center, g_pTagPoly->m_Radius, &g_pTagPoly->m_ClipFlags))
			{
				g_pTagPoly->m_FrameCode = g_CurFrameCode;
				d3d_QueuePoly(g_pTagPoly);
			}
		}
	}

	if (pNode->m_Sides[1]->m_Flags & NF_UNKNOWN8)
	{
		if (!d3d_AllBehind(pNode->m_pPlane))
			d3d_TagNodes(pNode->m_Sides[1]);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProcessAttachments
// ----------------------------------------------------------------------- //

static __inline void d3d_ProcessAttachments(LTObject *pObject)
{
	Attachment *pAttachment;
	LTObject *pAttached;

	for (pAttachment=pObject->m_Attachments; pAttachment; pAttachment=pAttachment->m_pNext)
	{
		pAttached = g_pStruct->ProcessAttachment(pObject, pAttachment);
		if (pAttached && (pAttached->m_Flags & FLAG_VISIBLE) && pAttached->m_FrameCode != g_CurObjectFrameCode)
		{
			g_ObjectHandlers[pAttached->m_ObjectType].m_ProcessObjectFn(pAttached);
			pAttached->m_FrameCode = g_CurObjectFrameCode;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProcessObjectCB   [0x10036860]
//
//	PURPOSE:	The object callback of the walk.
// ----------------------------------------------------------------------- //

void d3d_ProcessObjectCB(LTObject *pObject, void *pUser)
{
	g_ObjectHandlers[pObject->m_ObjectType].m_ProcessObjectFn(pObject);
	d3d_ProcessAttachments(pObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_AllBehind   [0x100368d0]
//
//	PURPOSE:	TRUE if all the points of the view (the eye and the far
//				corners) are behind a plane.
// ----------------------------------------------------------------------- //

inline BOOL d3d_AllBehind(DPlane *pPlane)
{
	if (d3d_PlaneDist(pPlane, g_ViewPoints[0]) < 0.0f)
	if (d3d_PlaneDist(pPlane, g_ViewPoints[1]) < 0.0f)
	if (d3d_PlaneDist(pPlane, g_ViewPoints[2]) < 0.0f)
	if (d3d_PlaneDist(pPlane, g_ViewPoints[3]) < 0.0f)
	if (d3d_PlaneDist(pPlane, g_ViewPoints[4]) < 0.0f)
		return(TRUE);

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawNodes   [0x100369d0]
//
//	PURPOSE:	Draws the polygons of the BSP from back to front (the
//				polygons that d3d_TagNodes tagged in this frame).
//
// NEAR: the FPU order in the expanded copies of d3d_AllBehind and
// d3d_AllInFront.
// ----------------------------------------------------------------------- //

void d3d_DrawNodes(Node *pNode)
{
	WorldPoly *pPoly;

	if (pNode->m_Flags & (NF_IN|NF_OUT))
		return;

	if (d3d_PlaneDist(pNode->m_pPlane, g_ViewPos) > 0.001f)
	{
		if (!d3d_AllBehind(pNode->m_pPlane))
			d3d_DrawNodes(pNode->m_Sides[1]);

		pPoly = pNode->m_pPoly;
		if (pPoly && pPoly->m_FrameCode == g_CurFrameCode &&
			!(pPoly->m_pSurface->m_Flags & (SURF_INVISIBLE|SURF_SKY)))
		{
			if (pPoly->m_pSurface->m_pTexture)
			{
				d3d_DrawGouraudPoly(pPoly);
			}
			else
			{
				if (g_pCurTexture[g_CurTextureStage])
				{
					g_pD3DDevice->SetTexture(0, NULL);
					g_pCurTexture[g_CurTextureStage] = NULL;
				}

				d3d_DrawPolyFlat(pPoly);
			}
		}

		if (!d3d_AllInFront(pNode->m_pPlane))
			d3d_DrawNodes(pNode->m_Sides[0]);
	}
	else
	{
		if (!d3d_AllInFront(pNode->m_pPlane))
			d3d_DrawNodes(pNode->m_Sides[0]);

		if (!d3d_AllBehind(pNode->m_pPlane))
			d3d_DrawNodes(pNode->m_Sides[1]);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_AllInFront   [0x10036cb0]
//
//	PURPOSE:	TRUE if all the points of the view are in front of a plane.
// ----------------------------------------------------------------------- //

inline BOOL d3d_AllInFront(DPlane *pPlane)
{
	if (d3d_PlaneDist(pPlane, g_ViewPoints[0]) > 0.0f)
	if (d3d_PlaneDist(pPlane, g_ViewPoints[1]) > 0.0f)
	if (d3d_PlaneDist(pPlane, g_ViewPoints[2]) > 0.0f)
	if (d3d_PlaneDist(pPlane, g_ViewPoints[3]) > 0.0f)
	if (d3d_PlaneDist(pPlane, g_ViewPoints[4]) > 0.0f)
		return(TRUE);

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawWorld   [0x10036db0]
// ----------------------------------------------------------------------- //

void d3d_DrawWorld(BOOL bDraw)
{
	if (!g_pViewLeaf || g_pWorldBsp->m_LeafListDataSize <= 0 || g_CV_DrawAll)
		d3d_TagAndDrawWorld(TRUE, bDraw);
	else
		d3d_TagAndDrawWorld(FALSE, bDraw);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProcessLeafObjects
// ----------------------------------------------------------------------- //

static __inline void d3d_ProcessLeafObjects(Leaf *pLeaf)
{
	DLink *pCur;
	LTObject *pObject;

	for (pCur=pLeaf->m_Objects.m_pNext; pCur != &pLeaf->m_Objects; pCur=pCur->m_pNext)
	{
		pObject = ((LeafObjRef*)pCur->m_pData)->m_pObject;
		if (pObject->m_ObjectType == OT_POLYGRID &&
			(pObject->m_Flags & FLAG_VISIBLE) &&
			pObject->m_FrameCode != g_CurObjectFrameCode)
		{
			pObject->m_FrameCode = g_CurObjectFrameCode;
			g_ObjectHandlers[OT_POLYGRID].m_ProcessObjectFn(pObject);
			d3d_ProcessAttachments(pObject);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TagAndDrawWorld   [0x10036df0]
//
//	PURPOSE:	Fills the visible set (if it is too old), then draws the
//				sky, the lights and the polygons.
//
// NEAR: 2 lines. The order of two increments in the loop of the polygons.
// ----------------------------------------------------------------------- //

void d3d_TagAndDrawWorld(BOOL bNoPVS, BOOL bDraw)
{
	FindObjInfo info;
	DWORD i, nPolies;
	Leaf *pViewLeaf;
	WorldPoly **ppPoly, *pPoly;
	DPlane *pPlane;
	float dist;

	if (g_VisibleSet.m_Flags & VSFLAG_REBUILD)
	{
		pViewLeaf = g_pViewLeaf;

		if (bNoPVS || g_CV_VisInterval == 0.0f ||
			!((int)g_nVisPasses % (int)g_CV_VisInterval) ||
			pViewLeaf != g_VisibleSet.m_pViewLeaf ||
			(g_pStruct->m_ObjectChanges & (OBJECTS_ADDED | OBJECTS_REMOVED)))
		{
			g_VisibleSet.ClearSet();
			g_VisibleSet.m_pViewLeaf = g_pViewLeaf;

			if (bNoPVS)
			{
				d3d_TagNodes(g_pWorldBsp->m_RootNode);

				for (i=0; i < g_pWorldBsp->m_nLeafs; i++)
					d3d_ProcessLeafObjects(&g_pWorldBsp->m_Leafs[i]);
			}
			else
			{
				info.m_pViewLeaf = g_pViewLeaf;
				info.m_pWorld = g_pRenderWorld->m_pWorldBsp;
				info.m_FrameCode = g_CurObjectFrameCode;
				info.m_ObjectCB = d3d_ProcessObjectCB;
				info.m_LeafCB = d3d_ProcessLeafCB;
				info.m_ObjListCB = d3d_AddNodeObjects;
				info.m_PortalFilterCB = (WTPortalFn)d3d_NodeFilter;
				wt_FindObjectsInVisibleArea(&info);
			}
		}
	}

	if (!bDraw)
		return;

	g_nVisPasses++;

	d3d_DrawSky();
	d3d_ProcessLights();

	if (!g_CV_DrawWorld)
		return;

	if (g_CV_ShowPVS)
	{
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, FALSE);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
		d3d_DrawNodes(g_pWorldBsp->m_RootNode);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, TRUE);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
		return;
	}

	ppPoly = g_VisibleSet.m_SolidPolies.GetArray();
	for (nPolies=g_VisibleSet.m_nSolidPolies; nPolies; nPolies--, ppPoly++)
	{
		pPoly = *ppPoly;

		if (d3d_PlaneDist(pPoly->m_pSurface->m_pPlane, g_ViewPos) <= 0.01f)
			continue;

		g_ClipFlags = 0x3f;
		pPlane = g_ClipPlanes;
		for (i=0; i < 6; i++, pPlane++)
		{
			dist = d3d_PlaneDist(pPlane, pPoly->m_Center);
			if (dist < -pPoly->m_Radius)
				goto NextPoly;

			if (dist > pPoly->m_Radius)
				g_ClipFlags &= ~(1 << i);
		}

		g_nWorldPoliesProcessed++;

		d3d_DrawWorldPoly(pPoly);

NextPoly:;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_AddNodeObjects   [0x100371f0]
//
//	PURPOSE:	The object list callback of the walk: adds the objects of a
//				node that an object module draws.
// ----------------------------------------------------------------------- //

void d3d_AddNodeObjects(ObjectTreeNode *pNode, LTObject ***pppList, int *pnObjects)
{
	DLink *pCur;
	LTObject *pObject;

	for (pCur=pNode->m_Objects.m_pPrev; pCur != &pNode->m_Objects; pCur=pCur->m_pPrev)
	{
		pObject = (LTObject*)pCur->m_pData;
		if (pObject->sd)
			return;

		if (d3d_ShouldProcessObject(pObject))
			(*pppList)[(*pnObjects)++] = pObject;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProcessLeafCB   [0x10037280]
//
//	PURPOSE:	The leaf callback of the walk: queues the objects and the
//				polygons of a visible leaf.
// ----------------------------------------------------------------------- //

void d3d_ProcessLeafCB(Leaf *pLeaf, void *pUser)
{
	WORD nPolies;
	WorldPoly **ppPoly, *pPoly;

	pLeaf->m_FrameCode = g_CurFrameCode;
	g_nLeavesVisible++;

	d3d_ProcessLeafObjects(pLeaf);

	ppPoly = pLeaf->m_Polies;
	nPolies = pLeaf->m_nPolies;
	while (nPolies--)
	{
		pPoly = *ppPoly;
		if (pPoly->m_FrameCode != g_CurFrameCode)
		{
			d3d_QueuePoly(pPoly);
			pPoly->m_FrameCode = g_CurFrameCode;
			g_nLeafPolies++;
		}

		ppPoly++;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetVisibleSet   [0x100374b0]
// ----------------------------------------------------------------------- //

VisibleSet* d3d_GetVisibleSet()
{
	return(&g_VisibleSet);
}
