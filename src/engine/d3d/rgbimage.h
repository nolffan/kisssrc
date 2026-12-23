// rgbimage.h -- the classes that write a small 256-color copy of the screen.
//
// KISS only (Shogo does not have them). All names are ours. d3d_surface.cpp
// (d3d_WriteScreenPCX) is the only user.
//
//   CRGBImage		an image with 8 or 16 bits for each pixel
//   CColorHistogram	the number of pixels of each color (histogram.cpp)
//   CColorQuantizer	finds 256 colors for an image (quantize.cpp)
//   CPCXFile		reads and writes PCX files (pcxfile.cpp)

#ifndef __RGBIMAGE_H__
#define __RGBIMAGE_H__

	#include <math.h>


	// ------------------------------------------------------------------ //
	// CRGBImage (0x38 bytes; vtable 0x10042290). It does not own the bits.
	// ------------------------------------------------------------------ //

	class CRGBImage
	{
	public:

		CRGBImage() : m_pBits8(NULL), m_pBits16(NULL), m_nPixels(0)		// 0x10021f2a
		{
			Clear();
		}

		void Clear()
		{
			m_pBits8 = NULL;
			m_pBits16 = NULL;
			m_nPixels = 0;
		}

		// 0x10021f3e
		void Init(void *pBits, DWORD nPixels, DWORD width, DWORD height, DWORD pitch,
			WORD rBits, WORD gBits, WORD bBits, WORD rShift, WORD gShift, WORD bShift, WORD nPixelBytes)
		{
			int i;

			if(nPixelBytes > 2)
			{
				Clear();
				return;
			}

			m_pBits8 = (BYTE*)pBits;
			m_pBits16 = (WORD*)pBits;
			m_nPixels = nPixels;
			m_Width = width;
			m_Height = height;
			m_Pitch = pitch;
			m_nPixelBytes = nPixelBytes;
			m_rBits = rBits;
			m_gBits = gBits;
			m_bBits = bBits;

			m_rMask = 0;
			for(i=0; i < m_rBits; i++)
				m_rMask |= 1 << i;

			m_gMask = 0;
			for(i=0; i < m_gBits; i++)
				m_gMask |= 1 << i;

			m_bMask = 0;
			for(i=0; i < m_bBits; i++)
				m_bMask |= 1 << i;

			m_rShift = rShift;
			m_gShift = gShift;
			m_bShift = bShift;
		}

		virtual BYTE& GetRed(DWORD iPixel)		// 0x1002200e
		{
			DWORD y = iPixel / m_Width;
			DWORD offset = y*m_Pitch + (iPixel - y*m_Width)*m_nPixelBytes;

			m_Red = RedOf(m_pBits8[offset]);

			if(m_nPixelBytes == 1)
				m_Red = (m_pBits8[offset] >> m_rShift) & m_rMask;
			else if(m_nPixelBytes == 2)
				m_Red = (m_pBits16[offset >> 1] >> m_rShift) & m_rMask;

			return(m_Red);
		}

		// The parts of a color value.
		BYTE RedOf(DWORD color)					// 0x1002207e
		{
			if(m_nPixelBytes == 1)
				return((BYTE)((color >> m_rShift) & m_rMask));

			if(m_nPixelBytes == 2)
				return((BYTE)((color >> m_rShift) & m_rMask));

			return(0);
		}

		BYTE GreenOf(DWORD color)
		{
			if(m_nPixelBytes == 1)
				return((BYTE)((color >> m_gShift) & m_gMask));

			if(m_nPixelBytes == 2)
				return((BYTE)((color >> m_gShift) & m_gMask));

			return(0);
		}

		BYTE BlueOf(DWORD color)
		{
			if(m_nPixelBytes == 1)
				return((BYTE)((color >> m_bShift) & m_bMask));

			if(m_nPixelBytes == 2)
				return((BYTE)((color >> m_bShift) & m_bMask));

			return(0);
		}

		// RETAIL BUG: this writes m_Blue and returns m_Green. Nothing calls it.
		virtual BYTE& GetGreen(DWORD iPixel)	// 0x100220a3
		{
			DWORD y = iPixel / m_Width;
			DWORD offset = y*m_Pitch + (iPixel - y*m_Width)*m_nPixelBytes;

			if(m_nPixelBytes == 1)
				m_Blue = (m_pBits8[offset] >> m_gShift) & m_gMask;
			else if(m_nPixelBytes == 2)
				m_Blue = (m_pBits16[offset >> 1] >> m_gShift) & m_gMask;

			return(m_Green);
		}

		virtual BYTE& GetBlue(DWORD iPixel)		// 0x100220fc
		{
			DWORD y = iPixel / m_Width;
			DWORD offset = y*m_Pitch + (iPixel - y*m_Width)*m_nPixelBytes;

			if(m_nPixelBytes == 1)
				m_Blue = (m_pBits8[offset] >> m_bShift) & m_bMask;
			else if(m_nPixelBytes == 2)
				m_Blue = (m_pBits16[offset >> 1] >> m_bShift) & m_bMask;

			return(m_Blue);
		}

		virtual void GetRGB(DWORD iPixel, BYTE &r, BYTE &g, BYTE &b)	// 0x10022155
		{
			DWORD y = iPixel / m_Width;
			DWORD offset = y*m_Pitch + (iPixel - y*m_Width)*m_nPixelBytes;

			if(m_nPixelBytes == 1)
			{
				r = (m_pBits8[offset] >> m_rShift) & m_rMask;
				g = (m_pBits8[offset] >> m_gShift) & m_gMask;
				b = (m_pBits8[offset] >> m_bShift) & m_bMask;
			}
			else if(m_nPixelBytes == 2)
			{
				offset >>= 1;
				r = (m_pBits16[offset] >> m_rShift) & m_rMask;
				g = (m_pBits16[offset] >> m_gShift) & m_gMask;
				b = (m_pBits16[offset] >> m_bShift) & m_bMask;
			}
		}

		virtual void GetRGB(DWORD x, DWORD y, BYTE &r, BYTE &g, BYTE &b)	// 0x10022206
		{
			DWORD offset = y*m_Pitch + x*m_nPixelBytes;

			if(m_nPixelBytes == 1)
			{
				r = (m_pBits8[offset] >> m_rShift) & m_rMask;
				g = (m_pBits8[offset] >> m_gShift) & m_gMask;
				b = (m_pBits8[offset] >> m_bShift) & m_bMask;
			}
			else if(m_nPixelBytes == 2)
			{
				offset >>= 1;
				r = (m_pBits16[offset] >> m_rShift) & m_rMask;
				g = (m_pBits16[offset] >> m_gShift) & m_gMask;
				b = (m_pBits16[offset] >> m_bShift) & m_bMask;
			}
		}

		virtual void SetRGB(DWORD x, DWORD y, BYTE &r, BYTE &g, BYTE &b)	// 0x100222a6
		{
			DWORD offset = y*m_Pitch + x*m_nPixelBytes;

			if(m_nPixelBytes == 1)
			{
				m_pBits8[offset] = ((r & m_rMask) << m_rShift) |
					((g & m_gMask) << m_gShift) | ((b & m_bMask) << m_bShift);
			}
			else if(m_nPixelBytes == 2)
			{
				m_pBits16[offset >> 1] = (((WORD)r & m_rMask) << m_rShift) |
					(((WORD)g & m_gMask) << m_gShift) | (((WORD)b & m_bMask) << m_bShift);
			}
		}

		virtual void* AllocBits(DWORD nPixels)	// 0x1002234a
		{
			if(m_nPixelBytes == 1)
				return(new BYTE[nPixels]);

			if(m_nPixelBytes == 2)
				return(new WORD[nPixels]);

			return(NULL);
		}


	public:

		BYTE	*m_pBits8;			// 0x04 the bits
		DWORD	m_nPixels;			// 0x08
		WORD	*m_pBits16;			// 0x0c the same bits
		DWORD	m_Width;			// 0x10
		DWORD	m_Height;			// 0x14
		DWORD	m_Pitch;			// 0x18 in bytes
		DWORD	m_nPixelBytes;		// 0x1c 1 or 2
		WORD	m_rBits;			// 0x20 the number of bits of each part
		WORD	m_gBits;			// 0x22
		WORD	m_bBits;			// 0x24
		WORD	m_rShift;			// 0x26
		WORD	m_gShift;			// 0x28
		WORD	m_bShift;			// 0x2a
		WORD	m_rMask;			// 0x2c
		WORD	m_gMask;			// 0x2e
		WORD	m_bMask;			// 0x30
		BYTE	m_Red;				// 0x32 the results of GetRed, GetGreen, GetBlue
		BYTE	m_Green;			// 0x33
		BYTE	m_Blue;				// 0x34
	};


	// ------------------------------------------------------------------ //
	// CColorHistogram (0x40 bytes). After CColorQuantizer::Quantize, the
	// table has the index of the palette color of each color.
	// ------------------------------------------------------------------ //

	class CColorHistogram
	{
	public:

		CColorHistogram()
		{
			m_pCounts = NULL;
			m_nColors = 0;
		}

		~CColorHistogram()
		{
			if(m_pCounts)
			{
				delete m_pCounts;
				m_pCounts = NULL;
			}
		}

		void	Create(void *pBits, DWORD nPixels, DWORD width, DWORD height, DWORD pitch,
					WORD rBits, WORD gBits, WORD bBits, WORD rShift, WORD gShift, WORD bShift, WORD nPixelBytes);	// 0x10011790


	public:

		WORD		*m_pCounts;		// 0x00
		DWORD		m_nColors;		// 0x04 2 ^ the number of bits of a color
		CRGBImage	m_Image;		// 0x08
	};


	// ------------------------------------------------------------------ //
	// CColorQuantizer (0x180c bytes): median cut.
	// ------------------------------------------------------------------ //

	#define MAX_COLOR_BOXES		256

	struct ColorBox
	{
		DWORD	m_iFirst;			// 0x00 in m_pColors
		DWORD	m_iLast;			// 0x04
		DWORD	m_nPixels;			// 0x08
		int		m_Level;			// 0x0c the number of cuts
		BYTE	m_rMin, m_rMax;		// 0x10
		BYTE	m_gMin, m_gMax;		// 0x12
		BYTE	m_bMin, m_bMax;		// 0x14
	};

	class CColorQuantizer
	{
	public:

		CColorQuantizer()
		{
			m_pColors = NULL;
			m_Unknown1808 = 0;
		}

		~CColorQuantizer()
		{
			if(m_pColors)
			{
				delete m_pColors;
				m_pColors = NULL;
			}
		}

		WORD	Quantize(CColorHistogram *pHistogram, BYTE *pPalette, DWORD nMaxColors);		// 0x10015320


	protected:

		void	ShrinkBox(ColorBox *pBox, CColorHistogram *pHistogram);							// 0x10015610
		void	MakePalette(CColorHistogram *pHistogram, BYTE *pPalette, DWORD nBoxes);		// 0x10015710


	protected:

		ColorBox	m_Boxes[MAX_COLOR_BOXES];	// 0x0000
		DWORD		m_iAxis;					// 0x1800 0 red, 1 green, 2 blue
		WORD		*m_pColors;					// 0x1804 the colors that the image uses
		DWORD		m_Unknown1808;				// 0x1808 (?) set to 0
	};


	// ------------------------------------------------------------------ //
	// CPCXFile (vtable 0x10042218)
	// ------------------------------------------------------------------ //

	#pragma pack(push, 1)
	struct PCXHeader
	{
		BYTE	m_Manufacturer;		// 0x00 10
		BYTE	m_Version;			// 0x01 5: with a palette
		BYTE	m_Encoding;			// 0x02 1: run lengths
		BYTE	m_nBitsPerPixel;	// 0x03
		WORD	m_xMin, m_yMin;		// 0x04
		WORD	m_xMax, m_yMax;		// 0x08
		WORD	m_xDPI, m_yDPI;		// 0x0c
		BYTE	m_Palette[48];		// 0x10
		BYTE	m_Reserved;			// 0x40
		BYTE	m_nPlanes;			// 0x41
		WORD	m_nBytesPerLine;	// 0x42
		WORD	m_PaletteType;		// 0x44
		BYTE	m_Filler[58];		// 0x46
	};
	#pragma pack(pop)

	class CPCXFile
	{
	public:

				CPCXFile();			// 0x10015c10
				~CPCXFile();		// 0x10015c30

		virtual bool	Load(char *pFilename);						// 0x10015c70
		int				EncodeLine(BYTE *pLine, int len, BYTE **ppDest);	// 0x10015d30
		bool			Save(char *pFilename, BYTE *pBits, int width, int height, int pitch, BYTE *pPalette);	// 0x10015e20


	protected:

		PCXHeader	*m_pHeader;		// 0x04
		BYTE		*m_pFile;		// 0x08
		long		m_FileSize;		// 0x0c
		BYTE		*m_pData;		// 0x10 after the header
		BYTE		*m_pBits;		// 0x14 (?)
		DWORD		m_Unknown18;	// 0x18 (?)
		BYTE		m_Unknown1c[0x308];	// 0x1c (?) not used
	};

#endif  // __RGBIMAGE_H__
