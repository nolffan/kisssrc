// MenuControl.h -- the base class of the controls of the menus: a picture for each state.
//
// cshell.dll 0x200221d0 to 0x20022b80. The names are ours.

#ifndef __MENUCONTROL_H__
#define __MENUCONTROL_H__

#include "ClientGlobals.h"
#include "DisplayMgr.h"

class MenuCursor;
class MenuMgr;

enum ControlState
{
	CONTROL_NORMAL,
	CONTROL_CURRENT,			// the menu of this control is open
	CONTROL_HIGHLIGHT			// the mouse is over the control
};

#define MAX_TOOLTIP		128

// The size is 0xf4. The coordinates are for a screen of 640 x 480.
class MenuControl
{
	public:

						MenuControl();					// 0x200221d0
		virtual			~MenuControl();					// 0x20022280

		virtual bool	InitCursor(ClientDE *pClientDE, DisplayMgr *pDisplay, MenuCursor *pCursor);	// 0x200222c0
		virtual bool	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay);			// 0x20022290
		virtual void	Draw(HSURFACE hDest);			// 0x200225c0: only if the picture must change
		virtual void	DrawPicture(HSURFACE hDest);		// 0x20022440
		virtual void	DrawClicked(HSURFACE hDest);	// 0x20022640: for 0.25 seconds after a click
		virtual void	DrawNormal(HSURFACE hDest);		// 0x20022780
		virtual void	Load(char *pNormal, char *pHighlight, char *pCurrent);	// 0x200222f0
		virtual void	Term();							// 0x200223d0
		virtual void	OnMouseMove(DDWORD x, DDWORD y);	// 0x20022860
		virtual bool	IsInside(DDWORD x, DDWORD y);	// 0x200229b0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20022a70
		virtual void	Reset();						// 0x20022a80
		virtual void	OnClick(bool bSound);			// 0x20022ab0
		virtual void	SetHighlight(bool bHighlight, bool bSound);	// 0x20022b00
		virtual void	SetCurrent(bool bCurrent);		// 0x20022b60

		int				GetState()
		{
			if(m_bDisabled == true)
				return CONTROL_NORMAL;
			if(m_bCurrent == true)
				return CONTROL_CURRENT;
			return m_bHighlight == true ? CONTROL_HIGHLIGHT : CONTROL_NORMAL;
		}

		DDWORD			GetWidth()			{return m_nWidth;}
		DDWORD			GetHeight()			{return m_nHeight;}

		void			SetLeft(DDWORD x)	{m_nX = x;}
		void			SetTop(DDWORD y)	{m_nY = y;}
		void			SetHighlightSound(char *pName)	{m_pHighlightSound = pName;}

		void			SetPos(DDWORD x, DDWORD y)
		{
			m_nX = x;
			m_nY = y;
		}

		void			SetToolTip(char *pText)
		{
			if(pText && strlen(pText))
				strncpy(m_ToolTip, pText, MAX_TOOLTIP);
		}

		// A part of the picture that is for the mouse, if m_bUseHitRect is true.
		void			SetHitRect(DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight)
		{
			m_nHitX = x;
			m_nHitY = y;
			m_nHitWidth = nWidth;
			m_nHitHeight = nHeight;
		}

		ClientDE		*m_pClientDE;			// +0x04
		MenuMgr			*m_pMenuMgr;			// +0x08
		DisplayMgr		*m_pDisplay;			// +0x0c
		MenuCursor		*m_pCursor;				// +0x10
		HSURFACE		m_hNormal;				// +0x14
		HSURFACE		m_hCurrent;				// +0x18
		HSURFACE		m_hHighlight;			// +0x1c
		HDECOLOR		m_hTransparent;			// +0x20
		bool			m_bHighlight;			// +0x24
		bool			m_bMouseOver;			// +0x25
		bool			m_bCurrent;				// +0x26
		// Each buffer needs the picture again.
		void			Redraw()			{m_nRedraw = m_pDisplay->m_nBuffers;}

		DDWORD			m_nX;					// +0x28
		DDWORD			m_nY;					// +0x2c
		DDWORD			m_nWidth;				// +0x30
		DDWORD			m_nHeight;				// +0x34
		int				m_nRedraw;				// +0x38: how many back buffers have the old picture
		int				m_nLastState;			// +0x3c: CONTROL_
		char			m_ToolTip[MAX_TOOLTIP];	// +0x40
		float			m_fMouseOverTime;		// +0xc0
		bool			m_bWasMouseOver;		// +0xc4
		float			m_fClickTime;			// +0xc8
		int				m_Unknowncc;
		bool			m_bTransparent;			// +0xd0
		char			*m_pHighlightSound;		// +0xd4
		char			*m_pClickSound;			// +0xd8
		bool			m_bUseHitRect;			// +0xdc
		DDWORD			m_nHitX;				// +0xe0
		DDWORD			m_nHitY;				// +0xe4
		DDWORD			m_nHitWidth;			// +0xe8
		DDWORD			m_nHitHeight;			// +0xec
		bool			m_bDisabled;			// +0xf0
};

#endif  // __MENUCONTROL_H__
