// GameOptionsMenu.h -- the settings of the game.
//
// cshell.dll 0x200129d0 to 0x200132b0. The names are ours.

#ifndef __GAMEOPTIONSMENU_H__
#define __GAMEOPTIONSMENU_H__

#include "Menu.h"

// The size is 0x78. This is not complete.
class GameOptionsMenu : public Menu
{
	public:

						GameOptionsMenu();	// 0x20012a60
		virtual			~GameOptionsMenu();	// 0x20012ac0

		DBYTE			m_Unknown64[0x78 - 0x64];
};

#endif  // __GAMEOPTIONSMENU_H__
