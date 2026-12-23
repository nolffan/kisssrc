// common_draw.h -- the frame state of d3d.ren (common_draw.cpp,
// 0x1000c8f0 .. 0x1000f6c0, .bss 0x10045510 .. 0x10045a8f).
//
// The files of d3d.ren give their own (partial) layouts to the structures
// here. Only the tag names must agree, because the tag names are in the
// mangled names of the globals and of the functions. Include this header
// after the definition of DVector (the SDK's _CVector<float>, or a local
// copy of it with the same name).
//
// icl puts the .bss of a file in the reverse order of definition. The
// definitions in common_draw.cpp are thus in the order of the addresses,
// from the highest to the lowest. Do not change that order.

#ifndef __COMMON_DRAW_H__
#define __COMMON_DRAW_H__

	#include "d3d_state.h"


	// The sine tables that move the texture coordinates and the vertices of
	// the world polygons that warble (KISS: new; names ours).
	class WarbleTable
	{
	public:

					WarbleTable()	{ m_bInitted = FALSE; }	// 0x10016350 (static initializer)
		void		Update(SceneDesc *pDesc);		// 0x10016360
		void		Reset();						// 0x100164a0

		float		m_Sin[256];			// +0x000
		float		m_Cos[256];			// +0x400
		int			m_iOffset;			// +0x800
		float		m_fOffset;			// +0x804
		DWORD		m_bInitted;			// +0x808
		float		m_LastScale;		// +0x80c (g_CV_WorldWarbleScale of the tables)
	};

	extern WarbleTable		g_WarbleTable;			// 0x101658d0


	// ------------------------------------------------------------------ //
	// The globals (from the highest address to the lowest).
	// ------------------------------------------------------------------ //

	// The polygons that the dynamic lights touch (drawlight.cpp), and
	// the StdLith banks of their links.
	extern LitPolyLink		*g_LitPolys;			// 0x10045a8c
	extern long				g_nLitPolies;			// 0x10045a88
	extern StructBank_t		g_LightLinkBank;		// 0x10045a6c
	extern StructBank_t		g_LitPolyBank;			// 0x10045a50
	extern StructBank_t		g_WorldBank12;			// 0x10045a34 (12-byte structures: the sky portals)

	// The engine data at RenderStruct +0xe0: the global pan texture (the
	// sky pan and the cloud map) and its scale and offset.
	extern PanInfo			*g_pGlobalPan;			// 0x10045a30
	extern D3DRenderContext			*g_pMainWorld;			// 0x10045a2c (the world object of the scene)
	extern SceneDesc		*g_pSceneDesc;			// 0x10045a28 (the scene of the frame)
	extern WorldBsp			*g_pWorldBsp;			// 0x10045a24 (the BSP of the main world)
	extern MainWorld		*g_pRenderWorld;		// 0x10045a20 (the data of the main world)
	extern WORD				g_CurFrameCode;			// 0x10045a1c (the frame code of the world)
	extern WORD				g_CurObjectFrameCode;	// 0x10045a18 (SceneDesc +0x6c)

	// The global light scale (SceneDesc +0x50, 0..1).
	extern _CVector<float>	g_vLightScale;			// 0x100459f4
	// The light scale as a D3D color (B, G, R, A = 0xff): the diffuse
	// color of the lightmap vertices.
	extern DWORD			g_LMColor;				// 0x100459d8
	// The alpha of the object that is drawn (0xff at the frame start).
	extern BYTE				g_CurObjectAlpha;		// 0x100459d4

	// The frame counters (d3d_InitFrame sets them to 0, ShowPolyCounts
	// shows them).
	extern DWORD			g_nWorldPoliesDrawn;		// 0x100459d0
	extern DWORD			g_nWorldPoliesProcessed;	// 0x100459cc
	extern DWORD			g_nModelTrisDrawn;			// 0x100459c4
	extern DWORD			g_nParticlesDrawn;			// 0x100459c0
	extern DWORD			g_nLightTests;				// 0x100459bc
	extern DWORD			g_nClipTests;				// 0x100459b8
	extern DWORD			g_nLeavesVisible;			// 0x100459b4
	extern DWORD			g_nLeafPolies;				// 0x10166634 KISS (name ours)
	extern DWORD			g_nSkyPortals;				// 0x100459b0
	extern DWORD			g_nSkyPolies;				// 0x100459ac
	extern DWORD			g_nTrianglesDrawn;			// 0x100459a8
	extern float			g_fFillArea;				// 0x100459a4
	extern DWORD			g_nTextureUploadSaves;		// 0x100459a0
	extern DWORD			g_nLitPoliesUploaded;		// 0x1004599c

	// The dynamic lights of the frame.
	extern LTObject			*g_DynamicLights[40];		// 0x100458fc
	extern DWORD			g_nDynamicLights;			// 0x100458f8

	extern DWORD			g_nTextureBinds;			// 0x100458f4
	extern DWORD			g_nTextureUploads;			// 0x100458f0
	extern DWORD			g_nLightPolysRejected;		// 0x100458ec
	extern Leaf				*g_pViewLeaf;				// 0x100458e8 (the leaf of the eye)

	extern ViewParams		g_ViewParams;				// 0x1004551c (0x3c0 bytes)

	// The clip scratch buffer of the frame (the second argument of
	// d3d_InitFrame: a buffer on the stack of d3d_RenderScene).
	extern ClipVert			*g_pClipScratch;			// 0x10045518
	// The clip planes of the polygon that is drawn (CPLANE_ flags).
	extern DWORD			g_ClipFlags;				// 0x10045514


	// ------------------------------------------------------------------ //
	// The functions.
	// ------------------------------------------------------------------ //

	void	d3d_GetDynamicLightColor(LTObject *pObj, _CVector<float> *pColor);		// 0x1000c8f0
	void	d3d_GetFogColor(_CVector<float> *pPos, BYTE *pColor);					// 0x1000ca20 (writes pColor[3])
	void	d3d_TermWorldBanks();													// 0x1000d190
	void	d3d_InitWorldBanks();													// 0x1000d1d0
	void	d3d_ClearWorldBankList();												// 0x1000d220
	int		d3d_InitFrame(SceneDesc *pDesc, ClipVert *pScratch);	// 0x100198c0
	int		d3d_InitViewParams(ViewParams *pParams, ViewBox *pBox,
				float screenMinX, float screenMinY, float screenMaxX, float screenMaxY,
				DMatrix *pMat, _CVector<float> vScale);				// 0x10016c90
	// KISS (names ours). The box for a part of the screen in pParams.
	void	d3d_InitViewBox(ViewBox *pBox, float nearZ, float farZ, ViewParams *pParams,
				float minX, float minY, float maxX, float maxY);	// 0x10016a30
	// MatVMul_3x3 with a real body. 0x10010a30 (name ours).
	void	d3d_MatVMul_3x3(DVector *pDest, DMatrix *pMat, DVector *pSrc);

	// MatVMul_InPlace_3x3 that calls it (name ours).
	inline void d3d_MatVMul_InPlace_3x3(DMatrix *pMat, DVector *pSrc)
	{
		DVector temp;

		d3d_MatVMul_3x3(&temp, pMat, pSrc);
		VEC_COPY(*pSrc, temp);
	}

	void	d3d_NextFrameCode(struct D3DRenderContext *pContext);	// 0x10016800
	void	d3d_ResetBspFrameCodes(WorldBsp *pBsp);					// 0x10016860
	int		d3d_NodeFilter(struct VisNode *pNode);					// 0x10016920
	void	d3d_SetupSkyStuff();									// 0x100197d0

#endif  // __COMMON_DRAW_H__
