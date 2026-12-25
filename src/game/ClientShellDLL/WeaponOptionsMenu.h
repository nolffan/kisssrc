// WeaponOptionsMenu.h -- the settings of the weapons.
//
// cshell.dll 0x20035200 to 0x20036000. The names are ours.

#ifndef __WEAPONOPTIONSMENU_H__
#define __WEAPONOPTIONSMENU_H__

#include "Menu.h"

// The size is 0x8c. This is not complete.
class WeaponOptionsMenu : public Menu
{
	public:

						WeaponOptionsMenu();	// 0x20035380
		virtual			~WeaponOptionsMenu();	// 0x200353e0

		DBYTE			m_Unknown64[0x8c - 0x64];
};

#endif  // __WEAPONOPTIONSMENU_H__
