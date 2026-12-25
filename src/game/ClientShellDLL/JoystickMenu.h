// JoystickMenu.h -- the settings of the joystick.
//
// cshell.dll 0x2001a100 to 0x2001b900. The names are ours.

#ifndef __JOYSTICKMENU_H__
#define __JOYSTICKMENU_H__

#include "Menu.h"

// The size is 0xb4. This is not complete.
class JoystickMenu : public Menu
{
	public:

						JoystickMenu();	// 0x2001a220
		virtual			~JoystickMenu();	// 0x2001a280

		DBYTE			m_Unknown64[0xb4 - 0x64];
};

#endif  // __JOYSTICKMENU_H__
