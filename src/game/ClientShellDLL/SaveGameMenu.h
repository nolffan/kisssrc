// SaveGameMenu.h -- the menu to save a game.
//
// cshell.dll 0x2002c870 to 0x2002e610. The names are ours.

#ifndef __SAVEGAMEMENU_H__
#define __SAVEGAMEMENU_H__

#include "Menu.h"

// The size is 0x6b4. This is not complete.
class SaveGameMenu : public Menu
{
	public:

						SaveGameMenu();	// 0x2002c8b0
		virtual			~SaveGameMenu();	// 0x2002c9a0

		DBYTE			m_Unknown64[0x6b4 - 0x64];
};

#endif  // __SAVEGAMEMENU_H__
