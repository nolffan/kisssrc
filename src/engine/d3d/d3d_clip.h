// d3d_clip.h -- the polygon clippers of the draw code.
//
// A polygon in camera space is clipped against the planes of the view, one
// plane at a time, into the clip scratch buffer. The functions are
// templates and inline functions: each file that uses them has its own
// copies, and the linker keeps one of each (retail 0x10009250 to
// 0x1000a27c, ClipPoly 0x1000d5c0).
//
// KISS has a seventh plane that LithTech 1.0 does not have: the plane of a
// portal (ViewParams::m_ClipPlane).

#ifndef __D3D_CLIP_H__
#define __D3D_CLIP_H__

	#include "r_types.h"
	#include "common_draw.h"


	#ifndef CPLANE_NEAR
		#define CPLANE_NEAR		0x01
		#define CPLANE_FAR		0x02
		#define CPLANE_LEFT		0x04
		#define CPLANE_TOP		0x08
		#define CPLANE_RIGHT	0x10
		#define CPLANE_BOTTOM	0x20
	#endif

	#define CLIP_MAX_VERTS	50


	// Rounds with the mode of the FPU.
	inline long RoundF(float f)
	{
		long n;

		__asm fld f
		__asm fistp n
		return(n);
	}

	// The vertex between a and b, without the position. 0x10004170.
	inline void LerpClipVert(ClipVert *a, ClipVert *b, ClipVert *dst, float t)
	{
		dst->m_fU = (b->m_fU - a->m_fU) * t + a->m_fU;
		dst->m_fV = (b->m_fV - a->m_fV) * t + a->m_fV;
		dst->m_Color[2] = (BYTE)RoundF((b->m_Color[2] - a->m_Color[2]) * t + a->m_Color[2]);
		dst->m_Color[1] = (BYTE)RoundF((b->m_Color[1] - a->m_Color[1]) * t + a->m_Color[1]);
		dst->m_Color[0] = (BYTE)RoundF((b->m_Color[0] - a->m_Color[0]) * t + a->m_Color[0]);
		dst->m_Color[3] = (BYTE)RoundF((b->m_Color[3] - a->m_Color[3]) * t + a->m_Color[3]);
	}

	// The same for a vertex with two pairs of texture coordinates.
	// 0x1000e1b0.
	inline void LerpClipVert(LMVert *a, LMVert *b, LMVert *dst, float t)
	{
		dst->m_fU = (b->m_fU - a->m_fU) * t + a->m_fU;
		dst->m_fV = (b->m_fV - a->m_fV) * t + a->m_fV;
		dst->m_fU2 = (b->m_fU2 - a->m_fU2) * t + a->m_fU2;
		dst->m_fV2 = (b->m_fV2 - a->m_fV2) * t + a->m_fV2;
		dst->m_Color[2] = (BYTE)RoundF((b->m_Color[2] - a->m_Color[2]) * t + a->m_Color[2]);
		dst->m_Color[1] = (BYTE)RoundF((b->m_Color[1] - a->m_Color[1]) * t + a->m_Color[1]);
		dst->m_Color[0] = (BYTE)RoundF((b->m_Color[0] - a->m_Color[0]) * t + a->m_Color[0]);
		dst->m_Color[3] = (BYTE)RoundF((b->m_Color[3] - a->m_Color[3]) * t + a->m_Color[3]);
		dst->m_SpecularColor[3] = (BYTE)RoundF((b->m_SpecularColor[3] - a->m_SpecularColor[3]) * t + a->m_SpecularColor[3]);
	}


	// ------------------------------------------------------------------ //
	// The point where the edge a-b goes through a plane. They return the
	// position on the edge (0: a, 1: b).
	// ------------------------------------------------------------------ //

	// 0x10004250
	inline float ClipEdgeNear(DVector *a, DVector *b, DVector *dst)
	{
		float t;

		t = (g_ViewParams.m_NearZ - a->z) / (b->z - a->z);
		dst->x = (b->x - a->x) * t + a->x;
		dst->y = (b->y - a->y) * t + a->y;
		dst->z = g_ViewParams.m_NearZ;
		return(t);
	}

	// 0x10004290
	inline float ClipEdgeLeft(DVector *a, DVector *b, DVector *dst)
	{
		float t;

		t = -(a->x + a->z) / (b->x - a->x + b->z - a->z);
		dst->y = (b->y - a->y) * t + a->y;
		dst->z = (b->z - a->z) * t + a->z;
		dst->x = -dst->z;
		return(t);
	}

	// 0x1000db30
	inline float ClipEdgeTop(DVector *a, DVector *b, DVector *dst)
	{
		float t;

		t = -(a->y - a->z) / ((b->y - a->y) - b->z + a->z);
		dst->x = (b->x - a->x) * t + a->x;
		dst->y = dst->z = (b->z - a->z) * t + a->z;
		return(t);
	}

	inline float ClipEdgeRight(DVector *a, DVector *b, DVector *dst)
	{
		float t;

		t = -(a->x - a->z) / ((b->x - a->x) - b->z + a->z);
		dst->y = (b->y - a->y) * t + a->y;
		dst->x = dst->z = (b->z - a->z) * t + a->z;
		return(t);
	}

	inline float ClipEdgeBottom(DVector *a, DVector *b, DVector *dst)
	{
		float t;

		t = -(a->y + a->z) / (b->y - a->y + b->z - a->z);
		dst->x = (b->x - a->x) * t + a->x;
		dst->z = (b->z - a->z) * t + a->z;
		dst->y = -dst->z;
		return(t);
	}

	inline float ClipEdgeFar(DVector *a, DVector *b, DVector *dst)
	{
		float t;

		t = (g_ViewParams.m_FarZ2 - a->z) / (b->z - a->z);
		dst->x = (b->x - a->x) * t + a->x;
		dst->y = (b->y - a->y) * t + a->y;
		dst->z = g_ViewParams.m_FarZ2;
		return(t);
	}

	inline float ClipEdgePlane(DVector *a, DVector *b, DVector *dst)
	{
		float t, d1, d2;

		d1 = (g_ViewParams.m_ClipPlane.m_Normal.x*a->x + (g_ViewParams.m_ClipPlane.m_Normal.y*a->y + g_ViewParams.m_ClipPlane.m_Normal.z*a->z)) - g_ViewParams.m_ClipPlane.m_Dist;
		d2 = VEC_DOT(g_ViewParams.m_ClipPlane.m_Normal, *b) - g_ViewParams.m_ClipPlane.m_Dist;
		t = -d1 / (d2 - d1);
		dst->x = (b->x - a->x) * t + a->x;
		dst->y = (b->y - a->y) * t + a->y;
		dst->z = (b->z - a->z) * t + a->z;
		return(t);
	}


	// ------------------------------------------------------------------ //
	// The clippers. They clip the polygon *ppVerts (*pnVerts vertices)
	// against one plane, into *ppOut. FALSE: nothing is left.
	// NEAR (only ClipNear, ClipFar and ClipPlane of LMVert: 0x10033dd0,
	// 0x1000e810, 0x1000eab0): one pair of loads has the other order.
	// ------------------------------------------------------------------ //

	#define CLIP_PLANE(NAME, INSIDE, EDGE) \
	template<class V> \
	inline BOOL NAME(BYTE *pUnused, V **ppVerts, int *pnVerts, V **ppOut) \
	{ \
		DWORD inside[CLIP_MAX_VERTS]; \
		V *pV, *pEnd, *pPrev, *pCur, *pOutStart; \
		DWORD *pFlag; \
		int nInside, i, iPrev; \
		float t; \
	\
		nInside = 0; \
		++g_nClipTests; \
	\
		pV = *ppVerts; \
		pEnd = pV + *pnVerts; \
		pFlag = inside; \
		for(; pV != pEnd; ++pV) \
		{ \
			DWORD bIn = INSIDE; \
	\
			*pFlag = bIn; \
			nInside += bIn; \
			pFlag++; \
		} \
	\
		if(nInside == 0) \
			return(FALSE); \
	\
		if(nInside != *pnVerts) \
		{ \
			pOutStart = *ppOut; \
			iPrev = *pnVerts - 1; \
			pPrev = &(*ppVerts)[iPrev]; \
			for(i=0; i < *pnVerts; i++) \
			{ \
				pCur = &(*ppVerts)[i]; \
	\
				if(inside[iPrev]) \
				{ \
					**ppOut = *pPrev; \
					++(*ppOut); \
				} \
	\
				if(inside[iPrev] != inside[i]) \
				{ \
					t = EDGE(&pPrev->m_vPos, &pCur->m_vPos, &(*ppOut)->m_vPos); \
					LerpClipVert(pPrev, pCur, *ppOut, t); \
					++(*ppOut); \
				} \
	\
				iPrev = i; \
				pPrev = pCur; \
			} \
	\
			*pnVerts = *ppOut - pOutStart; \
			*ppVerts = pOutStart; \
			*ppOut += *pnVerts; \
		} \
	\
		return(TRUE); \
	}

	CLIP_PLANE(ClipNear,	(pV->m_vPos.z >= g_ViewParams.m_NearZ),	ClipEdgeNear)	// 0x10009250
	CLIP_PLANE(ClipLeft,	(-pV->m_vPos.z < pV->m_vPos.x),			ClipEdgeLeft)	// 0x10009490
	CLIP_PLANE(ClipTop,		(pV->m_vPos.y < pV->m_vPos.z),			ClipEdgeTop)	// 0x100096d0
	CLIP_PLANE(ClipRight,	(pV->m_vPos.x < pV->m_vPos.z),			ClipEdgeRight)	// 0x10009910
	CLIP_PLANE(ClipBottom,	(-pV->m_vPos.z < pV->m_vPos.y),			ClipEdgeBottom)	// 0x10009b50
	CLIP_PLANE(ClipFar,		(pV->m_vPos.z <= g_ViewParams.m_FarZ2),	ClipEdgeFar)	// 0x10009d90
	CLIP_PLANE(ClipPlane,	(VEC_DOT(g_ViewParams.m_ClipPlane.m_Normal, pV->m_vPos) - g_ViewParams.m_ClipPlane.m_Dist > 0.0f),	ClipEdgePlane)	// 0x10009fd0


	// Clips a polygon against the planes in nClipFlags (CPLANE_) and the
	// plane of the portal, into the clip scratch buffer. FALSE: nothing
	// is left. 0x1000d5c0.
	template<class V>
	inline BOOL ClipPoly(DWORD nClipFlags, V **ppVerts, int *pnVerts)
	{
		V *pOut, *pVerts;
		int nVerts;
		BYTE cNear, cLeft, cTop, cRight, cBottom, cFar, cPlane;

		pOut = (V*)g_pClipScratch;
		pVerts = *ppVerts;
		nVerts = *pnVerts;

		if(nClipFlags & CPLANE_NEAR)
		{
			if(!ClipNear(&cNear, &pVerts, &nVerts, &pOut))
				return(FALSE);
		}
		if(nClipFlags & CPLANE_LEFT)
		{
			if(!ClipLeft(&cLeft, &pVerts, &nVerts, &pOut))
				return(FALSE);
		}
		if(nClipFlags & CPLANE_TOP)
		{
			if(!ClipTop(&cTop, &pVerts, &nVerts, &pOut))
				return(FALSE);
		}
		if(nClipFlags & CPLANE_RIGHT)
		{
			if(!ClipRight(&cRight, &pVerts, &nVerts, &pOut))
				return(FALSE);
		}
		if(nClipFlags & CPLANE_BOTTOM)
		{
			if(!ClipBottom(&cBottom, &pVerts, &nVerts, &pOut))
				return(FALSE);
		}
		if(nClipFlags & CPLANE_FAR)
		{
			if(!ClipFar(&cFar, &pVerts, &nVerts, &pOut))
				return(FALSE);
		}
		if(g_ViewParams.m_bClipPlane == 1)
		{
			if(!ClipPlane(&cPlane, &pVerts, &nVerts, &pOut))
				return(FALSE);
		}

		*ppVerts = pVerts;
		*pnVerts = nVerts;
		return(TRUE);
	}


	// Transforms a vertex to camera space. 0x1000dbd0.
	inline void d3d_XFormVert(ClipVert *pVert, ViewParams *pParams)
	{
		float x, y;

		x = pParams->m_mWorldToCamera.m[0][0]*pVert->m_vPos.x + pParams->m_mWorldToCamera.m[0][1]*pVert->m_vPos.y + pParams->m_mWorldToCamera.m[0][2]*pVert->m_vPos.z + pParams->m_mWorldToCamera.m[0][3];
		y = pParams->m_mWorldToCamera.m[1][0]*pVert->m_vPos.x + pParams->m_mWorldToCamera.m[1][1]*pVert->m_vPos.y + pParams->m_mWorldToCamera.m[1][2]*pVert->m_vPos.z + pParams->m_mWorldToCamera.m[1][3];
		pVert->m_vPos.z = pParams->m_mWorldToCamera.m[2][0]*pVert->m_vPos.x + pParams->m_mWorldToCamera.m[2][1]*pVert->m_vPos.y + pParams->m_mWorldToCamera.m[2][2]*pVert->m_vPos.z + pParams->m_mWorldToCamera.m[2][3];
		pVert->m_vPos.x = x;
		pVert->m_vPos.y = y;
	}

	// Projects a camera-space vertex to the screen. 0x1000db70.
	inline void d3d_ProjectVert(ClipVert *pVert, ViewParams *pParams)
	{
		pVert->m_fRHW = 1.0f / pVert->m_vPos.z;
		pVert->m_vPos.x = (pVert->m_vPos.x*pParams->m_fProjX + pVert->m_vPos.z*pParams->m_fProjXZ) * pVert->m_fRHW;
		pVert->m_vPos.y = (pVert->m_vPos.y*pParams->m_fProjY + pVert->m_vPos.z*pParams->m_fProjYZ) * pVert->m_fRHW;
		pVert->m_vPos.z = (pVert->m_vPos.z*pParams->m_fProjZ + pParams->m_fProjZW) * pVert->m_fRHW;
	}

	// Transforms a polygon to the screen, and clips it if g_ClipFlags is
	// not 0. FALSE: nothing is left. Retail calculates the nearest depth
	// and does not use it. The last parameter is not used.
	//
	// Retail expands this function in some callers (for example Portal::Project
	// and CanvasDraw::DrawPrimitive). The other callers use
	// d3d_XFormClipPoly.
	//
	// NEAR: only the order of the loads and one FPU instruction are
	// different.
	#define XFORM_CLIP_BODY(V) \
	{ \
		V *pVert; \
		float z, minZ; \
		int i; \
	 \
		minZ = 100000.0f; \
		if(!g_ClipFlags) \
		{ \
			pVert = *ppVerts; \
			for(i=*pnVerts; i; i--) \
			{ \
				pVert->m_fRHW = MatVMul_InPlace_H(&pParams->m_mFullTransform, &pVert->m_vPos); \
				z = 1.0f / pVert->m_fRHW; \
				if(z < minZ) \
					minZ = z; \
	 \
				pVert++; \
			} \
		} \
		else \
		{ \
			pVert = *ppVerts; \
			for(i=*pnVerts; i; i--) \
			{ \
				d3d_XFormVert((ClipVert*)pVert, pParams); \
				pVert++; \
			} \
	 \
			if(!ClipPoly(g_ClipFlags, ppVerts, pnVerts)) \
				return(FALSE); \
	 \
			pVert = *ppVerts; \
			for(i=*pnVerts; i; i--) \
			{ \
				if(pVert->m_vPos.z < minZ) \
					minZ = pVert->m_vPos.z; \
	 \
				d3d_ProjectVert((ClipVert*)pVert, pParams); \
				pVert++; \
			} \
		} \
	 \
		return(TRUE); \
	}

	inline BOOL d3d_XFormClip(ClipVert **ppVerts, int *pnVerts, ViewParams *pParams, DWORD unused)
	XFORM_CLIP_BODY(ClipVert)

	inline BOOL d3d_XFormClip(LMVert **ppVerts, int *pnVerts, ViewParams *pParams, DWORD unused)
	XFORM_CLIP_BODY(LMVert)


	// Clips a line (two vertices in camera space) against the planes in
	// flags (CPLANE_). FALSE: the line is outside. 0x10029040.
	//
	// NEAR: the same instructions; the order of some loads of the alpha
	// value, and one operand order (CPLANE_BOTTOM), are different.
	inline BOOL d3d_ClipLine(ClipVert *pVerts, DWORD flags)
	{
		float t;

		if(flags & CPLANE_NEAR)
		{
			if(pVerts[0].m_vPos.z >= g_ViewParams.m_NearZ)
			{
				if(!(pVerts[1].m_vPos.z >= g_ViewParams.m_NearZ))
				{
					t = (g_ViewParams.m_NearZ - pVerts[0].m_vPos.z) / (pVerts[1].m_vPos.z - pVerts[0].m_vPos.z);
					pVerts[1].m_vPos.x = (pVerts[1].m_vPos.x - pVerts[0].m_vPos.x) * t + pVerts[0].m_vPos.x;
					pVerts[1].m_vPos.y = (pVerts[1].m_vPos.y - pVerts[0].m_vPos.y) * t + pVerts[0].m_vPos.y;
					pVerts[1].m_vPos.z = g_ViewParams.m_NearZ;
					LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[1], t);
				}
			}
			else if(pVerts[1].m_vPos.z >= g_ViewParams.m_NearZ)
			{
				t = (g_ViewParams.m_NearZ - pVerts[0].m_vPos.z) / (pVerts[1].m_vPos.z - pVerts[0].m_vPos.z);
				pVerts[0].m_vPos.x = (pVerts[1].m_vPos.x - pVerts[0].m_vPos.x) * t + pVerts[0].m_vPos.x;
				pVerts[0].m_vPos.y = (pVerts[1].m_vPos.y - pVerts[0].m_vPos.y) * t + pVerts[0].m_vPos.y;
				pVerts[0].m_vPos.z = g_ViewParams.m_NearZ;
				LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[0], t);
			}
			else
				return(FALSE);
		}

		if(flags & CPLANE_LEFT)
		{
			if(-pVerts[0].m_vPos.z < pVerts[0].m_vPos.x)
			{
				if(!(-pVerts[1].m_vPos.z < pVerts[1].m_vPos.x))
				{
					t = -(pVerts[0].m_vPos.x + pVerts[0].m_vPos.z) / (pVerts[1].m_vPos.x - pVerts[0].m_vPos.x + pVerts[1].m_vPos.z - pVerts[0].m_vPos.z);
					pVerts[1].m_vPos.y = (pVerts[1].m_vPos.y - pVerts[0].m_vPos.y) * t + pVerts[0].m_vPos.y;
					pVerts[1].m_vPos.z = (pVerts[1].m_vPos.z - pVerts[0].m_vPos.z) * t + pVerts[0].m_vPos.z;
					pVerts[1].m_vPos.x = -pVerts[1].m_vPos.z;
					LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[1], t);
				}
			}
			else if(-pVerts[1].m_vPos.z < pVerts[1].m_vPos.x)
			{
				t = -(pVerts[0].m_vPos.x + pVerts[0].m_vPos.z) / (pVerts[1].m_vPos.x - pVerts[0].m_vPos.x + pVerts[1].m_vPos.z - pVerts[0].m_vPos.z);
				pVerts[0].m_vPos.y = (pVerts[1].m_vPos.y - pVerts[0].m_vPos.y) * t + pVerts[0].m_vPos.y;
				pVerts[0].m_vPos.z = (pVerts[1].m_vPos.z - pVerts[0].m_vPos.z) * t + pVerts[0].m_vPos.z;
				pVerts[0].m_vPos.x = -pVerts[0].m_vPos.z;
				LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[0], t);
			}
			else
				return(FALSE);
		}

		if(flags & CPLANE_TOP)
		{
			if(pVerts[0].m_vPos.y < pVerts[0].m_vPos.z)
			{
				if(!(pVerts[1].m_vPos.y < pVerts[1].m_vPos.z))
				{
					t = -(pVerts[0].m_vPos.y - pVerts[0].m_vPos.z) / ((pVerts[1].m_vPos.y - pVerts[0].m_vPos.y) - pVerts[1].m_vPos.z + pVerts[0].m_vPos.z);
					pVerts[1].m_vPos.x = (pVerts[1].m_vPos.x - pVerts[0].m_vPos.x) * t + pVerts[0].m_vPos.x;
					pVerts[1].m_vPos.y = pVerts[1].m_vPos.z = (pVerts[1].m_vPos.z - pVerts[0].m_vPos.z) * t + pVerts[0].m_vPos.z;
					LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[1], t);
				}
			}
			else if(pVerts[1].m_vPos.y < pVerts[1].m_vPos.z)
			{
				t = -(pVerts[0].m_vPos.y - pVerts[0].m_vPos.z) / ((pVerts[1].m_vPos.y - pVerts[0].m_vPos.y) - pVerts[1].m_vPos.z + pVerts[0].m_vPos.z);
				pVerts[0].m_vPos.x = (pVerts[1].m_vPos.x - pVerts[0].m_vPos.x) * t + pVerts[0].m_vPos.x;
				pVerts[0].m_vPos.y = pVerts[0].m_vPos.z = (pVerts[1].m_vPos.z - pVerts[0].m_vPos.z) * t + pVerts[0].m_vPos.z;
				LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[0], t);
			}
			else
				return(FALSE);
		}

		if(flags & CPLANE_RIGHT)
		{
			if(pVerts[0].m_vPos.x < pVerts[0].m_vPos.z)
			{
				if(!(pVerts[1].m_vPos.x < pVerts[1].m_vPos.z))
				{
					t = -(pVerts[0].m_vPos.x - pVerts[0].m_vPos.z) / ((pVerts[1].m_vPos.x - pVerts[0].m_vPos.x) - pVerts[1].m_vPos.z + pVerts[0].m_vPos.z);
					pVerts[1].m_vPos.y = (pVerts[1].m_vPos.y - pVerts[0].m_vPos.y) * t + pVerts[0].m_vPos.y;
					pVerts[1].m_vPos.x = pVerts[1].m_vPos.z = (pVerts[1].m_vPos.z - pVerts[0].m_vPos.z) * t + pVerts[0].m_vPos.z;
					LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[1], t);
				}
			}
			else if(pVerts[1].m_vPos.x < pVerts[1].m_vPos.z)
			{
				t = -(pVerts[0].m_vPos.x - pVerts[0].m_vPos.z) / ((pVerts[1].m_vPos.x - pVerts[0].m_vPos.x) - pVerts[1].m_vPos.z + pVerts[0].m_vPos.z);
				pVerts[0].m_vPos.y = (pVerts[1].m_vPos.y - pVerts[0].m_vPos.y) * t + pVerts[0].m_vPos.y;
				pVerts[0].m_vPos.x = pVerts[0].m_vPos.z = (pVerts[1].m_vPos.z - pVerts[0].m_vPos.z) * t + pVerts[0].m_vPos.z;
				LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[0], t);
			}
			else
				return(FALSE);
		}

		if(flags & CPLANE_BOTTOM)
		{
			if(-pVerts[0].m_vPos.z < pVerts[0].m_vPos.y)
			{
				if(!(-pVerts[1].m_vPos.z < pVerts[1].m_vPos.y))
				{
					t = -(pVerts[0].m_vPos.y + pVerts[0].m_vPos.z) / (pVerts[1].m_vPos.y - pVerts[0].m_vPos.y + pVerts[1].m_vPos.z - pVerts[0].m_vPos.z);
					pVerts[1].m_vPos.x = (pVerts[1].m_vPos.x - pVerts[0].m_vPos.x) * t + pVerts[0].m_vPos.x;
					pVerts[1].m_vPos.z = (pVerts[1].m_vPos.z - pVerts[0].m_vPos.z) * t + pVerts[0].m_vPos.z;
					pVerts[1].m_vPos.y = -pVerts[1].m_vPos.z;
					LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[1], t);
				}
			}
			else if(-pVerts[1].m_vPos.z < pVerts[1].m_vPos.y)
			{
				t = -(pVerts[0].m_vPos.y + pVerts[0].m_vPos.z) / (pVerts[1].m_vPos.y - pVerts[0].m_vPos.y + pVerts[1].m_vPos.z - pVerts[0].m_vPos.z);
				pVerts[0].m_vPos.x = (pVerts[1].m_vPos.x - pVerts[0].m_vPos.x) * t + pVerts[0].m_vPos.x;
				pVerts[0].m_vPos.z = (pVerts[1].m_vPos.z - pVerts[0].m_vPos.z) * t + pVerts[0].m_vPos.z;
				pVerts[0].m_vPos.y = -pVerts[0].m_vPos.z;
				LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[0], t);
			}
			else
				return(FALSE);
		}

		if(flags & CPLANE_FAR)
		{
			if(pVerts[0].m_vPos.z <= g_ViewParams.m_FarZ2)
			{
				if(!(pVerts[1].m_vPos.z <= g_ViewParams.m_FarZ2))
				{
					t = (g_ViewParams.m_FarZ2 - pVerts[0].m_vPos.z) / (pVerts[1].m_vPos.z - pVerts[0].m_vPos.z);
					pVerts[1].m_vPos.x = (pVerts[1].m_vPos.x - pVerts[0].m_vPos.x) * t + pVerts[0].m_vPos.x;
					pVerts[1].m_vPos.y = (pVerts[1].m_vPos.y - pVerts[0].m_vPos.y) * t + pVerts[0].m_vPos.y;
					pVerts[1].m_vPos.z = g_ViewParams.m_FarZ2;
					LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[1], t);
				}
			}
			else if(pVerts[1].m_vPos.z <= g_ViewParams.m_FarZ2)
			{
				t = (g_ViewParams.m_FarZ2 - pVerts[0].m_vPos.z) / (pVerts[1].m_vPos.z - pVerts[0].m_vPos.z);
				pVerts[0].m_vPos.x = (pVerts[1].m_vPos.x - pVerts[0].m_vPos.x) * t + pVerts[0].m_vPos.x;
				pVerts[0].m_vPos.y = (pVerts[1].m_vPos.y - pVerts[0].m_vPos.y) * t + pVerts[0].m_vPos.y;
				pVerts[0].m_vPos.z = g_ViewParams.m_FarZ2;
				LerpClipVert(&pVerts[0], &pVerts[1], &pVerts[0], t);
			}
			else
				return(FALSE);
		}

		return(TRUE);
	}

	// The same, not inline. 0x1001e6a0 (d3d_skyobjects.cpp, name ours).
	BOOL	d3d_XFormClipPoly(ClipVert **ppVerts, int *pnVerts, ViewParams *pParams, DWORD unused);

#endif  // __D3D_CLIP_H__
