// drawpsys_tri.cpp -- the particle system draw.
//
// d3d.ren 0x1000ab00 .. 0x1000b733 (Shogo 0x10007dc0 .. 0x10009390).
//
// The particle system draw (d3d_DrawParticleSystem) and its batch drawer
// d3d_DrawParticleBatch.
//
// Functions (retail address, name):
//   0x1000ab00  d3d_DrawParticleSystem
//   0x1000b260  d3d_DrawParticleBatch


// Includes...

#include "r_types.h"
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include "counter.h"


// The engine structures that this file reads (de_objects.h).


// PS_ flags (m_psFlags).
#define PS_SHADOWS			2

// The engine's texture (only the render data is used here).

// The BSP node (de_world.h): only a pointer here.


#include "common_draw.h"
#include "texbind.h"
#include "objtransform.h"

// A texture in video memory (d3d_state.h, range B).

// The engine's RenderStruct (render.h): only +0x40 here.

// common_draw.cpp: the view state (only the fields used here).

// common_draw.cpp: the scene description (only +0x14 here).


extern "C" float		g_100459dc;						// common_draw.cpp: the light scale (r)
extern "C" float		g_100459e0;						// common_draw.cpp: (g)
extern "C" float		g_100459e4;						// common_draw.cpp: (b)

extern LPDIRECT3DDEVICE3	g_pD3DDevice;				// 0x100461f8 (d3d_init.cpp)
extern DWORD				g_CurTextureStage;			// 0x1004603c (d3d_init.cpp)
extern RTexture				*g_pCurTexture[2];			// 0x10046520 (d3d_texture.cpp)
extern float				g_TextureScale[2][2];		// 0x10046510 (d3d_texture.cpp)
extern CMoArray<WORD>		g_ParticleIndices;			// 0x100466c0 (drawparticles.cpp): the quad indices

Node*	i_IntersectLine(Node *pRoot, DVector *pPoint1, DVector *pPoint2,
			DVector *pIPos, DPlane *pIPlane, void (*fn)(Node *pNode), DDWORD clipToFlags);	// 0x1000b870 (intersect_line.cpp)


// Globals...

DVector		g_PSColorScale;		
float		g_PSUMin;			
float		g_PSVMin;			
float		g_PSUMax;			
float		g_PSVMax;			


#define MAX_PS_BATCH		128

#define PSDRAW_NORMAL		1
#define PSDRAW_SHADOW		2


inline long RoundFloatToLong(float val)
{
	long ret;

	__asm
	{
		fld		val
		fistp	ret
	}

	return(ret);
}


PSParticle* d3d_DrawParticleBatch(LTParticleSystem *pSystem, PSParticle *pParticle,
	int nParticles, DMatrix *pMat, int drawMode, float fParticleSize);


// Draws all the particles of a system, MAX_PS_BATCH at a time (name ours).
inline void d3d_DrawParticleBatches(LTParticleSystem *pSystem, DMatrix *pMat, int drawMode, float fParticleSize)
{
	PSParticle *pParticle;
	int i, nBatches, nLeft;

	nBatches = pSystem->m_nParticles / MAX_PS_BATCH;
	nLeft = pSystem->m_nParticles - nBatches * MAX_PS_BATCH;
	pParticle = pSystem->m_ParticleHead.m_pNext;
	for(i=0; i < nBatches; i++)
	{
		pParticle = d3d_DrawParticleBatch(pSystem, pParticle, MAX_PS_BATCH, pMat,
			drawMode, fParticleSize);
	}

	if(nLeft)
	{
		d3d_DrawParticleBatch(pSystem, pParticle, nLeft, pMat,
			drawMode, fParticleSize);
	}
}


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawParticleSystem   [0x1000ab00]
//
//	PURPOSE:	Draws a particle system, and its shadow on the world
//				polygon under it (PS_SHADOWS).
//
// NEAR: the same instructions. Our frame is 4 bytes larger, and the
// counter, the matrices and vTo have other stack slots.
// ----------------------------------------------------------------------- //

void d3d_DrawParticleSystem(LTParticleSystem *pSystem)
{
	CountAdder cntAdd(g_pSceneDesc->m_pTicks_Render_ParticleSystems);
	DMatrix mObj, mShadow, mTemp, mFull;
	DMatrix *pShadow;
	DVector vFrom, vTo, vIPos;
	DPlane iPlane;
	RTexture *pTex;
	SharedTexture *pTexture;

	pTexture = (SharedTexture*)pSystem->m_pCurTexture;
	if(pTexture && d3d_SetPolyTexture(pTexture, g_CurTextureStage))
	{
		pTex = g_pCurTexture[g_CurTextureStage];
		g_PSUMin = g_TextureScale[0][0] * 2.0f;
		g_PSUMax = ((float)pTex->m_pSelf->m_Width - 2.0f) * g_TextureScale[0][0];
		g_PSVMin = g_TextureScale[0][1] * 2.0f;
		g_PSVMax = ((float)pTex->m_pSelf->m_Height - 2.0f) * g_TextureScale[0][1];
	}
	else
	{
		g_PSVMax = g_PSUMax = g_PSVMin = g_PSUMin = 0.0f;

		d3d_DisableStageTexture();
	}

	d3d_SetupTransform(&pSystem->m_Pos, (float*)&pSystem->m_Rotation, &pSystem->m_Scale, &mObj);
	MatMul(&mFull, &g_ViewParams.m_mWorldToCamera, &mObj);

	vFrom = pSystem->m_Pos;

	g_PSColorScale.x = g_100459dc;
	g_PSColorScale.y = g_100459e0;
	g_PSColorScale.z = g_100459e4;

	d3d_DrawParticleBatches(pSystem, &mFull, PSDRAW_NORMAL, pSystem->m_ParticleRadius);

	// The shadow: the particles projected along -y on the first world
	// polygon under the system.
	if(pSystem->m_psFlags & PS_SHADOWS)
	{
		vTo.x = vFrom.x;
		vTo.y = vFrom.y - 200.0f;
		vTo.z = vFrom.z;

		if(i_IntersectLine(g_pWorldBsp->m_RootNode, &vFrom, &vTo, &vIPos, &iPlane, NULL, 1))
		{
			pShadow = &mShadow;
			pShadow->m[0][0] = iPlane.m_Normal.y;
			pShadow->m[0][1] = 0.0f;
			pShadow->m[0][2] = 0.0f;
			pShadow->m[0][3] = 0.0f;

			pShadow->m[1][0] = -iPlane.m_Normal.x;
			pShadow->m[1][1] = 0.0f;
			pShadow->m[1][2] = -iPlane.m_Normal.z;
			pShadow->m[1][3] = iPlane.m_Dist;

			pShadow->m[2][0] = 0.0f;
			pShadow->m[2][1] = 0.0f;
			pShadow->m[2][2] = iPlane.m_Normal.y;
			pShadow->m[2][3] = 0.0f;

			pShadow->m[3][0] = 0.0f;
			pShadow->m[3][1] = 0.0f;
			pShadow->m[3][2] = 0.0f;
			pShadow->m[3][3] = iPlane.m_Normal.y;

			g_PSColorScale.x = g_PSColorScale.y = g_PSColorScale.z = 0.0f;

			MatMul(&mTemp, &g_ViewParams.m_mWorldToCamera, &mShadow);
			MatMul(&mShadow, &mTemp, &mObj);

			d3d_DrawParticleBatches(pSystem, &mShadow, PSDRAW_SHADOW, 1.0f);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawParticleBatch   [0x1000b260]
//
//	PURPOSE:	Draws at most MAX_PS_BATCH particles of a system, starting at
//				pParticle. Returns the next particle.
//
//	RETAIL BUG:	only PSDRAW_NORMAL draws. The shadow pass (PSDRAW_SHADOW)
//				walks no particle and draws nothing.
//
// NEAR: retail keeps two pointers into the vertices (+0 and +0x3c) in the
// loop, and writes the fields in another order.
// ----------------------------------------------------------------------- //

PSParticle* d3d_DrawParticleBatch(LTParticleSystem *pSystem, PSParticle *pParticle,
	int nParticles, DMatrix *pMat, int drawMode, float fParticleSize)
{
	D3DTLVERTEX verts[MAX_PS_BATCH * 4];
	D3DTLVERTEX *pVert, *pStart;
	DVector vColor;
	DVector vPt;
	float fRHW, fSizeScale, fSize;
	float fUMin, fVMin, fUMax, fVMax;
	float x0, y0, x1, y1;
	float u0, v0, u1, v1;
	DWORD color;
	BYTE rgba[4];
	long rgb[3];
	int nVerts, nQuads;

	vColor.x = pSystem->m_ColorR * g_PSColorScale.x;
	vColor.y = pSystem->m_ColorG * g_PSColorScale.y;
	vColor.z = pSystem->m_ColorB * g_PSColorScale.z;
	fSizeScale = g_ViewParams.m_fFovXScale * fParticleSize * (float)(g_ViewParams.m_Right - g_ViewParams.m_Left);
	rgba[0] = rgba[1] = rgba[2] = 0;
	rgba[3] = pSystem->m_ColorA;

	pVert = pStart = verts;
	fUMin = g_PSUMin;
	fVMin = g_PSVMin;
	fUMax = g_PSUMax;
	fVMax = g_PSVMax;

	if(drawMode == PSDRAW_NORMAL)
	{
		while(nParticles)
		{
			MatVMul_H(&vPt, pMat, &pParticle->m_Pos);

			if(vPt.z > g_ViewParams.m_NearZ && vPt.z < g_ViewParams.m_FarZ &&
				vPt.x > -vPt.z && vPt.x < vPt.z && vPt.y < vPt.z && vPt.y > -vPt.z)
			{
				fRHW = MatVMul_InPlace_H(&g_ViewParams.m_DeviceTimesProjection, &vPt);
				fSize = fSizeScale * fRHW;

				rgb[0] = RoundFloatToLong(vColor.x * pParticle->m_Color.x);
				rgb[1] = RoundFloatToLong(vColor.y * pParticle->m_Color.y);
				rgb[2] = RoundFloatToLong(vColor.z * pParticle->m_Color.z);
				color = *(DWORD*)rgba | ((((rgb[0] << 8) | rgb[1]) << 8) | rgb[2]);

				u0 = fUMin;
				v0 = fVMin;
				u1 = fUMax;
				v1 = fVMax;

				x0 = vPt.x - fSize;
				y0 = vPt.y - fSize;
				x1 = vPt.x + fSize;
				y1 = vPt.y + fSize;

				if(x0 < g_ViewParams.m_fScreenMinX)
				{
					u0 += ((g_ViewParams.m_fScreenMinX - x0) / (x1 - x0)) * (u1 - u0);
					x0 = g_ViewParams.m_fScreenMinX;
				}

				if(y0 < g_ViewParams.m_fScreenMinY)
				{
					v0 += ((g_ViewParams.m_fScreenMinY - y0) / (y1 - y0)) * (v1 - v0);
					y0 = g_ViewParams.m_fScreenMinY;
				}

				if(x1 > g_ViewParams.m_fScreenMaxX)
				{
					u1 = u0 + ((g_ViewParams.m_fScreenMaxX - x0) / (x1 - x0)) * (u1 - u0);
					x1 = g_ViewParams.m_fScreenMaxX;
				}

				if(y1 > g_ViewParams.m_fScreenMaxY)
				{
					v1 = v0 + ((g_ViewParams.m_fScreenMaxY - y0) / (y1 - y0)) * (v1 - v0);
					y1 = g_ViewParams.m_fScreenMaxY;
				}

				pVert[0].sx = x0;
				pVert[0].sy = y0;
				pVert[0].sz = vPt.z;
				pVert[0].rhw = fRHW;
				pVert[0].color = color;
				pVert[0].tu = u0;
				pVert[0].tv = v0;

				pVert[1].sx = x1;
				pVert[1].sy = y0;
				pVert[1].sz = vPt.z;
				pVert[1].rhw = fRHW;
				pVert[1].color = color;
				pVert[1].tu = u1;
				pVert[1].tv = v0;

				pVert[2].sx = x1;
				pVert[2].sy = y1;
				pVert[2].sz = vPt.z;
				pVert[2].rhw = fRHW;
				pVert[2].color = color;
				pVert[2].tu = u1;
				pVert[2].tv = v1;

				pVert[3].sx = x0;
				pVert[3].sy = y1;
				pVert[3].sz = vPt.z;
				pVert[3].rhw = fRHW;
				pVert[3].color = color;
				pVert[3].tu = u0;
				pVert[3].tv = v1;

				pVert += 4;
			}

			pParticle = pParticle->m_pNext;
			nParticles--;
		}

		if(pVert != pStart)
		{
			nVerts = pVert - pStart;
			nQuads = nVerts >> 2;
			g_nParticlesDrawn += nQuads;

			g_pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX,
				pStart, nVerts, g_ParticleIndices.GetArray(), nQuads * 6,
				D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
		}
	}

	return(pParticle);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	NullVertFn
//
//	PURPOSE:	The vertex callback that does nothing.
// ----------------------------------------------------------------------- //


void __fastcall NullVertFn(ClipVert *pDest, ClipVert *pSrc)
{
}
