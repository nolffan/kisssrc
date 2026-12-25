// DetailMenu.h -- the settings of the detail.
//
// cshell.dll 0x2000de10 to 0x2000f8a0. The names are ours.

#ifndef __DETAILMENU_H__
#define __DETAILMENU_H__

#include "Menu.h"

// The size is 0xa8. This is not complete.
class DetailMenu : public Menu
{
	public:

						DetailMenu();	// 0x2000e200
		virtual			~DetailMenu();	// 0x2000e260

		DBYTE			m_Unknown64[0xa8 - 0x64];
};

#endif  // __DETAILMENU_H__
