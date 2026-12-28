// d3d_surface.cpp -- 2D surfaces and the screen.
//
// d3d.ren 0x10016330 .. 0x10016be0: 12 functions, 2224 bytes.
//
// Surfaces and the screen: CreateSurface, DeleteSurface, GetSurfaceInfo,
// Lock/UnlockSurface, LockScreen, UnlockScreen, the non-optimized blit
// (0x10016610), BlitToScreen, MakeScreenShot ("wb"), GetScreenFormat and
// SwapBuffers.
//
// Evidence: Register entry 0x10016614 is called from 0x10016710. The
// strings after 0x10016760 come before the new pool at 0x10016be0. The
// .bss 0x10046200 .. 0x10046213 (the screen lock) is only used here.
//
// Related source: PH d3d_surface.cpp
//
// Functions (retail address, size, name):
//   0x10016330   304  d3d_CreateSurface (0xa8)
//   0x10016460    48  d3d_DeleteSurface (0xac)
//   0x10016490    48  d3d_GetSurfaceInfo (0xb0)
//   0x100164c0    80  d3d_LockSurface (0xb4)
//   0x10016510    32  d3d_UnlockSurface (0xb8)
//   0x10016530   160  d3d_LockScreen (0xc4)
//   0x100165d0    64  d3d_UnlockScreen (0xc8)
//   0x10016610   256  d3d_BlitNormal (register entry 0x10016614)
//   0x10016710    80  d3d_BlitToScreen (0xcc)
//   0x10016760   736  d3d_MakeScreenShot (0xd0)
//   0x10016a40    16  d3d_GetScreenFormat (0xa4)
//   0x10016a50   400  d3d_SwapBuffers (0x9c)


// Includes...

#include "r_types.h"
#include <stdio.h>
#include <string.h>
#include "d3d_state.h"
#include "rgbimage.h"


// Globals...

long	g_bScreenLocked = 0;			// 0x10046200
RECT	g_ScreenLockRect;				// 0x10046204


void	d3d_UpdateGammaRamp();			// KISS 0x1001f0e0 (d3d_gamma.cpp)


// Functions...

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_CreateSurface   [0x10016330]
//
//	PURPOSE:	Makes a 2D surface in system memory.
// ----------------------------------------------------------------------- //

void* d3d_CreateSurface(int width, int height)
{
	DDSURFACEDESC2 desc;
	LPDIRECTDRAWSURFACE4 pDDSurface;
	D3DSurface *pSurface;
	DDCOLORKEY colorKey;

	if(!g_pDirectDraw)
		return(NULL);

	if(!width || !height)
		return(NULL);

	memset(&desc, 0, sizeof(desc));
	desc.dwSize = sizeof(desc);
	desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
	desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
	desc.dwWidth = width;
	desc.dwHeight = height;
#ifdef KISSSRC_MODERN
	// M-7: 5-6-5 on a 32-bit screen.
	d3dm_SurfaceDesc(&desc);
#endif

	if(g_pDirectDraw->CreateSurface(&desc, &pDDSurface, NULL) != DD_OK)
		return(NULL);

	pSurface = (D3DSurface*)dalloc_z(sizeof(D3DSurface));
	if(!pSurface)
	{
		pDDSurface->Release();
		return(NULL);
	}

	pSurface->m_pSurface = pDDSurface;

	colorKey.dwColorSpaceHighValue = colorKey.dwColorSpaceLowValue = 0;
	pDDSurface->SetColorKey(DDCKEY_SRCBLT, &colorKey);
	pSurface->m_TransparentColor = 0;

	memset(&pSurface->m_Desc, 0, sizeof(pSurface->m_Desc));
	pSurface->m_Desc.dwSize = sizeof(pSurface->m_Desc);
	pDDSurface->GetSurfaceDesc(&pSurface->m_Desc);

	return(pSurface);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DeleteSurface   [0x10016460]
// ----------------------------------------------------------------------- //

void d3d_DeleteSurface(void *hSurface)
{
	D3DSurface *pSurface = (D3DSurface*)hSurface;

	if(!pSurface)
		return;

	d3d_FreeOptimizedSurface(pSurface);
#ifdef KISSSRC_MODERN
	d3dm_FreeSurface(pSurface);
#endif
	pSurface->m_pSurface->Release();
	dfree(pSurface);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetSurfaceInfo   [0x10016490]
// ----------------------------------------------------------------------- //

void d3d_GetSurfaceInfo(void *hSurface, DWORD *pWidth, DWORD *pHeight, int *pPitch)
{
	D3DSurface *pSurface = (D3DSurface*)hSurface;

	if(pSurface)
	{
		if(pWidth)
			*pWidth = pSurface->m_Desc.dwWidth;

		if(pHeight)
			*pHeight = pSurface->m_Desc.dwHeight;

		if(pPitch)
			*pPitch = pSurface->m_Desc.lPitch;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_LockSurface   [0x100164c0]
// ----------------------------------------------------------------------- //

void* d3d_LockSurface(void *hSurface)
{
	D3DSurface *pSurface = (D3DSurface*)hSurface;
	DDSURFACEDESC2 desc;

	if(!pSurface)
		return(NULL);

	desc.dwSize = sizeof(desc);
	if(pSurface->m_pSurface->Lock(NULL, &desc, 0, NULL) == DD_OK)
		return(desc.lpSurface);
	else
		return(NULL);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_UnlockSurface   [0x10016510]
// ----------------------------------------------------------------------- //

void d3d_UnlockSurface(void *hSurface)
{
	D3DSurface *pSurface = (D3DSurface*)hSurface;

	if(!pSurface)
		return;

#ifdef KISSSRC_MODERN
	// M-7: the 32-bit copy must be made again.
	pSurface->m_bMirrorDirty = TRUE;
#endif
	pSurface->m_pSurface->Unlock(NULL);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_LockScreen   [0x10016530]
// ----------------------------------------------------------------------- //

DBOOL d3d_LockScreen(int left, int top, int right, int bottom, void **pData, long *pPitch)
{
	DDSURFACEDESC2 desc;

#ifdef KISSSRC_MODERN
	if(g_bScreen32)
		return((DBOOL)d3dm_LockScreen(left, top, right, bottom, pData, pPitch));
#endif
	if(!g_pBackBuffer || g_bScreenLocked)
		return(FALSE);

	g_ScreenLockRect.left = left;
	g_ScreenLockRect.top = top;
	g_ScreenLockRect.right = right;
	g_ScreenLockRect.bottom = bottom;

	desc.dwSize = sizeof(desc);
	if(g_pBackBuffer->Lock(&g_ScreenLockRect, &desc, DDLOCK_WAIT, NULL) == DD_OK)
	{
		if(pData)
			*pData = desc.lpSurface;

		if(pPitch)
			*pPitch = desc.lPitch;

		g_bScreenLocked = 1;
		return(TRUE);
	}
	else
	{
		return(FALSE);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_UnlockScreen   [0x100165d0]
// ----------------------------------------------------------------------- //

void d3d_UnlockScreen()
{
#ifdef KISSSRC_MODERN
	if(g_bScreen32)
	{
		d3dm_UnlockScreen();
		return;
	}
#endif
	if(!g_pBackBuffer || !g_bScreenLocked)
		return;

	g_pBackBuffer->Unlock(&g_ScreenLockRect);
	g_bScreenLocked = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_BlitNormal   [0x10016610]
//
//	PURPOSE:	Blits a surface to the back buffer with DirectDraw.
//
// NEAR: only the stack places of the locals differ. Retail has srcRect at
// -0x2c, colorKey at -0x1c and destRect at -0x14; ours has destRect at
// -0x1c and colorKey at -0xc. Tried: other declaration orders, colorKey
// in the inner block, colorKey at function scope (first, last, between
// the two RECTs), the color key code in an inline function, struct
// copies of the RECTs. The declaration order has no effect on the
// stack places.
// ----------------------------------------------------------------------- //

void d3d_BlitNormal(BlitRequest *pRequest)
{
	D3DSurface *pSurface;
	RECT srcRect, destRect, *pRect;
	DDBLTFX fx;
	DWORD flags;

#ifdef KISSSRC_MODERN
	if(g_bScreen32)
	{
		d3dm_BlitNormal(pRequest);
		return;
	}
#endif
	pSurface = pRequest->m_pSurface;

	if(g_bIn3D)
	{
		AddDebugMessage(20, "Warning: drawing a nonoptimized surface while in 3D mode.");
		if(g_pD3DDevice)
			g_pD3DDevice->EndScene();
	}

	pRect = pRequest->m_pSrcRect;
	srcRect.left = pRect->left;
	srcRect.top = pRect->top;
	srcRect.right = pRect->right;
	srcRect.bottom = pRect->bottom;
	pRect = pRequest->m_pDestRect;
	destRect.left = pRect->left;
	destRect.top = pRect->top;
	destRect.right = pRect->right;
	destRect.bottom = pRect->bottom;
	fx.dwSize = sizeof(fx);

	flags = 0;
	if(pRequest->m_BlitOptions & BLIT_TRANSPARENT)
	{
		if(pSurface->m_TransparentColor != pRequest->m_TransparentColor)
		{
			DDCOLORKEY colorKey;

			colorKey.dwColorSpaceLowValue = pRequest->m_TransparentColor;
			colorKey.dwColorSpaceHighValue = pRequest->m_TransparentColor;
			pSurface->m_pSurface->SetColorKey(DDCKEY_SRCBLT, &colorKey);
			pSurface->m_TransparentColor = pRequest->m_TransparentColor;
		}

		flags = DDBLT_KEYSRC;
	}

	g_pBackBuffer->Blt(&destRect, pSurface->m_pSurface, &srcRect, flags, &fx);

	if(g_bIn3D)
	{
		if(g_pD3DDevice)
			g_pD3DDevice->BeginScene();
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_BlitToScreen   [0x10016710]
// ----------------------------------------------------------------------- //

void d3d_BlitToScreen(void *pParams)
{
	BlitRequest *pRequest = (BlitRequest*)pParams;

	if(!g_pBackBuffer || !pRequest || !pRequest->m_pSurface)
		return;

	if(pRequest->m_pSurface->m_pOptimized && g_bInOptimized2D && g_bIn3D)
		d3d_BlitOptimized(pRequest);
	else
		d3d_BlitNormal(pRequest);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_MakeScreenShot   [0x10016760]
//
//	PURPOSE:	Writes the back buffer to a 24-bit BMP file.
// ----------------------------------------------------------------------- //

void d3d_MakeScreenShot(char *pFilename)
{
	DDSURFACEDESC2 desc;
	DWORD width, height, x, y, imageSize;
	FILE *fp;
	BITMAPFILEHEADER fileHeader;
	BITMAPINFOHEADER infoHeader;
	long pitch;
	WORD *pBits, *pLine;
	WORD color;
	unsigned char r, g, b;

#ifdef KISSSRC_MODERN
	if(g_bScreen32)
	{
		d3dm_MakeScreenShot(pFilename);
		return;
	}
#endif
	if(!g_pBackBuffer)
		return;

	memset(&desc, 0, sizeof(desc));
	desc.dwSize = sizeof(desc);
	g_pBackBuffer->GetSurfaceDesc(&desc);

	width = desc.dwWidth;
	height = desc.dwHeight;
	imageSize = width * height;

	fp = fopen(pFilename, "wb");
	if(!fp)
		return;

	memset(&fileHeader, 0, sizeof(fileHeader));
	memset(&infoHeader, 0, sizeof(infoHeader));

	fileHeader.bfType = 0x4d42;
	fileHeader.bfSize = imageSize*3 + sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
	fileHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);

	infoHeader.biSize = sizeof(BITMAPINFOHEADER);
	infoHeader.biWidth = width;
	infoHeader.biHeight = height;
	infoHeader.biPlanes = 1;
	infoHeader.biBitCount = 24;
	infoHeader.biCompression = BI_RGB;

	fwrite(&fileHeader, sizeof(fileHeader), 1, fp);
	fwrite(&infoHeader, sizeof(infoHeader), 1, fp);

	desc.dwSize = sizeof(desc);
	if(g_pBackBuffer->Lock(NULL, &desc, DDLOCK_WAIT, NULL) == DD_OK)
	{
		pitch = desc.lPitch >> 1;
		pBits = (WORD*)desc.lpSurface;

		// The BMP lines go from the bottom to the top.
		y = height;
		while(y > 0)
		{
			--y;
			pLine = &pBits[y * pitch];

			if(!g_ScreenFormat)
			{
				// 565
				for(x=0; x < width; x++)
				{
					color = *pLine++;
					r = (unsigned char)((color >> 11) << 3);
					g = (unsigned char)(((color >> 5) & 0x3F) << 2);
					b = (unsigned char)((color & 0x1F) << 3);

					fwrite(&b, 1, 1, fp);
					fwrite(&g, 1, 1, fp);
					fwrite(&r, 1, 1, fp);
				}
			}
			else
			{
				// 555
				for(x=0; x < width; x++)
				{
					color = *pLine++;
					r = (unsigned char)((color >> 10) << 3);
					g = (unsigned char)(((color >> 5) & 0x1F) << 3);
					b = (unsigned char)((color & 0x1F) << 3);

					fwrite(&b, 1, 1, fp);
					fwrite(&g, 1, 1, fp);
					fwrite(&r, 1, 1, fp);
				}
			}
		}

		g_pBackBuffer->Unlock(NULL);
		fclose(fp);
		return;
	}

	fclose(fp);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetScreenFormat   [0x10016a40]
// ----------------------------------------------------------------------- //

DWORD d3d_GetScreenFormat()
{
	return(g_ScreenFormat);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SwapBuffers   [0x10016a50]
//
//	PURPOSE:	Shows the frame. Full screen: a flip. Windowed: a blit to
//				the client area of the window.
//
// The Flip call is in the else of "if(g_pWindowPrimary)" (with an early
// return, the blocks are in a different order). "srcRect.top" gets its
// value before "srcRect.left" (the store order of retail).
//
// ----------------------------------------------------------------------- //

void d3d_SwapBuffers()
{
	RECT rect, srcRect, destRect;
	POINT pt;
	DDBLTFX fx;
	HWND hWnd;

	if(!g_pFrontBuffer)
		return;

#ifdef KISSSRC_MODERN
	// M-21: Direct3D 9 shows the screen, for all the kinds of window.
	ddemu_Present();
	return;
#endif
	d3d_UpdateGammaRamp();

	if(g_pWindowPrimary)
	{
		if(g_bWindowed)
		{
			GetClientRect(g_hWnd, &rect);
			pt.x = rect.left;
			pt.y = rect.top;
			ClientToScreen(g_hWnd, &pt);
		}
		else
		{
			hWnd = GetDesktopWindow();
			GetWindowRect(hWnd, &rect);
			pt.x = rect.left;
			pt.y = rect.top;
		}

		srcRect.top = srcRect.left = 0;
		srcRect.right = g_ScreenWidth;
		srcRect.bottom = g_ScreenHeight;

		destRect.left = pt.x;
		destRect.top = pt.y;
		destRect.right = pt.x + g_ScreenWidth*g_ScreenScaleX;
		destRect.bottom = pt.y + g_ScreenHeight*g_ScreenScaleY;

		memset(&fx, 0, sizeof(fx));
		fx.dwSize = sizeof(fx);
		g_pWindowPrimary->Blt(&destRect, g_pFrontBuffer, &srcRect, DDBLT_WAIT, &fx);
	}
	else
	{
		g_pFrontBuffer->Flip(NULL, DDFLIP_WAIT);
	}
}


// KISS 0x1002278e (RenderStruct 0xe4; name ours).
void d3d_GetNumBackBuffers(DWORD *pNumBackBuffers)
{
	DDSURFACEDESC2 ddsd;

	memset(&ddsd, 0, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	IDirectDrawSurface4_GetSurfaceDesc(g_pFrontBuffer, &ddsd);
	*pNumBackBuffers = ddsd.dwBackBufferCount;
}


// ----------------------------------------------------------------------- //
//	CLASS:		CImageScaler   (name ours)
//
//	PURPOSE:	Copies an image to an image of a different size.
// ----------------------------------------------------------------------- //

class CImageScaler
{
public:

	void	Scale(CRGBImage *pSrc, CRGBImage *pDest);		// 0x10022371
};


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_WriteScreenPCX   [KISS 0x10021c36]
//
//	PURPOSE:	Writes a small copy of the back buffer to a PCX file with
//				256 colors.
//
//	RETAIL BUG: the function reads the pixels after it unlocks the surface.
// ----------------------------------------------------------------------- //

// NEAR: the same instructions. In the loop that makes the 8-bit palette,
// retail has the pointer in ecx and the scale in edx, not edi and ecx.
void d3d_WriteScreenPCX(char *pFilename, DWORD width, DWORD height)
{
	DDSURFACEDESC2 desc;
	DWORD screenWidth, screenHeight, nPixels, i;
	long pitch;
	void *pBits;
	WORD *pMap, *pDest;
	BYTE *pOut;
	DWORD rShift, gBits;
	BYTE r, g, b;
	int gScale;
	BYTE palette[256*3];

	if(!g_pBackBuffer)
		return;

	memset(&desc, 0, sizeof(desc));
	desc.dwSize = sizeof(desc);
	g_pBackBuffer->GetSurfaceDesc(&desc);
	screenWidth = desc.dwWidth;
	screenHeight = desc.dwHeight;

#ifdef KISSSRC_MODERN
	// M-7: the 5-6-5 copy of the 32-bit screen. The copy stays after the
	// screen is unlocked, thus the retail bug below is not here.
	if(!d3dm_LockScreen(0, 0, screenWidth, screenHeight, &desc.lpSurface, &desc.lPitch))
		return;

	d3dm_UnlockScreen();
#else
	desc.dwSize = sizeof(desc);
	if(g_pBackBuffer->Lock(NULL, &desc, DDLOCK_WAIT, NULL) != DD_OK)
		return;

	g_pBackBuffer->Unlock(NULL);
#endif

	nPixels = width * height;
	pBits = desc.lpSurface;
	pitch = desc.lPitch >> 1;
	pDest = (WORD*)dalloc(nPixels * sizeof(WORD));

	rShift = 10;
	gBits = 5;
	if(!g_ScreenFormat)
	{
		rShift = 11;
		gBits = 6;
	}

	// Make the small image.
	CRGBImage src;
	src.Init(pBits, pitch * screenHeight, screenWidth, screenHeight, desc.lPitch, 5, gBits, 5, rShift, 5, 0, 2);

	CRGBImage dest;
	dest.Init(pDest, nPixels, width, height, width * 2, 5, gBits, 5, rShift, 5, 0, 2);

	CImageScaler scaler;
	scaler.Scale(&src, &dest);

	// Find its colors.
	CColorHistogram histogram;
	histogram.Create(pDest, nPixels, width, height, width * 2, 5, gBits, 5, rShift, 5, 0, 2);

	memset(palette, 0, sizeof(palette));
	CColorQuantizer quantizer;
	if(quantizer.Quantize(&histogram, palette, 256) > 256)
		AddMessage("The world has broken.  Could not save PCX.");

	pOut = (BYTE*)dalloc(nPixels);
	pMap = histogram.m_pCounts;
	for(i=0; i < nPixels; i++)
	{
		dest.GetRGB(i, r, g, b);
		pOut[i] = (BYTE)pMap[(WORD)(r << rShift) | (WORD)(g << 5) | b];
	}

	// The palette has 8 bits for each part.
	gScale = 8;
	if(!g_ScreenFormat)
		gScale = 4;

	for(i=0; i < 256; i++)
	{
		palette[i*3] *= 8;
		palette[i*3+1] *= gScale;
		palette[i*3+2] *= 8;
	}

	CPCXFile pcx;
	pcx.Save(pFilename, pOut, width, height, width, palette);

	if(pDest)
		dfree(pDest);

	if(pOut)
		dfree(pOut);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CImageScaler::Scale   [KISS 0x10022371]
// ----------------------------------------------------------------------- //

void CImageScaler::Scale(CRGBImage *pSrc, CRGBImage *pDest)
{
	DWORD x, y, srcX, srcY;
	float scaleX, scaleY;
	BYTE r, g, b;

	scaleY = (float)pSrc->m_Height / (float)pDest->m_Height;
	scaleX = (float)pSrc->m_Width / (float)pDest->m_Width;

	for(y=0; y < pDest->m_Height; y++)
	{
		srcY = (DWORD)floor(y * scaleY);

		for(x=0; x < pDest->m_Width; x++)
		{
			srcX = (DWORD)floor(x * scaleX);
			pSrc->GetRGB(srcX, srcY, r, g, b);
			pDest->SetRGB(x, y, r, g, b);
		}
	}
}
