// InterfaceMenu.h -- the settings of the display in the game.
//
// cshell.dll 0x200161c0 to 0x20016e20. The names are ours.

#ifndef __INTERFACEMENU_H__
#define __INTERFACEMENU_H__

#include "Menu.h"

// The size is 0x7c. This is not complete.
class InterfaceMenu : public Menu
{
	public:

						InterfaceMenu();	// 0x20016280
		virtual			~InterfaceMenu();	// 0x200162e0

		DBYTE			m_Unknown64[0x7c - 0x64];
};

#endif  // __INTERFACEMENU_H__
