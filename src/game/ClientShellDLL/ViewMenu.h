// ViewMenu.h -- the menu to look at things.
//
// cshell.dll 0x200342a0 to 0x20035000. The names are ours.

#ifndef __VIEWMENU_H__
#define __VIEWMENU_H__

#include "Menu.h"

// The size is 0x11b0. This is not complete.
class ViewMenu : public Menu
{
	public:

						ViewMenu();
		virtual			~ViewMenu();

		void			OpenItem();						// 0x20034890: not sure

		DBYTE			m_Unknown64[0x11b0 - 0x64];
};

#endif  // __VIEWMENU_H__
