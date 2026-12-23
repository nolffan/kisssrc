// drawmodel.h -- what the model files of d3d.ren share: drawmodel.cpp (the
// main draw) and modellight.cpp (the models with dynamic lights). Names ours.

#ifndef __DRAWMODEL_H__
#define __DRAWMODEL_H__


	#define MAX_MODEL_LIGHT_NODES	32

	// ModelInstance::m_Flags2 (de_objects.h; from the code of d3d.ren
	// 0x1000fae0).
	#define MODELFLAG2_ENVMAPSCROLL	0x20	// The environment map moves in u and v.
	#define MODELFLAG2_WARBLE		0x80	// The model warbles.


	// The transformed vertex (D3DTLVERTEX, 0x20 bytes).
	struct TLVertex
	{
		float	sx, sy, sz, rhw;		// +0x00
		DWORD	color;					// +0x10
		DWORD	specular;				// +0x14
		float	tu, tv;					// +0x18
	};

	// The transform of a model node.
	struct ModelNodeXForm
	{
		float	m[16];
	};

	// The functions that the vertex loops call: once before the loops, for
	// each vertex, and for each vertex after the lighting.
	typedef void (*PreFn)();
	typedef void (__fastcall *TransformFn)(ModelVert *pSrc, TLVertex *pDest, ModelNodeXForm *pNode);
	typedef void (__fastcall *PostFn)(ModelVert *pSrc, TLVertex *pDest);


	extern "C"
	{
		extern Model			*g_100453dc;		// 0x1011fa50 the model
		extern ModelInstance	*g_100453d8;		// 0x1011f930 the instance
		extern LTAnimTracker	*g_100453d4;		// 0x1011f994 its animation
		extern long				g_100453d0;			// 0x1011fac4 the LOD
		extern TLVertex			*g_10045354;		// 0x1011f93c the transformed vertices
		extern TLVertex			**g_10045334;		// 0x1011fae4 for each model vertex: its transformed vertex
	}
	extern unsigned char	g_ModelAlpha;			// 0x1011f960
	extern NodeDefInfo		g_ModelDefInfo[MAX_MODEL_LIGHT_NODES];	// 0x10120438


	// drawmodel.cpp
	void __fastcall	d3d_EnvMapVert(ModelVert *pSrc, TLVertex *pDest);			// 0x1000ee20
	void __fastcall	d3d_EnvMapVertScrollUV(ModelVert *pSrc, TLVertex *pDest);	// 0x1000eeb0
	void __fastcall	d3d_EnvMapVertScrollU(ModelVert *pSrc, TLVertex *pDest);	// 0x1000ef50
	void __fastcall	d3d_EnvMapVertScrollV(ModelVert *pSrc, TLVertex *pDest);	// 0x1000eff0
	void	d3d_GetLightGridColor(LightTable *pGrid, DVector *pPos, BYTE *pColor);	// 0x10010af0

	// modellight.cpp
	void	d3d_TransformLitVerts(PreFn fnPre, TransformFn fnTransform, PostFn fnPost);			// 0x10013e60
	void	d3d_TransformLitVertsFlags(PreFn fnPre, TransformFn fnTransform, PostFn fnPost);	// 0x10014430
	void	d3d_SetupModelLights(DMatrix *pMat);												// 0x10014d90

	// modelanim.cpp
	void	d3d_SetupModelTransforms(Model *pModel, ModelAnim *pFromAnim, ModelAnim *pToAnim,
				DWORD iFromKey, DWORD iToKey, float fPercent, DMatrix *pMat, DMatrix *pNodes,
				NodeDefInfo *pDefInfo);													// 0x10034e90
	void	d3d_GetNodeTransform(Model *pModel, ModelAnim *pAnim1, ModelAnim *pAnim2,
				DWORD iKey1, DWORD iKey2, float t, DWORD iNode, DMatrix *pMat, DMatrix *pOut);	// 0x10034ef0
	void	d3d_SetupNodeTransforms(Model *pModel, ModelAnim *pFromAnim, ModelAnim *pToAnim,
				DWORD iFromFrame, DWORD iToFrame, float fPercent);						// 0x10035430


#endif  // __DRAWMODEL_H__
