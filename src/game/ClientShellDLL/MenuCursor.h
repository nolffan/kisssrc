// MenuCursor.h -- the mouse pointer of the menus, and the small text next to it.
//
// cshell.dll 0x20023df0 to 0x20024650. The names are ours.

#ifndef __MENUCURSOR_H__
#define __MENUCURSOR_H__

#include "ClientGlobals.h"
#include "DisplayMgr.h"

#define MAX_CURSOR_BUFFERS	4

// The code that OnKey gets when the player releases the left button.
#define KEY_MOUSE_FIRST		0xb0

// The size is 0xa4.
class MenuCursor
{
	public:

						MenuCursor();					// 0x20023df0
						~MenuCursor()	{Term();}		// 0x20023e60

		void			ForgetBackground();				// 0x20023e70: the screen is new
		bool			CreateBackground();				// 0x20023ea0
		void			DeleteBackground();				// 0x20023f50
		void			Reset();						// 0x20023fa0: after a change of the screen mode
		bool			Init(DisplayMgr *pDisplay, char *pName, int nPictures);	// 0x20023fc0
		void			Term();							// 0x20024110
		void			GetTextSize(char *pText, int *pWidth, int *pHeight);	// 0x200241c0
		void			RestoreBackground(HSURFACE hDest);	// 0x20024250
		void			SaveBackground(HSURFACE hDest);	// 0x200242c0
		void			SetToolTip(char *pText);		// 0x20024410: for one frame
		void			Draw(HSURFACE hDest);			// 0x20024440
		void			Move(DDWORD nMaxX, DDWORD nMaxY);	// 0x20024590

		void			SetX(float x)		{m_fX = x;}
		void			SetY(float y)		{m_fY = y;}
		void			SetPicture(int nPicture)	{m_nPicture = nPicture;}

		// The width of the picture that is in use.
		DDWORD			GetWidth()
		{
			if(m_nPicture < 0 || m_nPicture > 2)
				return 0;
			return m_nWidths[m_nPicture];
		}

		DisplayMgr		*m_pDisplay;			// +0x00
		float			m_fX;					// +0x04
		float			m_fY;					// +0x08
		HSURFACE		m_hPictures[2];			// +0x0c
		DDWORD			m_nWidths[2];			// +0x14
		DDWORD			m_nHeights[2];			// +0x1c
		int				m_nPicture;				// +0x24: the one that is in use
		int				m_nOldX[MAX_CURSOR_BUFFERS];		// +0x28: where the background goes
		int				m_nOldY[MAX_CURSOR_BUFFERS];		// +0x38
		DDWORD			m_nMaxWidth;			// +0x48
		DDWORD			m_nMaxHeight;			// +0x4c
		HSURFACE		m_hBackgrounds[MAX_CURSOR_BUFFERS];	// +0x50
		bool			m_bSaved[MAX_CURSOR_BUFFERS];		// +0x60
		int				m_nPictures;			// +0x64
		bool			m_bTextSaved[MAX_CURSOR_BUFFERS];	// +0x68
		HSURFACE		m_hTextBackgrounds[MAX_CURSOR_BUFFERS];	// +0x6c
		char			*m_pToolTip;			// +0x7c
		bool			m_bToolTip;				// +0x80
		bool			m_Unknown81;
		int				m_nTextWidth;			// +0x84
		int				m_nTextHeight;			// +0x88
		HDEFONT			m_hFont;				// +0x8c
		HDECOLOR		m_hTextColor;			// +0x90
		HDECOLOR		m_hBackColor;			// +0x94
		HSTRING			m_hText;				// +0x98
		int				m_nBuffers;				// +0x9c
		bool			m_bHidden;				// +0xa0
};

#endif  // __MENUCURSOR_H__
