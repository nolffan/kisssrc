// NewGameMenu.h -- the menu to start a new game: the difficulty.
//
// cshell.dll 0x2000fd50 to 0x200106d0. The names are ours.

#ifndef __NEWGAMEMENU_H__
#define __NEWGAMEMENU_H__

#include "CharacterMenu.h"
#include "Menu.h"
#include "MenuControl.h"

enum NewGameMenuItem
{
	NEWGAMEMENU_LULLABY,
	NEWGAMEMENU_DAYDREAM,
	NEWGAMEMENU_SLEEP,
	NEWGAMEMENU_COLD,
	NEWGAMEMENU_NIGHTMARE,
	NEWGAMEMENU_BACK,
	NUM_NEWGAMEMENU_ITEMS
};

// The size is 0x978.
class NewGameMenu : public Menu
{
	public:

						NewGameMenu();					// 0x2000fd50
		virtual			~NewGameMenu();					// 0x2000fe10

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x2000fe70
		virtual void	Load();							// 0x2000feb0
		virtual void	Term();							// 0x20010280
		virtual void	Draw(HSURFACE hDest);			// 0x200102c0
		virtual void	Update();						// 0x200102f0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20010420
		virtual void	Start();						// 0x20010600
		virtual bool	IsMouseOverItem();				// 0x200103c0

		bool			SetLullaby();					// 0x20010630
		bool			SetDaydream();					// 0x20010650
		bool			SetSleep();						// 0x20010670
		bool			SetCold();						// 0x20010690
		bool			SetNightmare();					// 0x200106b0

		MenuControl		*m_pItems[NUM_NEWGAMEMENU_ITEMS];	// +0x64
		CharacterMenu	m_CharacterMenu;		// +0x7c
		int				m_nButton;				// +0x974
};

#endif  // __NEWGAMEMENU_H__
