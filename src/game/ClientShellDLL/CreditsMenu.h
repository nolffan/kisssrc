// CreditsMenu.h -- the names of the people who made the game.
//
// cshell.dll 0x20001000 to 0x20006e40. The names are ours.

#ifndef __CREDITSMENU_H__
#define __CREDITSMENU_H__

#include "Menu.h"

// The size is 0xf60. This is not complete.
class CreditsMenu : public Menu
{
	public:

						CreditsMenu();	// 0x20001030
		virtual			~CreditsMenu();	// 0x20001220

		DBYTE			m_Unknown64[0xf60 - 0x64];
};

#endif  // __CREDITSMENU_H__
