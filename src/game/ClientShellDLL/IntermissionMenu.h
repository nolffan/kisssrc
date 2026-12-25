// IntermissionMenu.h -- the screen between two levels.
//
// cshell.dll 0x20036c90 to 0x20038000. The names are ours.

#ifndef __INTERMISSIONMENU_H__
#define __INTERMISSIONMENU_H__

#include "Menu.h"

// The size is 0xc38. This is not complete.
class IntermissionMenu : public Menu
{
	public:

						IntermissionMenu();
		virtual			~IntermissionMenu();

		DBYTE			m_Unknown64[0xc38 - 0x64];
};

#endif  // __INTERMISSIONMENU_H__
