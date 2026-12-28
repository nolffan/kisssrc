// drawpolygrid.cpp -- poly grids.
//
// d3d.ren 0x1002c1f0 .. 0x1002db0c (Shogo 0x10021bf0 .. 0x10023c50).
//
// Poly grids (a module table type) and their draw.
//
// KISS: the vertex code (0x1002d640, 0x1002d6f0), the environment map code
// (0x1002d7a0) and the projection (0x1002da20) are functions. The grids
// go into the visible set, and the ones with an alpha are drawn later.
//
// Related source: PH drawpolygrid.cpp
//
// Functions (retail address, name):
//   0x1002c1f0  d3d_DrawPolyGrid
//   0x1002d360  d3d_ClassifyTriangle
//   0x1002d640  d3d_SetupSignedVert (name ours)
//   0x1002d6f0  d3d_SetupUnsignedVert (name ours)
//   0x1002d7a0  d3d_SetupEnvMapCoords (name ours)
//   0x1002d890  d3d_ProcessPolyGrid
//   0x1002d8e0  d3d_DrawPolyGrids
//   0x1002d990  d3d_DrawTranslucentPolyGrids
//   0x1002d9c0  d3d_PolyGridModuleInit
//   0x1002d9e0  d3d_PolyGridModuleTerm
//   0x1002da20  d3d_ProjectVerts (name ours)


// Includes...

#include "r_types.h"
#include "visibleset.h"

#define FLAG_VISIBLE		1
#include <math.h>
#include "d3d_state.h"
#include "common_stuff.h"


#include "common_draw.h"
#include "d3d_clip.h"
#include "texbind.h"
#include "objtransform.h"
#include "polyqueue.h"


// StdLith struct_bank.h.


// A link of an object queue (0x10 bytes, from g_ObjectLinkBank).

// The view parameters of the frame (common_draw.cpp).

// The engine's texture (only the fields used here).

// A frame of a sprite animation.

// The sprite animation state of an object (0x14 bytes).


// The 32-byte TL vertex (D3DTLVERTEX, FVF 0x1c4).

#define CPLANE_ALL				0x3F

extern StructBank	g_ObjectLinkBank;			// 0x10045a98 (common_init.cpp (?))


// Globals...

static float		g_fPolyGridAlphaScale;			// 0x1016a1b0
static float		g_fPolyGridVScale;				// 0x1016a1b4
static float		g_fPolyGridUScale;				// 0x1016a1b8
static float		g_fPolyGridVOffset;				// 0x1016a1bc
static float		g_fPolyGridUOffset;				// 0x1016a1c0
static DWORD		g_nPolyGridIndices;				// 0x1016a1e4
static WORD			*g_pPolyGridIndices;			// 0x1016a1e8
static DWORD		g_nPolyGridVerts;				// 0x1016a1ec
static ClipVert		*g_pPolyGridVerts;				// 0x1016a1f0


// Functions...

int		d3d_ClassifyTriangle(DWORD nClipMask, DWORD *pOutMask, ClipVert *pV0, ClipVert *pV1, ClipVert *pV2);
void	d3d_SetupSignedVert(LTPolyGrid *pGrid, ClipVert *pVert, float fU, float fV, char height);
void	d3d_SetupUnsignedVert(LTPolyGrid *pGrid, ClipVert *pVert, float fU, float fV, BYTE height);
void	d3d_SetupEnvMapCoords(LTPolyGrid *pGrid);
void	d3d_ProjectVerts(ClipVert *pVerts, DWORD nVerts, DWORD bUnused);


// Defines...

#define CLIP_TEST(bit, test, remaining) \
	if(nClipMask & (bit)) \
	{ \
		nInside = test(pV0) + test(pV1) + test(pV2); \
		if(nInside == 0) \
			return 1; \
		if(nInside != 3) \
		{ \
			*pOutMask = nClipMask & (remaining); \
			return 2; \
		} \
	}

#define INSIDE_NEAR(v)		((v)->m_vPos.z >= g_ViewParams.m_NearZ)
#define INSIDE_LEFT(v)		(-(v)->m_vPos.z < (v)->m_vPos.x)
#define INSIDE_TOP(v)		((v)->m_vPos.y < (v)->m_vPos.z)
#define INSIDE_RIGHT(v)		((v)->m_vPos.x < (v)->m_vPos.z)
#define INSIDE_BOTTOM(v)	(-(v)->m_vPos.z < (v)->m_vPos.y)
#define INSIDE_FAR(v)		((v)->m_vPos.z <= g_ViewParams.m_FarZ2)


// Inline functions...

// Returns FALSE if the sphere is outside a view plane. Clears the bit of
// each plane that the sphere is fully inside of.
inline BOOL d3d_ClipSphere(DVector *pPos, float radius, DPlane *pPlanes, DWORD *pClipFlags)
{
	int i;
	float dist;

	*pClipFlags = 0x3f;
	for(i=0; i < 6; pPlanes++, i++)
	{
		dist = DIST_TO_PLANE(*pPos, *pPlanes);
		if(dist < -radius)
			return FALSE;

		if(dist > radius)
			*pClipFlags &= ~(1 << i);
	}

	return TRUE;
}

// Functions...


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawPolyGrid   [0x1002c1f0]
//
//	PURPOSE:	Draws one poly grid. A second pass draws it with its
//				environment map.
//
//	NEAR:		retail calls Identity, ClipPoly, d3d_ProjectVert and
//				MatVMul_InPlace_H where ours expands some of them, and it
//				expands the first two MatMul.
// ----------------------------------------------------------------------- //

void d3d_DrawPolyGrid(ViewParams *pParams, LTObject *pObject)
{
	LTPolyGrid *pGrid;
	DMatrix mCentre, mTransform, mTemp, mCamera, mTemp2, mFull;
	ClipVert tri[3];
	ClipVert *pClipVerts, *pVert, *pVerts;
	int nClipVerts, status;
	DWORD clipFlags, outMask;
	DVector vDims, vScale;
	float radius, fU, fV;
	DWORD nVerts, i, x, y, nTris, nIndicesPerRow;
	BOOL bClip, bEnvPass;
	char *pRow, *pData;
	BYTE *pURow, *pUData;
	WORD *pRowIndices, *pIndices, *pOut;

	pGrid = (LTPolyGrid*)pObject;
	if(!pGrid->m_Data)
		return;

	// The bounding sphere.
	vDims.x = (float)pGrid->m_Width * 0.5f * pGrid->m_Scale.x;
	vDims.y = 128.0f * pGrid->m_Scale.y;
	vDims.z = (float)pGrid->m_Height * 0.5f * pGrid->m_Scale.z;
	radius = VEC_MAG(vDims) + 1.0f;
	if(!d3d_ClipSphere(&pGrid->m_Pos, radius, pParams->m_ClipPlanes, &clipFlags))
		return;

	// The texture.
	if(!(pGrid->m_pSprite && ((SpriteTrackerFields*)&pGrid->m_SpriteTracker)->m_pCurFrame &&
		((SpriteTrackerFields*)&pGrid->m_SpriteTracker)->m_pCurFrame->m_pTex &&
		d3d_SetPolyTexture(((SpriteTrackerFields*)&pGrid->m_SpriteTracker)->m_pCurFrame->m_pTex, g_CurTextureStage)))
	{
		d3d_DisableStageTexture();
	}

	bEnvPass = FALSE;
	bClip = (clipFlags & CPLANE_ALL) != 0;

	g_fPolyGridUOffset = g_TextureScale[0][0] * pGrid->m_xPan;
	g_fPolyGridVOffset = g_TextureScale[0][1] * pGrid->m_yPan;
	g_fPolyGridUScale = (1.0f / pGrid->m_xScale) * g_TextureScale[0][0] * pGrid->m_Scale.x;
	g_fPolyGridVScale = (1.0f / pGrid->m_yScale) * pGrid->m_Scale.z * g_TextureScale[0][1];
	g_fPolyGridUScale *= (float)pGrid->m_Width / (float)(pGrid->m_Width - 1);
	g_fPolyGridVScale *= (float)pGrid->m_Height / (float)(pGrid->m_Height - 1);
	g_fPolyGridAlphaScale = (float)pGrid->m_ColorA * (1.0f / 255.0f);

	pGrid->m_Flags |= FLAG_INTERNAL1;

	// The transformation. The grid is centred on the object.
	vScale.y = pGrid->m_Scale.y;
	vScale.x = ((float)(pGrid->m_Width + 1) * pGrid->m_Scale.x) / (float)pGrid->m_Width;
	vScale.z = ((float)(pGrid->m_Height + 1) * pGrid->m_Scale.z) / (float)pGrid->m_Height;
	d3d_SetupTransform(&pGrid->m_Pos, (float*)&pGrid->m_Rotation, &vScale, &mTransform);

	mCentre.Identity();
	mCentre.m[0][3] = -((float)(pGrid->m_Width - 1) * 0.5f);
	mCentre.m[2][3] = -((float)(pGrid->m_Height - 1) * 0.5f);
	if(pGrid->m_Flags & 2)
		mCentre.m[1][3] = -128.0f;

	MatMul(&mTemp, &pParams->m_mWorldToCamera, &mTransform);
	MatMul(&mCamera, &mTemp, &mCentre);

	// The vertex buffer.
	nVerts = pGrid->m_Height * pGrid->m_Width;
	if(nVerts > g_nPolyGridVerts)
	{
		dfree(g_pPolyGridVerts);
		g_pPolyGridVerts = (ClipVert*)dalloc(nVerts * sizeof(ClipVert));
		if(!g_pPolyGridVerts)
		{
			g_nPolyGridVerts = 0;
			return;
		}

		g_nPolyGridVerts = nVerts;
	}

	for(;;)
	{
		if(!(pGrid->m_Flags & 0x20) || bEnvPass)
		{
			// Make the vertices.
			pVerts = g_pPolyGridVerts;
			pVert = pVerts;
			fV = 0.0f;
			if(pGrid->m_Flags & 2)
			{
				// Unsigned heights.
				pURow = (BYTE*)pGrid->m_Data;
				y = pGrid->m_Height;
				while(y--)
				{
					pUData = pURow;
					fU = 0.0f;
					x = pGrid->m_Width;
					while(x--)
					{
						d3d_SetupUnsignedVert(pGrid, pVert, fU, fV, *pUData);
						pUData++;
						pVert++;
						fU += 1.0f;
					}

					fV += 1.0f;
					pURow += pGrid->m_Width;
				}
			}
			else
			{
				// Signed heights.
				pRow = pGrid->m_Data;
				y = pGrid->m_Height;
				while(y--)
				{
					pData = pRow;
					fU = 0.0f;
					x = pGrid->m_Width;
					while(x--)
					{
						d3d_SetupSignedVert(pGrid, pVert, fU, fV, *pData);
						pData++;
						pVert++;
						fU += 1.0f;
					}

					fV += 1.0f;
					pRow += pGrid->m_Width;
				}
			}

			if(bEnvPass)
				d3d_SetupEnvMapCoords(pGrid);

			if(bClip)
			{
				// RETAIL BUG: the old index buffer is not freed.
				if(pGrid->m_nIndices > g_nPolyGridIndices)
				{
					g_pPolyGridIndices = (WORD*)dalloc(pGrid->m_nIndices * sizeof(WORD));
					if(!g_pPolyGridIndices)
					{
						g_nPolyGridIndices = 0;
						return;
					}

					g_nPolyGridIndices = pGrid->m_nIndices;
				}

				// The vertices to camera space.
				pVert = pVerts;
				for(i=nVerts; i; i--)
				{
					MatVMul_InPlace_H(&mCamera, &pVert->m_vPos);
					pVert++;
				}

				// Clip and draw the triangles that the frustum cuts. Keep
				// the others.
				pRowIndices = pGrid->m_Indices;
				pOut = g_pPolyGridIndices;
				nIndicesPerRow = (pGrid->m_Width * 3 - 3) * 2;
				nTris = pGrid->m_Width * 2 - 2;
				y = pGrid->m_Height - 1;
				while(y--)
				{
					pIndices = pRowIndices;
					for(i=nTris; i; i--)
					{
						status = d3d_ClassifyTriangle(clipFlags, &outMask,
							&pVerts[pIndices[0]], &pVerts[pIndices[1]], &pVerts[pIndices[2]]);
						if(status == 0)
						{
							*pOut++ = pIndices[0];
							*pOut++ = pIndices[1];
							*pOut++ = pIndices[2];
						}
						else if(status != 1)
						{
							tri[0] = pVerts[pIndices[0]];
							tri[1] = pVerts[pIndices[1]];
							tri[2] = pVerts[pIndices[2]];

							pClipVerts = tri;
							nClipVerts = 3;
							if(ClipPoly(outMask, &pClipVerts, &nClipVerts))
							{
								pVert = pClipVerts;
								for(x=nClipVerts; x; x--)
								{
									d3d_ProjectVert(pVert, &g_ViewParams);
									pVert++;
								}

								g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN,
									D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_SPECULAR|D3DFVF_TEX1,
									pClipVerts, nClipVerts,
									D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);
							}
						}

						pIndices += 3;
					}

					pRowIndices += nIndicesPerRow;
				}

				// The kept triangles.
				if(pOut - g_pPolyGridIndices > 0)
				{
					d3d_ProjectVerts(pVerts, nVerts, 0);
					g_pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,
						D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_SPECULAR|D3DFVF_TEX1,
						pVerts, nVerts, g_pPolyGridIndices, pOut - g_pPolyGridIndices,
						D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);
				}
			}
			else
			{
				// Nothing to clip: project all the vertices and draw the
				// grid with one call.
				MatMul(&mTemp2, &pParams->m_mFullTransform, &mTransform);
				MatMul(&mFull, &mTemp2, &mCentre);

				pVert = pVerts;
				for(i=nVerts; i; i--)
				{
					pVert->m_fRHW = MatVMul_InPlace_H(&mFull, &pVert->m_vPos);
					pVert++;
				}

				if(pGrid->m_nIndices)
				{
					g_pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,
						D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_SPECULAR|D3DFVF_TEX1,
						pVerts, nVerts, pGrid->m_Indices, pGrid->m_nIndices,
						D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);
				}
			}
		}

		// A second pass with the environment map.
		if(!pGrid->m_pEnvMap || bEnvPass)
			return;

		if(!d3d_SetPolyTexture(pGrid->m_pEnvMap, g_CurTextureStage))
			return;

		bEnvPass = TRUE;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ClassifyTriangle   [0x1002d360]
//
//	PURPOSE:	Compares a camera-space triangle with the view planes.
//				1: it is fully out of a plane. 2: a plane cuts it
//				(*pOutMask has the planes that are still to clip). 0: it is
//				in all the planes.
// ----------------------------------------------------------------------- //

int d3d_ClassifyTriangle(DWORD nClipMask, DWORD *pOutMask,
	ClipVert *pV0, ClipVert *pV1, ClipVert *pV2)
{
	int nInside;

	CLIP_TEST(CPLANE_NEAR,		INSIDE_NEAR,	0x3f)
	CLIP_TEST(CPLANE_LEFT,		INSIDE_LEFT,	0x3e)
	CLIP_TEST(CPLANE_TOP,		INSIDE_TOP,		0x3a)
	CLIP_TEST(CPLANE_RIGHT,		INSIDE_RIGHT,	0x32)
	CLIP_TEST(CPLANE_BOTTOM,	INSIDE_BOTTOM,	0x22)
	CLIP_TEST(CPLANE_FAR,		INSIDE_FAR,		0x02)

	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupSignedVert   [0x1002d640]
//
//	PURPOSE:	Makes a vertex of a grid with signed heights.
// ----------------------------------------------------------------------- //

void d3d_SetupSignedVert(LTPolyGrid *pGrid, ClipVert *pVert, float fU, float fV, char height)
{
	PGColor *pColor;

	pColor = &pGrid->m_ColorTable[height + 128];

	pVert->m_vPos.x = fU;
	pVert->m_vPos.y = (float)height;
	pVert->m_vPos.z = fV;

	pVert->m_Color[2] = g_LightTableR[(BYTE)pColor->x];
	pVert->m_Color[1] = g_LightTableG[(BYTE)pColor->y];
	pVert->m_Color[0] = g_LightTableB[(BYTE)pColor->z];
	pVert->m_Color[3] = (BYTE)(pColor->a * g_fPolyGridAlphaScale);

	d3d_SetUV(pVert, (fU + g_fPolyGridUOffset) * g_fPolyGridUScale,
		(fV + g_fPolyGridVOffset) * g_fPolyGridVScale);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupUnsignedVert   [0x1002d6f0]
//
//	PURPOSE:	Makes a vertex of a grid with unsigned heights.
// ----------------------------------------------------------------------- //

void d3d_SetupUnsignedVert(LTPolyGrid *pGrid, ClipVert *pVert, float fU, float fV, BYTE height)
{
	PGColor *pColor;

	pColor = &pGrid->m_ColorTable[height];

	pVert->m_vPos.x = fU;
	pVert->m_vPos.y = (float)height;
	pVert->m_vPos.z = fV;

	pVert->m_Color[2] = g_LightTableR[(BYTE)pColor->x];
	pVert->m_Color[1] = g_LightTableG[(BYTE)pColor->y];
	pVert->m_Color[0] = g_LightTableB[(BYTE)pColor->z];
	pVert->m_Color[3] = (BYTE)(pColor->a * g_fPolyGridAlphaScale);

	d3d_SetUV(pVert, (fU + g_fPolyGridUOffset) * g_fPolyGridUScale,
		(fV + g_fPolyGridVOffset) * g_fPolyGridVScale);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupEnvMapCoords   [0x1002d7a0]
//
//	PURPOSE:	Makes the environment map coordinates of the inner
//				vertices of a grid.
// ----------------------------------------------------------------------- //

void d3d_SetupEnvMapCoords(LTPolyGrid *pGrid)
{
	ClipVert *pRowVerts, *pVert;
	char *pRow, *pData;
	DWORD x, y;
	float fDX, fDZ, fScale;

	pRow = &pGrid->m_Data[pGrid->m_Width + 1];
	pRowVerts = &g_pPolyGridVerts[pGrid->m_Width + 1];

	y = pGrid->m_Height - 2;
	while(y--)
	{
		pData = pRow;
		pVert = pRowVerts;
		x = pGrid->m_Width - 2;
		while(x--)
		{
			// RETAIL BUG: these are sums of the heights, not differences.
			// Thus they do not give the slope.
#ifdef KISSSRC_MODERN
			fDX = (float)(pData[0] - pData[-1]);
			fDZ = (float)(pData[0] - pData[-(int)pGrid->m_Width]);
			fScale = fDX*fDX + fDZ*fDZ;
			fScale = fScale > 0.0f ? 1.0f / (float)sqrt(fScale) : 0.0f;
#else
			fDX = (float)(pData[0] + pData[-1]);
			fDZ = (float)(pData[0] + pData[-(int)pGrid->m_Width]);
			fScale = 1.0f / (float)sqrt(fDX*fDX + fDZ*fDZ);
#endif
			pVert->m_fU = fDX * fScale + 0.5f;
			pVert->m_fV = fDZ * fScale + 0.5f;
			pData++;
			pVert++;
		}

		pRowVerts += pGrid->m_Width;
		pRow += pGrid->m_Width;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProcessPolyGrid   [0x1002d890]
//
//	PURPOSE:	Puts a poly grid in the visible set. d3d_DrawPolyGrids
//				moves the translucent grids to their set.
// ----------------------------------------------------------------------- //

void d3d_ProcessPolyGrid(LTObject *pObject)
{
	d3d_GetVisibleSet()->m_SolidPolyGrids.Add(pObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawPolyGrids   [0x1002d8e0]
// ----------------------------------------------------------------------- //

void d3d_DrawPolyGrids()
{
	VisibleSet *pVisibleSet;
	LTObject *pObject;
	DWORD i;

	if(!g_CV_DrawPolyGrids)
		return;

	pVisibleSet = d3d_GetVisibleSet();
	pVisibleSet->m_TranslucentPolyGrids.ClearSet();

	for(i=0; i < pVisibleSet->m_SolidPolyGrids.m_nObjects; i++)
	{
		pObject = pVisibleSet->m_SolidPolyGrids.m_pObjects[i];

		if(!(pObject->m_Flags & FLAG_VISIBLE))
			continue;

		if(g_ViewParams.m_bDrawHidden && (pObject->m_Flags2 & 8))
			continue;

		if(pObject->m_ColorA != 255)
			pVisibleSet->m_TranslucentPolyGrids.Add(pObject);
		else
			d3d_DrawPolyGrid(&g_ViewParams, pObject);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawTranslucentPolyGrids   [0x1002d990]
// ----------------------------------------------------------------------- //

void d3d_DrawTranslucentPolyGrids()
{
	if(g_CV_DrawPolyGrids)
		d3d_GetVisibleSet()->m_TranslucentPolyGrids.Draw(&g_ViewParams, d3d_DrawPolyGrid);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_PolyGridModuleInit   [0x1002d9c0]
// ----------------------------------------------------------------------- //

void d3d_PolyGridModuleInit()
{
	g_pPolyGridVerts = NULL;
	g_nPolyGridVerts = 0;
	g_pPolyGridIndices = NULL;
	g_nPolyGridIndices = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_PolyGridModuleTerm   [0x1002d9e0]
// ----------------------------------------------------------------------- //

void d3d_PolyGridModuleTerm()
{
	dfree(g_pPolyGridVerts);
	dfree(g_pPolyGridIndices);
	g_pPolyGridVerts = NULL;
	g_nPolyGridVerts = 0;
	g_pPolyGridIndices = NULL;
	g_nPolyGridIndices = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ProjectVerts   [0x1002da20]
//
//	PURPOSE:	Projects camera-space vertices to the screen. The last
//				argument is not used.
// ----------------------------------------------------------------------- //

void d3d_ProjectVerts(ClipVert *pVerts, DWORD nVerts, DWORD bUnused)
{
	while(nVerts)
	{
		nVerts--;
		pVerts->m_fRHW = MatVMul_InPlace_H(&g_ViewParams.m_DeviceTimesProjection, &pVerts->m_vPos);
		pVerts++;
	}
}
