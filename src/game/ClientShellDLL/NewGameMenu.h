// NewGameMenu.h -- the menu to start a new game.
//
// cshell.dll 0x2000f8a0 to 0x20010e00. The names are ours.

#ifndef __NEWGAMEMENU_H__
#define __NEWGAMEMENU_H__

#include "Menu.h"

// The size is 0x978. This is not complete.
class NewGameMenu : public Menu
{
	public:

						NewGameMenu();	// 0x2000fd50
		virtual			~NewGameMenu();	// 0x2000fe10

		DBYTE			m_Unknown64[0x978 - 0x64];
};

#endif  // __NEWGAMEMENU_H__
