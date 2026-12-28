// d3d_optimizedsurface.cpp -- optimized 2D surfaces.
//
// d3d.ren 0x10015480 .. 0x10016330: 8 functions, 3760 bytes.
//
// An optimized surface is a copy of a 2D surface in textures of at most
// 128x128 pixels (the tiles). In 3D mode the tiles are drawn as polygons
// (d3d_BlitOptimized), and not blitted with DirectDraw.
//
// Evidence: Register entry 0x1001550c is called from 0x100159b0:
// 0x10015500 .. 0x100159b0 is one TU. OptimizeSurface has three inline
// copies of 0x10015480, thus 0x10015480 is in this file too. The table
// of tile sizes (.data 0x10041900) is only used here.
//
// Related source: PH d3d_optimizedsurface.cpp
//
// Functions (retail address, size, name):
//   0x10015480   128  d3d_FreeOptimizedSurface
//   0x10015500  1072  d3d_FillOptimizedSurface (register entry 0x1001550c)
//   0x10015930   128  d3d_UnoptimizeSurface (0xc0)
//   0x100159b0  1120  d3d_OptimizeSurface (0xbc)
//   0x10015e10   224  d3d_StartOptimized2D (0x84)
//   0x10015ef0   192  d3d_EndOptimized2D (0x88)
//   0x10015fb0    16  d3d_IsInOptimized2D (0x8c)
//   0x10015fc0   880  d3d_BlitOptimized


// Includes...

#include "r_types.h"
#include <string.h>
#include "d3d_state.h"


// d3d_texture.cpp: a texture format (0x9c bytes). A copy of the
// declaration in d3d_texture.cpp (to d3d_state.h at integration).


void	d3d_SetTextureModulate();						// 0x10010660 (d3d_common.cpp)


// Defines...

#define TILE_SIZE			128
#define NUM_TILE_SIZES		7

#define MIN(a, b)			((a) < (b) ? (a) : (b))
#define MAX(a, b)			((a) > (b) ? (a) : (b))


// Globals...

// The sizes of the tile textures.
DWORD	g_TileSizes[NUM_TILE_SIZES] = {2, 4, 8, 16, 32, 64, 128};	// KISS 0x10045bc8

// This value moves the polygons of a surface to the left and up.
float	g_OptimizedOffset = 0.01f;	// KISS 0x10045be4


// The size of the tile texture for the pixels that are left (dim).
//
// RETAIL BUG: the test is "dim < size", not "dim <= size". A tile of
// exactly 64 pixels gets a 128 texture, and so on.
static __inline DWORD GetTileSize(const DWORD &dim)
{
	DWORD i;

	for(i=0; i < NUM_TILE_SIZES; i++)
	{
		if(dim < g_TileSizes[i])
			return(g_TileSizes[i]);
	}

	return(g_TileSizes[NUM_TILE_SIZES-1]);
}


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FreeOptimizedSurface   [0x10015480]
//
//	PURPOSE:	Frees the tiles of an optimized surface.
// ----------------------------------------------------------------------- //

void d3d_FreeOptimizedSurface(D3DSurface *pSurface)
{
	OptimizedTile *pTile;
	DWORD i, nTiles;

	if(pSurface->m_pOptimized)
	{
		nTiles = pSurface->m_pOptimized->m_nTilesX * pSurface->m_pOptimized->m_nTilesY;
		for(i=0; i < nTiles; i++)
		{
			pTile = &pSurface->m_pOptimized->m_Tiles[i];

			if(pTile->m_pTexture)
				pTile->m_pTexture->Release();

			if(pTile->m_pSurface)
				pTile->m_pSurface->Release();
		}

		dfree(pSurface->m_pOptimized);
		pSurface->m_pOptimized = NULL;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FillOptimizedSurface   [0x10015500]
//
//	PURPOSE:	Copies the pixels of the surface to its tiles, in the
//				texture format.
//
// NEAR: 277 instructions, retail 274. The parts of the opaque pixels have
// another order, and pTile has another register. Tried: the order of the
// tile rectangle, MIN or if, and the order of the color parts.
// ----------------------------------------------------------------------- //

BOOL d3d_FillOptimizedSurface(D3DSurface *pSurface, TextureFormat *pFormat, DWORD transparentColor)
{
	DDSURFACEDESC2 desc;
	long rRight, rLeft, gRight, gLeft, bRight, bLeft;
	WORD alphaBits;
	long srcPitch, destPitch;
	WORD *pSrcBits;
	WORD *pSrcLine, *pDestLine, *pSrc, *pDest;
	DWORD x, y;
	OptimizedTile *pTile;
	long left, top, right, bottom;
	long nLines, nPixels, width;
	WORD color;

	if(g_ScreenFormat == 1)
	{
		rLeft = pFormat->m_555Shifts[0][1];
		rRight = pFormat->m_555Shifts[0][0];
		gLeft = pFormat->m_555Shifts[1][1];
		gRight = pFormat->m_555Shifts[1][0];
		bLeft = pFormat->m_555Shifts[2][1];
		bRight = pFormat->m_555Shifts[2][0];
	}
	else
	{
		rLeft = pFormat->m_565Shifts[0][1];
		rRight = pFormat->m_565Shifts[0][0];
		gLeft = pFormat->m_565Shifts[1][1];
		gRight = pFormat->m_565Shifts[1][0];
		bLeft = pFormat->m_565Shifts[2][1];
		bRight = pFormat->m_565Shifts[2][0];
	}

	alphaBits = pFormat->m_Masks[3];
	pSurface->m_bOptTransparent = (transparentColor != 0xFFFFFFFF);

	memset(&desc, 0, sizeof(desc));
	desc.dwSize = sizeof(desc);
	if(pSurface->m_pSurface->Lock(NULL, &desc, DDLOCK_WAIT | DDLOCK_READONLY, NULL) != DD_OK)
		goto Fail;

	srcPitch = desc.lPitch >> 1;
	pSrcBits = (WORD*)desc.lpSurface;

	for(x=0; x < pSurface->m_pOptimized->m_nTilesX; x++)
	{
		for(y=0; y < pSurface->m_pOptimized->m_nTilesY; y++)
		{
			pTile = &pSurface->m_pOptimized->m_Tiles[y*pSurface->m_pOptimized->m_nTilesX + x];

			memset(&desc, 0, sizeof(desc));
			desc.dwSize = sizeof(desc);
			if(pTile->m_pSurface->Lock(NULL, &desc, DDLOCK_WAIT | DDLOCK_WRITEONLY, NULL) != DD_OK)
			{
				pSurface->m_pSurface->Unlock(NULL);
				goto Fail;
			}

			destPitch = desc.lPitch >> 1;
			pDestLine = (WORD*)desc.lpSurface;

			left = x << 7;
			right = left + TILE_SIZE;
			if(right > (long)pSurface->m_Desc.dwWidth)
				right = pSurface->m_Desc.dwWidth;
			top = y << 7;
			bottom = top + TILE_SIZE;
			if(bottom > (long)pSurface->m_Desc.dwHeight)
				bottom = pSurface->m_Desc.dwHeight;

			pTile->m_Rect.left = left;
			pTile->m_Rect.top = top;
			pTile->m_Rect.right = right;
			pTile->m_Rect.bottom = bottom;

			pSrcLine = &pSrcBits[top*srcPitch + left];
			nLines = bottom - top;
			while(nLines--)
			{
				pSrc = pSrcLine;
				pDest = pDestLine;
				nPixels = right - left;

				if(transparentColor == 0xFFFFFFFF)
				{
					while(nPixels--)
					{
						color = *pSrc;
						*pDest = (WORD)((((color >> rRight) << rLeft) & pFormat->m_Masks[0]) |
							(((color >> gRight) << gLeft) & pFormat->m_Masks[1]) |
							(((color >> bRight) << bLeft) & pFormat->m_Masks[2]) |
							alphaBits);

						++pDest;
						++pSrc;
					}
				}
				else
				{
					while(nPixels--)
					{
						if(*pSrc == (WORD)transparentColor)
						{
							*pDest = 0;
						}
						else
						{
							color = *pSrc;
							*pDest = (WORD)((((color >> rRight) << rLeft) & pFormat->m_Masks[0]) |
								(((color >> gRight) << gLeft) & pFormat->m_Masks[1]) |
								(((color >> bRight) << bLeft) & pFormat->m_Masks[2]) |
								alphaBits);
						}

						++pDest;
						++pSrc;
					}
				}

				pSrcLine += srcPitch;
				pDestLine += destPitch;
			}

			pTile->m_pSurface->Unlock(NULL);
		}
	}

	pSurface->m_pSurface->Unlock(NULL);
	return(TRUE);

Fail:
	return(FALSE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_UnoptimizeSurface   [0x10015930]
// ----------------------------------------------------------------------- //

void d3d_UnoptimizeSurface(void *hSurface)
{
	D3DSurface *pSurface = (D3DSurface*)hSurface;

	if(pSurface)
		d3d_FreeOptimizedSurface(pSurface);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_OptimizeSurface   [0x100159b0]
//
//	PURPOSE:	Makes the tiles of a surface (if it has none) and copies
//				the pixels to them.
// ----------------------------------------------------------------------- //

DBOOL d3d_OptimizeSurface(void *hSurface, DWORD transparentColor)
{
	D3DSurface *pSurface = (D3DSurface*)hSurface;
	TextureFormat *pFormat;
	DWORD nTilesX, nTilesY, x, y;
	DWORD texWidth, texHeight;
	OptimizedTile *pTile;
	DDSURFACEDESC2 desc;

	if(!pSurface || !g_CV_OptimizeSurfaces || (g_D3DCaps.m_TriCaps.dwTextureCaps & D3DPTEXTURECAPS_SQUAREONLY))
		return(FALSE);

	pFormat = g_TextureFormats[TF_INTERFACE];
	if(!pFormat)
		return(FALSE);

	if(!pSurface->m_pOptimized)
	{
		nTilesX = pSurface->m_Desc.dwWidth >> 7;
		nTilesY = pSurface->m_Desc.dwHeight >> 7;

		if((nTilesX << 7) != pSurface->m_Desc.dwWidth)
			++nTilesX;

		if((nTilesY << 7) != pSurface->m_Desc.dwHeight)
			++nTilesY;

		if(!nTilesX && !nTilesY)
			return(FALSE);

		pSurface->m_pOptimized = (OptimizedSurface*)dalloc_z(sizeof(OptimizedSurface) + (nTilesX*nTilesY - 1)*sizeof(OptimizedTile));
		if(!pSurface->m_pOptimized)
			return(FALSE);

		pSurface->m_pOptimized->m_nTilesX = nTilesX;
		pSurface->m_pOptimized->m_nTilesY = nTilesY;

		for(x=0; x < nTilesX; x++)
		{
			texWidth = GetTileSize(pSurface->m_Desc.dwWidth - x*TILE_SIZE);

			for(y=0; y < nTilesY; y++)
			{
				texHeight = GetTileSize(pSurface->m_Desc.dwHeight - y*TILE_SIZE);

				pTile = &pSurface->m_pOptimized->m_Tiles[y*nTilesX + x];
				if(g_D3DCaps.m_TriCaps.dwTextureCaps & D3DPTEXTURECAPS_SQUAREONLY)
				{
					pTile->m_TexWidth = MAX(texWidth, texHeight);
					pTile->m_TexHeight = MAX(texWidth, texHeight);
				}
				else
				{
					pTile->m_TexWidth = texWidth;
					pTile->m_TexHeight = texHeight;
				}

				memset(&desc, 0, sizeof(desc));
				desc.dwSize = sizeof(desc);
				desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
				desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE;
				desc.ddsCaps.dwCaps2 = DDSCAPS2_TEXTUREMANAGE;
				desc.dwWidth = pTile->m_TexWidth;
				desc.dwHeight = pTile->m_TexHeight;
				memcpy(&desc.ddpfPixelFormat, &pFormat->m_PF, sizeof(DDPIXELFORMAT));

				if(g_pDirectDraw->CreateSurface(&desc, &pTile->m_pSurface, NULL) != DD_OK)
				{
					d3d_FreeOptimizedSurface(pSurface);
					return(FALSE);
				}

				if(pTile->m_pSurface->QueryInterface(IID_IDirect3DTexture2, (void**)&pTile->m_pTexture) != DD_OK)
				{
					d3d_FreeOptimizedSurface(pSurface);
					return(FALSE);
				}
			}
		}
	}

	if(!d3d_FillOptimizedSurface(pSurface, pFormat, transparentColor))
	{
		d3d_FreeOptimizedSurface(pSurface);
		return(FALSE);
	}

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_StartOptimized2D   [0x10015e10]
// ----------------------------------------------------------------------- //

DBOOL d3d_StartOptimized2D()
{
	if(!g_pD3DDevice || !g_bIn3D)
		return(FALSE);

	if(g_bInOptimized2D)
		return(TRUE);

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, FALSE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, FALSE);

	if(!g_CV_FilterOptimized && g_CV_Bilinear)
	{
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_POINT);
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTFP_POINT);
	}

	d3d_SetTextureModulate();
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);

	g_bInOptimized2D = TRUE;
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_EndOptimized2D   [0x10015ef0]
// ----------------------------------------------------------------------- //

void d3d_EndOptimized2D()
{
	if(!g_pD3DDevice || !g_bIn3D || !g_bInOptimized2D)
		return;

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, TRUE);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);

	if(!g_CV_FilterOptimized && g_CV_Bilinear)
	{
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTFP_POINT);
	}

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);

	g_bInOptimized2D = FALSE;
#ifdef KISSSRC_MODERN
	// M-8: the filters of the 3D textures again.
	d3dm_SetFilters(TRUE);
#endif
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_IsInOptimized2D   [0x10015fb0]
// ----------------------------------------------------------------------- //

DBOOL d3d_IsInOptimized2D()
{
	return((DBOOL)g_bInOptimized2D);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_BlitOptimized   [0x10015fc0]
//
//	PURPOSE:	Draws the tiles of an optimized surface as polygons.
//
//	RETAIL BUG: GetTexture adds a reference to the old texture, and the
//				function does not release it.
//
// NEAR: 377 instructions, retail 374. Retail stores the texture sizes to
// the stack before each division, and it has other stack slots.
// ----------------------------------------------------------------------- //

void d3d_BlitOptimized(BlitRequest *pRequest)
{
	OptimizedSurface *pOpt;
	RECT *pSrcRect, *pDestRect;
	float srcWidth, srcHeight, destWidth, destHeight;
	LPDIRECT3DTEXTURE2 pOldTexture;
	D3DTLVERTEX verts[4];
	long x, y, xEnd, yEnd, tileX;
	OptimizedTile *pTile;
	float left, top, right, bottom;
	float uLeft, vTop, uRight, vBottom;
	DWORD bFog;
	BYTE alpha;

	pOpt = pRequest->m_pSurface->m_pOptimized;
	if(!pOpt)
		return;

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, pRequest->m_pSurface->m_bOptTransparent);

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_FOGENABLE, &bFog);
	if(bFog)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);

	if((pRequest->m_BlitOptions & BLIT_ADDITIVE) && g_D3DCaps.m_bSaturate == TRUE)
	{
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
	}
	else
	{
		DWORD blend;

		g_pD3DDevice->GetRenderState(D3DRENDERSTATE_SRCBLEND, &blend);
		if(blend != D3DBLEND_SRCALPHA)
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);

		g_pD3DDevice->GetRenderState(D3DRENDERSTATE_DESTBLEND, &blend);
		if(blend != D3DBLEND_INVSRCALPHA)
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
	}

	pSrcRect = pRequest->m_pSrcRect;

	srcWidth = (float)(pSrcRect->right - pSrcRect->left);
	srcHeight = (float)(pSrcRect->bottom - pSrcRect->top);
	pDestRect = pRequest->m_pDestRect;
	destWidth = (float)(pDestRect->right - pDestRect->left);
	destHeight = (float)(pDestRect->bottom - pDestRect->top);

	verts[0].color = verts[1].color = verts[2].color = verts[3].color = 0xFFFFFFFF;

	alpha = (BYTE)(pRequest->m_Alpha * 255.0f);
	((BYTE*)&verts[0].color)[3] = ((BYTE*)&verts[1].color)[3] =
		((BYTE*)&verts[2].color)[3] = ((BYTE*)&verts[3].color)[3] = alpha;

	verts[0].rhw = verts[1].rhw = verts[2].rhw = verts[3].rhw = 1.0f;

	pOldTexture = NULL;
	g_pD3DDevice->GetTexture(0, &pOldTexture);

	for(x=pSrcRect->left; x < pSrcRect->right; x=xEnd)
	{
		tileX = x / TILE_SIZE;
		xEnd = x + TILE_SIZE;
		pTile = &pOpt->m_Tiles[tileX];
		xEnd = MIN(pTile->m_Rect.right, MIN(xEnd, pSrcRect->right));

		for(y=pSrcRect->top; y < pSrcRect->bottom; y=yEnd)
		{
			pTile = &pOpt->m_Tiles[(y / TILE_SIZE)*pOpt->m_nTilesX + tileX];
			yEnd = y + TILE_SIZE;
			yEnd = MIN(pTile->m_Rect.bottom, MIN(yEnd, pSrcRect->bottom));

			left = (float)(x - pSrcRect->left) / srcWidth * destWidth + (float)pDestRect->left;
			right = (float)(xEnd - pSrcRect->left) / srcWidth * destWidth + (float)pDestRect->left;
			top = (float)(y - pSrcRect->top) / srcHeight * destHeight + (float)pDestRect->top;
			bottom = (float)(yEnd - pSrcRect->top) / srcHeight * destHeight + (float)pDestRect->top;

			uLeft = (float)(x - pTile->m_Rect.left) / (float)pTile->m_TexWidth;
			uRight = (float)(xEnd - pTile->m_Rect.left) / (float)pTile->m_TexWidth;
			vTop = (float)(y - pTile->m_Rect.top) / (float)pTile->m_TexHeight;
			vBottom = (float)(yEnd - pTile->m_Rect.top) / (float)pTile->m_TexHeight;

			left = MAX(0.0f, left - g_OptimizedOffset);
			top = MAX(0.0f, top - g_OptimizedOffset);
			right = MAX(0.0f, right - g_OptimizedOffset);
			bottom = MAX(0.0f, bottom - g_OptimizedOffset);

			verts[0].sx = left;
			verts[0].sy = top;
			verts[0].sz = 1.0f;
			verts[0].tu = uLeft;
			verts[0].tv = vTop;

			verts[1].sx = right;
			verts[1].sy = top;
			verts[1].sz = 1.0f;
			verts[1].tu = uRight;
			verts[1].tv = vTop;

			verts[2].sx = right;
			verts[2].sy = bottom;
			verts[2].sz = 1.0f;
			verts[2].tu = uRight;
			verts[2].tv = vBottom;

			verts[3].sx = left;
			verts[3].sy = bottom;
			verts[3].sz = 1.0f;
			verts[3].tu = uLeft;
			verts[3].tv = vBottom;

			g_pD3DDevice->SetTexture(0, pTile->m_pTexture);
			g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, verts, 4,
				D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT);
		}
	}

	g_pD3DDevice->SetTexture(0, pOldTexture);

	if(bFog)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, TRUE);
}
