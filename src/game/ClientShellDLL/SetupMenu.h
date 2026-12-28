// SetupMenu.h -- the menu of the settings.
//
// cshell.dll 0x2002e610 to 0x2002f000. The names are ours.

#ifndef __SETUPMENU_H__
#define __SETUPMENU_H__

#include "Menu.h"
#include "MenuControl.h"
#include "KeysMenu.h"
#include "MouseMenu.h"
#include "DisplayMenu.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/displaymenu.h"
#endif
#include "SoundMenu.h"
#include "PreferencesMenu.h"
#include "JoystickMenu.h"

enum SetupMenuItem
{
	SETUPMENU_KEYS,
	SETUPMENU_MOUSE,
	SETUPMENU_JOYSTICK,
	SETUPMENU_PREFERENCES,
	SETUPMENU_DISPLAY,
	SETUPMENU_SOUND,
	SETUPMENU_BACK,
	NUM_SETUPMENU_ITEMS
};

// The size is 0x6c38.
class SetupMenu : public Menu
{
	public:

						SetupMenu();					// 0x2002e610
		virtual			~SetupMenu();				// 0x2002e730

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x2002e800
		virtual void	Load();							// 0x2002e8e0
		virtual void	Term();							// 0x2002ebe0
		virtual void	Draw(HSURFACE hDest);			// 0x2002ec60
		virtual void	Update();						// 0x2002ec90
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x2002edc0
		virtual void	Start();						// 0x2002efa0
		virtual bool	IsMouseOverItem();				// 0x2002ed50

		void			OpenDisplay();					// 0x2002efd0

		MenuControl		m_Items[NUM_SETUPMENU_ITEMS];	// +0x64
		KeysMenu		m_KeysMenu;			// +0x710
		MouseMenu		m_MouseMenu;			// +0x12c4
#ifdef KISSSRC_MODERN
		ModernDisplayMenu	m_DisplayMenu;
#else
		DisplayMenu		m_DisplayMenu;			// +0x1350
#endif
		SoundMenu		m_SoundMenu;			// +0x623c
		PreferencesMenu		m_PreferencesMenu;			// +0x62c4
		JoystickMenu		m_JoystickMenu;			// +0x6b80
		int				m_nButton;				// +0x6c34
};

#endif  // __SETUPMENU_H__
