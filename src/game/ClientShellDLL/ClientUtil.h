// ClientUtil.h -- small functions for the client: the console, and the files of the game.
//
// cshell.dll 0x200dab00 to 0x200dae70. The names are ours.

#ifndef __CLIENTUTIL_H__
#define __CLIENTUTIL_H__

#include "GameEngine.h"

void		DebugPrintf(char *pFormat, ...);					// 0x20041790: empty in this version
void		ConsolePrintf(char *pFormat, ...);				// 0x200dab00
SpriteControl*	GetSpriteControl(HLOCALOBJ *pObject);		// 0x200dab30
DBYTE		GetPlayerFlags(HLOCALOBJ hObject);				// 0x200dab60

// Turns an object (a camera) around a point. It keeps the distance.
void		OrbitObject(HLOCALOBJ hObject, DVector vCenter, float *pPitch, float fPitchChange, float *pYaw, float fYawChange, bool bLimitPitch);	// 0x200dabb0

char*		GetComputerUser();								// 0x200c5b10

// The full name of a file in the folder of the game. These give 0 if they find it.
int			GetGameFolder(char *pBuf, int nLen);			// 0x200dada0
int			GetConfigFolder(char *pBuf, int nLen);			// 0x200dae10

#endif  // __CLIENTUTIL_H__
