// TitleMenu.h -- the title screen.
//
// cshell.dll 0x200305d0 to 0x20030a00. The names are ours.

#ifndef __TITLEMENU_H__
#define __TITLEMENU_H__

#include "Menu.h"

// The size is 0x7c. This is not complete.
class TitleMenu : public Menu
{
	public:

						TitleMenu();
		virtual			~TitleMenu();

		DBYTE			m_Unknown64[0x7c - 0x64];
};

#endif  // __TITLEMENU_H__
