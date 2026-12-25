// Joystick.h -- tells if the engine has a joystick, and starts it.
//
// cshell.dll 0x200d44a0 to 0x200d4610. The names are ours.

#ifndef __JOYSTICK_H__
#define __JOYSTICK_H__

#include "ClientGlobals.h"

class Joystick
{
	public:

					Joystick();			// 0x200d44e0
					~Joystick();		// 0x200d44f0
		bool		IsOn();				// 0x200d4500
		bool		Enable();			// 0x200d4570: nothing calls it
};

extern Joystick	g_Joystick;			// 0x201d2450

#endif  // __JOYSTICK_H__
