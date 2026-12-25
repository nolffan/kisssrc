// LoadGameMenu.h -- the menu to load a game.
//
// cshell.dll 0x2001f600 to 0x200210f0. The names are ours.

#ifndef __LOADGAMEMENU_H__
#define __LOADGAMEMENU_H__

#include "Menu.h"

// The size is 0x908. This is not complete.
class LoadGameMenu : public Menu
{
	public:

						LoadGameMenu();	// 0x2001f700
		virtual			~LoadGameMenu();	// 0x2001f840

		DBYTE			m_Unknown64[0x908 - 0x64];
};

#endif  // __LOADGAMEMENU_H__
