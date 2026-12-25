// MouseLook.h -- the direction in which the player looks: from the mouse, the keys and the joystick.
//
// cshell.dll 0x200e4810 to 0x200e4fd0. The names are ours.

#ifndef __MOUSELOOK_H__
#define __MOUSELOOK_H__

#include "ClientGlobals.h"
#include "Rotation.h"

void	SetPitchLimit(bool bLimit);						// 0x200e4810
void	ClearAxisOffsets();								// 0x200e4820
void	UpdateLook();									// 0x200e4840
void	GetLookAngles(float *pYaw, float *pPitch);		// 0x200e4d50
void	GetLookRotation(Rotation *pRot);				// 0x200e4d70
void	SetLookAngles(float fYaw, float fPitch);		// 0x200e4d90
void	SetLookPitch(float fPitch);						// 0x200e4dd0
float	GetAxisOffset(int nAxis);						// 0x200e4de0
void	SaveLook(HMESSAGEWRITE hWrite);					// 0x200e4e00
void	LoadLook(HMESSAGEREAD hRead);					// 0x200e4ea0

// These belong to other files.
bool	GetSceneAngles(float *pYaw, float *pPitch);		// 0x200a7fb0: false if no scene turns the player

class Joystick
{
	public:

		bool		IsOn();			// 0x200d4500
};

extern Joystick	g_Joystick;			// 0x201d2450

#endif  // __MOUSELOOK_H__
