// CameraStates.h -- what moves the camera: the player, a death, a chase, a scene.
//
// cshell.dll 0x200a8280 to 0x200abc60. The names are ours.

#ifndef __CAMERASTATES_H__
#define __CAMERASTATES_H__

#include "ClientGlobals.h"
#include "Rotation.h"

void	SetCameraShift(float x, float y, float z);		// 0x200ab4d0: a rotation in radians for each frame

#endif  // __CAMERASTATES_H__
