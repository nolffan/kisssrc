// SceneMove.h -- a scene of the game: the server moves the player and the camera.
//
// cshell.dll 0x200a7a50 to 0x200a8280. The names are ours. The server sends
// all of the parts of a scene in one message (ReadScene).

#ifndef __SCENEMOVE_H__
#define __SCENEMOVE_H__

#include "ClientGlobals.h"
#include "Rotation.h"

#define MAX_SCENE_NAME		0x100

// The first byte of the message.
enum SceneCommand
{
	SCENE_START,			// a byte: start or stop. The name of the scene.
	SCENE_INPUT,			// a byte: the player can use the keys
	SCENE_WALK,				// a position, and a byte: run
	SCENE_TURN,				// a position
	SCENE_CAMERA_START,
	SCENE_CAMERA_MOVE,		// a position and a rotation
	SCENE_CAMERA_FOV,		// a float
	SCENE_CAMERA_STOP
};

void	ClearSceneName();								// 0x200a7a50
void	ReadScene(HMESSAGEREAD hRead);					// 0x200a7a60
void	StopScene();									// 0x200a7c60
bool	IsSceneOn();									// 0x200a7cb0
void	SkipScene();									// 0x200a7cc0

void	WalkTo(DVector *pPos, bool bRun);				// 0x200a7d70
void	TurnTo(DVector *pPos);							// 0x200a7f20
void	EndWalk();										// 0x200a7f40
bool	GetSceneAngles(float *pYaw, float *pPitch);		// 0x200a7fb0: false if no scene turns the player

#endif  // __SCENEMOVE_H__
