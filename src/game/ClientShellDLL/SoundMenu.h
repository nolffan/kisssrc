// SoundMenu.h -- the settings of the sound.
//
// cshell.dll 0x20007000 to 0x20008150. The names are ours.

#ifndef __SOUNDMENU_H__
#define __SOUNDMENU_H__

#include "Menu.h"

// The size is 0x88. This is not complete.
class SoundMenu : public Menu
{
	public:

						SoundMenu();	// 0x20007280
		virtual			~SoundMenu();	// 0x200072e0

		DBYTE			m_Unknown64[0x88 - 0x64];
};

#endif  // __SOUNDMENU_H__
