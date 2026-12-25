// JoinTcpMenu.h -- the menu to find a server.
//
// cshell.dll 0x20017580 to 0x2001a220. The names are ours.

#ifndef __JOINTCPMENU_H__
#define __JOINTCPMENU_H__

#include "Menu.h"

// The size is 0x14d0. This is not complete.
class JoinTcpMenu : public Menu
{
	public:

						JoinTcpMenu();	// 0x200175f0
		virtual			~JoinTcpMenu();	// 0x20017700

		DBYTE			m_Unknown64[0x14d0 - 0x64];
};

#endif  // __JOINTCPMENU_H__
