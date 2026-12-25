// ViewMenu.h -- the menu to look at things: only the credits.
//
// cshell.dll 0x200342a0 to 0x200348c0. The names are ours.

#ifndef __VIEWMENU_H__
#define __VIEWMENU_H__

#include "Menu.h"
#include "MenuControl.h"
#include "CreditsMenu.h"

enum ViewMenuItem
{
	VIEWMENU_CREDITS,
	VIEWMENU_BACK,
	NUM_VIEWMENU_ITEMS
};

// The size is 0x11b0.
class ViewMenu : public Menu
{
	public:

						ViewMenu();					// 0x200342a0
		virtual			~ViewMenu();				// 0x20034350

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x200343d0
		virtual void	Load();							// 0x20034440
		virtual void	Term();							// 0x20034550
		virtual void	Draw(HSURFACE hDest);			// 0x20034580
		virtual void	Update();						// 0x200345b0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x200346e0
		virtual void	Start();						// 0x20034860
		virtual bool	IsMouseOverItem();				// 0x20034670

		void			OpenCredits();					// 0x20034890

		MenuControl		m_Items[NUM_VIEWMENU_ITEMS];	// +0x64
		CreditsMenu		m_CreditsMenu;			// +0x24c
		int				m_nButton;				// +0x11ac
};

#endif  // __VIEWMENU_H__
