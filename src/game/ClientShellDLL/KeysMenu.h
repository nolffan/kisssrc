// KeysMenu.h -- the keys.
//
// cshell.dll 0x2001b900 to 0x2001d9f0. The names are ours.

#ifndef __KEYSMENU_H__
#define __KEYSMENU_H__

#include "Menu.h"

// The size is 0xbb4. This is not complete.
class KeysMenu : public Menu
{
	public:

						KeysMenu();	// 0x2001ba90
		virtual			~KeysMenu();	// 0x2001bb50

		DBYTE			m_Unknown64[0xbb4 - 0x64];
};

#endif  // __KEYSMENU_H__
