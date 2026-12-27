// MenuSlider.h -- a bar with a part that the player moves, and its text above it.
//
// cshell.dll 0x2002f000 to 0x2002fc60. The names are ours.

#ifndef __MENUSLIDER_H__
#define __MENUSLIDER_H__

#include "MenuControl.h"
#include "MenuFont.h"

#define MAX_SLIDER_TEXT		128

// The size is 0x1b0.
class MenuSlider : public MenuControl
{
	public:

		typedef void	(*ChangeFn)(MenuSlider *pSlider);

						MenuSlider();					// 0x2002f000
		virtual			~MenuSlider();					// 0x2002f0d0

		virtual bool	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay);	// 0x2002f120
		virtual void	Draw(HSURFACE hDest);			// 0x2002fb00
		virtual void	Term();							// 0x2002f2b0
		virtual void	OnMouseMove(DDWORD x, DDWORD y);	// 0x2002f530
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x2002f8f0
		virtual void	OnClick(bool bSound);			// 0x2002fc40

		bool			LoadPictures(char *pBar, char *pSlider);	// 0x2002f170
		bool			IsMouseOverBar();				// 0x2002f310
		bool			IsMouseOverSlider();			// 0x2002f3a0
		bool			IsMouseOverText();				// 0x2002f480
		bool			MoveToMouse();					// 0x2002f5f0: after a click on the bar
		bool			DragToMouse();					// 0x2002f760
		void			PlayMoveSound();				// 0x2002f890

		void			SetText(char *pText)
		{
			strncpy(m_Text, pText, MAX_SLIDER_TEXT-1);
			m_Text[MAX_SLIDER_TEXT-1] = 0;
			SetY(m_nTextY);
		}

		// The bar is below the text.
		void			SetY(DDWORD y)					// 0x20007c30
		{
			m_nTextY = y;
			if(!m_pFont)
				m_nY = y;
			else
				m_nY = m_pFont->GetHeight() + y;
		}

		__forceinline void	PlaceSlider()
		{
			m_nSliderX = m_nX + (int)((m_nWidth - m_nHalf*2) * (m_fValue * 0.01f));
			m_nSliderY = (m_nHeight - m_nSliderHeight) / 2 + m_nY;
		}

		void			SetCallback(ChangeFn pfnChange)	{m_pfnChange = pfnChange;}
		float			GetValue()					{return m_fValue;}

		void			SetValue(float fValue)
		{
			if(fValue < 0.0f)
				fValue = 0.0f;
			else if(fValue > 100.0f)
				fValue = 100.0f;
			m_fValue = fValue;
			PlaceSlider();
		}

		MenuFont		*m_pFont;				// +0xf4
		MenuFont		*m_pBoldFont;			// +0xf8
		MenuFont		*m_pHighlightFont;		// +0xfc
		HSURFACE		m_hBar;					// +0x100
		HSURFACE		m_hSlider;				// +0x104
		DDWORD			m_nSliderWidth;			// +0x108
		DDWORD			m_nSliderHeight;		// +0x10c
		DDWORD			m_nHalf;				// +0x110: half of the width of the slider, and 1 more
		float			m_fValue;				// +0x114: 0 to 100
		DDWORD			m_nSliderX;				// +0x118
		DDWORD			m_nSliderY;				// +0x11c
		bool			m_bDragging;			// +0x120
		float			m_fNextSound;			// +0x124: not more than 2 sounds in a second
		char			m_Text[MAX_SLIDER_TEXT];	// +0x128
		DDWORD			m_nTextY;				// +0x1a8
		ChangeFn		m_pfnChange;			// +0x1ac
};

#endif  // __MENUSLIDER_H__
