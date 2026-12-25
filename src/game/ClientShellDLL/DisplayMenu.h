// DisplayMenu.h -- the mode of the screen.
//
// cshell.dll 0x20032000 to 0x200342a0. The names are ours.

#ifndef __DISPLAYMENU_H__
#define __DISPLAYMENU_H__

#include "Menu.h"

// The size is 0x4eec. This is not complete.
class DisplayMenu : public Menu
{
	public:

						DisplayMenu();	// 0x200320d0
		virtual			~DisplayMenu();	// 0x200321c0

		DBYTE			m_Unknown64[0x4eec - 0x64];
};

#endif  // __DISPLAYMENU_H__
