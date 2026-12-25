// PlayerEffects.h -- the parts of two classes that the weapons use.
//
// The names are ours. The classes belong to other files: only what the weapons
// need is here.

#ifndef __PLAYEREFFECTS_H__
#define __PLAYEREFFECTS_H__

#include "ClientGlobals.h"

// The movement of the camera, and the colors on the full screen. The size is 0x10c.
class CameraSway
{
	public:

		void		StartFlash(float fTime, DVector vColor);		// 0x200b7660
};

// The text that the screen shows for some seconds.
class ScreenText
{
	public:

		void		Clear();											// 0x200d4fe0
		void		ClearCaption();										// 0x200d50b0
		void		Print(char *pText, float fTime, int p3, int p4);	// 0x200d56d0
};

extern ScreenText	g_ScreenText;		// 0x201d24b8

#endif  // __PLAYEREFFECTS_H__
