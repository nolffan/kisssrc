//------------------------------------------------------------------
//
//	FILE	  : pixelformat.h
//
//	PURPOSE	  : The formats of pixels, and the conversion of a block
//              of pixels from one format to another.
//
//	NOTE	  : Client.exe 0x1cf0500..0x1cf2053. Nothing in the retail
//              client calls this module. The names are from the
//              LithTech 3.x engine (pixelformat.h), which has a later
//              version with compressed formats.
//
//------------------------------------------------------------------

#ifndef __PIXELFORMAT_H__
#define __PIXELFORMAT_H__


	#include "basedefs_de.h"


	// A color with 8 bits for each plane: A8R8G8B8.
	typedef DDWORD PValue;

	#define PVALUE_A(val)	((val) >> 24)
	#define PVALUE_R(val)	(((val) >> 16) & 0xFF)
	#define PVALUE_G(val)	(((val) >> 8) & 0xFF)
	#define PVALUE_B(val)	((val) & 0xFF)

	// The indices of the color planes.
	#define CP_ALPHA		0
	#define CP_RED			1
	#define CP_GREEN		2
	#define CP_BLUE			3
	#define NUM_COLORPLANES	4

	// PFormat::m_Type.
	#define BPP_8P			0		// 8 bits, with a palette.
	#define BPP_8			1
	#define BPP_16			2
	#define BPP_32			3
	#define NUM_PIXELFORMATS 4

	#define FMCONVERT_OR	1		// Add the pixels to the destination.


	// The format of a pixel.
	class PFormat
	{
	public:
		void		Init(DDWORD type, DDWORD aMask, DDWORD rMask, DDWORD gMask, DDWORD bMask);	// 0x1cf1d20
		DDWORD		GetBytesPerPixelShift();		// 0x1cf1df0
		DDWORD		GetType();						// 0x1cf1e00
		BOOL		IsSameFormat(PFormat *pOther);	// 0x1cf1e10

		DDWORD		m_Type;							// +0x00 BPP_
		DDWORD		m_Masks[NUM_COLORPLANES];		// +0x04
		DDWORD		m_nBits[NUM_COLORPLANES];		// +0x14
		DDWORD		m_FirstBits[NUM_COLORPLANES];	// +0x24
	};
	typedef char __check_PFormat[(sizeof(PFormat) == 0x34) ? 1 : -1];


	// The input of FormatMgr::ConvertPixels.
	class FMConvertRequest
	{
	public:
					FMConvertRequest();				// 0x1cf1e60
		BOOL		IsValid();						// 0x1cf1e90

		PFormat		*m_pSrcFormat;		// +0x00
		DBYTE		*m_pSrc;			// +0x04
		int			m_SrcPitch;			// +0x08
		DBYTE		*m_pSrcPalette;		// +0x0c BPP_8P: 256 colors: A, R, G, B.
		PFormat		*m_pDestFormat;		// +0x10
		DBYTE		*m_pDest;			// +0x14
		int			m_DestPitch;		// +0x18
		DDWORD		m_Width;			// +0x1c
		DDWORD		m_Height;			// +0x20
		DDWORD		m_Flags;			// +0x24 FMCONVERT_
		class FormatMgr	*m_pFormatMgr;	// +0x28 (ConvertPixels sets it)
	};


	class FormatMgr
	{
	public:
					FormatMgr();					// 0x1cf1ee0
		void		InitTables();					// 0x1cf1f10 (name ours)
		DRESULT		ConvertPixels(FMConvertRequest *pRequest);	// 0x1cf2000

		PFormat		m_PValueFormat;					// +0x000
		DBYTE		m_ToTables[9][256];				// +0x034 8 bits to n bits
		DBYTE		*m_FromTables[9];				// +0x934 n bits to 8 bits
		DBYTE		m_FromTableData[511];			// +0x958
	};


#endif  // __PIXELFORMAT_H__
