// SceneMove.cpp -- a scene of the game: the server moves the player and the camera.
//
// See SceneMove.h.

#include "SceneMove.h"
#include "ClientShell.h"
#include "PlayerDecls.h"
#include "PlayerEffects.h"
#include "HudDecls.h"
#include "VectorNorm.h"
#include <math.h>
#include <string.h>

// The message to the server, and its first byte.
#define MID_CLIENT_COMMAND		0x3d
#define CLIENTCMD_WALK_DONE		0x80
#define CLIENTCMD_SKIP_SCENE	0x81

// The player goes forward when the direction is not farther from the target than this.
#define WALK_ANGLE			1.2566371f
#define TURN_SPEED			4.71238899f			// radians for each second
#define TURN_DISTANCE		318.309875f			// for each radian
#define TARGET_WIDTH		20.0f

#define CONTROL_FORWARD		8

// Partial: the classes and the functions belong to the files InputLock.h,
// CameraStates.h, MouseLook.h and Canvas.h.
enum
{
	IT_COMMANDS,
	IT_KEYS,
	IT_SERVER_COMMANDS
};

#define DISABLE_CINEMATIC	2

class InputLock
{
	public:

		void		Lock(int nType, DDWORD dwFlags, float fDelay);		// 0x200d3f90
		void		Unlock(int nType, DDWORD dwFlags, float fDelay);	// 0x200d4070
};

extern InputLock	g_InputLock;		// 0x201d2340
extern bool			g_bDrawBiased;		// 0x2010e744

void	StartSceneCamera();								// 0x200ab060
void	SetSceneCamera(DVector *pPos, Rotation *pRot);	// 0x200ab0f0
void	SetSceneFOV(float fFOV);						// 0x200ab110
void	StopSceneCamera();								// 0x200ab130
void	GetLookAngles(float *pYaw, float *pPitch);		// 0x200e4d50

// All of the points p with dot(p, m_vNormal) + m_fDist = 0.
class ScenePlane
{
	public:

					ScenePlane()		{}
					~ScenePlane()		{}

		void		Set(const DVector &vNormal, DVector &vPoint)
		{
			m_vNormal = vNormal;
			m_fDist = -((Vector3*)&vPoint)->DotPtr(&m_vNormal);
		}

		float		GetDistance(DVector *pPos)
		{
			return ((Vector3*)&m_vNormal)->DotPtr(pPos) + m_fDist;
		}

		DVector		m_vNormal;			// +0x00
		float		m_fDist;			// +0x0c
};

static bool			s_bTurnOnly;					// 0x201c47f8
static ScenePlane	s_Plane;						// 0x201c4800: the player stops when it goes through this
static bool			s_bTurn;						// 0x201c4810: the player turns before it goes
static bool			s_bRun;							// 0x201c4811
static DVector		s_vTarget;						// 0x201c4818
static char			s_SceneName[MAX_SCENE_NAME];	// 0x201c4824
static bool			s_bWalking;						// 0x201c4924

// The same as Normalize, and it returns the length: 0 for a vector that is too short.
static inline float NormalizeLength(DVector *pVec)
{
	float fMagSqr = ((Vector3*)pVec)->DotPtr(pVec);
	if(fMagSqr < 0.0001f)
	{
		pVec->Init(0.0f, 0.0f, 1.0f);
		return 0.0f;
	}

	float fMag = (float)sqrt(fMagSqr);
	*pVec *= 1.0f / fMag;
	return fMag;
}

void ClearSceneName()
{
	s_SceneName[0] = 0;
}

void ReadScene(HMESSAGEREAD hRead)
{
	switch(g_pClientDE->ReadFromMessageByte(hRead))
	{
		case SCENE_START:
		{
			if(g_pClientDE->ReadFromMessageByte(hRead))
			{
				strncpy(s_SceneName, g_pClientDE->ReadFromMessageString(hRead), MAX_SCENE_NAME - 1);
				s_SceneName[MAX_SCENE_NAME - 1] = 0;
				g_bDrawBiased = false;
				StartLetterbox();
			}
			else
			{
				g_bDrawBiased = true;
				StopLetterbox();
				s_SceneName[0] = 0;
				g_ScreenText.ClearCaption();
			}
			break;
		}

		case SCENE_INPUT:
		{
			if(g_pClientDE->ReadFromMessageByte(hRead))
			{
				g_InputLock.Unlock(IT_COMMANDS, DISABLE_CINEMATIC, 0.5f);
				g_InputLock.Unlock(IT_SERVER_COMMANDS, DISABLE_CINEMATIC, 0.0f);
			}
			else
			{
				g_InputLock.Lock(IT_COMMANDS, DISABLE_CINEMATIC, 0.0f);
				g_InputLock.Lock(IT_SERVER_COMMANDS, DISABLE_CINEMATIC, 0.0f);
			}
			break;
		}

		case SCENE_WALK:
		{
			DVector vPos;
			g_pClientDE->ReadFromMessageVector(hRead, &vPos);
			WalkTo(&vPos, g_pClientDE->ReadFromMessageByte(hRead) != 0);
			break;
		}

		case SCENE_TURN:
		{
			DVector vPos;
			g_pClientDE->ReadFromMessageVector(hRead, &vPos);
			TurnTo(&vPos);
			break;
		}

		case SCENE_CAMERA_START:
			StartSceneCamera();
			break;

		case SCENE_CAMERA_MOVE:
		{
			DVector vPos;
			g_pClientDE->ReadFromMessageVector(hRead, &vPos);
			Rotation rRot;
			g_pClientDE->ReadFromMessageRotation(hRead, &rRot);
			SetSceneCamera(&vPos, &rRot);
			break;
		}

		case SCENE_CAMERA_FOV:
			SetSceneFOV(g_pClientDE->ReadFromMessageFloat(hRead));
			break;

		case SCENE_CAMERA_STOP:
			StopSceneCamera();
			break;
	}
}

void StopScene()
{
	StopSceneCamera();
	StopLetterbox();
	g_InputLock.Unlock(IT_COMMANDS, DISABLE_CINEMATIC, 0.0f);
	g_InputLock.Unlock(IT_SERVER_COMMANDS, DISABLE_CINEMATIC, 0.0f);
	g_ScreenText.ClearCaption();
}

bool IsSceneOn()
{
	return s_SceneName[0] != 0;
}

// Asks the server for the end of the scene.
void SkipScene()
{
	if(!IsSceneOn())
		return;

	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_CLIENT_COMMAND);
	g_pClientDE->WriteToMessageByte(hWrite, CLIENTCMD_SKIP_SCENE);
	g_pClientDE->WriteToMessageString(hWrite, s_SceneName);
	g_pClientDE->EndMessage(hWrite);
}

// The player goes to pPos in a horizontal line.
void WalkTo(DVector *pPos, bool bRun)
{
	s_vTarget = *pPos;
	s_bRun = bRun;
	s_bTurnOnly = false;

	DVector vPlayer;
	g_pClientShell->GetPlayerPos(&vPlayer);

	DVector vDir;
	vDir.x = s_vTarget.x - vPlayer.x;
	vDir.y = 0.0f;
	vDir.z = s_vTarget.z - vPlayer.z;
	float fLength;
	float fMagSqr = ((Vector3*)&vDir)->DotPtr(&vDir);
	if(fMagSqr < 0.0001f)
	{
		vDir.Init(0.0f, 0.0f, 1.0f);
		fLength = 0.0f;
	}
	else
	{
		fLength = (float)sqrt(fMagSqr);
		vDir *= 1.0f / fLength;
	}
	if(fLength <= 2.0f)
	{
		EndWalk();
		return;
	}

	s_Plane.Set(vDir, s_vTarget);
	s_bWalking = true;

	float fYaw, fPitch;
	GetLookAngles(&fYaw, &fPitch);
	DVector vForward;
	vForward.x = (float)sin(fYaw);
	vForward.z = (float)cos(fYaw);
	float fAngle = (float)acos(vForward.z * vDir.z + vForward.x * vDir.x);

	if(fAngle >= WALK_ANGLE)
		s_bTurn = true;
	else
	{
		s_bTurn = true;
		if(fAngle * TURN_DISTANCE <= fLength)
			s_bTurn = false;
	}
}

// The player turns to pPos and does not go.
void TurnTo(DVector *pPos)
{
	WalkTo(pPos, false);
	s_bTurnOnly = true;
}

// Tells the server that the player is at the target.
void EndWalk()
{
	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_CLIENT_COMMAND);
	g_pClientDE->WriteToMessageByte(hWrite, CLIENTCMD_WALK_DONE);
	g_pClientDE->EndMessage(hWrite);
	s_bWalking = false;
}

bool MoveMgr::ReadSceneCommands()
{
	if(!s_bWalking)
		return false;

	m_dwFlags = 0;
	if(s_bTurn != true && s_bTurnOnly != true)
		m_dwFlags = CONTROL_FORWARD;
	return true;
}

bool GetSceneAngles(float *pYaw, float *pPitch)
{
	if(!s_bWalking)
		return false;

	GetLookAngles(pYaw, pPitch);
	*pPitch = 0.0f;

	DVector vPlayer;
	g_pClientShell->GetPlayerPos(&vPlayer);
	DVector vDir;
	vDir.x = s_vTarget.x - vPlayer.x;
	vDir.y = 0.0f;
	vDir.z = s_vTarget.z - vPlayer.z;
	Normalize(&vDir);

	if(s_Plane.GetDistance(&vPlayer) > 0.0f)
	{
		EndWalk();
		return true;
	}

	float fSin = (float)sin(*pYaw);
	float fCos = (float)cos(*pYaw);
	float fAngle = vDir.z * fCos + fSin * vDir.x + 0.0f;
	if(fAngle > 1.0f)
		fAngle = 1.0f;
	else if(fAngle < -1.0f)
		fAngle = -1.0f;
	fAngle = (float)acos(fAngle);

	DVector vRight;
	vRight.x = fCos;
	vRight.y = 0.0f;
	vRight.z = -fSin;
	bool bRight = vRight.z * vDir.z + vDir.x * vRight.x + 0.0f > 0.0f;

	// The player does not turn if it is almost on the line to the target.
	ScenePlane plane;
	plane.Set(vRight, vPlayer);
	if(!s_bTurn && (float)fabs(plane.GetDistance(&s_vTarget)) < TARGET_WIDTH)
		fAngle = 0.0f;

	// The first time is not used.
	g_pClientDE->GetFrameTime();
	float fMax = g_pClientDE->GetFrameTime() * TURN_SPEED;
	if(fAngle > fMax)
	{
		if(bRight == true)
			*pYaw += fMax;
		else
			*pYaw -= fMax;
		return true;
	}

	*pYaw += (bRight ? 1.0f : -1.0f) * fAngle;
	if(s_bTurn == true)
		s_bTurn = false;
	if(s_bTurnOnly == true)
	{
		EndWalk();
		return true;
	}
	return true;
}
