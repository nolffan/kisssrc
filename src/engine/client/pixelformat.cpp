//------------------------------------------------------------------
//
//	FILE	  : pixelformat.cpp
//
//	PURPOSE	  : Converts blocks of pixels from one format to another.
//
//	NOTE	  : Client.exe 0x1cf0500..0x1cf2053. Nothing in the retail
//              client calls this module. The names of the public
//              classes are from the LithTech 3.x engine; the names of
//              the local classes and functions are ours.
//
//------------------------------------------------------------------

#include "bdefs.h"
#include "pixelformat.h"

// Retail expands the functions of the converters, but not the functions of
// the readers and the writers that they call.
#pragma inline_depth(2)


// ------------------------------------------------------------------ //
// Pixel readers and the pixel writer.
// ------------------------------------------------------------------ //

// NOTE: retail has each pixel function after the first conversion that uses
// it, and calls most of them. That is the form of the functions of a class
// template, thus they are templates here.

// Reads the pixels of a format with a palette.
template<class T>
class PaletteReader
{
public:

	struct Color
	{
		DBYTE a, r, g, b;
	};

	void Init(FMConvertRequest *pRequest)
	{
		m_pPalette = (Color*)pRequest->m_pSrcPalette;
	}

	PValue		Convert(T *pSrc);

	Color		*m_pPalette;
};


// 0x1cf0770.
template<class T>
PValue PaletteReader<T>::Convert(T *pSrc)
{
	return (m_pPalette[*pSrc].r << 16) | (m_pPalette[*pSrc].g << 8) | m_pPalette[*pSrc].b;
}


// Reads the pixels of a format without a palette.
template<class T>
class PixelReader
{
public:

	void Init(FMConvertRequest *pRequest)
	{
		FormatMgr *pMgr = pRequest->m_pFormatMgr;
		PFormat *pFormat = pRequest->m_pSrcFormat;

		m_pTables[CP_ALPHA] = pMgr->m_FromTables[pFormat->m_nBits[CP_ALPHA]];
		m_pTables[CP_RED] = pMgr->m_FromTables[pFormat->m_nBits[CP_RED]];
		m_pTables[CP_GREEN] = pMgr->m_FromTables[pFormat->m_nBits[CP_GREEN]];
		m_pTables[CP_BLUE] = pMgr->m_FromTables[pFormat->m_nBits[CP_BLUE]];
		m_pFormat = pFormat;
	}

	PValue		Convert(T *pSrc);

	PFormat		*m_pFormat;							// +0x00
	DBYTE		*m_pTables[NUM_COLORPLANES];		// +0x04
};


// 0x1cf0d50 (8 bits), 0x1cf12b0 (16 bits).
template<class T>
PValue PixelReader<T>::Convert(T *pSrc)
{
	DDWORD data = *pSrc;
	DDWORD planes[NUM_COLORPLANES];

	planes[CP_ALPHA] = m_pTables[CP_ALPHA][(m_pFormat->m_Masks[CP_ALPHA] & data) >> m_pFormat->m_FirstBits[CP_ALPHA]];
	planes[CP_RED] = m_pTables[CP_RED][(m_pFormat->m_Masks[CP_RED] & data) >> m_pFormat->m_FirstBits[CP_RED]];
	planes[CP_GREEN] = m_pTables[CP_GREEN][(m_pFormat->m_Masks[CP_GREEN] & data) >> m_pFormat->m_FirstBits[CP_GREEN]];
	planes[CP_BLUE] = m_pTables[CP_BLUE][(m_pFormat->m_Masks[CP_BLUE] & data) >> m_pFormat->m_FirstBits[CP_BLUE]];
	return (planes[CP_ALPHA] << 24) | (planes[CP_RED] << 16) | (planes[CP_GREEN] << 8) | planes[CP_BLUE];
}


// Reads the pixels of a format with 8 bits for each plane.
template<class T>
class PixelReader32 : public PixelReader<T>
{
public:

	PValue		Convert(T *pSrc);
};


// 0x1cf1910.
template<class T>
PValue PixelReader32<T>::Convert(T *pSrc)
{
	DDWORD data = *pSrc;
	DDWORD planes[NUM_COLORPLANES];

	planes[CP_ALPHA] = (data >> m_pFormat->m_FirstBits[CP_ALPHA]) & 0xFF;
	planes[CP_RED] = (data >> m_pFormat->m_FirstBits[CP_RED]) & 0xFF;
	planes[CP_GREEN] = (data >> m_pFormat->m_FirstBits[CP_GREEN]) & 0xFF;
	planes[CP_BLUE] = (data >> m_pFormat->m_FirstBits[CP_BLUE]) & 0xFF;
	return (planes[CP_ALPHA] << 24) | (planes[CP_RED] << 16) | (planes[CP_GREEN] << 8) | planes[CP_BLUE];
}


// Makes a pixel of a format from a color.
template<class T>
class PixelWriter
{
public:

	void Init(FMConvertRequest *pRequest)
	{
		FormatMgr *pMgr = pRequest->m_pFormatMgr;
		PFormat *pFormat = pRequest->m_pDestFormat;

		m_pFormat = pFormat;
		m_pTables[CP_ALPHA] = pMgr->m_ToTables[pFormat->m_nBits[CP_ALPHA]];
		m_pTables[CP_RED] = pMgr->m_ToTables[pFormat->m_nBits[CP_RED]];
		m_pTables[CP_GREEN] = pMgr->m_ToTables[pFormat->m_nBits[CP_GREEN]];
		m_pTables[CP_BLUE] = pMgr->m_ToTables[pFormat->m_nBits[CP_BLUE]];
	}

	T			Convert(PValue *pValue);

	DBYTE		*m_pTables[NUM_COLORPLANES];		// +0x00
	PFormat		*m_pFormat;							// +0x10
};


// 0x1cf07a0 (8 bits), 0x1cf0930 (16 bits), 0x1cf0b70 (32 bits).
template<class T>
T PixelWriter<T>::Convert(PValue *pValue)
{
	PValue value = *pValue;
	T data;

	data = (T)m_pTables[CP_ALPHA][PVALUE_A(value)] << m_pFormat->m_FirstBits[CP_ALPHA];
	data |= (T)m_pTables[CP_RED][PVALUE_R(value)] << m_pFormat->m_FirstBits[CP_RED];
	data |= (T)m_pTables[CP_GREEN][PVALUE_G(value)] << m_pFormat->m_FirstBits[CP_GREEN];
	data |= (T)m_pTables[CP_BLUE][PVALUE_B(value)] << m_pFormat->m_FirstBits[CP_BLUE];
	return data;
}


// The loops of a conversion.
// NEAR: the sizes are those of retail (but for the readers of a palette,
// which retail expands in some of the loops). Two variables have each the
// stack slot of the other.
template<class SrcType, class DestType, class Converter>
inline void fm_ConvertLines(FMConvertRequest *pRequest, Converter &converter, SrcType *pDummySrc, DestType *pDummyDest)
{
	SrcType *pSrc;
	DestType *pDest;
	DBYTE *pSrcLine, *pDestLine;
	DDWORD x, y;

	pSrcLine = pRequest->m_pSrc;
	pDestLine = pRequest->m_pDest;

	for (y=pRequest->m_Height; y; y--)
	{
		x = pRequest->m_Width;
		pSrc = (SrcType*)pSrcLine;
		pDest = (DestType*)pDestLine;

		if (pRequest->m_Flags & FMCONVERT_OR)
		{
			for (; x; x--)
			{
				*pDest |= converter.Convert(pSrc);
				pSrc++;
				pDest++;
			}
		}
		else
		{
			for (; x; x--)
			{
				*pDest = converter.Convert(pSrc);
				pSrc++;
				pDest++;
			}
		}

		pSrcLine += pRequest->m_SrcPitch;
		pDestLine += pRequest->m_DestPitch;
	}
}


// Reads a pixel, then makes a pixel of the other format.
template<class SrcType, class DestType, class Reader, class Writer>
class PixelConverter
{
public:

	void Init(FMConvertRequest *pRequest)
	{
		m_Reader.Init(pRequest);
		m_Writer.Init(pRequest);
	}

	DestType Convert(SrcType *pSrc)
	{
		PValue value = m_Reader.Convert(pSrc);
		return m_Writer.Convert(&value);
	}

	Reader		m_Reader;
	Writer		m_Writer;
};


// Uses only a reader or only a writer.
template<class SrcType, class DestType, class Part>
class HalfConverter
{
public:

	void Init(FMConvertRequest *pRequest)
	{
		m_Part.Init(pRequest);
	}

	DestType Convert(SrcType *pSrc)
	{
		return m_Part.Convert(pSrc);
	}

	Part		m_Part;
};


// ------------------------------------------------------------------ //
// The conversions. fm_XToY: 8P is a format with a palette.
// ------------------------------------------------------------------ //

// 0x1cf0500. The formats are the same.
// RETAIL BUG: with FMCONVERT_OR, this adds the destination to the source.
static DRESULT fm_CopyPixels(FMConvertRequest *pRequest)
{
	DDWORD nBytes, nDWords, nWords, x, y;
	DBYTE *pSrcLine, *pDestLine, *pSrc, *pDest;

	nBytes = pRequest->m_Width << pRequest->m_pSrcFormat->GetBytesPerPixelShift();
	pSrcLine = pRequest->m_pSrc;
	pDestLine = pRequest->m_pDest;

	if (pRequest->m_Flags & FMCONVERT_OR)
	{
		nDWords = nWords = 0;

		if (!((DDWORD)pSrcLine & 3) && !((DDWORD)pDestLine & 3))
		{
			nDWords = nBytes >> 2;
			nBytes -= nDWords << 2;
		}
		else if (!((DDWORD)pSrcLine & 1) && !((DDWORD)pDestLine & 1))
		{
			nWords = nBytes >> 1;
			nBytes -= nWords << 1;
		}

		for (y=pRequest->m_Height; y; y--)
		{
			pDest = pDestLine;
			pSrc = pSrcLine;

			for (x=nDWords; x; x--)
			{
				*(DDWORD*)pSrc |= *(DDWORD*)pDest;
				pDest += 4;
				pSrc += 4;
			}

			for (x=nWords; x; x--)
			{
				*(D_WORD*)pSrc |= *(D_WORD*)pDest;
				pDest += 2;
				pSrc += 2;
			}

			for (x=nBytes; x; x--)
			{
				*pSrc |= *pDest;
				pDest++;
				pSrc++;
			}

			pDestLine += pRequest->m_DestPitch;
			pSrcLine += pRequest->m_SrcPitch;
		}
	}
	else
	{
		for (y=pRequest->m_Height; y; y--)
		{
			memcpy(pDestLine, pSrcLine, nBytes);
			pSrcLine += pRequest->m_SrcPitch;
			pDestLine += pRequest->m_DestPitch;
		}
	}

	return DE_OK;
}


// 0x1cf0630.
static DRESULT fm_8PTo8(FMConvertRequest *pRequest)
{
	PixelConverter<DBYTE, DBYTE, PaletteReader<DBYTE>, PixelWriter<DBYTE> > converter;

	converter.Init(pRequest);
	fm_ConvertLines(pRequest, converter, (DBYTE*)DNULL, (DBYTE*)DNULL);
	return DE_OK;
}


// 0x1cf0800.
static DRESULT fm_8PTo16(FMConvertRequest *pRequest)
{
	PixelConverter<DBYTE, D_WORD, PaletteReader<DBYTE>, PixelWriter<D_WORD> > converter;

	converter.Init(pRequest);
	fm_ConvertLines(pRequest, converter, (DBYTE*)DNULL, (D_WORD*)DNULL);
	return DE_OK;
}


// 0x1cf09a0.
static DRESULT fm_8PTo32(FMConvertRequest *pRequest)
{
	PixelConverter<DBYTE, DDWORD, PaletteReader<DBYTE>, PixelWriter<DDWORD> > converter;

	if (pRequest->m_pDestFormat->IsSameFormat(&pRequest->m_pFormatMgr->m_PValueFormat))
	{
		HalfConverter<DBYTE, DDWORD, PaletteReader<DBYTE> > reader;

		reader.Init(pRequest);
		fm_ConvertLines(pRequest, reader, (DBYTE*)DNULL, (DDWORD*)DNULL);
		return DE_OK;
	}

	converter.Init(pRequest);
	fm_ConvertLines(pRequest, converter, (DBYTE*)DNULL, (DDWORD*)DNULL);
	return DE_OK;
}


// 0x1cf0be0.
static DRESULT fm_8To8(FMConvertRequest *pRequest)
{
	PixelConverter<DBYTE, DBYTE, PixelReader<DBYTE>, PixelWriter<DBYTE> > converter;

	if (pRequest->m_pSrcFormat->IsSameFormat(pRequest->m_pDestFormat))
		return fm_CopyPixels(pRequest);

	converter.Init(pRequest);
	fm_ConvertLines(pRequest, converter, (DBYTE*)DNULL, (DBYTE*)DNULL);
	return DE_OK;
}


// 0x1cf0de0.
static DRESULT fm_8To16(FMConvertRequest *pRequest)
{
	PixelConverter<DBYTE, D_WORD, PixelReader<DBYTE>, PixelWriter<D_WORD> > converter;

	converter.Init(pRequest);
	fm_ConvertLines(pRequest, converter, (DBYTE*)DNULL, (D_WORD*)DNULL);
	return DE_OK;
}


// 0x1cf0f30.
static DRESULT fm_8To32(FMConvertRequest *pRequest)
{
	PixelConverter<DBYTE, DDWORD, PixelReader<DBYTE>, PixelWriter<DDWORD> > converter;

	if (pRequest->m_pDestFormat->IsSameFormat(&pRequest->m_pFormatMgr->m_PValueFormat))
	{
		HalfConverter<DBYTE, DDWORD, PixelReader<DBYTE> > reader;

		reader.Init(pRequest);
		fm_ConvertLines(pRequest, reader, (DBYTE*)DNULL, (DDWORD*)DNULL);
		return DE_OK;
	}

	converter.Init(pRequest);
	fm_ConvertLines(pRequest, converter, (DBYTE*)DNULL, (DDWORD*)DNULL);
	return DE_OK;
}


// 0x1cf1160.
static DRESULT fm_16To8(FMConvertRequest *pRequest)
{
	PixelConverter<D_WORD, DBYTE, PixelReader<D_WORD>, PixelWriter<DBYTE> > converter;

	converter.Init(pRequest);
	fm_ConvertLines(pRequest, converter, (D_WORD*)DNULL, (DBYTE*)DNULL);
	return DE_OK;
}


// 0x1cf1340.
static DRESULT fm_16To16(FMConvertRequest *pRequest)
{
	PixelConverter<D_WORD, D_WORD, PixelReader<D_WORD>, PixelWriter<D_WORD> > converter;

	if (pRequest->m_pSrcFormat->IsSameFormat(pRequest->m_pDestFormat))
		return fm_CopyPixels(pRequest);

	converter.Init(pRequest);
	fm_ConvertLines(pRequest, converter, (D_WORD*)DNULL, (D_WORD*)DNULL);
	return DE_OK;
}


// 0x1cf14b0.
static DRESULT fm_16To32(FMConvertRequest *pRequest)
{
	PixelConverter<D_WORD, DDWORD, PixelReader<D_WORD>, PixelWriter<DDWORD> > converter;

	if (pRequest->m_pDestFormat->IsSameFormat(&pRequest->m_pFormatMgr->m_PValueFormat))
	{
		HalfConverter<D_WORD, DDWORD, PixelReader<D_WORD> > reader;

		reader.Init(pRequest);
		fm_ConvertLines(pRequest, reader, (D_WORD*)DNULL, (DDWORD*)DNULL);
		return DE_OK;
	}

	converter.Init(pRequest);
	fm_ConvertLines(pRequest, converter, (D_WORD*)DNULL, (DDWORD*)DNULL);
	return DE_OK;
}


// 0x1cf16e0.
static DRESULT fm_32To8(FMConvertRequest *pRequest)
{
	PixelConverter<DDWORD, DBYTE, PixelReader32<DDWORD>, PixelWriter<DBYTE> > converter;

	if (pRequest->m_pSrcFormat->IsSameFormat(&pRequest->m_pFormatMgr->m_PValueFormat))
	{
		HalfConverter<DDWORD, DBYTE, PixelWriter<DBYTE> > writer;

		writer.Init(pRequest);
		fm_ConvertLines(pRequest, writer, (DDWORD*)DNULL, (DBYTE*)DNULL);
		return DE_OK;
	}

	converter.Init(pRequest);
	fm_ConvertLines(pRequest, converter, (DDWORD*)DNULL, (DBYTE*)DNULL);
	return DE_OK;
}


// 0x1cf1970.
static DRESULT fm_32To16(FMConvertRequest *pRequest)
{
	PixelConverter<DDWORD, D_WORD, PixelReader32<DDWORD>, PixelWriter<D_WORD> > converter;

	if (pRequest->m_pSrcFormat->IsSameFormat(&pRequest->m_pFormatMgr->m_PValueFormat))
	{
		HalfConverter<DDWORD, D_WORD, PixelWriter<D_WORD> > writer;

		writer.Init(pRequest);
		fm_ConvertLines(pRequest, writer, (DDWORD*)DNULL, (D_WORD*)DNULL);
		return DE_OK;
	}

	converter.Init(pRequest);
	fm_ConvertLines(pRequest, converter, (DDWORD*)DNULL, (D_WORD*)DNULL);
	return DE_OK;
}


// 0x1cf1ba0.
// RETAIL BUG: this copies the pixels if the destination has the format of
// PValue. It does not examine the format of the source.
static DRESULT fm_32To32(FMConvertRequest *pRequest)
{
	PixelConverter<DDWORD, DDWORD, PixelReader32<DDWORD>, PixelWriter<DDWORD> > converter;

	if (pRequest->m_pDestFormat->IsSameFormat(&pRequest->m_pFormatMgr->m_PValueFormat))
		return fm_CopyPixels(pRequest);

	converter.Init(pRequest);
	fm_ConvertLines(pRequest, converter, (DDWORD*)DNULL, (DDWORD*)DNULL);
	return DE_OK;
}


// ------------------------------------------------------------------ //
// Tables.
// ------------------------------------------------------------------ //

// 0x1d43980.
static DDWORD g_BytesPerPixelShifts[NUM_PIXELFORMATS] = {0, 0, 1, 2};

typedef DRESULT (*FMConvertFn)(FMConvertRequest *pRequest);

// 0x1d43990: [source][destination].
static FMConvertFn g_ConvertFns[NUM_PIXELFORMATS][NUM_PIXELFORMATS] =
{
	fm_CopyPixels,	fm_8PTo8,	fm_8PTo16,	fm_8PTo32,
	DNULL,			fm_8To8,	fm_8To16,	fm_8To32,
	DNULL,			fm_16To8,	fm_16To16,	fm_16To32,
	DNULL,			fm_32To8,	fm_32To16,	fm_32To32
};


// ------------------------------------------------------------------ //
// PFormat.
// ------------------------------------------------------------------ //

static void pf_SetupPlane(PFormat *pFormat, DDWORD iPlane);
static void pf_GetMaskBits(DDWORD mask, DDWORD *pLastBit, DDWORD *pFirstBit);


void PFormat::Init(DDWORD type, DDWORD aMask, DDWORD rMask, DDWORD gMask, DDWORD bMask)
{
	DDWORD i;

	m_Type = type;
	m_Masks[CP_ALPHA] = aMask;
	m_Masks[CP_RED] = rMask;
	m_Masks[CP_GREEN] = gMask;
	m_Masks[CP_BLUE] = bMask;

	for (i=0; i < NUM_COLORPLANES; i++)
		pf_SetupPlane(this, i);
}


// 0x1cf1d60.
static void pf_SetupPlane(PFormat *pFormat, DDWORD iPlane)
{
	DDWORD firstBit, lastBit;

	pf_GetMaskBits(pFormat->m_Masks[iPlane], &lastBit, &firstBit);
	pFormat->m_nBits[iPlane] = lastBit - firstBit;
	pFormat->m_FirstBits[iPlane] = firstBit;
}


// 0x1cf1da0. *pLastBit is the bit after the last bit of the mask.
static void pf_GetMaskBits(DDWORD mask, DDWORD *pLastBit, DDWORD *pFirstBit)
{
	DDWORD i, testBit;

	*pFirstBit = 0;
	testBit = 1;
	for (i=0; i < 32; i++)
	{
		if (mask & testBit)
			break;

		testBit <<= 1;
		(*pFirstBit)++;
	}

	*pLastBit = *pFirstBit;
	for (i=0; i < 32; i++)
	{
		if (!(mask & testBit))
			break;

		testBit <<= 1;
		(*pLastBit)++;
	}
}


DDWORD PFormat::GetBytesPerPixelShift()
{
	return g_BytesPerPixelShifts[m_Type];
}


DDWORD PFormat::GetType()
{
	return m_Type;
}


BOOL PFormat::IsSameFormat(PFormat *pOther)
{
	return m_Type == pOther->m_Type &&
		m_Masks[CP_ALPHA] == pOther->m_Masks[CP_ALPHA] &&
		m_Masks[CP_RED] == pOther->m_Masks[CP_RED] &&
		m_Masks[CP_GREEN] == pOther->m_Masks[CP_GREEN] &&
		m_Masks[CP_BLUE] == pOther->m_Masks[CP_BLUE];
}


// ------------------------------------------------------------------ //
// FMConvertRequest.
// ------------------------------------------------------------------ //

FMConvertRequest::FMConvertRequest()
{
	m_pSrcPalette = DNULL;
	m_pSrcFormat = DNULL;
	m_pSrc = DNULL;
	m_SrcPitch = -1;
	m_pDestFormat = DNULL;
	m_pDest = DNULL;
	m_DestPitch = -1;
	m_Height = m_Width = (DDWORD)-1;
	m_Flags = 0;
}


BOOL FMConvertRequest::IsValid()
{
	if (!m_pSrcFormat || !m_pSrc || m_SrcPitch == -1 || !m_pDestFormat || !m_pDest ||
		m_DestPitch == -1 || m_Width == (DDWORD)-1 || m_Height == (DDWORD)-1)
	{
		return FALSE;
	}

	if (m_pSrcFormat->m_Type == BPP_8P && !m_pSrcPalette)
		return FALSE;

	return TRUE;
}


// ------------------------------------------------------------------ //
// FormatMgr.
// ------------------------------------------------------------------ //

FormatMgr::FormatMgr()
{
	m_PValueFormat.Init(BPP_32, 0xFF000000, 0x00FF0000, 0x0000FF00, 0x000000FF);
	InitTables();
}


void FormatMgr::InitTables()
{
	DDWORD i, j, maxValue;

	m_FromTables[0] = &m_FromTableData[0];
	m_FromTables[1] = &m_FromTableData[1];
	m_FromTables[2] = &m_FromTableData[1+2];
	m_FromTables[3] = &m_FromTableData[1+2+4];
	m_FromTables[4] = &m_FromTableData[1+2+4+8];
	m_FromTables[5] = &m_FromTableData[1+2+4+8+16];
	m_FromTables[6] = &m_FromTableData[1+2+4+8+16+32];
	m_FromTables[7] = &m_FromTableData[1+2+4+8+16+32+64];
	m_FromTables[8] = &m_FromTableData[1+2+4+8+16+32+64+128];

	for (i=0; i < 9; i++)
	{
		maxValue = (1 << i) - 1;

		for (j=0; j <= maxValue; j++)
		{
			if (maxValue == 0)
				m_FromTables[i][j] = 0;
			else
				m_FromTables[i][j] = (DBYTE)((j * 255) / maxValue);
		}

		for (j=0; j < 256; j++)
			m_ToTables[i][j] = (DBYTE)((j * maxValue) / 255);
	}
}


DRESULT FormatMgr::ConvertPixels(FMConvertRequest *pRequest)
{
	FMConvertFn fn;

	if (!pRequest->IsValid())
		return DE_ERROR;

	pRequest->m_pFormatMgr = this;

	fn = g_ConvertFns[pRequest->m_pSrcFormat->GetType()][pRequest->m_pDestFormat->GetType()];
	if (!fn)
		return LT_UNSUPPORTED;

	return fn(pRequest);
}
