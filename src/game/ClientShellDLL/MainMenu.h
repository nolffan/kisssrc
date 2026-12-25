// MainMenu.h -- the main menu: the buttons at the left of the other menus.
//
// cshell.dll 0x200210f0 to 0x200221d0. The names are ours.

#ifndef __MAINMENU_H__
#define __MAINMENU_H__

#include "Menu.h"
#include "MenuButton.h"
#include "GameMenu.h"
#include "SetupMenu.h"
#include "ViewMenu.h"

enum MainMenuItem
{
	MAINMENU_GAME,
	MAINMENU_SETUP,
	MAINMENU_VIEW,
	MAINMENU_CONTINUE,			// only if there is a game
	MAINMENU_QUIT,
	NUM_MAINMENU_ITEMS
};

// The size is 0xc61c.
class MainMenu : public Menu
{
	public:

						MainMenu();						// 0x200210f0
		virtual			~MainMenu();					// 0x200211e0

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20021280
		virtual void	Load();							// 0x20021320
		virtual void	Term();							// 0x20021790
		virtual void	Draw(HSURFACE hDest);			// 0x20021930
		virtual void	Update();						// 0x20021a40
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20021c00
		virtual void	Start();						// 0x20021ef0
		virtual void	Unknown20();					// 0x20021f20: no button is in use
		virtual bool	IsMouseOverItem();				// 0x20021b90
		virtual void	Apply();						// 0x20021f60

		void			DrawBracket(HSURFACE hDest);	// 0x20021830

		void			OpenDisplayMenu();				// 0x20021f70
		void			OpenSaveMenu();					// 0x20021ff0
		void			OpenLoadMenu();					// 0x20022060
		void			OpenGameMenu();					// 0x200220d0
		void			OpenViewMenu();					// 0x20022150

		MenuButton		m_Buttons[NUM_MAINMENU_ITEMS];	// +0x64
		GameMenu		m_GameMenu;				// +0x640
		SetupMenu		m_SetupMenu;			// +0x481c
		ViewMenu		m_ViewMenu;				// +0xb454
		int				m_nButton;				// +0xc604
		DDWORD			m_nBracketWidth;		// +0xc608
		DDWORD			m_nBracketHeight;		// +0xc60c
		HSURFACE		m_hBracketOn;			// +0xc610
		HSURFACE		m_hBracketOff;			// +0xc614
		bool			m_bBracketOn;			// +0xc618: another menu is open
};

#endif  // __MAINMENU_H__
