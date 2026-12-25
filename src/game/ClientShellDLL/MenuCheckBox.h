// MenuCheckBox.h -- a box with a mark, and its text.
//
// cshell.dll 0x2000d060 to 0x2000d680. The names are ours.

#ifndef __MENUCHECKBOX_H__
#define __MENUCHECKBOX_H__

#include "MenuControl.h"
#include "MenuFont.h"

#define MAX_CHECKBOX_TEXT	64

// The size is 0x154.
class MenuCheckBox : public MenuControl
{
	public:

		typedef void	(*ChangeFn)(MenuCheckBox *pCheckBox);

						MenuCheckBox();					// 0x2000d060
		virtual			~MenuCheckBox();				// 0x2000d110

		virtual bool	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay);	// 0x2000d160
		virtual void	Draw(HSURFACE hDest);			// 0x2000d290
		virtual void	Term();							// 0x2000d240
		virtual void	OnMouseMove(DDWORD x, DDWORD y);	// 0x2000d4e0
		virtual bool	IsInside(DDWORD x, DDWORD y);	// 0x2000d4b0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x2000d590
		virtual void	OnClick(bool bSound);			// 0x2000d660

		bool			LoadPictures(char *pChecked, char *pUnchecked);	// 0x2000d1b0
		bool			IsMouseOverBox();				// 0x2000d370
		bool			IsMouseOverText();				// 0x2000d400

		void			SetText(char *pText)		{strncpy(m_Text, pText, MAX_CHECKBOX_TEXT);}

		void			SetChecked(DBOOL bChecked)	{m_bChecked = bChecked;}
		void			SetCallback(ChangeFn pfnChange)	{m_pfnChange = pfnChange;}

		void			SetX(DDWORD x)
		{
			m_nX = x;
			if(m_pFont)
				m_nTextX = m_nWidth + m_pFont->m_Data.m_nSpaceWidth + x;
		}

		MenuFont		*m_pFont;				// +0xf4
		MenuFont		*m_pBoldFont;			// +0xf8
		MenuFont		*m_pHighlightFont;		// +0xfc
		HSURFACE		m_hChecked;				// +0x100
		HSURFACE		m_hUnchecked;			// +0x104
		char			m_Text[MAX_CHECKBOX_TEXT];	// +0x108
		DDWORD			m_nTextX;				// +0x148
		DBOOL			m_bChecked;				// +0x14c
		ChangeFn		m_pfnChange;			// +0x150
};

#endif  // __MENUCHECKBOX_H__
