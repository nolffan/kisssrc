// SetupMenu.h -- the menu of the settings.
//
// cshell.dll 0x2002e610 to 0x200305d0. The names are ours.

#ifndef __SETUPMENU_H__
#define __SETUPMENU_H__

#include "Menu.h"

// The size is 0x6c38. This is not complete.
class SetupMenu : public Menu
{
	public:

						SetupMenu();
		virtual			~SetupMenu();

		void			OpenDisplay();					// 0x2002efd0: not sure

		DBYTE			m_Unknown64[0x6c38 - 0x64];
};

#endif  // __SETUPMENU_H__
