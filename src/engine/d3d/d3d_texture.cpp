// d3d_texture.cpp -- pixel formats, palettes and textures.
//
// d3d.ren (KISS) 0x100227d0 .. 0x10025980.
//
// The texture formats of the device (EnumTextureFormats, the selection of
// the formats), the palettes, the upload of the mipmaps, the RTextures,
// the lightmap textures, BindTexture, UnbindTexture, ReleaseTexture and
// SetMasterTexture. The addresses are those of KISS.
//
// Different from Shogo: 32-bit textures, the limits on the size and on the
// aspect ratio, more than one RTexture for a texture (one for each stage),
// the detail textures, and no counters of the uploads.


// Includes...

#include "r_types.h"
#include <string.h>
#include <math.h>
#include "d3d_state.h"
#define ASSERT(x)		// struct_bank.h needs it.


// Defines...

// The texture format groups (TF_, g_TextureFormats) are in d3d_state.h.

#define NUM_LM_SIZES	4
#define MAX_START_MIP	3

// DDSCAPS2_ flags that the DirectX 6 header does not have.
#define CAPS2_OPAQUE		0x80
#define CAPS2_DONOTPERSIST	0x40000


// Structures...

// What a texture format must have to be selected (0x18 bytes).
struct FormatSpec
{
	DWORD			m_nRBits;
	DWORD			m_nGBits;
	DWORD			m_nBBits;
	DWORD			m_nABits;			// Not compared.
	DWORD			m_FlagsOn;			// One of these flags must be set.
	DWORD			m_FlagsOff;			// None of these flags must be set.
};


// The palette of a palettized texture (0x414 bytes).
struct PaletteData
{
	WORD					m_Colors[2][256];	// 0x000 (without, with the alpha bits)
	LPDIRECTDRAWPALETTE		m_pDDPalette;		// 0x400
	DLink					m_Link;				// 0x404 (in g_PaletteList)
	void					*m_pSharedTexture;	// 0x410
};


// TextureData m_Flags.
#define TD_FULLBRITE	1		// The texture has fullbrite colors.
#define TD_ALPHA		2		// The texture has alpha.
#define TD_NOPALETTE	0x20	// Do not use the master palette.

// What d3d_CreateTextureSurface makes (the first fields of an RTexture).
struct TextureSurfaceInfo
{
	float					m_fInvWidth;		// 0x00
	float					m_fInvHeight;		// 0x04
	LPDIRECT3DTEXTURE2		m_pD3DTexture;		// 0x08
	LPDIRECTDRAWSURFACE4	m_pSurface;			// 0x0c
	DWORD					m_MemoryUse;		// 0x10
	WORD					m_FrameCode;		// 0x14
	WORD					m_Pad16;			// 0x16
	DWORD					m_Unknown18;		// 0x18
};

// The lightmap surface of a polygon (lmworld.cpp), as this file uses it.
struct LMTexture
{
	BYTE					m_Pad00[0x18];
	LPDIRECTDRAWSURFACE4	m_pSurface;			// 0x18 (the lightmap with the static lights)
};


// What d3d_CreateRTexture makes a texture from.
struct TextureSource
{
	SharedTexture	*m_pSharedTexture;	// 0x00
	TextureData		*m_pData;			// 0x04
	DWORD			m_Stage;			// 0x08
};

// One color of the engine's texture palette (4 bytes).
struct PaletteColor
{
	BYTE	a, r, g, b;
};

// RenderStruct GetTexture, as this file calls it. The second argument is
// a pointer (render.h says DBOOL).
typedef void* (*GetTextureFn)(void *pTexture, DWORD *pUnknown);


#include "common_draw.h"


BOOL	lm_AddDynamicLights(WorldPoly *pPoly, WORD *pSrc, long srcPitch,
	DWORD width, DWORD height, WORD *pDest, long destPitch);	// 0x10031660 (lightmap.cpp)
void	lm_InitClampTable();									// 0x10031630 (lightmap.cpp)


// Globals...

// .data
DECLARE_DLINK(g_TextureFormatList);		// 0x10045c70
DECLARE_DLIST(g_PaletteList);			// 0x10045c80
DECLARE_DLINK(g_TextureList);			// 0x10045c90
DWORD				g_LMSizes[NUM_LM_SIZES] = {4, 8, 16, 32};						// 0x10045c9c
float				g_LMInvSizes[NUM_LM_SIZES] = {0.25f, 0.125f, 0.0625f, 0.03125f};	// 0x10045cac
DWORD				g_LMCounts[NUM_LM_SIZES] = {125, 72, 24, 10};					// 0x10045cbc

// .bss (in the reverse order of the addresses)
static DWORD		g_bTexturesInitted;					// 0x10167424
BYTE				g_Alpha4To8[16];					// 0x10167414 (a 4-bit alpha to 8 bits)
TextureFormat		*g_TextureFormats[NUM_TF];			// 0x10167400
DLink				g_LMTextureLists[NUM_LM_SIZES];		// 0x101673d0
float				g_TextureScale[2][2];				// 0x101673c0
StructBank			g_RTextureBank;						// 0x101673a0
RTexture			*g_pCurTexture[2];					// 0x10167394
PaletteData			*g_pMasterPalette;					// 0x10167390
RTexture			*g_pLMTextures[NUM_LM_SIZES];		// 0x10167380
BYTE				g_PaletteRemap[256];				// 0x10167280


// Functions...

static void d3d_FreeTexture(RTexture *pTexture, BOOL bForce);


// Round to the nearest integer in the mode of the FPU.
inline long RoundF(float f)
{
	long n;
	__asm fld f
	__asm fistp n
	return n;
}


// RoundF, but the result is a WORD. The DirectDraw palette loop of
// d3d_GetPaletteData uses it: then icl compares the WORD without the
// extra "and eax,0xffff" (as retail). The 16-bit loop uses RoundF.
inline WORD RoundW(float f)
{
	long n;
	__asm fld f
	__asm fistp n
	return (WORD)n;
}

// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetPaletteData   [0x100227d0]
//
//	PURPOSE:	Returns the palette data of a texture. Makes it if the
//				texture does not have it. If bCreateDDPalette is TRUE, it
//				also makes the DirectDraw palette.
// ----------------------------------------------------------------------- //

#ifdef KISSSRC_MODERN
static void d3d_FreePaletteData(PaletteData *pData);

#endif
PaletteData* d3d_GetPaletteData(void *pTexture, BOOL bCreateDDPalette)
{
	PaletteData *pData;
	PaletteColor *pPalette, *pCur;
	TextureFormat *pFormat;
	DWORD i, j;
	WORD rAdd, gAdd, bAdd;
	WORD r, g, b;
	WORD rBits, gBits, bBits;
	WORD *pColor;
	WORD val;
	PALETTEENTRY entries[256];

	pData = (PaletteData*)g_pStruct->GetTextureRenderData(pTexture);
	if(!pData)
	{
		pPalette = (PaletteColor*)g_pStruct->GetTextureRect(pTexture);
		if(!pPalette)
			return(NULL);

		pData = (PaletteData*)dalloc(sizeof(PaletteData));
		if(!pData)
			return(NULL);

		pData->m_Link.m_pData = pData;
		pData->m_pSharedTexture = pTexture;
		pData->m_pDDPalette = NULL;
		dl_AddHead(&g_PaletteList, &pData->m_Link, pData);

		for(i=0; i < 2; i++)
		{
			pFormat = g_TextureFormats[i];

			rAdd = (WORD)(1 << (pFormat->m_nRBits - 1));
			gAdd = (WORD)(1 << (pFormat->m_nGBits - 1));
			bAdd = (WORD)(1 << (pFormat->m_nBBits - 1));

			pColor = pData->m_Colors[i];
			pCur = pPalette;
			for(j=0; j < 256; j++)
			{
				r = (WORD)RoundF((float)((WORD)pCur->r + rAdd) * g_CV_ColorScale);
				if(r > 255)
					r = 255;
				rBits = (WORD)(((r >> pFormat->m_8888Shifts[0][0]) << pFormat->m_8888Shifts[0][1]) & pFormat->m_Masks[0]);

				g = (WORD)RoundF((float)((WORD)pCur->g + gAdd) * g_CV_ColorScale);
				if(g > 255)
					g = 255;
				gBits = (WORD)(((g >> pFormat->m_8888Shifts[1][0]) << pFormat->m_8888Shifts[1][1]) & pFormat->m_Masks[1]);

				b = (WORD)RoundF((float)((WORD)pCur->b + bAdd) * g_CV_ColorScale);
				if(b > 255)
					b = 255;
				bBits = (WORD)(((b >> pFormat->m_8888Shifts[2][0]) << pFormat->m_8888Shifts[2][1]) & pFormat->m_Masks[2]);

				*pColor = rBits | gBits | bBits;
				pCur++;
				pColor++;
			}

			// The last colors are the transparent ones.
			val = (WORD)pFormat->m_PF.dwRGBAlphaBitMask;
			for(j=246; j < 256; j++)
				pData->m_Colors[i][j] |= val;
		}

		g_pStruct->SetTextureRenderData(pTexture, pData);
	}

	if(bCreateDDPalette && !pData->m_pDDPalette)
	{
		pPalette = (PaletteColor*)g_pStruct->GetTextureRect(pTexture);
		if(!pPalette)
			return(NULL);

		for(i=0; i < 256; i++)
		{
			val = RoundW((float)(DWORD)pPalette[i].r * g_CV_ColorScale);
			entries[i].peRed = (BYTE)(val > 255 ? 255 : val);

			val = RoundW((float)(DWORD)pPalette[i].g * g_CV_ColorScale);
			entries[i].peGreen = (BYTE)(val > 255 ? 255 : val);

			val = RoundW((float)(DWORD)pPalette[i].b * g_CV_ColorScale);
			entries[i].peBlue = (BYTE)(val > 255 ? 255 : val);
			entries[i].peFlags = 0;
		}

		// RETAIL BUG: If CreatePalette fails, the palette data stays on
		// the texture and in g_PaletteList, but this returns NULL.
#ifdef KISSSRC_MODERN
		if(g_pDirectDraw->CreatePalette(DDPCAPS_8BIT|DDPCAPS_ALLOW256, entries, &pData->m_pDDPalette, NULL) != DD_OK)
		{
			pData->m_pDDPalette = NULL;
			d3d_FreePaletteData(pData);
			return(NULL);
		}
#else
		if(g_pDirectDraw->CreatePalette(DDPCAPS_8BIT|DDPCAPS_ALLOW256, entries, &pData->m_pDDPalette, NULL) != DD_OK)
			return(NULL);
#endif
	}

	return(pData);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_CreateLMTexture   [0x10022b40]
//
//	PURPOSE:	Makes one lightmap texture. iSize indexes g_LMSizes.
// ----------------------------------------------------------------------- //

static RTexture* d3d_CreateLMTexture(DWORD iSize, DWORD caps)
{
	DDSURFACEDESC2 desc;
	LPDIRECTDRAWSURFACE4 pSurface;
	LPDIRECT3DTEXTURE2 pD3DTexture;
	RTexture *pTexture;
	TextureFormat *pFormat;
	long size;

	pFormat = g_TextureFormats[TF_LIGHTMAP];
	if(!pFormat)
		return(NULL);

	size = g_LMSizes[iSize];
	memset(&desc, 0, sizeof(desc));
	desc.dwSize = sizeof(desc);
	desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT | DDSD_TEXTURESTAGE;
	desc.ddsCaps.dwCaps = caps | DDSCAPS_TEXTURE;
	desc.dwTextureStage = g_b1PassLightmaps;
	desc.dwWidth = size;
	desc.dwHeight = size;
	memcpy(&desc.ddpfPixelFormat, &pFormat->m_PF, sizeof(DDPIXELFORMAT));

	if(g_pDirectDraw->CreateSurface(&desc, &pSurface, NULL) != DD_OK)
		return(NULL);

	if(pSurface->QueryInterface(IID_IDirect3DTexture2, (void**)&pD3DTexture) != DD_OK)
	{
		pSurface->Release();
		return(NULL);
	}

	pTexture = (RTexture*)sb_Allocate_z(&g_RTextureBank);
	if(!pTexture)
	{
		pSurface->Release();
		pD3DTexture->Release();
		return(NULL);
	}

	pTexture->m_pSurface = pSurface;
	pTexture->m_pD3DTexture = pD3DTexture;
	pTexture->m_Width = (WORD)size;
	pTexture->m_pSharedTexture = NULL;
	pTexture->m_Link.m_pData = NULL;
	pTexture->m_bFullbrite = FALSE;
	pTexture->m_FrameCode = 0;
	pTexture->m_Height = (WORD)size;
	pTexture->m_fInvHeight = pTexture->m_fInvWidth = 1.0f / (float)size;
	pTexture->m_pSelf = pTexture;
	return(pTexture);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_CreateLMTextures   [0x10022cd0]
//
//	PURPOSE:	Makes the lightmap textures in video memory and the
//				lightmap textures in system memory.
// ----------------------------------------------------------------------- //

static void d3d_CreateLMTextures()
{
	DWORD i, j;
	RTexture *pTexture;

	if(!g_TextureFormats[TF_LIGHTMAP])
		return;

	for(i=0; i < NUM_LM_SIZES; i++)
	{
		for(j=0; j < g_LMCounts[i]; j++)
		{
			pTexture = d3d_CreateLMTexture(i, DDSCAPS_VIDEOMEMORY);
			if(pTexture)
			{
				pTexture->m_Link.m_pData = pTexture;
				dl_Insert(&g_LMTextureLists[i], &pTexture->m_Link);
			}

			// RETAIL BUG: This is in the loop. It makes g_LMCounts[i]
			// system memory textures and keeps only the last one. The
			// others are not freed.
#ifdef KISSSRC_MODERN
		}

		g_pLMTextures[i] = d3d_CreateLMTexture(i, DDSCAPS_SYSTEMMEMORY);
	}
#else
			g_pLMTextures[i] = d3d_CreateLMTexture(i, DDSCAPS_SYSTEMMEMORY);
		}
	}
#endif
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetMaskRange   [0x10023700]
//
//	PURPOSE:	Gets the first bit of a mask, and the bit after its last bit.
// ----------------------------------------------------------------------- //

static void d3d_GetMaskRange(DWORD mask, DWORD *pEnd, DWORD *pStart)
{
	DWORD i, bit;

	*pStart = 0;
	bit = 1;
	for(i=0; i < 32; i++)
	{
		if(bit & mask)
			break;

		bit <<= 1;
		(*pStart)++;
	}

	*pEnd = *pStart;
	for(i=0; i < 32; i++)
	{
		if(!(bit & mask))
			break;

		bit <<= 1;
		(*pEnd)++;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetShift
//
//	PURPOSE:	Gets the shifts that move the bits of srcMask to the bits
//				of destMask.
// ----------------------------------------------------------------------- //

static inline void d3d_GetShift(DWORD srcMask, DWORD destMask, DWORD *pRight, DWORD *pLeft)
{
	DWORD srcStart, srcEnd, destStart, destEnd;

	d3d_GetMaskRange(srcMask, &srcEnd, &srcStart);
	d3d_GetMaskRange(destMask, &destEnd, &destStart);

	if(srcEnd > destEnd)
	{
		*pRight = srcEnd - destEnd;
		*pLeft = 0;
	}
	else
	{
		*pRight = 0;
		*pLeft = destEnd - srcEnd;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_EnumTextureFormatsCB   [0x10023290]
// ----------------------------------------------------------------------- //

// NEAR: retail expands d3d_GetMaskRange in one place (the first mask of the
// 555 shifts). The compiler expands it in two other places here.
HRESULT CALLBACK d3d_EnumTextureFormatsCB(LPDDPIXELFORMAT pPF, LPVOID pUser)
{
	TextureFormat *pFormat;

	pFormat = (TextureFormat*)dalloc(sizeof(TextureFormat));
	if(pFormat)
	{
		pFormat->m_PF = *pPF;

		if(pFormat->m_PF.dwFlags & DDPF_PALETTEINDEXED8)
			pFormat->m_PixelShift = 0;
		else if(pFormat->m_PF.dwRGBBitCount == 16)
			pFormat->m_PixelShift = 1;
		else if(pFormat->m_PF.dwRGBBitCount == 32)
			pFormat->m_PixelShift = 2;

		pFormat->m_nPixelBytes = 1 << pFormat->m_PixelShift;

		pFormat->m_nRBits = CountBits(pPF->dwRBitMask);
		pFormat->m_nGBits = CountBits(pPF->dwGBitMask);
		pFormat->m_nBBits = CountBits(pPF->dwBBitMask);
		pFormat->m_nABits = CountBits(pPF->dwRGBAlphaBitMask);

		d3d_GetShift(0xFF, pPF->dwRBitMask, &pFormat->m_8888Shifts[0][0], &pFormat->m_8888Shifts[0][1]);
		d3d_GetShift(0xFF, pPF->dwGBitMask, &pFormat->m_8888Shifts[1][0], &pFormat->m_8888Shifts[1][1]);
		d3d_GetShift(0xFF, pPF->dwBBitMask, &pFormat->m_8888Shifts[2][0], &pFormat->m_8888Shifts[2][1]);
		d3d_GetShift(0xFF, pPF->dwRGBAlphaBitMask, &pFormat->m_8888Shifts[3][0], &pFormat->m_8888Shifts[3][1]);

		d3d_GetShift(0xF800, pPF->dwRBitMask, &pFormat->m_565Shifts[0][0], &pFormat->m_565Shifts[0][1]);
		d3d_GetShift(0x07E0, pPF->dwGBitMask, &pFormat->m_565Shifts[1][0], &pFormat->m_565Shifts[1][1]);
		d3d_GetShift(0x001F, pPF->dwBBitMask, &pFormat->m_565Shifts[2][0], &pFormat->m_565Shifts[2][1]);

		d3d_GetShift(0x7C00, pPF->dwRBitMask, &pFormat->m_555Shifts[0][0], &pFormat->m_555Shifts[0][1]);
		d3d_GetShift(0x03E0, pPF->dwGBitMask, &pFormat->m_555Shifts[1][0], &pFormat->m_555Shifts[1][1]);
		d3d_GetShift(0x001F, pPF->dwBBitMask, &pFormat->m_555Shifts[2][0], &pFormat->m_555Shifts[2][1]);

		pFormat->m_Masks[0] = (WORD)pPF->dwRBitMask;
		pFormat->m_Masks[1] = (WORD)pPF->dwGBitMask;
		pFormat->m_Masks[2] = (WORD)pPF->dwBBitMask;
		pFormat->m_Masks[3] = (WORD)pPF->dwRGBAlphaBitMask;

		if(pPF->dwRBitMask == 0x7C00 && pPF->dwGBitMask == 0x3E0 &&
			pPF->dwBBitMask == 0x1F && pPF->dwRGBAlphaBitMask == 0x8000)
		{
			pFormat->m_b1555 = TRUE;
		}
		else
		{
			pFormat->m_b1555 = FALSE;
		}

		if(pPF->dwRBitMask == 0xF800 && pPF->dwGBitMask == 0x7E0 &&
			pPF->dwBBitMask == 0x1F && pPF->dwRGBAlphaBitMask == 0)
		{
			pFormat->m_b565 = TRUE;
		}
		else
		{
			pFormat->m_b565 = FALSE;
		}

		pFormat->m_Link.m_pData = pFormat;
		dl_Insert(&g_TextureFormatList, &pFormat->m_Link);
	}

	return(DDENUMRET_OK);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FindFormat   [0x10023750]
//
//	PURPOSE:	Returns the first 16-bit or 32-bit format that fits one of the
//				specs (in order).
// ----------------------------------------------------------------------- //

static TextureFormat* d3d_FindFormat(FormatSpec *pSpecs, DWORD nSpecs)
{
	DWORD i;
	DLink *pCur;
	TextureFormat *pFormat;

	for(i=0; i < nSpecs; i++)
	{
		for(pCur=g_TextureFormatList.m_pNext; pCur != &g_TextureFormatList; pCur=pCur->m_pNext)
		{
			pFormat = (TextureFormat*)pCur->m_pData;

			if((pFormat->m_PF.dwRGBBitCount == 16 || (pFormat->m_PF.dwRGBBitCount == 32 && g_CV_Use32BitTextures)) &&
				pFormat->m_nRBits == pSpecs[i].m_nRBits &&
				pFormat->m_nGBits == pSpecs[i].m_nGBits &&
				pFormat->m_nBBits == pSpecs[i].m_nBBits &&
				(pFormat->m_PF.dwFlags & pSpecs[i].m_FlagsOn) &&
				!(pFormat->m_PF.dwFlags & pSpecs[i].m_FlagsOff))
			{
				return(pFormat);
			}
		}
	}

	return(NULL);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FindAlphaFormat
// ----------------------------------------------------------------------- //

static inline TextureFormat* d3d_FindAlphaFormat()
{
	FormatSpec specs[4] =
	{
		{8, 8, 8, 8, DDPF_ALPHAPIXELS, DDPF_LUMINANCE},
		{4, 4, 4, 4, DDPF_ALPHAPIXELS, DDPF_LUMINANCE},
		{5, 5, 5, 1, DDPF_ALPHAPIXELS, DDPF_LUMINANCE},
		{8, 3, 3, 2, DDPF_ALPHAPIXELS, DDPF_LUMINANCE}
	};

	return(d3d_FindFormat(specs, 4));
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FindInterfaceFormat
// ----------------------------------------------------------------------- //

static inline TextureFormat* d3d_FindInterfaceFormat()
{
	FormatSpec specs[3] =
	{
		{5, 5, 5, 1, DDPF_ALPHAPIXELS, DDPF_LUMINANCE|DDPF_PALETTEINDEXED8},
		{4, 4, 4, 4, DDPF_ALPHAPIXELS, DDPF_LUMINANCE|DDPF_PALETTEINDEXED8},
		{8, 3, 3, 2, DDPF_ALPHAPIXELS, DDPF_LUMINANCE|DDPF_PALETTEINDEXED8}
	};

	return(d3d_FindFormat(specs, 3));
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FindNormalFormat
// ----------------------------------------------------------------------- //

static inline TextureFormat* d3d_FindNormalFormat()
{
	FormatSpec specs[5] =
	{
		{8, 8, 8, 8, DDPF_ALPHAPIXELS, DDPF_LUMINANCE},
		{5, 5, 5, 1, DDPF_ALPHAPIXELS, DDPF_LUMINANCE},
		{5, 6, 5, 0, DDPF_RGB, DDPF_LUMINANCE},
		{4, 4, 4, 4, DDPF_ALPHAPIXELS, DDPF_LUMINANCE},
		{8, 3, 3, 2, DDPF_ALPHAPIXELS, DDPF_LUMINANCE}
	};
	FormatSpec powerVRSpecs[2] =
	{
		{5, 5, 5, 0, DDPF_RGB, DDPF_FOURCC},
		{4, 4, 4, 1, DDPF_LUMINANCE, 0}
	};

	if(g_bPowerVR)
		return(d3d_FindFormat(powerVRSpecs, 2));
	else
		return(d3d_FindFormat(specs, 5));
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FindLightmapFormat
// ----------------------------------------------------------------------- //

static inline TextureFormat* d3d_FindLightmapFormat()
{
	FormatSpec specs[4] =
	{
		{5, 6, 5, 0, DDPF_RGB, DDPF_LUMINANCE},
		{5, 5, 5, 1, DDPF_ALPHAPIXELS, DDPF_LUMINANCE},
		{4, 4, 4, 4, DDPF_ALPHAPIXELS, DDPF_LUMINANCE},
		{8, 3, 3, 2, DDPF_ALPHAPIXELS, DDPF_LUMINANCE}
	};

	return(d3d_FindFormat(specs, 4));
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FreePaletteData   [0x100237d0]
// ----------------------------------------------------------------------- //

static void d3d_FreePaletteData(PaletteData *pData)
{
	// RETAIL BUG: This does not decrement g_PaletteList.m_nElements.
#ifdef KISSSRC_MODERN
	dl_Remove(&pData->m_Link);
	g_PaletteList.m_nElements--;

	if(pData->m_pDDPalette)
		pData->m_pDDPalette->Release();
#else
	dl_Remove(&pData->m_Link);

	if(pData->m_pDDPalette)
		pData->m_pDDPalette->Release();
#endif

	if(pData->m_pSharedTexture)
		g_pStruct->SetTextureRenderData(pData->m_pSharedTexture, NULL);

	dfree(pData);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FreeTexture   [0x100239c0]
//
//	PURPOSE:	Frees an RTexture and the RTextures after it. A texture with
//				RT_KEEP is only freed if bForce is TRUE.
// ----------------------------------------------------------------------- //

static void d3d_FreeTexture(RTexture *pTexture, BOOL bForce)
{
	RTexture *pCur, *pNext;
	int i;

	if(pTexture->m_Flags & RT_KEEP)
	{
		if(!bForce)
			return;
	}
	else
	{
		pCur = pTexture->m_pNext;
		while(pCur)
		{
			pNext = pCur->m_pNext;
			d3d_FreeTexture(pCur, TRUE);
			pCur = pNext;
		}
	}

	if(pTexture->m_pSharedTexture)
	{
		pTexture->m_pSharedTexture->m_pRenderData = NULL;
		pTexture->m_pSharedTexture = NULL;
	}

	g_pStruct->m_Data54 -= pTexture->m_MemoryUse;

	for(i=0; i < 2; i++)
	{
		if(pTexture == g_pCurTexture[i])
			g_pCurTexture[i] = NULL;
	}

	if(pTexture->m_pD3DTexture)
		pTexture->m_pD3DTexture->Release();

	if(pTexture->m_pSurface)
		pTexture->m_pSurface->Release();

	if(pTexture->m_Link.m_pData)
		dl_Remove(&pTexture->m_Link);

	sb_Free(&g_RTextureBank, pTexture);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FreeTextures   [0x10023a80]
//
//	PURPOSE:	Frees all the RTextures that do not have RT_KEEP.
// ----------------------------------------------------------------------- //

inline void d3d_FreeTextures()
{
	DLink *pCur, *pNext;
	DWORD i;

	for(pCur=g_TextureList.m_pNext; pCur != &g_TextureList; pCur=pNext)
	{
		pNext = pCur->m_pNext;
		d3d_FreeTexture((RTexture*)pCur->m_pData, FALSE);
	}
	dl_TieOff(&g_TextureList);

	for(i=0; i < NUM_LM_SIZES; i++)
	{
		for(pCur=g_LMTextureLists[i].m_pNext; pCur != &g_LMTextureLists[i]; pCur=pNext)
		{
			pNext = pCur->m_pNext;
			d3d_FreeTexture((RTexture*)pCur->m_pData, FALSE);
		}
		dl_TieOff(&g_LMTextureLists[i]);

		if(g_pLMTextures[i])
		{
			d3d_FreeTexture(g_pLMTextures[i], FALSE);
			g_pLMTextures[i] = NULL;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TermTextureData   [0x10023830]
//
//	PURPOSE:	Frees all the textures, the palettes and the texture
//				formats.
// ----------------------------------------------------------------------- //

void d3d_TermTextureData()
{
	DLink *pCur, *pNext;

	if(!g_bTexturesInitted)
		return;

	d3d_FreeTextures();
	sb_Term(&g_RTextureBank);

	g_pMasterPalette = NULL;

	for(pCur=g_PaletteList.m_Head.m_pNext; pCur != &g_PaletteList.m_Head; pCur=pNext)
	{
		pNext = pCur->m_pNext;
		d3d_FreePaletteData((PaletteData*)pCur->m_pData);
	}
	dl_InitList(&g_PaletteList);

	for(pCur=g_TextureFormatList.m_pNext; pCur != &g_TextureFormatList; pCur=pNext)
	{
		pNext = pCur->m_pNext;
		dfree(pCur->m_pData);
	}
	dl_TieOff(&g_TextureFormatList);

	memset(g_TextureFormats, 0, sizeof(g_TextureFormats));
	g_bTexturesInitted = FALSE;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SelectTextureFormats   [0x10022d50]
//
//	PURPOSE:	Clears the texture state, gets the texture formats of the
//				device and selects the formats to use.
// ----------------------------------------------------------------------- //

static inline TextureFormat* d3d_FindPalettizedFormat()
{
	DLink *pCur;
	TextureFormat *pFormat;

	for(pCur=g_TextureFormatList.m_pNext; pCur != &g_TextureFormatList; pCur=pCur->m_pNext)
	{
		pFormat = (TextureFormat*)pCur->m_pData;
		if(pFormat->m_PF.dwFlags & DDPF_PALETTEINDEXED8)
			return(pFormat);
	}

	return(NULL);
}


int d3d_SelectTextureFormats()
{
	DWORD i;
	DLink *pCur;
	TextureFormat *pFormat;

	memset(g_TextureFormats, 0, sizeof(g_TextureFormats));
	g_pCurTexture[0] = g_pCurTexture[1] = NULL;
	g_pMasterPalette = NULL;
	dl_TieOff(&g_TextureFormatList);
	dl_InitList(&g_PaletteList);
	dl_TieOff(&g_TextureList);

	for(i=0; i < NUM_LM_SIZES; i++)
	{
		dl_TieOff(&g_LMTextureLists[i]);
		g_pLMTextures[i] = NULL;
	}

	sb_Init(&g_RTextureBank, sizeof(RTexture), 64);
	g_bTexturesInitted = TRUE;

	for(i=0; i < 16; i++)
	{
		g_Alpha4To8[i] = (BYTE)(((float)i / 15.0f) * 255.0f);
	}

	g_pD3DDevice->EnumTextureFormats(d3d_EnumTextureFormatsCB, NULL);

	g_TextureFormats[TF_ALPHA] = d3d_FindAlphaFormat();
	g_TextureFormats[TF_NORMAL] = d3d_FindNormalFormat();
	g_TextureFormats[TF_LIGHTMAP] = d3d_FindLightmapFormat();
	g_TextureFormats[TF_INTERFACE] = d3d_FindInterfaceFormat();

	g_TextureFormats[TF_PALETTIZED] = NULL;
	pFormat = d3d_FindPalettizedFormat();
	if(pFormat)
	{
		g_TextureFormats[TF_PALETTIZED] = pFormat;
		g_pStruct->ConsolePrint("Selected 8 bit texture format.");
	}
	else
	{
		g_pStruct->ConsolePrint("Couldn't find suitable 8 bit texture format.");
	}

	if(!g_TextureFormats[TF_LIGHTMAP])
	{
		AddDebugMessage(0, "Warning: device not lightmap capable.");
		g_bLightmapCapable = FALSE;
	}

	if(!g_TextureFormats[TF_ALPHA] && !g_TextureFormats[TF_NORMAL])
	{
		AddDebugMessage(1, "Couldn't find a usable texture format.");
		d3d_TermTextureData();
		return(FALSE);
	}

	if(!g_TextureFormats[TF_ALPHA])
		g_TextureFormats[TF_ALPHA] = g_TextureFormats[TF_NORMAL];

	if(!g_TextureFormats[TF_NORMAL])
		g_TextureFormats[TF_NORMAL] = g_TextureFormats[TF_ALPHA];

	d3d_CreateLMTextures();
	lm_InitClampTable();
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_AddFlagString
//
//	PURPOSE:	Adds a flag name and a space to pStr.
// ----------------------------------------------------------------------- //

static inline void d3d_AddFlagString(char *pStr, char *pFlag)
{
	strcat(pStr, pFlag);
	strcat(pStr, " ");
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetPFFlagString   [0x10023de0]
//
//	PURPOSE:	Gets the name of the first DDPF_ flag that is set.
// ----------------------------------------------------------------------- //

static void d3d_GetPFFlagString(DWORD flags, char *pStr)
{
	pStr[0] = 0;

	if(flags & DDPF_ALPHA)
		d3d_AddFlagString(pStr, "DDPF_ALPHA");
	else if(flags & DDPF_ALPHAPIXELS)
		d3d_AddFlagString(pStr, "DDPF_ALPHAPIXELS");
	else if(flags & DDPF_ALPHAPREMULT)
		d3d_AddFlagString(pStr, "DDPF_ALPHAPREMULT");
	else if(flags & DDPF_BUMPLUMINANCE)
		d3d_AddFlagString(pStr, "DDPF_BUMPLUMINANCE");
	else if(flags & DDPF_BUMPDUDV)
		d3d_AddFlagString(pStr, "DDPF_BUMPDUDV");
	else if(flags & DDPF_COMPRESSED)
		d3d_AddFlagString(pStr, "DDPF_COMPRESSED");
	else if(flags & DDPF_FOURCC)
		d3d_AddFlagString(pStr, "DDPF_FOURCC");
	else if(flags & DDPF_LUMINANCE)
		d3d_AddFlagString(pStr, "DDPF_LUMINANCE");
	else if(flags & DDPF_PALETTEINDEXED1)
		d3d_AddFlagString(pStr, "DDPF_PALETTEINDEXED1");
	else if(flags & DDPF_PALETTEINDEXED2)
		d3d_AddFlagString(pStr, "DDPF_PALETTEINDEXED2");
	else if(flags & DDPF_PALETTEINDEXED4)
		d3d_AddFlagString(pStr, "DDPF_PALETTEINDEXED4");
	else if(flags & DDPF_PALETTEINDEXED8)
		d3d_AddFlagString(pStr, "DDPF_PALETTEINDEXED8");
	else if(flags & DDPF_PALETTEINDEXEDTO8)
		d3d_AddFlagString(pStr, "DDPF_PALETTEINDEXEDTO8");
	else if(flags & DDPF_RGB)
		d3d_AddFlagString(pStr, "DDPF_RGB");
	else if(flags & DDPF_RGBTOYUV)
		d3d_AddFlagString(pStr, "DDPF_RGBTOYUV");
	else if(flags & DDPF_STENCILBUFFER)
		d3d_AddFlagString(pStr, "DDPF_STENCILBUFFER");
	else if(flags & DDPF_ZBUFFER)
		d3d_AddFlagString(pStr, "DDPF_ZBUFFER");
	else if(flags & DDPF_ZPIXELS)
		d3d_AddFlagString(pStr, "DDPF_ZPIXELS");
	else
		d3d_AddFlagString(pStr, "UNKNOWN");
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_PrintTextureFormat
// ----------------------------------------------------------------------- //

static inline void d3d_PrintTextureFormat(char *pPrefix, TextureFormat *pFormat)
{
	char flagStr[256];

	if(!pFormat)
	{
		g_pStruct->ConsolePrint("%sNONE", pPrefix);
		return;
	}

	d3d_GetPFFlagString(pFormat->m_PF.dwFlags, flagStr);
	g_pStruct->ConsolePrint("%s%s - %d bits (%d %d %d %d) (%x %x %x %x)", pPrefix,
		flagStr, pFormat->m_PF.dwRGBBitCount,
		pFormat->m_nRBits, pFormat->m_nGBits, pFormat->m_nBBits, pFormat->m_nABits,
		pFormat->m_PF.dwRBitMask, pFormat->m_PF.dwGBitMask, pFormat->m_PF.dwBBitMask,
		pFormat->m_PF.dwRGBAlphaBitMask);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ListTextureFormats   [0x10023b10]
//
//	PURPOSE:	Prints all the texture formats and the selected ones.
// ----------------------------------------------------------------------- //

void d3d_ListTextureFormats()
{
	DLink *pCur;

	for(pCur=g_TextureFormatList.m_pNext; pCur != &g_TextureFormatList; pCur=pCur->m_pNext)
	{
		d3d_PrintTextureFormat("", (TextureFormat*)pCur->m_pData);
	}

	d3d_PrintTextureFormat("[ALPHA] - ", g_TextureFormats[TF_ALPHA]);
	d3d_PrintTextureFormat("[NORMAL] - ", g_TextureFormats[TF_NORMAL]);
	d3d_PrintTextureFormat("[PALETTIZED] - ", g_TextureFormats[TF_PALETTIZED]);
	d3d_PrintTextureFormat("[INTERFACE] - ", g_TextureFormats[TF_INTERFACE]);
	d3d_PrintTextureFormat("[LIGHTMAP] - ", g_TextureFormats[TF_LIGHTMAP]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_UploadTexture   [0x100242b0]
//
//	PURPOSE:	Copies the mipmaps of a texture to its surface.
// ----------------------------------------------------------------------- //

// NEAR: same instructions, other stack locations for five variables.
static BOOL d3d_UploadTexture(RTexture *pTexture, TextureData *pData)
{
	LPDIRECTDRAWSURFACE4 pSurface, pCur;
	TextureFormat *pFormat;
	PaletteData *pPalData;
	PaletteColor *pColors, *pColor;
	DDSURFACEDESC2 desc;
	DDSCAPS2 caps;
	TextureMipData *pMip;
	DWORD width, height, mipWidth, mipHeight, halfWidth;
	DWORD iMip, x, y, iFormat;
	long i, nTiles, pitch;
	BYTE *pSrc, *pDest, *pCurSrc, *pCurDest;
	WORD *pDest16;
	DWORD *pDest32;

	if(pTexture->m_nMips + pTexture->m_iStartMip > pData->m_Header.m_nMipmaps)
		goto Fail;

	if(!(pData->m_Unknown_0xc4 & 2))
		goto Fail;

	pSurface = pTexture->m_pSurface;
	pFormat = g_TextureFormats[pTexture->m_iFormat];

	if(g_pMasterPalette && (pTexture->m_Flags & RT_MASTERPALETTE))
	{
		pPalData = g_pMasterPalette;
	}
	else
	{
		pPalData = d3d_GetPaletteData(pData->m_pPalette, FALSE);
		if(!pPalData)
			goto Fail;
	}

	if((pFormat->m_PF.dwFlags & DDPF_PALETTEINDEXED8) && pPalData->m_pDDPalette)
	{
		if(pSurface->SetPalette(pPalData->m_pDDPalette) != DD_OK)
			goto Fail;
	}

	desc.dwSize = sizeof(desc);
	desc.dwFlags = DDSD_WIDTH | DDSD_HEIGHT;
	pSurface->GetSurfaceDesc(&desc);

	width = desc.dwWidth;
	height = desc.dwHeight;
	AddDebugMessage(4, "Uploading a (%dx%d) texture", width, height);

	caps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_MIPMAP;
	pCur = pSurface;

	for(iMip=pTexture->m_iStartMip; iMip < (DWORD)(pTexture->m_iStartMip + pTexture->m_nMips); iMip++)
	{
		pMip = &pData->m_Mips[iMip];

		if(!pCur)
			goto Fail;

		mipWidth = pMip->m_Width;
		mipHeight = pMip->m_Height;

		desc.dwSize = sizeof(desc);
		if(pCur->Lock(NULL, &desc, DDLOCK_WRITEONLY, NULL) != DD_OK)
			goto Fail;

		pitch = desc.lPitch;

		if(pFormat->m_PF.dwFlags & DDPF_PALETTEINDEXED8)
		{
			// 8 bits to 8 bits.
			if(pTexture->m_Flags & RT_REMAP)
			{
				long destPitch = desc.lPitch;
				pDest = (BYTE*)desc.lpSurface;
				pSrc = pMip->m_Data;
				for(y=mipHeight; y; y--)
				{
					pCurDest = pDest;
					pCurSrc = pSrc;
					for(x=mipWidth; x; x--)
						*pCurDest++ = g_PaletteRemap[*pCurSrc++];

					pSrc += mipWidth;
					pDest += destPitch;
				}
			}
			else
			{
				long destPitch = desc.lPitch;
				pDest = (BYTE*)desc.lpSurface;
				pSrc = pMip->m_Data;
				for(y=mipHeight; y; y--)
				{
					memcpy(pDest, pSrc, mipWidth << pFormat->m_PixelShift);
					pSrc += mipWidth;
					pDest += destPitch;
				}
			}
		}
		else
		{
			// 8 bits to 16 or 32 bits.
			pDest = (BYTE*)desc.lpSurface;
			pSrc = pMip->m_Data;
			iFormat = pTexture->m_iFormat;

			if(pFormat->m_PF.dwRGBBitCount == 16)
			{
				for(y=mipHeight; y; y--)
				{
					pCurSrc = pSrc;
					pDest16 = (WORD*)pDest;
					for(x=mipWidth; x; x--)
					{
						*pDest16++ = pPalData->m_Colors[iFormat][*pCurSrc++];
					}

					pSrc += mipWidth;
					pDest += pitch;
				}
			}
			else if(pFormat->m_PF.dwRGBBitCount == 32)
			{
				pColors = (PaletteColor*)g_pStruct->GetTextureRect(pPalData->m_pSharedTexture);
				if(pColors)
				{
					for(y=mipHeight; y; y--)
					{
						pCurSrc = pSrc;
						pDest32 = (DWORD*)pDest;
						for(x=mipWidth; x; x--)
						{
							pColor = &pColors[*pCurSrc];
							*pDest32 = (pColor->r << pFormat->m_8888Shifts[0][1]) |
								(pColor->g << pFormat->m_8888Shifts[1][1]) |
								(pColor->b << pFormat->m_8888Shifts[2][1]);
							pDest32++;
							pCurSrc++;
						}

						pSrc += mipWidth;
						pDest += pitch;
					}
				}
			}

			// Add the 4-bit alpha (two pixels in each byte).
			if(pData->m_Header.m_IFlags & TD_ALPHA)
			{
				pDest = (BYTE*)desc.lpSurface;
				pSrc = pMip->m_AlphaData;
				halfWidth = mipWidth >> 1;

				if(pFormat->m_PF.dwRGBBitCount == 16)
				{
					for(y=mipHeight; y; y--)
					{
						pCurSrc = pSrc;
						pDest16 = (WORD*)pDest;
						for(x=halfWidth; x; x--)
						{
							*pDest16++ |= (WORD)*pCurSrc << 12;
							*pDest16++ |= (WORD)(*pCurSrc & 0xF0) << 8;
							pCurSrc++;
						}

						pSrc += halfWidth;
						pDest += pitch;
					}
				}
				else if(pFormat->m_PF.dwRGBBitCount == 32)
				{
					for(y=mipHeight; y; y--)
					{
						pCurSrc = pSrc;
						pDest32 = (DWORD*)pDest;
						for(x=halfWidth; x; x--)
						{
							*pDest32++ |= g_Alpha4To8[*pCurSrc & 0xF] << pFormat->m_8888Shifts[3][1];
							*pDest32++ |= g_Alpha4To8[*pCurSrc >> 4] << pFormat->m_8888Shifts[3][1];
							pCurSrc++;
						}

						pSrc += halfWidth;
						pDest += pitch;
					}
				}
			}
		}

		// Repeat the mipmap if the surface is larger (d3d_ClampTextureSize).
		nTiles = width / mipWidth;
		for(i=1; i < nTiles; i++)
		{
			pSrc = (BYTE*)desc.lpSurface;
			pDest = (BYTE*)desc.lpSurface + i * pFormat->m_nPixelBytes * mipWidth;
			for(y=mipHeight; y; y--)
			{
				memcpy(pDest, pSrc, mipWidth << pFormat->m_PixelShift);
				pSrc += pitch;
				pDest += pitch;
			}
		}

		nTiles = height / mipHeight;
		for(i=1; i < nTiles; i++)
		{
			pSrc = (BYTE*)desc.lpSurface;
			pDest = (BYTE*)desc.lpSurface + i * pitch * mipHeight;
			for(y=mipHeight; y; y--)
			{
				memcpy(pDest, pSrc, width << pFormat->m_PixelShift);
				pSrc += pitch;
				pDest += pitch;
			}
		}

		pCur->Unlock(NULL);
		pCur->GetAttachedSurface(&caps, &pCur);

		width >>= 1;
		height >>= 1;
	}

	return(TRUE);

Fail:
	return(FALSE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ClampTextureSize   [0x10025650]
//
//	PURPOSE:	Gets the size of the surface for a texture of a size: a
//				square if the device must have it, or not longer than
//				MaxTexAspectRatio.
// ----------------------------------------------------------------------- //

void d3d_ClampTextureSize(DWORD width, DWORD height, DWORD *pWidth, DWORD *pHeight)
{
	DWORD *pMin, *pMax;

	if(g_D3DCaps.m_TriCaps.dwTextureCaps & D3DPTEXTURECAPS_SQUAREONLY)
	{
		if(width > height)
			height = width;

		width = height;
	}
	else if(g_CV_MaxTexAspectRatio > 0)
	{
		pMin = width > height ? &height : &width;
		pMax = width > height ? &width : &height;
		if((long)(*pMax / *pMin) > g_CV_MaxTexAspectRatio)
			*pMin = *pMax / g_CV_MaxTexAspectRatio;
	}

	*pWidth = width;
	*pHeight = height;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_CreateTextureSurface   [0x100248d0]
//
//	PURPOSE:	Makes the surface and the Direct3D texture of a texture.
// ----------------------------------------------------------------------- //

inline BOOL d3d_CreateTextureSurface(TextureSource *pSource, TextureSurfaceInfo *pInfo,
	DWORD startMip, DWORD nMips, DWORD iFormat)
{
	CBaseCounter createCounter(0), uploadCounter(0);
	DDSURFACEDESC2 desc;
	LPDIRECTDRAWSURFACE4 pSurface;
	LPDIRECT3DTEXTURE2 pD3DTexture;
	TextureData *pData;
	DWORD width, height;

	pData = pSource->m_pData;
	cnt_StartCounter(&createCounter);

	memset(&desc, 0, sizeof(desc));
	desc.dwSize = sizeof(desc);
	desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT |
		DDSD_MIPMAPCOUNT | DDSD_TEXTURESTAGE;
	desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_MIPMAP | DDSCAPS_COMPLEX;
	desc.ddsCaps.dwCaps2 = g_CV_UseDX7Commands == 1 ?
		DDSCAPS2_TEXTUREMANAGE | CAPS2_OPAQUE | CAPS2_DONOTPERSIST :
		DDSCAPS2_TEXTUREMANAGE | CAPS2_OPAQUE;
	desc.dwWidth = pData->m_Mips[startMip].m_Width;
	desc.dwHeight = pData->m_Mips[startMip].m_Height;
	desc.dwMipMapCount = nMips;
	desc.dwTextureStage = pSource->m_Stage;
	desc.ddpfPixelFormat = g_TextureFormats[iFormat]->m_PF;

	d3d_ClampTextureSize(desc.dwWidth, desc.dwHeight, &desc.dwWidth, &desc.dwHeight);

	if(g_pDirectDraw->CreateSurface(&desc, &pSurface, NULL) != DD_OK)
	{
		AddDebugMessage(4, "Unable to create (%dx%d) texture surface.", desc.dwWidth, desc.dwHeight);
		return(FALSE);
	}

	if(pSurface->QueryInterface(IID_IDirect3DTexture2, (void**)&pD3DTexture) != DD_OK)
	{
		pSurface->Release();
		AddDebugMessage(4, "Unable to get IDirect3DTexture2 interface from surface.");
		return(FALSE);
	}

	cnt_EndCounter(&createCounter);

	d3d_ClampTextureSize(pData->m_Mips[0].m_Width, pData->m_Mips[0].m_Height, &width, &height);
	pInfo->m_fInvWidth = 1.0f / (float)width;
	pInfo->m_fInvHeight = 1.0f / (float)height;
	pInfo->m_pSurface = pSurface;
	pInfo->m_pD3DTexture = pD3DTexture;
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_BuildPaletteRemap   [0x10024b60]
//
//	PURPOSE:	Finds the nearest color of the master palette for each
//				color of a palette.
// ----------------------------------------------------------------------- //

inline BOOL d3d_BuildPaletteRemap(BYTE *pRemap, void *pPalette, void *pMasterPalette)
{
	PaletteColor *pSrcColors, *pMasterColors;
	DWORD i, j, best;
	long r, g, b, dr, dg, db, dist, bestDist;

	pSrcColors = (PaletteColor*)g_pStruct->GetTextureRect(pPalette);
	if(!pSrcColors)
		return(FALSE);

	pMasterColors = (PaletteColor*)g_pStruct->GetTextureRect(pMasterPalette);
	if(!pMasterColors)
		return(FALSE);

	for(i=0; i < 256; i++)
	{
		bestDist = 0x50000;
		best = 0;
		r = pSrcColors[i].r;
		g = pSrcColors[i].g;
		b = pSrcColors[i].b;

		for(j=0; j < 256; j++)
		{
			dr = pMasterColors[j].r - r;
			dg = pMasterColors[j].g - g;
			db = pMasterColors[j].b - b;
			dist = dr*dr + dg*dg + db*db;

			if(dist < bestDist)
			{
				bestDist = dist;
				best = j;
			}
		}

		pRemap[i] = (BYTE)best;
	}

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FindStartMip   [0x10024c70]
//
//	PURPOSE:	Returns the first mipmap that is not larger than the limit
//				of the device, of MaxTextureSize and of the screen. -1: all
//				are larger.
// ----------------------------------------------------------------------- //

inline long d3d_FindStartMip(TextureData *pData)
{
	DWORD maxWidth, maxHeight, i;

	maxWidth = min((DWORD)g_CV_MaxTextureSize, g_D3DCaps.m_Desc.dwMaxTextureWidth);
	maxHeight = min((DWORD)g_CV_MaxTextureSize, g_D3DCaps.m_Desc.dwMaxTextureHeight);

	if(!maxWidth)
		maxWidth = 256;

	if(!maxHeight)
		maxHeight = 256;

	if(!g_D3DCaps.m_bWideSurfaces)
	{
		maxWidth = min(maxWidth, g_ScreenWidth);
		maxHeight = min(maxWidth, g_ScreenHeight);
	}

	for(i=0; i < pData->m_Header.m_nMipmaps; i++)
	{
		if(pData->m_Mips[i].m_Width <= maxWidth && pData->m_Mips[i].m_Height <= maxHeight)
			return(i);
	}

	return(-1);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_CreateRTexture   [0x10025010]
//
//	PURPOSE:	Selects the format and the mipmaps of a texture, and makes
//				its surface and its RTexture. Does not copy the pixels.
// ----------------------------------------------------------------------- //

inline RTexture* d3d_CreateRTexture(TextureSource *pSource, DWORD flags)
{
	TextureData *pData;
	TextureSurfaceInfo info;
	RTexture *pTexture;
	DWORD iFormat, i, shift;
	long group, startMip, minMip, nMips, nMipsLeft;
	float fCos, fSin;

	pData = pSource->m_pData;

	if(pData->m_Header.m_IFlags & TD_ALPHA)
	{
		iFormat = TF_ALPHA;
	}
	else if(pData->m_Header.m_IFlags & TD_FULLBRITE)
	{
		if(g_bPowerVR)
			iFormat = TF_NORMAL;
		else if(g_TextureFormats[TF_NORMAL] && g_TextureFormats[TF_NORMAL]->m_nABits > 0)
			iFormat = TF_NORMAL;
		else
			iFormat = TF_NORMAL;
	}
	else if(pData->m_Header.m_IFlags & TD_NOPALETTE)
	{
		iFormat = TF_NORMAL;
	}
	else
	{
		iFormat = TF_NORMAL;

		if(g_TextureFormats[TF_PALETTIZED] && g_pMasterPalette)
		{
			if(pData->m_pPalette == g_pMasterPalette->m_pSharedTexture)
			{
				iFormat = TF_PALETTIZED;
				flags |= RT_MASTERPALETTE;
			}
			else if(g_CV_MasterPaletteMode == 1)
			{
				if(d3d_BuildPaletteRemap(g_PaletteRemap, pData->m_pPalette, g_pMasterPalette->m_pSharedTexture))
				{
					iFormat = TF_PALETTIZED;
					flags |= RT_MASTERPALETTE | RT_REMAP;
				}
			}
		}
	}

	memset(&info, 0, sizeof(info));

	// The first mipmap to use.
	group = pData->m_Header.GetTextureGroup();
	if(group > 9)
		group = 9;

	startMip = (&g_CV_GroupOffset0)[group] + g_CV_MipmapOffset;
	if(startMip < 0)
		startMip = 0;
	else if(startMip > MAX_START_MIP)
		startMip = MAX_START_MIP;

	if(startMip > pData->m_Header.m_nMipmaps - 1)
		startMip = pData->m_Header.m_nMipmaps - 1;

	minMip = d3d_FindStartMip(pData);
	if(minMip == -1)
		return(NULL);

	if(startMip <= minMip)
		startMip = minMip;

	nMips = pData->m_Header.GetMipsToUse();
	if(!nMips)
		nMips = 4;

	nMipsLeft = pData->m_Header.m_nMipmaps - startMip;
	if(!nMipsLeft)
		return(NULL);

	if(nMips < 1)
		nMips = 1;
	else if(nMips > nMipsLeft)
		nMips = nMipsLeft;

	if(!d3d_CreateTextureSurface(pSource, &info, startMip, nMips, iFormat))
		return(NULL);

	pTexture = (RTexture*)sb_Allocate(&g_RTextureBank);
	if(!pTexture)
	{
		info.m_pSurface->Release();
		info.m_pD3DTexture->Release();
		return(NULL);
	}

	pTexture->m_pNext = NULL;
	pTexture->m_Flags = (BYTE)flags;
	pTexture->m_Stage = (BYTE)pSource->m_Stage;
	*(TextureSurfaceInfo*)pTexture = info;
	pTexture->m_pSelf = pTexture;
	pTexture->m_iStartMip = (BYTE)startMip;
	pTexture->m_nMips = (BYTE)nMips;
	pTexture->m_iFormat = (BYTE)iFormat;

	// The scale and the angle of the detail texture.
	// RETAIL BUG: the sine is a cosine.
#ifdef KISSSRC_MODERN
	fCos = (float)cos((float)pData->m_Header.GetDetailAngle() * 0.01745329f);
	fSin = (float)sin((float)pData->m_Header.GetDetailAngle() * 0.01745329f);
#else
	fCos = (float)cos((float)pData->m_Header.GetDetailAngle());
	fSin = (float)cos((float)pData->m_Header.GetDetailAngle());
#endif
	pTexture->m_DetailMat[0][0] = pData->m_Header.GetDetailScale() * fCos;
	pTexture->m_DetailMat[0][1] = -(pData->m_Header.GetDetailScale() * fSin);
	pTexture->m_DetailMat[1][0] = pData->m_Header.GetDetailScale() * fSin;
	pTexture->m_DetailMat[1][1] = pData->m_Header.GetDetailScale() * fCos;

	// 16-bit formats use two bytes for each pixel.
	// RETAIL BUG: so do the 32-bit formats here.
	shift = !(g_TextureFormats[iFormat]->m_PF.dwFlags & DDPF_PALETTEINDEXED8);
#ifdef KISSSRC_MODERN
	if(shift && g_TextureFormats[iFormat]->m_PF.dwRGBBitCount == 32)
		shift = 2;
#endif
	pTexture->m_MemoryUse = 0;
	for(i=startMip; i < (DWORD)(startMip + nMips); i++)
	{
		pTexture->m_MemoryUse += (pData->m_Mips[i].m_Width * pData->m_Mips[i].m_Height) << shift;
	}

	pTexture->m_pSharedTexture = pSource->m_pSharedTexture;
	if(!(flags & RT_KEEP))
		pSource->m_pSharedTexture->m_pRenderData = pTexture;

	pTexture->m_bFullbrite = (BYTE)(pData->m_Header.m_IFlags & TD_FULLBRITE);
	pTexture->m_Width = (WORD)pData->m_Mips[0].m_Width;
	pTexture->m_Height = (WORD)pData->m_Mips[0].m_Height;

	pTexture->m_Link.m_pData = pTexture;
	dl_Insert(&g_TextureList, &pTexture->m_Link);

	g_pStruct->m_Data54 += pTexture->m_MemoryUse;
	return(pTexture);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetTexture   [0x10023f30]
//
//	PURPOSE:	Makes the RTexture of a texture for a stage, and copies the
//				pixels to it. Returns NULL if it cannot.
// ----------------------------------------------------------------------- //

RTexture* d3d_SetTexture(SharedTexture *pTexture, DWORD stage, DWORD flags)
{
	CBaseCounter counter(0);
	TextureSource source;
	TextureData *pData;
	RTexture *pRet = NULL;
	DWORD dummy;

	pData = (TextureData*)((GetTextureFn)g_pStruct->GetTexture)(pTexture, &dummy);
	if(pData)
	{
		source.m_pSharedTexture = pTexture;
		source.m_pData = pData;
		source.m_Stage = stage;

		pRet = d3d_CreateRTexture(&source, flags);
		if(pRet)
		{
			if(!d3d_UploadTexture(pRet, pData))
			{
				AddDebugMessage(4, "Unable to transfer texture data to video memory.");
				d3d_FreeTexture(pRet, FALSE);
				pRet = NULL;
			}
		}

		g_pStruct->FreeTexture(pTexture);
	}

	return(pRet);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_UpdateLightmap   [0x10024d00]
//
//	PURPOSE:	Copies the lightmap of a polygon to a system memory
//				texture, adds the dynamic lights and loads it into the
//				least recently used lightmap texture. Then sets that
//				texture on the lightmap stage. Returns FALSE if no
//				dynamic light changed the lightmap.
// ----------------------------------------------------------------------- //

// NEAR: same size of the code, other order of the instructions that fill
// the rectangles.
int d3d_UpdateLightmap(WorldPoly *pPoly)
{
	DWORD i;
	DLink *pList;
	RTexture *pTexture, *pSysTexture;
	LPDIRECTDRAWSURFACE4 pSurface;
	DDSURFACEDESC2 desc;
	RECT srcRect, destRect;
	BOOL bChanged, bRet;

	if(!pPoly->m_pLMTexture)
		return(FALSE);

	pList = NULL;
	for(i=0; i < NUM_LM_SIZES; i++)
	{
		if(pPoly->m_LMWidth <= g_LMSizes[i] && pPoly->m_LMHeight <= g_LMSizes[i])
		{
			pList = &g_LMTextureLists[i];
			break;
		}
	}

	if(!pList || pList->m_pNext == pList)
		return(FALSE);

	{
		CountAdder counter(g_pSceneDesc->m_pTicks_Lighting);

		bRet = FALSE;

		memset(&desc, 0, sizeof(desc));
		desc.dwSize = sizeof(desc);

		srcRect.left = pPoly->m_LMX;
		srcRect.top = pPoly->m_LMY;
		srcRect.right = srcRect.left + pPoly->m_LMWidth;
		srcRect.bottom = srcRect.top + pPoly->m_LMHeight;

		g_nLitPoliesUploaded++;

		pSysTexture = g_pLMTextures[i];
		pSurface = pSysTexture->m_pSurface;

		destRect.left = 0;
		destRect.top = 0;
		destRect.right = pPoly->m_LMWidth;
		destRect.bottom = pPoly->m_LMHeight;

		if(pSurface->BltFast(0, 0, pPoly->m_pLMTexture->m_pSurface, &srcRect, DDBLTFAST_WAIT) == DD_OK)
		{
			if(pSurface->Lock(&destRect, &desc, DDLOCK_WAIT | DDLOCK_NOSYSLOCK, NULL) == DD_OK)
			{
				bChanged = lm_AddDynamicLights(pPoly,
					(WORD*)desc.lpSurface, desc.lPitch, pPoly->m_LMWidth, pPoly->m_LMHeight,
					(WORD*)desc.lpSurface, desc.lPitch);

				pSurface->Unlock(&destRect);

				if(bChanged)
				{
					// Use the least recently used texture.
					pTexture = (RTexture*)pList->m_pNext->m_pData;

					if(pTexture->m_FrameCode == g_CurFrameCode)
						g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FLUSHBATCH, 0);
					else
						pTexture->m_FrameCode = g_CurFrameCode;

					if(pTexture->m_pD3DTexture->Load(pSysTexture->m_pD3DTexture) == DD_OK)
					{
						dl_Remove(&pTexture->m_Link);
						dl_Insert(pList->m_pPrev, &pTexture->m_Link);

						g_pCurTexture[g_b1PassLightmaps] = pTexture;
						g_pD3DDevice->SetTexture(g_b1PassLightmaps, pTexture->m_pD3DTexture);

						g_TextureScale[g_b1PassLightmaps][0] = g_LMInvSizes[i];
						g_TextureScale[g_b1PassLightmaps][1] = g_LMInvSizes[i];
						bRet = TRUE;
					}
				}
				else
				{
					g_nTextureUploadSaves++;
				}
			}
		}
	}

	return(bRet);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_GetTextureFullbrite   [0x10024f60]
//
//	PURPOSE:	Returns TRUE if the texture has fullbrite colors. Makes
//				the RTexture if the texture does not have it.
// ----------------------------------------------------------------------- //

DWORD d3d_GetTextureFullbrite(SharedTexture *pTexture, DWORD stage)
{
	if(!pTexture->m_pRenderData)
	{
		if(!d3d_SetTexture(pTexture, stage, 0))
			return(FALSE);
	}

	return(pTexture->m_pRenderData->m_bFullbrite);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_BindTexture   [0x100256f0]
//
//	PURPOSE:	Makes the RTexture of a texture, or copies the pixels again
//				if they are changed.
// ----------------------------------------------------------------------- //

void d3d_BindTexture(void *pTexture, DBOOL bChanged)
{
	SharedTexture *pShared;
	RTexture *pRTexture;
	TextureData *pData;
	DWORD dummy;

	pShared = (SharedTexture*)pTexture;
	pRTexture = pShared->m_pRenderData;
	if(pRTexture)
	{
		if(bChanged)
		{
			pData = (TextureData*)((GetTextureFn)g_pStruct->GetTexture)(pShared, &dummy);
			if(pData)
			{
				if(!d3d_UploadTexture(pRTexture, pData))
					AddDebugMessage(4, "Unable to transfer texture data to video memory.");

				g_pStruct->FreeTexture(pShared);
			}
		}
	}
	else
	{
		d3d_SetTexture(pShared, g_CurTextureStage, 0);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_UnbindTexture   [0x100257e0]
// ----------------------------------------------------------------------- //

void d3d_UnbindTexture(void *pTexture)
{
	RTexture *pRTexture;

	pRTexture = ((SharedTexture*)pTexture)->m_pRenderData;
	if(pRTexture)
		d3d_FreeTexture(pRTexture, FALSE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_ReleaseTexture   [0x10025800]
//
//	PURPOSE:	Frees the palette data of a texture. Returns FALSE if it
//				is the master palette.
// ----------------------------------------------------------------------- //

DBOOL d3d_ReleaseTexture(void *pTexture)
{
	PaletteData *pData;

	pData = (PaletteData*)g_pStruct->GetTextureRenderData(pTexture);
	if(pData)
	{
		if(pData == g_pMasterPalette)
			return(FALSE);

		d3d_FreePaletteData(pData);
	}

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetMasterTexture   [0x10025880]
//
//	PURPOSE:	Sets the texture whose palette the palettized textures
//				use.
// ----------------------------------------------------------------------- //

DBOOL d3d_SetMasterTexture(void *pTexture)
{
	TextureData *pData;

	g_pMasterPalette = NULL;

	if(pTexture)
	{
		pData = (TextureData*)g_pStruct->GetTexture(pTexture, FALSE);
		if(pData)
		{
			g_pMasterPalette = d3d_GetPaletteData(pData->m_pPalette, TRUE);
			if(g_pMasterPalette)
				return(TRUE);

			g_pStruct->FreeTexture(pTexture);
		}

		return(FALSE);
	}

	return(TRUE);
}


// Two objects that only the initializers 0x100258e0 and 0x10025930 use (?).
class CUnknownTexObj
{
public:
				CUnknownTexObj(DWORD type)
				{
					m_Type = type;
					m_04 = 0;
					m_08 = 0;
					m_0C = 0;
					m_10 = 0;
					m_14 = 0;
					m_18 = 0;
					m_1C = 0;
					m_20 = 0;
					m_24 = 0;
					m_28 = 0;
					m_2C = 0;
					m_30 = 0;
				}

	DWORD		m_Type;		// 0x00
	DWORD		m_04;		// 0x04
	DWORD		m_08;		// 0x08
	WORD		m_0C;		// 0x0c
	DWORD		m_10;		// 0x10
	DWORD		m_14;		// 0x14
	DWORD		m_18;		// 0x18
	DWORD		m_1C;		// 0x1c
	DWORD		m_20;		// 0x20
	DWORD		m_24;		// 0x24
	DWORD		m_28;		// 0x28
	DWORD		m_2C;		// 0x2c
	DWORD		m_30;		// 0x30
};

// The initializer constructs g_TexObj1 first, so it is defined last.
CUnknownTexObj		g_TexObj2(2);			// 0x10167468
CUnknownTexObj		g_TexObj1(1);			// 0x10167430
DWORD				g_TexObjUnknown[2] = {0, 0};				// 0x10041988 (?)
CUnknownTexObj		*g_pTexObjs[2] = {&g_TexObj1, &g_TexObj2};	// 0x10041990
