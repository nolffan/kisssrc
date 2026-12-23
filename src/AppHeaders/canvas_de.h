// canvas_de.h -- the draw interface of a canvas.
//
// A canvas (OT_CANVAS) is an object that a function of the game draws
// (ClientDE::SetCanvasFn). The renderer gives an ICanvasDraw to the
// function. LithTech 2 has a different interface with the same purpose
// (ILTCustomDraw). All the names in this file are ours: the order and the
// parameters are from the vtable 0x100422b0 of KISS's d3d.ren.

#ifndef __CANVAS_DE_H__
#define __CANVAS_DE_H__

	#include "basetypes_de.h"


	// The blend modes (CANVASSTATE_SRCBLEND, CANVASSTATE_DESTBLEND).
	#define CANVASBLEND_ZERO			1
	#define CANVASBLEND_ONE				2
	#define CANVASBLEND_SRCCOLOR		3
	#define CANVASBLEND_INVSRCCOLOR		4
	#define CANVASBLEND_SRCALPHA		5
	#define CANVASBLEND_INVSRCALPHA		6

	// The states.					Solid canvas	Translucent canvas
	#define CANVASSTATE_ALPHABLEND	0	// FALSE		TRUE
	#define CANVASSTATE_ZREAD		1	// TRUE			TRUE
	#define CANVASSTATE_ZWRITE		2	// TRUE			FALSE
	#define CANVASSTATE_SRCBLEND	3	// SRCALPHA		SRCALPHA
	#define CANVASSTATE_DESTBLEND	4	// INVSRCALPHA	INVSRCALPHA
	#define NUM_CANVASSTATES		5

	// ICanvasDraw::SetTexture: no texture.
	#define CANVASSPRITE_NONE		((HCANVASSPRITE)-1)


	struct CanvasVertex
	{
		DVector		m_Pos;				// +0x00
		float		m_RHW;				// +0x0c (the renderer writes it)
		DBYTE		m_B, m_G, m_R, m_A;	// +0x10
		DDWORD		m_Specular;			// +0x14
		float		m_U, m_V;			// +0x18
	};

	// The view that the canvas is drawn in.
	struct CanvasView
	{
		DMatrix		*m_pInvView;		// +0x00 the camera to the world
		DMatrix		*m_pView;			// +0x04
		DMatrix		*m_pProjection;		// +0x08
		DMatrix		*m_pWorldToCamera;	// +0x0c
		DMatrix		*m_pDeviceTimesProjection;	// +0x10
		DMatrix		*m_pUnknown14;		// +0x14 not known
		DMatrix		*m_pFullTransform;	// +0x18 the world to the screen
		DVector		m_Up;				// +0x1c
		DVector		m_Right;			// +0x28
		DVector		m_Forward;			// +0x34
		DVector		m_Pos;				// +0x40
		DDWORD		m_Unknown4C;		// +0x4c not known
		DBOOL		m_bDrawHidden;		// +0x50 (the pass of a mirror)
		DBOOL		m_bUnknown51;		// +0x51 not known
		float		m_FovXScale;		// +0x54
		float		m_FovYScale;		// +0x58
	};

	struct CanvasTextureStage
	{
		float		m_Width, m_Height;	// +0x00 the size of the texture
		float		m_ScaleU, m_ScaleV;	// +0x08 the size of a texel
	};

	struct CanvasTextureInfo
	{
		CanvasTextureStage m_Stages[2];	// +0x00
		DDWORD		m_iStage;			// +0x20 the stage that is in use
		DDWORD		m_iLightmapStage;	// +0x24 the stage of the light maps
	};


	// All the functions but GetView return DE_OK or DE_ERROR.
	class ICanvasDraw
	{
	public:
		// Draws a convex polygon with vertices in world space.
		virtual DRESULT	DrawPrimitive(CanvasVertex *pVerts, DDWORD nVerts, DDWORD flags)=0;	// 0x00
		// Draws a convex polygon with vertices in camera space.
		virtual DRESULT	DrawCameraPrimitive(CanvasVertex *pVerts, DDWORD nVerts, DDWORD flags)=0;	// 0x04
		virtual DRESULT	SetState(DDWORD state, DDWORD value)=0;		// 0x08
		virtual DRESULT	GetState(DDWORD state, DDWORD *pValue)=0;	// 0x0c
		virtual DRESULT	GetView(CanvasView **ppView)=0;				// 0x10
		virtual DRESULT	GetTextureInfo(CanvasTextureInfo *pInfo)=0;	// 0x14
		// The frame of a sprite of the canvas (ClientDE::AddCanvasSprite).
		// NULL: the sprite of the canvas object.
		virtual DRESULT	SetTexture(HCANVASSPRITE hSprite)=0;		// 0x18
		virtual DRESULT	SetDefaultTexture()=0;						// 0x1c
		virtual DRESULT	DisableTexture()=0;							// 0x20
	};

#endif  // __CANVAS_DE_H__
