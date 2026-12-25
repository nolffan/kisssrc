// UserMapsMenu.h -- the menu to play the maps of other people.
//
// cshell.dll 0x20031000 to 0x200320d0. The names are ours.

#ifndef __USERMAPSMENU_H__
#define __USERMAPSMENU_H__

#include "Menu.h"

// The size is 0x6fc. This is not complete.
class UserMapsMenu : public Menu
{
	public:

						UserMapsMenu();	// 0x20031310
		virtual			~UserMapsMenu();	// 0x200313c0

		void			SetFolder(char *pFolder);		// 0x200314d0

		DBYTE			m_Unknown64[0x6fc - 0x64];
};

#endif  // __USERMAPSMENU_H__
