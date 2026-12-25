// CinematicCamera.h -- the camera of the cinematics.
//
// object.lto 0x100c2b60 to 0x100c2d10, and StopCameraPath of EventCameraPath.cpp. The names are ours.

#ifndef __CINEMATICCAMERA_H__
#define __CINEMATICCAMERA_H__

#include "cpp_server_de.h"

void	UpdateCinematicFOV(float fTime);						// 0x100c2b60
void	StartCinematicCamera();									// 0x100c2be0
void	ReleaseCinematicCamera();								// 0x100c2c00: gives the camera back to the player
void	SetCinematicCamera(DVector *pPos, DRotation *pRot);		// 0x100c2c60
void	SetCinematicFOV(float fFOV, float fTime);				// 0x100c2cb0: in radians

void	StopCameraPath();										// 0x100b3190

#endif  // __CINEMATICCAMERA_H__
