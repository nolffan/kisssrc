// PreferencesMenu.h -- the menu of the preferences.
//
// cshell.dll 0x20029b20 to 0x2002a3e0. The names are ours.

#ifndef __PREFERENCESMENU_H__
#define __PREFERENCESMENU_H__

#include "Menu.h"
#include "MenuControl.h"
#include "DetailMenu.h"
#include "GameOptionsMenu.h"
#include "InterfaceMenu.h"
#include "WeaponOptionsMenu.h"
#include "ViolenceMenu.h"

enum PreferencesMenuItem
{
	PREFMENU_DETAIL,
	PREFMENU_GAME,
	PREFMENU_INTERFACE,
	PREFMENU_WEAPONS,
	PREFMENU_VIOLENCE,
	PREFMENU_BACK,
	NUM_PREFMENU_ITEMS
};

// The size is 0x8bc.
class PreferencesMenu : public Menu
{
	public:

						PreferencesMenu();					// 0x20029b20
		virtual			~PreferencesMenu();				// 0x20029c20

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20029ce0
		virtual void	Load();							// 0x20029db0
		virtual void	Term();							// 0x2002a050
		virtual void	Draw(HSURFACE hDest);			// 0x2002a080
		virtual void	Update();						// 0x2002a0b0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x2002a1e0
		virtual void	Start();						// 0x2002a3b0
		virtual bool	IsMouseOverItem();				// 0x2002a170

		MenuControl		m_Items[NUM_PREFMENU_ITEMS];	// +0x64
		DetailMenu		m_DetailMenu;			// +0x61c
		GameOptionsMenu		m_GameMenu;			// +0x6c4
		InterfaceMenu		m_InterfaceMenu;			// +0x73c
		WeaponOptionsMenu		m_WeaponMenu;			// +0x7b8
		ViolenceMenu		m_ViolenceMenu;			// +0x844
		int				m_nButton;				// +0x8b8
};

#endif  // __PREFERENCESMENU_H__
