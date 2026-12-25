// CharacterMenu.h -- the menu to select the character for a new game.
//
// cshell.dll 0x20008150 to 0x2000b7a0. The names are ours.

#ifndef __CHARACTERMENU_H__
#define __CHARACTERMENU_H__

#include "Menu.h"

// The size is 0x8f8. This is not complete.
class CharacterMenu : public Menu
{
	public:

						CharacterMenu();	// 0x20008150
		virtual			~CharacterMenu();	// 0x20008230

		DBYTE			m_Unknown64[0x8f8 - 0x64];
};

#endif  // __CHARACTERMENU_H__
