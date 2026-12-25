// HostMenu.h -- the menu to start a server.
//
// cshell.dll 0x20013970 to 0x20016280. The names are ours.

#ifndef __HOSTMENU_H__
#define __HOSTMENU_H__

#include "Menu.h"

// The size is 0xbc. This is not complete.
class HostMenu : public Menu
{
	public:

						HostMenu();	// 0x20013d80
		virtual			~HostMenu();	// 0x20013df0

		DBYTE			m_Unknown64[0xbc - 0x64];
};

#endif  // __HOSTMENU_H__
