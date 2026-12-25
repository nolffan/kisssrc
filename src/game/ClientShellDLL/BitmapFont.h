// BitmapFont.h -- a font that is a picture with the characters in one row.
//
// cshell.dll 0x200dae70 to 0x200dafb0 and 0x200b2410 to 0x200b36b0. The names
// are ours. A file .pcf has the places of the characters: the font and the
// picture have the same name.

#ifndef __BITMAPFONT_H__
#define __BITMAPFONT_H__

#include <stdarg.h>
#include "ClientGlobals.h"

#define ALIGN_CENTER		0x01		// x is the center
#define ALIGN_MIDDLE		0x02		// y is the middle
#define ALIGN_SCALED		0x04		// for a screen of 640 by 480
#define ALIGN_RIGHT			0x08		// x is the right side

// What the file has. The size is 0x51c.
struct FontData
{
	char			m_Picture[0x100];		// +0x000: the name of the picture
	short			m_Widths[0x100];		// +0x100
	short			m_Places[0x100];		// +0x300: X in the picture
	int				m_Unknown500;
	float			m_fRed;					// +0x504: the transparent color
	float			m_fGreen;				// +0x508
	float			m_fBlue;				// +0x50c
	int				m_nSpaceWidth;			// +0x510
	int				m_nMaxWidth;			// +0x514
	int				m_nHeight;				// +0x518
};

// The size is 0x520.
class FontFile
{
	public:

						FontFile();						// 0x200dae70
						~FontFile();					// 0x200dae90

		virtual int		Write(char *pFilename);			// 0x200daea0
		virtual int		Read(char *pFilename);			// 0x200daef0
		virtual short	GetWidth(char c);				// 0x200daf80

		void			FindSpaceWidth();				// 0x200daf40

		FontData		m_Data;							// +0x04
};

// The size is 0x53c.
class BitmapFont : public FontFile
{
	public:

						BitmapFont();					// 0x200b2410
						~BitmapFont();					// 0x200b2450

		virtual int		Read(char *pFilename);			// 0x200b24f0: with the files of the engine

		void			Term();							// 0x200b24a0
		bool			Init(ClientDE *pClientDE, class DisplayMgr *pDisplay, char *pName, bool bOptimize);	// 0x200b2550

		// These draw a text. They give false if there is no text or no surface.
		bool			DrawChar(HSURFACE hDest, int x, int y, char c);					// 0x200b26a0
		bool			Draw(HSURFACE hDest, int x, int y, char *pText);				// 0x200b2710
		bool			DrawMaxWidth(HSURFACE hDest, int x, int y, char *pText, DDWORD nMax);	// 0x200b2810
		bool			DrawScaled(HSURFACE hDest, int x, int y, char *pText);			// 0x200b2940
		bool			DrawScaled(HSURFACE hDest, int x, int y, float fScaleX, float fScaleY, char *pText);	// 0x200b2b10
		bool			DrawWrapped(HSURFACE hDest, int x, int y, int nWidth, char *pText);	// 0x200b2cf0: the spaces fill the width
		bool			DrawScaled2(HSURFACE hDest, int x, int y, char *pText, DDWORD nMax);	// 0x200b2f40: DrawScaled with a maximum width
		bool			DrawRight(HSURFACE hDest, int x, int y, char *pText);			// 0x200b3300: DrawScaled; x is the right side
		void			Print(HSURFACE hDest, int x, int y, char *pFormat, ...);			// 0x200b34f0
		void			PrintAligned(HSURFACE hDest, int x, int y, int nFlags, char *pFormat, ...);			// 0x200b3530: ALIGN_
		void			PrintAlignedV(HSURFACE hDest, int x, int y, int nFlags, char *pFormat, va_list marker);	// 0x200b3580
		void			DrawAligned(HSURFACE hDest, int x, int y, char *pText, int nFlags);			// 0x200b35d0
		void			DrawAlignedScaled(HSURFACE hDest, int x, int y, char *pText, int nFlags);	// 0x200b3640

		void			GetTextSize(char *pText, int *pWidth, int *pHeight);			// 0x200b3180
		void			GetScaledTextSize(char *pText, int *pWidth, int *pHeight);	// 0x200b3230
		virtual short	GetWidth(char c);												// 0x200b36b0: with the extra space

		DDWORD			GetHeight()
		{
			if(!m_hSurface)
				return 0;
			return m_nHeight;
		}

		DDWORD			GetTextHeight(int nLines)	{return GetHeight() * nLines;}

		void			SetAlpha(float fAlpha)
		{
			g_pClientDE->SetSurfaceAlpha(m_hSurface, fAlpha, 0);
		}

		ClientDE		*m_pClientDE;			// +0x520
		class DisplayMgr	*m_pDisplay;		// +0x524
		HSURFACE		m_hSurface;				// +0x528
		HDECOLOR		m_hTransparent;			// +0x52c
		DDWORD			m_nWidth;				// +0x530
		DDWORD			m_nHeight;				// +0x534
		int				m_nExtraSpace;			// +0x538: between two characters
};

#endif  // __BITMAPFONT_H__
