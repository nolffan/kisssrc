// PlayerMenu.h -- the menu for the player of a network game.
//
// cshell.dll 0x20027000 to 0x20029b20. The names are ours.

#ifndef __PLAYERMENU_H__
#define __PLAYERMENU_H__

#include "Menu.h"

// The size is 0xb8. This is not complete.
class PlayerMenu : public Menu
{
	public:

						PlayerMenu();	// 0x200279e0
		virtual			~PlayerMenu();	// 0x20027a60

		DBYTE			m_Unknown64[0xb8 - 0x64];
};

#endif  // __PLAYERMENU_H__
