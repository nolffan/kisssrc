// r_types.h -- the structures of the renderer (d3d.ren), KISS layouts.
//
// The structures of the engine (the objects, the world, the textures, the
// RenderStruct) are in the engine headers (src/engine/inc). This header has
// the structures that only the renderer uses, and the scene description
// that the client gives to d3d_RenderScene.

#ifndef __R_TYPES_H__
#define __R_TYPES_H__

	#include "bdefs.h"
	#include "de_world.h"
	#include "render.h"
	#include "dtxmgr.h"
	#include "model.h"
	#include "sprite.h"
	#include "de_objects.h"
	#include "Dynarray.h"
	#include "struct_bank.h"


	struct ModelHookData_t;
	typedef void (*ModelHookFn)(struct ModelHookData_t *pData, void *pUser);	// client_de.h


	// ------------------------------------------------------------------ //
	// The view.
	// ------------------------------------------------------------------ //

	struct ViewBox
	{
		DVector		m_COP;				// +0x00 the centre of projection
		float		m_WindowSize[2];	// +0x0c the half width and height
		float		m_NearZ;			// +0x14
		float		m_FarZ;				// +0x18
	};

	// The clip planes, in their order in the view.
	#define CPLANE_NEAR_INDEX		0
	#define CPLANE_FAR_INDEX		1
	#define CPLANE_LEFT_INDEX		2
	#define CPLANE_TOP_INDEX		3
	#define CPLANE_RIGHT_INDEX		4
	#define CPLANE_BOTTOM_INDEX		5
	#define NUM_CLIPPLANES			6

	#define MAX_FARZ				50000.0f

	// The view state that the draw modules share (0x458 bytes, g_ViewParams
	// at 0x10166108). The sky has its own one (0x1016a208).
	struct ViewParams
	{
					ViewParams()						// 0x100167f0
					{
						m_bClipPlane = FALSE;
						m_bUnknown46C = FALSE;
					}

		// Sets the direction of the depth in a mirror. 0x10012fa0 (name ours).
		void		SetMirror(BOOL bMirror)
		{
			m_Unknown44C = bMirror;
			m_Unknown450 = bMirror ? -1.0f : 1.0f;
		}

		ViewBox		m_ViewBox;					// +0x000
		long		m_Left;						// +0x01c
		long		m_Top;						// +0x020
		long		m_Right;					// +0x024
		long		m_Bottom;					// +0x028
		float		m_fScreenMinX;				// +0x02c
		float		m_fScreenMaxX;				// +0x030 (the last pixel)
		float		m_fScreenMinY;				// +0x034
		float		m_fScreenMaxY;				// +0x038
		long		m_ClipMinX;					// +0x03c
		long		m_ClipMaxX;					// +0x040
		long		m_ClipMinY;					// +0x044
		long		m_ClipMaxY;					// +0x048
		float		m_Unknown4C;				// +0x04c
		float		m_Unknown50;				// +0x050
		float		m_fScreenWidth;				// +0x054
		float		m_fScreenHeight;			// +0x058
		float		m_fHalfWidth;				// +0x05c
		float		m_fHalfHeight;				// +0x060
		float		m_fInvHalfWidth;			// +0x064
		float		m_fInvHalfHeight;			// +0x068
		float		m_fCenterX;					// +0x06c
		float		m_fCenterY;					// +0x070
		float		m_fScaleX;					// +0x074
		float		m_fScaleY;					// +0x078
		float		m_fInvScaleX;				// +0x07c
		float		m_fInvScaleY;				// +0x080
		float		m_fScaleXY;					// +0x084
		float		m_NearZ;					// +0x088
		float		m_FarZ;						// +0x08c
		float		m_FarZ2;					// +0x090
		float		m_fFovXScale;				// +0x094
		float		m_fFovYScale;				// +0x098
		DMatrix		m_mInvView;					// +0x09c the camera to the world
		DMatrix		m_mView;					// +0x0dc
		DMatrix		m_mProjection;				// +0x11c (the perspective matrix)
		DMatrix		m_mWorldToCamera;			// +0x15c
		DMatrix		m_DeviceTimesProjection;	// +0x19c
		DMatrix		m_mUnknown1DC;				// +0x1dc
		DMatrix		m_mFullTransform;			// +0x21c
		DMatrix		m_mWorldEnvMap;				// +0x25c
		float		m_fProjX;					// +0x29c
		float		m_fProjXZ;					// +0x2a0
		float		m_fProjY;					// +0x2a4
		float		m_fProjYZ;					// +0x2a8
		float		m_fProjZ;					// +0x2ac
		float		m_fProjZW;					// +0x2b0
		DVector		m_ViewPoints[5];			// +0x2b4 (the eye and the far corners)
		DPlane		m_CSClipPlanes[NUM_CLIPPLANES];			// +0x2f0
		DPlane		m_ClipPlanes[NUM_CLIPPLANES];			// +0x350
		DPlane		m_ReallyClosePlanes[NUM_CLIPPLANES];	// +0x3b0
		DVector		m_vUp;						// +0x410
		DVector		m_vRight;					// +0x41c
		DVector		m_vForward;					// +0x428
		DVector		m_Pos;						// +0x434
		DVector		m_SkyViewPos;				// +0x440
		DDWORD		m_Unknown44C;				// +0x44c TRUE: the view is a mirror
		float		m_Unknown450;				// +0x450 -1.0f in a mirror, or 1.0f
		DDWORD		m_bDrawHidden;				// +0x454 TRUE in a mirror pass (the PH name)
		DDWORD		m_bClipPlane;				// +0x458 KISS: 1 = clip against m_ClipPlane too (a portal)
		DPlane		m_ClipPlane;				// +0x45c in camera space
		DDWORD		m_bUnknown46C;				// +0x46c 1: the world warbles (WarbleWorld, or a portal)
	};
	typedef char __check_ViewParams[(sizeof(ViewParams) == 0x470) ? 1 : -1];


	// ------------------------------------------------------------------ //
	// The scene description. The client has the same structure
	// (clientmgr.cpp).
	// ------------------------------------------------------------------ //

	struct SceneDesc
	{
		int			m_DrawMode;						// +0x00
		DDWORD		*m_pTicks_Render_Objects;		// +0x04
		DDWORD		*m_pTicks_Render_Models;		// +0x08
		DDWORD		*m_pTicks_Render_Sprites;		// +0x0c
		DDWORD		*m_pTicks_Render_WorldModels;	// +0x10
		DDWORD		*m_pTicks_Render_ParticleSystems;	// +0x14
		DDWORD		*m_pTicks_Lighting;				// +0x18
		DVector		m_ModelAdd;						// +0x1c
		DVector		m_ModelDirAdd;					// +0x28
		struct D3DRenderContext *m_pRenderContext;	// +0x34 the render context of the world
		DVector		m_GlobalLightDirAdd;			// +0x38
		DVector		m_GlobalLightAdd;				// +0x44
		DVector		m_GlobalLightScale;				// +0x50
		DVector		m_CameraLightAdd;				// +0x5c
		float		m_FrameTime;					// +0x68
		D_WORD		m_FrameCode;					// +0x6c
		D_WORD		m_Unknown_0x6e;
		SkyDef		m_SkyDef;						// +0x70
		LTObject	**m_pSkyObjects;				// +0xa0
		int			m_nSkyObjects;					// +0xa4
		DRect		m_Rect;							// +0xa8
		float		m_xFov;							// +0xb8
		float		m_yFov;							// +0xbc
		float		m_FarZ;							// +0xc0
		DVector		m_Pos;							// +0xc4
		DRotation	m_Rotation;						// +0xd0
		LTObject	**m_pObjectList;				// +0xe0
		int			m_ObjectListSize;				// +0xe4
		ModelHookFn	m_ModelHookFn;					// +0xe8
		void		*m_ModelHookUser;				// +0xec
		LTObject	*m_SkyObjects[30];				// +0xf0
	};
	typedef char __check_SceneDesc[(sizeof(SceneDesc) == 0x168) ? 1 : -1];


	// The engine data at RenderStruct::m_GlobalPans: the global pan texture
	// (the sky pan and the cloud map) and its scale and offset.
	struct PanInfo
	{
		SharedTexture *m_pTexture;		// +0x00
		float		m_OffsetX;			// +0x04
		float		m_OffsetZ;			// +0x08
		float		m_ScaleX;			// +0x0c
		float		m_ScaleZ;			// +0x10
	};


	// ------------------------------------------------------------------ //
	// The vertices and the queues of the world polygons.
	// ------------------------------------------------------------------ //

	// The vertex of the polygon clippers and of the draw code (the 32-byte
	// D3DTLVERTEX).
	#include "clipvert.h"

	// A polygon in a queue of the texture pass or of the gouraud pass.
	struct DeferredPoly
	{
		WorldPoly	*m_pPoly;			// +0x00
		DWORD		m_iVert;			// +0x04 the first vertex in g_TLVertPool
		DWORD		m_nVerts;			// +0x08
		DWORD		m_bTransform;		// +0x0c 0: the vertices in g_TLVertPool are good
		DWORD		m_ClipFlags;		// +0x10
		DeferredPoly *m_pNext;			// +0x14
	};

	// The polygons of one texture.
	struct PolyGroup
	{
		SharedTexture *m_pTexture;		// +0x00
		DeferredPoly *m_pPolies;		// +0x04
		PolyGroup	*m_pNext;			// +0x08
	};

	struct GouraudGroup
	{
		SharedTexture *m_pTexture;		// +0x00
		DeferredPoly *m_pPolies;		// +0x04
		GouraudGroup *m_pNext;			// +0x08
	};

	// A dynamic light of a polygon (WorldPoly::m_pLights).
	struct LightLink
	{
		LightLink	*m_pNext;			// +0x00
		LTObject	*m_pLight;			// +0x04
	};

	// A polygon that a dynamic light touches.
	struct LitPolyLink
	{
		WorldPoly	*m_pPoly;			// +0x00
		LitPolyLink	*m_pNext;			// +0x04
	};

	// A link of the list of the poly grids of a leaf (Leaf::m_Objects;
	// de_objects.cpp calls it PGLeafLink).
	struct LeafObjRef
	{
		BYTE		m_Pad00[0x18];
		LTObject	*m_pObject;			// +0x18
	};


	// A link of an object queue (from g_ObjectLinkBank).
	struct ObjectLink
	{
		DLink		m_Link;				// +0x00
		LTObject	*m_pObject;			// +0x0c
	};

	// The animations of a tracker.
	inline ModelAnim* trk_FromAnim(LTAnimTracker *pTracker)
	{
		return(pTracker->m_pModel->m_Anims[pTracker->m_Prev.m_iAnim]);
	}

	inline ModelAnim* trk_ToAnim(LTAnimTracker *pTracker)
	{
		return(pTracker->m_pModel->m_Anims[pTracker->m_Cur.m_iAnim]);
	}


	// ------------------------------------------------------------------ //
	// The object modules (drawobjects.cpp).
	// ------------------------------------------------------------------ //

	struct ObjectHandler
	{
		// One-time module init and term.
		void		(*m_ModuleInit)();
		void		(*m_ModuleTerm)();
		DWORD		m_bModuleInitted;

		// This is called before each frame.
		void		(*m_PreFrameFn)();

		// This is called as objects are tagged visible.
		void		(*m_ProcessObjectFn)(LTObject *pObject);
	};

	extern ObjectHandler	g_ObjectHandlers[];			// 0x10046048 (drawobjects.cpp)

#endif  // __R_TYPES_H__
