// MenuButton.h -- a button of the menus. It has a light around it when it is in use.
//
// cshell.dll 0x200132b0 to 0x20013970. The names are ours.

#ifndef __MENUBUTTON_H__
#define __MENUBUTTON_H__

#include "MenuControl.h"

// The size is 0x12c.
class MenuButton : public MenuControl
{
	public:

						MenuButton();					// 0x200132b0
		virtual			~MenuButton();					// 0x20013340

		virtual void	Term();							// 0x20013460
		virtual void	SetHighlight(bool bHighlight, bool bSound);	// 0x200138e0
		virtual void	SetCurrent(bool bCurrent);		// 0x20013860

		virtual void	LoadGlow(char *pNormal, char *pHighlight, char *pCurrent, char *pGlow);	// 0x20013390
		virtual void	DrawGlow(HSURFACE hDest, float fAlpha);			// 0x200137b0
		virtual void	DrawGlowState(HSURFACE hDest, float fAlpha);	// 0x20013620

		void			FindGlowPos();					// 0x200134b0
		void			GetGlowRects(DRect *pSource, DRect *pDest);		// 0x20013510: for 640 x 480, and for the screen
		void			RestoreBackground(HSURFACE hDest);	// 0x200135c0

		void			SetGlowPos(DDWORD x, DDWORD y)	{m_nGlowX = x; m_nGlowY = y; m_bGlowPos = true;}

		HSURFACE		m_hGlow;				// +0xf4
		bool			m_bGlowPos;				// +0xf8: if false, the light has the same center as the button
		DDWORD			m_nGlowX;				// +0xfc
		DDWORD			m_nGlowY;				// +0x100
		DDWORD			m_nGlowWidth;			// +0x104
		DDWORD			m_nGlowHeight;			// +0x108
		HDECOLOR		m_hGlowTransparent;		// +0x10c
		bool			m_bPulse;				// +0x110
		float			m_fAngle;				// +0x114
		float			m_fPulseSpeed;			// +0x118
		float			m_fMaxAlpha;			// +0x11c
		bool			m_bRestored;			// +0x120
		int				m_nGlowState;			// +0x124: CONTROL_, the state that has the light
		float			m_fOffTime;				// +0x128
};

#endif  // __MENUBUTTON_H__
