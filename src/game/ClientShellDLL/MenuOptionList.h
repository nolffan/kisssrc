// MenuOptionList.h -- a list of texts. The player sees one, between two arrows.
//
// cshell.dll 0x20025660 to 0x200262d0. The names are ours.

#ifndef __MENUOPTIONLIST_H__
#define __MENUOPTIONLIST_H__

#include "MenuControl.h"
#include "MenuFont.h"

#define MAX_OPTION_TEXT		64

// The size is 0x44.
struct MenuOption
{
	char			m_Text[MAX_OPTION_TEXT];	// +0x00
	MenuOption		*m_pNext;				// +0x40
};

// The size is 4.
class MenuOptions
{
	public:

						MenuOptions()		{m_pFirst = 0;}
						~MenuOptions()		{Clear();}	// 0x20025790

		// At the end of the list.
		MenuOption*		Add(char *pText)				// 0x20007bd0
		{
			MenuOption *pLast = m_pFirst;
			MenuOption *pNew = new MenuOption;
			if(!pNew)
				return 0;

			strncpy(pNew->m_Text, pText, MAX_OPTION_TEXT-1);
			pNew->m_Text[MAX_OPTION_TEXT-1] = 0;
			pNew->m_pNext = 0;
			if(!pLast)
			{
				m_pFirst = pNew;
				return pNew;
			}

			MenuOption *pPrev;
			do
			{
				pPrev = pLast;
				pLast = pLast->m_pNext;
			} while(pLast);
			pPrev->m_pNext = pNew;
			return pNew;
		}

		void			Clear()
		{
			MenuOption *pOption = m_pFirst;
			while(pOption)
			{
				MenuOption *pNext = pOption->m_pNext;
				delete pOption;
				pOption = pNext;
			}
			m_pFirst = 0;
		}

		char*			GetText(int nOption)
		{
			int i = 0;
			for(MenuOption *pOption=m_pFirst; pOption; pOption=pOption->m_pNext, i++)
			{
				if(i == nOption)
					return pOption->m_Text;
			}
			return 0;
		}

		MenuOption		*m_pFirst;				// +0x00
};

// The size is 0x180.
class MenuOptionList : public MenuControl
{
	public:

		typedef void	(*ChangeFn)(MenuOptionList *pList);

						MenuOptionList();				// 0x20025660
		virtual			~MenuOptionList();				// 0x20025710

		virtual void	Term();							// 0x20025af0
		virtual void	OnMouseMove(DDWORD x, DDWORD y);	// 0x20025cc0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20025e90: false if the list uses the key
		virtual void	Reset();						// 0x20025f90
		virtual void	OnClick(bool bSound);			// 0x200262b0

		// The names of the arrows are without "_d.pcx", "_e.pcx" and "_mo.pcx".
		virtual void	LoadList(char *pLabel, char *pLeft, char *pRight, DDWORD nWidth, DDWORD nHeight);	// 0x200257c0

		bool			IsMouseOverLabel();				// 0x20025bf0
		void			MakePicture(HSURFACE *pSurface, MenuFont *pFont, char *pText);	// 0x20025fc0
		void			MakePictures();					// 0x20026240

		void			SetCallback(ChangeFn pfnChange)	{m_pfnChange = pfnChange;}

		// The option that the player sees.
		char*			GetText()					{return m_Options.GetText(m_nValue);}

		void			ClearOptions()
		{
			m_Options.Clear();
			m_nOptions = 0;
			m_nValue = 0;
			m_nOldValue = 0;
		}

		void			AddOption(char *pText)
		{
			m_Options.Add(pText);
			m_nOptions++;
			if(m_nOptions-1 == m_nValue)
				MakePictures();
		}

		void			SetValue(int nValue)
		{
			if(nValue < m_nOptions)
			{
				m_nOldValue = m_nValue;
				m_nValue = nValue;
				MakePictures();
			}
		}

		MenuFont		*m_pFont;				// +0xf4
		MenuFont		*m_pBoldFont;			// +0xf8
		MenuFont		*m_pHighlightFont;		// +0xfc
		char			m_Label[MAX_OPTION_TEXT];	// +0x100
		MenuOptions		m_Options;				// +0x140
		int				m_nOptions;				// +0x144
		int				m_nValue;				// +0x148: the option that the player sees
		int				m_nOldValue;			// +0x14c
		HSURFACE		m_hLeftOff;				// +0x150: at the first option
		HSURFACE		m_hLeft;				// +0x154
		HSURFACE		m_hLeftHighlight;		// +0x158
		int				m_nLeftWidth;			// +0x15c
		int				m_nLeftHeight;			// +0x160
		HSURFACE		m_hRightOff;			// +0x164: at the last option
		HSURFACE		m_hRight;				// +0x168
		HSURFACE		m_hRightHighlight;		// +0x16c
		int				m_nRightWidth;			// +0x170
		int				m_nRightHeight;			// +0x174
		bool			m_bOverLeft;			// +0x178: the mouse is over the arrow
		bool			m_bOverRight;			// +0x179
		ChangeFn		m_pfnChange;			// +0x17c
};

#endif  // __MENUOPTIONLIST_H__
