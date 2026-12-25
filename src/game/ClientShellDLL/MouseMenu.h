// MouseMenu.h -- the settings of the mouse.
//
// cshell.dll 0x20024700 to 0x20025660. The names are ours.

#ifndef __MOUSEMENU_H__
#define __MOUSEMENU_H__

#include "Menu.h"

// The size is 0x8c. This is not complete.
class MouseMenu : public Menu
{
	public:

						MouseMenu();	// 0x20024840
		virtual			~MouseMenu();	// 0x200248a0

		DBYTE			m_Unknown64[0x8c - 0x64];
};

#endif  // __MOUSEMENU_H__
