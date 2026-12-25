// ViolenceMenu.h -- the settings of the blood.
//
// cshell.dll 0x200348c0 to 0x20035200. The names are ours.

#ifndef __VIOLENCEMENU_H__
#define __VIOLENCEMENU_H__

#include "Menu.h"

// The size is 0x74. This is not complete.
class ViolenceMenu : public Menu
{
	public:

						ViolenceMenu();	// 0x20034960
		virtual			~ViolenceMenu();	// 0x200349c0

		DBYTE			m_Unknown64[0x74 - 0x64];
};

#endif  // __VIOLENCEMENU_H__
