// CameraStates.h -- the cameras of the client. Partial.
//
// cshell.dll 0x200aacd0 to 0x200ab890: the source belongs to the client shell.
// Only what the effects use is here. The names are ours.

#ifndef __CAMERASTATES_H__
#define __CAMERASTATES_H__

#include "ClientGlobals.h"

void	GetCameraStatePos(DVector *pPos);				// 0x200aaf50
void	ShakeCamera(DVector *pPos, float fSize);		// 0x200ab420: an explosion at pPos

#endif  // __CAMERASTATES_H__
