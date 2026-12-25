// CinematicCamera.cpp -- the camera of the cinematics.
//
// object.lto 0x100c2b60 to 0x100c2d10. The names are ours.

#include "CharMgr.h"
#include "CinematicCamera.h"
#include "CinematicScript.h"
#include "PlayerObj.h"

#define DEFAULT_FOV		MATH_HALFPI

static bool		s_bActive;						// 0x10159e94
static bool		s_bChangeFOV;					// 0x10159e95
static float	s_fTimeLeft;					// 0x10159e98
static float	s_fFOV = DEFAULT_FOV;			// 0x1013dc14
static float	s_fNewFOV = DEFAULT_FOV;		// 0x1013dc18


void UpdateCinematicFOV(float fTime)
{
	if(s_bChangeFOV == true)
	{
		if(fTime >= s_fTimeLeft)
		{
			s_bChangeFOV = false;
			s_fFOV = s_fNewFOV;
			SendCameraFOV(s_fFOV);
		}
		else
		{
			s_fFOV += (s_fNewFOV - s_fFOV) * (fTime / s_fTimeLeft);
			s_fTimeLeft -= fTime;
			SendCameraFOV(s_fFOV);
		}
	}
}


void StartCinematicCamera()
{
	SendCameraStart();
	if(s_bActive != true)
		s_bActive = true;
}


void ReleaseCinematicCamera()
{
	if(s_bActive)
	{
		SendCameraStop();
		s_bActive = false;
		s_bChangeFOV = false;
		s_fFOV = DEFAULT_FOV;
		SendCameraFOV(DEFAULT_FOV);

		HOBJECT hPlayer = 0;
		GetPlayerObject(&hPlayer);
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer)
			pPlayer->FreeCamera();
	}
}


void SetCinematicCamera(DVector *pPos, DRotation *pRot)
{
	StartCinematicCamera();
	SendCameraPos(pPos, pRot);

	HOBJECT hPlayer = 0;
	GetPlayerObject(&hPlayer);
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
	if(pPlayer)
		pPlayer->FixCamera(pPos);
}


void SetCinematicFOV(float fFOV, float fTime)
{
	s_bChangeFOV = true;
	s_fTimeLeft = fTime;
	s_fNewFOV = fFOV;
}
