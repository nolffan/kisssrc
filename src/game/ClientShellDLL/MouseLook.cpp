// MouseLook.cpp -- the direction in which the player looks: from the mouse, the keys and the joystick.
//
// cshell.dll 0x200e4810 to 0x200e4fd0. The names are ours.

#include "MouseLook.h"
#include "ClientShell.h"
#include "ConVar.h"
#include "InputLock.h"
#include "MoveMgr.h"
#include "Settings.h"
#include "ShellParts.h"
#include "SaveLoad.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/frametime.h"
#include "../../modern/cshell/pad.h"
#endif

#define MAX_PITCH			1.55079639f
#define MOUSE_SCALE			0.05f
#define JOYSTICK_SCALE		0.1f

static float	s_fOffsets[3];			// 0x201d89f8
static float	s_fYaw;					// 0x201d8a04
static float	s_fPitch;				// 0x201d8a08
static bool		s_bClear;				// 0x201d8a0c
static bool		s_bLimitPitch = true;	// 0x201247d4


void SetPitchLimit(bool bLimit)
{
	s_bLimitPitch = bLimit;
}


void ClearAxisOffsets()
{
	s_bClear = true;
}


static inline float Wrap(float f)
{
	return f - (float)(floor(f * (1.0f/MATH_CIRCLE)) * MATH_CIRCLE);
}


// The value of an axis of the joystick moves the view if it is out of the dead zone.
#define READ_AXIS(name, offset)									\
	hVar = g_pCommonLT->GetConVar(name);						\
	if(hVar)													\
	{															\
		float fValue = g_pCommonLT->GetVarValueFloat(hVar);		\
		if(fValue > fDeadZone || fValue < -fDeadZone)			\
		{														\
			bJoystick = true;									\
			offset += fSensitivity * fValue * JOYSTICK_SCALE;	\
		}														\
	}

void UpdateLook()
{
	DDWORD dwFlags = g_pClientShell->GetControlFlags();
	float fFrameTime = g_pClientDE->GetFrameTime();
#ifdef KISSSRC_MODERN
	float fAxisFrames = ModernFrames(fFrameTime);
#endif
	float fYaw, fPitch;

	if(GetSceneAngles(&fYaw, &fPitch) == true)
	{
		s_fYaw = fYaw;
		s_fPitch = fPitch;
	}
	else if(!g_InputLock.m_dwLocks[IT_COMMANDS])
	{
		float fMouse = g_pSettings->m_Group0[2].m_fValue;

		g_pClientDE->GetAxisOffsets(s_fOffsets);
		if(s_bClear == true)
		{
			s_fOffsets[0] = s_fOffsets[1] = s_fOffsets[2] = 0.0f;
			s_bClear = false;
		}

		bool bJoystick = false;
		if(g_Joystick.IsOn())
		{
			float fSensitivity = g_pSettings->m_Group0[12].m_fValue;
			float fDeadZone = 0.1f;
			HCONSOLEVAR hVar = g_pCommonLT->GetConVar("c_JoyDeadZone");
			if(hVar)
				fDeadZone = g_pCommonLT->GetVarValueFloat(hVar);

#ifdef KISSSRC_MODERN
			// The value of an axis is a speed: retail turns faster at a higher frame rate.
			float fAxis[2] = {0.0f, 0.0f};
			READ_AXIS("AxisYaw", fAxis[0])
			READ_AXIS("AxisPitch", fAxis[1])
			s_fOffsets[0] += fAxis[0] * fAxisFrames;
			s_fOffsets[1] += fAxis[1] * fAxisFrames;
#else
			READ_AXIS("AxisYaw", s_fOffsets[0])
			READ_AXIS("AxisPitch", s_fOffsets[1])
#endif

			// The engine moves the player: the values have no effect here.
			hVar = g_pCommonLT->GetConVar("AxisLeftRight");
			if(hVar)
				g_pCommonLT->GetVarValueFloat(hVar);
			hVar = g_pCommonLT->GetConVar("AxisForwardBackward");
			if(hVar)
				g_pCommonLT->GetVarValueFloat(hVar);
		}

		if(g_pClientShell->GetMoveMgr())
			g_pClientShell->GetMoveMgr()->ReadAxes(s_fOffsets);

		float fTurn = s_fOffsets[0] * MOUSE_SCALE;
		if(!bJoystick)
			fTurn *= fMouse;

		float fRate = (dwFlags & CONTROL_RUN) ? g_pSettings->m_Group0[8].m_fValue : g_pSettings->m_Group0[9].m_fValue;
		if(!(dwFlags & CONTROL_STRAFE) && (dwFlags & CONTROL_LEFT))
			fTurn = -(fRate * fFrameTime);
		if(!(dwFlags & CONTROL_STRAFE) && (dwFlags & CONTROL_RIGHT))
			fTurn = fRate * fFrameTime;

		float fUp = 0.0f;
		bool bMouseLook = g_pSettings->m_Group0[0].m_fValue != 0.0f;
		bool bInvert = g_pSettings->m_Group0[1].m_fValue != 0.0f;
		bool bLookSpring = g_pSettings->m_Group0[6].m_fValue != 0.0f;

		if(bMouseLook == true)
		{
			fUp = bInvert ? s_fOffsets[1] * -MOUSE_SCALE : s_fOffsets[1] * MOUSE_SCALE;
			if(!bJoystick)
				fUp *= fMouse;
		}
		else if(!(dwFlags & (CONTROL_LOOKUP | CONTROL_LOOKDOWN)))
		{
			// The view goes back to the horizontal.
			if(s_fPitch != 0.0f && bLookSpring)
			{
				if(s_fPitch > 0.0f)
				{
					fUp = fFrameTime * -MATH_HALFPI;
					if(fUp < -s_fPitch)
						fUp = -s_fPitch;
				}
				else if(s_fPitch < 0.0f)
				{
					fUp = fFrameTime * MATH_HALFPI;
					if(fUp > -s_fPitch)
						fUp = -s_fPitch;
				}
			}
			goto Zoom;
		}

		if(dwFlags & CONTROL_LOOKUP)
			fUp -= fFrameTime * MATH_HALFPI;
		if(dwFlags & CONTROL_LOOKDOWN)
			fUp = fFrameTime * MATH_HALFPI;

	Zoom:
#ifdef KISSSRC_MODERN
		float fPadYaw, fPadPitch;
		ModernPadLook(&fPadYaw, &fPadPitch, fFrameTime);
		fTurn += fPadYaw;
		fUp += fPadPitch;
#endif
		if(g_pClientShell->m_pWeaponMgr->m_Zoom.IsOn())
		{
			fTurn *= 0.25f;
			fUp *= 0.25f;
		}
		s_fYaw += fTurn;
		s_fPitch += fUp;
	}

	s_fYaw = Wrap(s_fYaw);
	if(s_bLimitPitch == true)
	{
		if(s_fPitch > MAX_PITCH)
			s_fPitch = MAX_PITCH;
		else if(s_fPitch < -MAX_PITCH)
			s_fPitch = -MAX_PITCH;
	}
	else
		s_fPitch = Wrap(s_fPitch);
}


void GetLookAngles(float *pYaw, float *pPitch)
{
	*pYaw = s_fYaw;
	*pPitch = s_fPitch;
}


void GetLookRotation(Rotation *pRot)
{
	pRot->SetEuler(s_fYaw, s_fPitch, 0.0f);
}


void SetLookAngles(float fYaw, float fPitch)
{
	s_fYaw = Wrap(fYaw);
	s_fPitch = fPitch;
}


void SetLookPitch(float fPitch)
{
	s_fPitch = fPitch;
}


float GetAxisOffset(int nAxis)
{
	if(nAxis >= 0 && nAxis < 3)
		return s_fOffsets[nAxis];
	return 0.0f;
}


void SaveLook(HMESSAGEWRITE hWrite)
{
	SaveFloat(hWrite, s_fYaw);
	SaveFloat(hWrite, s_fPitch);
	SaveFloat(hWrite, s_fOffsets[0]);
	SaveFloat(hWrite, s_fOffsets[1]);
	SaveFloat(hWrite, s_fOffsets[2]);
	g_pClientDE->WriteToMessageByte(hWrite, s_bClear);
	g_pClientDE->WriteToMessageByte(hWrite, s_bLimitPitch);
}


void LoadLook(HMESSAGEREAD hRead)
{
	s_fYaw = g_pClientDE->ReadFromMessageFloat(hRead);
	s_fPitch = g_pClientDE->ReadFromMessageFloat(hRead);
	s_fOffsets[0] = g_pClientDE->ReadFromMessageFloat(hRead);
	s_fOffsets[1] = g_pClientDE->ReadFromMessageFloat(hRead);
	s_fOffsets[2] = g_pClientDE->ReadFromMessageFloat(hRead);
	*(DBYTE*)&s_bClear = g_pClientDE->ReadFromMessageByte(hRead);
	*(DBYTE*)&s_bLimitPitch = g_pClientDE->ReadFromMessageByte(hRead);
}
