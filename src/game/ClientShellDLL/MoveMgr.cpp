// MoveMgr.cpp -- the movement of the player: the client moves the player and tells the server.
//
// cshell.dll 0x200ba5a0 to 0x200be7d0. The names are ours.

#include "MoveMgr.h"
#include "CameraStates.h"
#include "ClientShell.h"
#include "ContainerCodes.h"
#include "ConVar.h"
#include "HeadBob.h"
#include "InputLock.h"
#include "MouseLook.h"
#include "NetClient.h"
#include "ObjectCreate.h"
#include "ClientUtil.h"
#include "PlayerSounds.h"
#include "Random.h"
#include "Trace.h"
#include "Settings.h"
#include "ShellParts.h"
#include "Sound.h"
#include "StrCopy.h"
#include "ViewSize.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/frametime.h"
#include "../../modern/cshell/pad.h"
#endif

#define MAX_MOVE_CONTAINERS		32
#define PLAYER_CLIP_TO			0x4007

// The box of the player: standing and crouched.
static DVector	s_vLadder;							// 0x201c5d98: the direction to the ladder
DVector			g_vPlayerMin(-20.0f, -46.0f, -20.0f);		// 0x201c5d88
DVector			g_vPlayerMax(20.0f, 46.0f, 20.0f);		// 0x201c5d78
static DVector	s_vDuckMax(20.0f, 14.0f, 20.0f);	// 0x201c5d68

static float	s_fDepthDrag[6] = {0.0f, 0.2f, 0.4f, 0.6f, 0.8f, 1.0f};		// 0x20118ab0
static float	s_fGravity[8] = {0.0f, -300.0f, -600.0f, -1200.0f, -2400.0f, -3600.0f, -4800.0f, -6000.0f};	// 0x20118ac8
static float	s_fDrag[7] = {0.0f, 0.1f, 0.2f, 0.35f, 0.45f, 0.55f, 0.75f};	// 0x20118ae8
static float	s_fCodeSpeed[11] = {1.0f, 0.8f, 0.8f, 0.8f, 0.2f, 0.65f, 0.65f, 0.45f, 0.25f, 0.25f, 0.0f};	// 0x20118b04


MoveMgr::MoveMgr(CClientShell *pShell)
{
	m_hObject = 0;
	m_dwFlags = 0;
	m_dwOldFlags = 0;
	m_Unknown5b = false;
	m_bJumpOut = false;
	m_bSpectator = false;
	m_bNoClip = false;
	m_bSwimming = false;
	m_bWasUnderWater = false;
	m_bRun = false;
	m_bDuck = false;
	m_bOffset = false;
	m_bTeleported = false;
	m_nLiquid = 0;
	m_pContainers = new MoveContainerList(MAX_MOVE_CONTAINERS);
	m_bAlwaysRun = false;
	m_Unknown1e8 = 0;
	m_fAxisTime = 0.0f;
}


MoveMgr::~MoveMgr()
{
	if(m_pContainers)
	{
		delete m_pContainers;
		m_pContainers = 0;
	}
}


bool MoveMgr::Init(CClientShell *pShell)
{
	m_fSendTime = 0.0f;
	m_hObject = 0;
	m_Unknown6c = 0.0f;
	m_fRunSpeed = 0.0f;
	m_fWalkSpeed = 400.0f;
	m_fJumpSpeed = 550.0f;
	m_Unknown7c = 1.0f;
	m_fAccel = 0.0f;
	m_fAccelScale = 1.0f;
	m_dwAxes = 0;
	m_bOnGround = false;
	m_bInLiquid = false;
	m_bClimbing = false;
	m_bSticky = false;
	m_dwFlags = 0;
	m_dwOldFlags = 0;
	m_bOffset = false;
	m_bTeleported = false;
	m_bTarget = false;
	m_fTargetSpeed = 800.0f;
	m_fMaxTargetSpeed = 1600.0f;
	m_pContainers->RemoveAll();
	m_bAlwaysRun = false;
	m_Unknown1e8 = 0;
	m_fAxisTime = 0.0f;
	return true;
}


void MoveMgr::ReadAxes(float *pOffsets)
{
	if(!(m_dwOldFlags & CONTROL_STRAFE))
	{
		m_dwAxes = 0;
		return;
	}

	if((!(g_pClientDE->GetTime() < m_fAxisTime) && (pOffsets[0] != 0.0f || pOffsets[1] != 0.0f)) ||
		m_fAxisTime + 0.15f <= g_pClientDE->GetTime())
	{
		m_dwAxes = 0;
		m_fAxisTime = g_pClientDE->GetTime() + 0.1f;
	}

	if(pOffsets[0] < 0.0f)
		m_dwAxes |= AXIS_LEFT;
	else if(pOffsets[0] > 0.0f)
		m_dwAxes |= AXIS_RIGHT;

	if(pOffsets[1] < 0.0f)
		m_dwAxes |= AXIS_FORWARD;
	else if(pOffsets[1] > 0.0f)
		m_dwAxes |= AXIS_BACKWARD;

	pOffsets[0] = 0.0f;
	pOffsets[1] = 0.0f;
}


// c_AlwaysWalk
#define ALWAYS_RUN()	((char)(int)g_pSettings->m_Group0[7].m_fValue)

void MoveMgr::ReadCommands()
{
	m_dwOldFlags = m_dwFlags;
	m_dwFlags = 0;

	if(!m_hObject)
		return;
	if(g_pClientShell->m_nState == CLIENTSTATE_MENU || g_pClientShell->m_nState == CLIENTSTATE_SCORES)
		return;

	if(ReadSceneCommands() == true)
	{
		m_bScene = true;
		return;
	}
	m_bScene = false;

	if(g_InputLock.m_dwLocks[IT_COMMANDS])
		return;

	if((g_pClientDE->IsCommandOn(0x0b) && !ALWAYS_RUN()) ||
		(!g_pClientDE->IsCommandOn(0x0b) && ALWAYS_RUN() == 1))
		m_dwFlags |= CONTROL_RUN;
	if(g_pClientDE->IsCommandOn(0x0d))
		m_dwFlags |= CONTROL_DUCK;
	if(g_pClientDE->IsCommandOn(0x0e))
		m_dwFlags |= CONTROL_MOVEUP;
	if(g_pClientDE->IsCommandOn(0x02))
		m_dwFlags |= CONTROL_JUMP;
	if(g_pClientDE->IsCommandOn(0x00))
		m_dwFlags |= CONTROL_FORWARD;
	if(g_pClientDE->IsCommandOn(0x01))
		m_dwFlags |= CONTROL_BACKWARD;
	if(g_pClientDE->IsCommandOn(0x14))
		m_dwFlags |= CONTROL_LEFT;
	if(g_pClientDE->IsCommandOn(0x15))
		m_dwFlags |= CONTROL_RIGHT;
	if(g_pClientDE->IsCommandOn(0x0c))
		m_dwFlags |= CONTROL_STRAFE;
	if(g_pClientDE->IsCommandOn(0x21))
		m_dwFlags |= CONTROL_POSE;
	if(g_pClientDE->IsCommandOn(0x04))
		m_dwFlags |= CONTROL_STRAFERIGHT;
	if(g_pClientDE->IsCommandOn(0x03))
		m_dwFlags |= CONTROL_STRAFELEFT;
	if(g_pClientDE->IsCommandOn(0x1f))
		m_dwFlags |= CONTROL_FIRE;
	if(g_pClientDE->IsCommandOn(0x05))
		m_dwFlags |= CONTROL_SPECIAL;
	if(g_pClientDE->IsCommandOn(0x16))
		m_dwFlags |= CONTROL_LOOKUP;
	if(g_pClientDE->IsCommandOn(0x17))
		m_dwFlags |= CONTROL_LOOKDOWN;
	if(g_pClientDE->IsCommandOn(0x20))
		m_dwFlags |= CONTROL_USE;
#ifdef KISSSRC_MODERN

	// The flags tell the server and the sounds of the steps that the player moves.
	float fRight, fForward, fPadSpeed;
	if(ModernPadMove(&fRight, &fForward, &fPadSpeed))
	{
		m_dwFlags &= ~(CONTROL_FORWARD | CONTROL_BACKWARD | CONTROL_STRAFELEFT | CONTROL_STRAFERIGHT);
		if(fForward > 0.38f)
			m_dwFlags |= CONTROL_FORWARD;
		else if(fForward < -0.38f)
			m_dwFlags |= CONTROL_BACKWARD;
		if(fRight > 0.38f)
			m_dwFlags |= CONTROL_STRAFERIGHT;
		else if(fRight < -0.38f)
			m_dwFlags |= CONTROL_STRAFELEFT;
	}
#endif
}


void MoveMgr::UpdateGround(DVector *pVel)
{
	CollisionInfo info;
	bool bWasOnGround = m_bOnGround;

	g_pPhysicsLT->GetStandingOn(m_hObject, &info);
	if(info.m_hObject)
	{
		m_fGroundTime = m_fTime;
		m_bOnGround = true;
		m_hGround = info.m_hPoly;

		// The player slides down a slope that is too steep.
		if(info.m_Plane.m_Normal.y < 0.76)
		{
			DVector vFlat, vSide, vVel;
			VEC_SET(vFlat, 0.0f - info.m_Plane.m_Normal.x, 0.0f, 0.0f - info.m_Plane.m_Normal.z);
			vFlat *= VEC_INVMAG(vFlat);

			DVector vDown;
			VEC_CROSS(vSide, vFlat, info.m_Plane.m_Normal);
			VEC_CROSS(vDown, vFlat, vSide);
			vSide *= m_fFrameTime * -1200.0f;
			g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
			vVel += vSide;
			g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
			m_bOnGround = false;
		}

		if(!bWasOnGround && m_bOnGround == true)
		{
			DVector vVel;
			g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
			if(m_vVelocity.y - vVel.y < -200.0f)
			{
				char *pSound = GetLandSound();
				SoundInfo sound;
				sound.PlayLocal(pSound, 1, 0);
			}
		}
	}
	else
	{
		if(m_bOnGround == true)
			m_fGroundTime = m_fTime;
		m_bOnGround = false;
	}
}


void MoveMgr::StepUp(bool p1, bool p2, bool bUp, bool p4, bool p5, bool bDown, float fHeight, DVector *pPos)
{
	if(!p1 && !p2)
	{
		m_bWasUnderWater = false;
		return;
	}

	DVector vPos = *pPos;
	if(p5 || p4)
	{
		if(bUp)
			vPos.y += fHeight;
	}
	else if(bDown)
		vPos.y -= fHeight;
	if(bUp)
		m_bWasUnderWater = true;
	*pPos = vPos;
}


static inline bool IsLiquid(int nCode)
{
	return nCode > 0 && nCode <= 0x0f;
}


bool MoveMgr::IsInLiquid()
{
	for(MoveContainer *pItem = m_pContainers->m_pFirst; pItem; pItem = pItem->m_pNext)
	{
		if(IsLiquid(pItem->m_nCode))
			return true;
	}
	return false;
}


void MoveMgr::GetWishMove(DVector *pForward, DVector *pRight, DVector *pUp, DVector *pWish, float *pSpeed)
{
	if(g_pClientShell->m_nPlayerState != PLAYERSTATE_ALIVE)
	{
		pWish->x = pWish->y = pWish->z = 0.0f;
		*pSpeed = 0.0f;
		return;
	}

	bool bRun = (m_dwFlags & CONTROL_RUN) != 0;
	bool bStrafe = (m_dwFlags & CONTROL_STRAFE) != 0;
	m_bRun = bRun;

	// With the strafe key, the keys to turn move the player to the side.
	if(bStrafe == true)
	{
		if(m_dwFlags & CONTROL_RIGHT)
			m_dwFlags = (m_dwFlags & ~(CONTROL_RIGHT | CONTROL_STRAFE)) | CONTROL_STRAFERIGHT;
		else if(m_dwFlags & CONTROL_LEFT)
			m_dwFlags = (m_dwFlags & ~(CONTROL_LEFT | CONTROL_STRAFE)) | CONTROL_STRAFELEFT;
	}

	if(m_dwAxes)
	{
		if(m_dwAxes & AXIS_FORWARD)
			m_dwFlags = (m_dwFlags & ~CONTROL_BACKWARD) | CONTROL_FORWARD;
		else if(m_dwAxes & AXIS_BACKWARD)
			m_dwFlags = (m_dwFlags & ~CONTROL_FORWARD) | CONTROL_BACKWARD;

		if(m_dwAxes & AXIS_LEFT)
			m_dwFlags = (m_dwFlags & ~CONTROL_STRAFERIGHT) | CONTROL_STRAFELEFT;
		else if(m_dwAxes & AXIS_RIGHT)
			m_dwFlags = (m_dwFlags & ~CONTROL_STRAFELEFT) | CONTROL_STRAFERIGHT;
	}

	if(m_bAlwaysRun == true)
		m_bRun = true;

	float fAccel;
	if(m_bNoClip)
	{
		float fSpeed = m_fWalkSpeed * 1.5f;
		m_fMaxSpeed = fSpeed;
		fAccel = 50.0f;
		if(bRun)
		{
			m_fMaxSpeed = (float)(fSpeed * 4.0);
			fAccel = 400.0f;
		}
	}
	else if(m_bSpectator)
	{
		m_fMaxSpeed = m_fWalkSpeed;
		fAccel = 25.0f;
	}
	else
	{
		if(!m_bRun)
		{
			if(m_bClimbing)
				m_fMaxSpeed = m_fWalkSpeed * 0.75f;
			else if(m_bInLiquid)
				m_fMaxSpeed = m_fWalkSpeed;
			else if(m_bDuck == true)
				m_fMaxSpeed = m_fWalkSpeed * 0.5f;
			else
				m_fMaxSpeed = m_fWalkSpeed;
		}
		else
		{
			if(m_bClimbing)
				m_fMaxSpeed = m_fRunSpeed * 0.75f;
			else if(!m_bInLiquid && m_bDuck == true)
				m_fMaxSpeed = m_fRunSpeed * 0.75f;
			else
				m_fMaxSpeed = m_fRunSpeed;
		}

		fAccel = m_fAccelScale * m_fAccel;
		if(!m_bRun && !m_bDuck)
			fAccel += fAccel;
	}

	pWish->x = pWish->y = pWish->z = 0.0f;
	if(m_dwFlags & CONTROL_FORWARD)
	{
		if(m_bClimbing == true)
		{
			// The player goes up if the ladder is in front.
			DVector vFlat;
			VEC_SET(vFlat, pForward->x, 0.0f, pForward->z);
			vFlat *= VEC_INVMAG(vFlat);
			if(VEC_DOT(vFlat, s_vLadder) > 0.7071f)
			{
				DVector vUp;
				VEC_SET(vUp, 0.0f, pForward->y, 0.0f);
				VEC_MULSCALAR(*pWish, vUp, fAccel);
			}
			else
				VEC_MULSCALAR(*pWish, *pForward, fAccel);
		}
		else
			VEC_MULSCALAR(*pWish, *pForward, fAccel);
	}
	else if(m_dwFlags & CONTROL_BACKWARD)
		VEC_MULSCALAR(*pWish, *pForward, -fAccel);

	if(m_dwFlags & CONTROL_STRAFELEFT)
	{
		float fSide = -fAccel;
		if(m_bClimbing == true)
			fSide *= 0.25f;
		VEC_ADDSCALED(*pWish, *pWish, *pRight, fSide);
	}
	else if(m_dwFlags & CONTROL_STRAFERIGHT)
	{
		float fSide = fAccel;
		if(m_bClimbing == true)
			fSide *= 0.25f;
		VEC_ADDSCALED(*pWish, *pWish, *pRight, fSide);
	}

#ifdef KISSSRC_MODERN
	float fPadRight, fPadForward, fPadSpeed = 1.0f;
	bool bPad = !m_bScene && !g_InputLock.m_dwLocks[IT_COMMANDS] &&
		ModernPadMove(&fPadRight, &fPadForward, &fPadSpeed);
	if(!bPad)
		fPadSpeed = 1.0f;
	else if(!m_bClimbing)
	{
		VEC_MULSCALAR(*pWish, *pForward, fPadForward * fAccel);
		VEC_ADDSCALED(*pWish, *pWish, *pRight, fPadRight * fAccel);
	}
#endif
	if(m_bSpectator || m_bNoClip || (m_bInContainer == true && !m_bInLiquid) || m_bClimbing ||
		(m_bInLiquid == true && m_bWasUnderWater == true))
	{
		if(m_dwFlags & (CONTROL_JUMP | CONTROL_MOVEUP))
		{
			if(!m_bSticky)
				pWish->y += fAccel;
		}
		else if(m_bDuck == true && !m_bSticky)
			pWish->y -= fAccel;
	}

	if((pWish->y > 0.0f && m_bSwimming && !m_bClimbing) || m_bSticky == true)
		pWish->y = 0.0f;

	*pSpeed = VEC_MAG(*pWish);
	if(*pSpeed > m_fMaxSpeed)
	{
		VEC_MULSCALAR(*pWish, *pWish, m_fMaxSpeed / *pSpeed);
		*pSpeed = m_fMaxSpeed;
	}
	else
		*pSpeed = m_fMaxSpeed;
#ifdef KISSSRC_MODERN
	*pSpeed *= fPadSpeed;
#endif
}


float MoveMgr::GetFriction()
{
	return 0.5f;
}


void MoveMgr::ApplyLadder(MoveContainer *pItem, DVector *pVel)
{
	DDWORD dwFlags = g_pClientDE->GetObjectFlags(m_hObject);
	g_pClientDE->SetObjectFlags(m_hObject, dwFlags & ~FLAG_GRAVITY);
}


void MoveMgr::ApplyLiquid(MoveContainer *pItem, DVector *pVel)
{
	if(m_bJumpOut && pVel->y > 0.0f)
		return;
	m_bJumpOut = false;

	int nDepth;
	if(!m_bSwimming)
		nDepth = pItem->m_nDepth;
	else
		nDepth = 5;

	float fDrag = s_fDepthDrag[nDepth] * s_fDrag[pItem->m_nDrag];
#ifdef KISSSRC_MODERN
	// A part of the speed in each frame.
	fDrag = ModernChance(fDrag, m_fFrameTime);
#endif
	float fMax = s_fCodeSpeed[pItem->m_nCode] * m_fMaxSpeed;

	if(pItem->m_nCode != CC_QUICKSAND && pItem->m_nCode != CC_COLDTAR)
	{
		if(nDepth > 3)
		{
			RemoveObjectFlags(m_hObject, FLAG_GRAVITY);
			if(!m_bClimbing && ((!(m_dwFlags & (CONTROL_JUMP | CONTROL_MOVEUP)) && !m_bSwimming) || m_bSticky == true))
				pVel->y += s_fGravity[pItem->m_nGravity] * m_fFrameTime;
		}

		DVector vFlat;
		float fY = 0.0f;
		float fSpeed;
		bool bFlat;
		vFlat.z = 0.0f;
		vFlat.x = 0.0f;
		if(nDepth < 3 && !m_bSwimming)
		{
			vFlat.x = pVel->x;
			vFlat.z = pVel->z;
			fY = pVel->y;
			fSpeed = (float)sqrt(vFlat.x*vFlat.x + vFlat.z*vFlat.z);
			bFlat = true;
		}
		else
		{
			fSpeed = VEC_MAG(*pVel);
			bFlat = false;
		}

		if(fSpeed > fMax)
			fSpeed = fMax;
		float fSlow = fSpeed * fDrag;
		if(fSlow > 0.0f)
		{
			DVector vDir;
			if(bFlat == true)
			{
				VEC_SET(vDir, vFlat.x, 0.0f, vFlat.z);
			}
			else
				vDir = *pVel;
			vDir *= VEC_INVMAG(vDir);

			if(fSpeed > fSlow)
			{
				if(m_bSwimming && pVel->y > 0.0f)
				{
					float fNew = fSpeed - fSlow;
					pVel->x = fNew * vDir.x;
					pVel->z = fNew * vDir.z;
					float fDown = fNew * m_fFrameTime * 10.0f;
					if(fDown < pVel->y)
						pVel->y = (fNew - fDown) * vDir.y;
					else
						pVel->y = 0.0f;
				}
				else
				{
					float fNew = fSpeed - fSlow;
					VEC_MULSCALAR(*pVel, vDir, fNew);
				}
			}
			else
				pVel->x = pVel->y = pVel->z = 0.0f;

			if(bFlat == true)
				pVel->y = fY;
		}
	}
	else
	{
		RemoveObjectFlags(m_hObject, FLAG_GRAVITY);

		float fSpeed = VEC_MAG(*pVel);
		if(fSpeed > fMax)
			fSpeed = fMax;
		float fSlow = fSpeed * fDrag;
		if(fSlow > 0.0f)
		{
			DVector vDir = *pVel;
			vDir *= VEC_INVMAG(vDir);
			if(fSpeed > fSlow)
			{
				VEC_MULSCALAR(*pVel, vDir, fSpeed - fSlow);
			}
			else
				pVel->x = pVel->y = pVel->z = 0.0f;
		}

		if(!m_bClimbing && ((!(m_dwFlags & (CONTROL_JUMP | CONTROL_MOVEUP)) && !m_bSwimming) || m_bSticky == true))
			pVel->y += s_fGravity[pItem->m_nGravity] * m_fFrameTime;
	}
}


int MoveMgr::GetDepth(HLOCALOBJ hContainer)
{
	DVector vPos, vFeet;
	HLOCALOBJ hList[8];

	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	VEC_SET(vFeet, vPos.x, vPos.y + g_vPlayerMin.y, vPos.z);
	g_pClientDE->GetPointContainers(&vFeet, hList, 8);

	for(int i=0; i < 8; i++)
	{
		if(hList[i] == hContainer)
		{
			DVector vMin, vMax, vTop;
			g_pPhysicsLT->GetObjectDims(hContainer, &vMin, &vMax);
			g_pClientDE->GetObjectPos(hContainer, &vTop);

			float fDepth = vMax.y + vTop.y - vFeet.y;
			if(!(fDepth > 0.0f))
				return 0;

			float fHeight = g_vPlayerMax.y - g_vPlayerMin.y;
			if(fDepth > fHeight)
				return 5;
			int nDepth = (int)(fDepth / (fHeight * 0.2f)) + 1;
			if(nDepth > 5)
				nDepth = 5;
			return nDepth;
		}
	}
	return 0;
}


static inline bool IsMoveContainer(int nCode)
{
	return IsLiquid(nCode) || (nCode >= 0x15 && nCode <= 0x16) || nCode == CC_LADDER;
}


void MoveMgr::UpdateContainers()
{
	m_bInLiquid = false;
	m_bClimbing = false;
	m_bInContainer = false;
	m_bSticky = false;
	m_nDepth = 0;

	for(MoveContainer *pItem = m_pContainers->m_pFirst; pItem; pItem = pItem->m_pNext)
	{
		if(pItem->m_bHidden)
			continue;

		if(pItem->m_nCode == CC_QUICKSAND || pItem->m_nCode == CC_COLDTAR)
			m_bSticky = true;

		if(pItem->m_nCode == CC_LADDER)
			m_bClimbing = true;
		else if(IsMoveContainer(pItem->m_nCode))
		{
			m_bInContainer = true;
			m_bInLiquid = IsLiquid(pItem->m_nCode);
			if(m_bInLiquid == true)
				m_nLiquid = pItem->m_nCode;
			pItem->m_nDepth = GetDepth(pItem->m_hObject);
			if(pItem->m_nDepth > m_nDepth)
				m_nDepth = pItem->m_nDepth;
		}
	}
}


void MoveMgr::ApplyContainers(DVector *pVel)
{
	bool bLiquid = false;
	bool bLadder = false;

	for(MoveContainer *pItem = m_pContainers->m_pFirst; pItem; pItem = pItem->m_pNext)
	{
		if(pItem->m_bHidden)
			continue;

		if(pItem->m_nCode == CC_QUICKSAND || pItem->m_nCode == CC_COLDTAR)
			m_bSticky = true;

		if(pItem->m_nCode == CC_LADDER && !bLadder)
		{
			ApplyLadder(pItem, pVel);
			bLadder = true;
			continue;
		}

		if(IsMoveContainer(pItem->m_nCode) && !bLiquid && !m_bClimbing)
		{
			ApplyLiquid(pItem, pVel);
			bLiquid = true;
		}

		DVector vCurrent;
		VEC_MULSCALAR(vCurrent, pItem->m_vCurrent, m_fFrameTime);
		*pVel += vCurrent;
	}
}


void MoveMgr::ApplyFriction(DVector *pVel, float fFriction)
{
	DVector vForce;

	g_pPhysicsLT->GetGlobalForce(vForce);
	float fSlow = vForce.y * fFriction * m_fFrameTime * fFriction;
	if(fSlow < 0.0f)
		fSlow = -fSlow;

	float fSpeed = VEC_MAG(*pVel);
	if(fSlow != 0.0f && fSpeed != 0.0f)
	{
		float fNew = fSpeed - fSlow;
		if(fNew < 0.0f)
			fNew = 0.0f;
		float fScale = 1.0f / fSpeed;
		pVel->x = fScale * pVel->x * fNew;
		pVel->y = fScale * pVel->y * fNew;
		pVel->z = fScale * pVel->z * fNew;
	}
}


void MoveMgr::Accelerate(DVector *pWish, float fSpeed, DVector *pVel, float fAccel)
{
	DVector vDir;
	VEC_COPY(vDir, *pWish);
	VEC_NORM(vDir);

	float fAdd = fSpeed - VEC_DOT(vDir, *pVel);
	if(fAdd > 0.0f)
	{
		float fNew = fSpeed * m_fFrameTime * fAccel;
		if(fNew > fAdd)
			fNew = fAdd;

		DVector vAdd;
		VEC_MULSCALAR(vAdd, vDir, fNew);
		VEC_ADD(*pVel, vAdd, *pVel);
	}
}


void MoveMgr::MoveNoClip(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel)
{
	DVector vWish;
	float fSpeed;

	GetWishMove(pForward, pRight, pUp, &vWish, &fSpeed);
	if(m_dwFlags & (CONTROL_DUCK | CONTROL_FORWARD | CONTROL_BACKWARD | CONTROL_STRAFERIGHT |
							CONTROL_STRAFELEFT | CONTROL_MOVEUP))
		ApplyFriction(pVel, 1.75f);
	else
		ApplyFriction(pVel, 4.0f);
	if(VEC_MAG(vWish) != 0.0f)
		Accelerate(&vWish, fSpeed, pVel, m_fAccelScale * m_fAccel);
}


void MoveMgr::MoveSpectator(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel)
{
	DVector vWish;
	float fSpeed;

	GetWishMove(pForward, pRight, pUp, &vWish, &fSpeed);
	ApplyFriction(pVel, 1.25f);
	if(VEC_MAG(vWish) != 0.0f)
		Accelerate(&vWish, fSpeed, pVel, m_fAccelScale * m_fAccel);
}


#define IS_WORLD(hObj, hWorld)	(!(hObj) || g_pClientDE->GetObjectType(hObj) == OT_WORLDMODEL || (hWorld) == (hObj))

bool MoveMgr::CanJumpOut(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel)
{
	TraceInfo hit;
	DVector vPos, vDir;
	HOBJECT hWorld;

	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	VEC_SET(vDir, pForward->x, 0.0f, pForward->z);
	vDir *= VEC_INVMAG(vDir);
	g_pPhysicsLT->GetWorldObject(&hWorld);

	// A wall in front of the player, and a free space above it.
	hit.TraceDir(vPos, vDir, 64.0f, 3, FilterObject, m_hObject, 0x6003);
	if(IS_WORLD(hit.m_hObject, hWorld))
	{
		float fFirst = hit.m_fFraction;
		if(hit.m_fFraction != 1.0)
		{
			DVector vHigh;
			VEC_SET(vHigh, vPos.x, vPos.y + 48.0f, vPos.z);
			hit.TraceDir(vHigh, vDir, 64.0f, 3, FilterObject, m_hObject, 0x6003);
			if(IS_WORLD(hit.m_hObject, hWorld))
			{
				if(hit.m_fFraction > fFirst)
					return true;
			}
		}
	}
	return false;
}


void MoveMgr::JumpOut(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel)
{
	AddObjectFlags(m_hObject, FLAG_GRAVITY);
	pForward->y = 0.0f;
	*pForward *= VEC_INVMAG(*pForward);
	VEC_MULSCALAR(*pVel, *pForward, 240.0f);
	pVel->y += 423.75;
	m_bJumpOut = true;
}


void MoveMgr::MoveOnLadder(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel)
{
	DVector vWish;
	float fSpeed;

	GetWishMove(pForward, pRight, pUp, &vWish, &fSpeed);
	ApplyFriction(pVel, 1.5f);
	if(VEC_MAG(vWish) != 0.0f)
		Accelerate(&vWish, fSpeed, pVel, m_fAccelScale * m_fAccel);
}


void MoveMgr::MoveInLiquid(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel)
{
	if(m_nDepth < 3 && !m_bUnderWater && !m_bSwimming && !m_bSticky)
	{
		MoveOnGround(pUp, pRight, pForward, pVel);
		return;
	}

	DVector vWish;
	float fSpeed;
	GetWishMove(pForward, pRight, pUp, &vWish, &fSpeed);
	if(VEC_MAG(vWish) != 0.0f)
		Accelerate(&vWish, fSpeed, pVel, m_fAccelScale * m_fAccel);

	if(!m_bUnderWater && (m_dwFlags & CONTROL_FORWARD))
	{
		if(CanJumpOut(pUp, pRight, pForward, pVel))
			JumpOut(pUp, pRight, pForward, pVel);
	}
}


void MoveMgr::MoveOnGround(DVector *pUp, DVector *pRight, DVector *pForward, DVector *pVel)
{
	if(pForward->y != 1.0f)
	{
		pForward->y = 0.0f;
		*pForward *= VEC_INVMAG(*pForward);
	}

	DVector vWish;
	float fSpeed;
	GetWishMove(pForward, pRight, pUp, &vWish, &fSpeed);
	float fFriction = GetFriction();
	ApplyFriction(pVel, fFriction);
	if(VEC_MAG(vWish) != 0.0f)
	{
		float fAccel = m_fAccelScale * m_fAccel;
		if(!m_bOnGround)
			fAccel *= 0.25f;
		Accelerate(&vWish, fSpeed, pVel, fAccel);
	}
	UpdateGround(pVel);

	bool bJump = (m_dwFlags & CONTROL_JUMP) != 0;
	bool bCanJump = m_bOnGround && !(m_dwOldFlags & CONTROL_JUMP) &&
						g_pClientShell->m_nPlayerState == PLAYERSTATE_ALIVE;
	if(bJump && bCanJump)
	{
		pVel->y += m_fJumpScale * m_fJumpSpeed;
		SoundInfo sound;
		sound.PlayLocal(g_CharacterSounds[g_NetClient.m_nCharacter].m_Jump[RandomInt(0, 2)], 2, 0);
	}
	else
		m_dwFlags &= ~CONTROL_JUMP;
}


void MoveMgr::Move()
{
	g_pPhysicsLT->SetAcceleration(m_hObject, &g_vZero);

	if(!m_bSpectator && !m_bNoClip && !m_bTarget)
		AddObjectFlags(m_hObject, FLAG_GRAVITY);
	else
		RemoveObjectFlags(m_hObject, FLAG_GRAVITY);

	Rotation rView;
	DVector vUp, vRight, vForward, vVel;
	GetLookRotation(&rView);
	g_pClientDE->GetRotationVectors(&rView, &vUp, &vRight, &vForward);
	g_pPhysicsLT->GetVelocity(m_hObject, &vVel);

	if(m_bTarget)
	{
		DVector vPos, vWay;
		g_pClientDE->GetObjectPos(m_hObject, &vPos);
		VEC_SUB(vWay, m_vTarget, vPos);
		float fDist = VEC_MAG(vWay);
		vVel = vWay;
		if(fDist != 0.0f)
			VEC_MULSCALAR(vVel, vVel, 1.0f / fDist);
		VEC_MULSCALAR(vVel, vVel, m_fTargetSpeed);
		if(fDist <= 75.0f)
			vVel = g_vZero;

		if(m_fTargetSpeed < m_fMaxTargetSpeed)
		{
			m_fTargetSpeed += g_pClientDE->GetFrameTime() * 300.0f;
			if(m_fTargetSpeed > m_fMaxTargetSpeed)
				m_fTargetSpeed = m_fMaxTargetSpeed;
		}
	}

	if(m_bNoClip)
		MoveNoClip(&vUp, &vRight, &vForward, &vVel);
	else if(m_bSpectator)
		MoveSpectator(&vUp, &vRight, &vForward, &vVel);
	else
	{
		m_bUnderWater = g_pClientShell->IsInWater();
		UpdateContainers();

		if(m_bClimbing == true)
			MoveOnLadder(&vUp, &vRight, &vForward, &vVel);
		else if(m_bInLiquid == true || m_bInContainer == true)
			MoveInLiquid(&vUp, &vRight, &vForward, &vVel);
		else
			MoveOnGround(&vUp, &vRight, &vForward, &vVel);

		ApplyContainers(&vVel);

		if(!m_bInLiquid)
		{
			m_bWasUnderWater = false;
			m_bSwimming = false;
			m_bJumpOut = false;
		}
		else if(m_bUnderWater)
		{
			m_bSwimming = false;
			m_bWasUnderWater = true;
			m_bJumpOut = false;
		}
		else if(m_bWasUnderWater)
			m_bSwimming = true;
	}

	g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
}


void MoveMgr::UpdateModel(bool bForce)
{
	if((g_pClientShell->m_nPlayerState == 2 || g_pClientShell->m_nPlayerState == PLAYERSTATE_DEAD) && !bForce)
		return;

	HLOCALOBJ hClient = g_pClientDE->GetClientObject();
	if(!hClient)
		return;

	DDWORD nAnim = g_pClientDE->GetModelAnimation(hClient);
	if(nAnim != g_pClientDE->GetModelAnimation(m_hObject) || bForce)
	{
		g_pClientDE->SetModelAnimation(m_hObject, nAnim);
		if(m_bDuck == true)
		{
			g_pPhysicsLT->SetObjectDims(m_hObject, &g_vPlayerMin, &s_vDuckMax, 0);
			g_pPhysicsLT->SetObjectDims(hClient, &g_vPlayerMin, &s_vDuckMax, 0);
		}
		else
		{
			g_pPhysicsLT->SetObjectDims(m_hObject, &g_vPlayerMin, &g_vPlayerMax, 0);
			g_pPhysicsLT->SetObjectDims(hClient, &g_vPlayerMin, &g_vPlayerMax, 0);
		}
	}
}


bool MoveMgr::Unknownbc9b0()
{
	return true;
}


void MoveMgr::SetStandDims(int p1)
{
	g_pPhysicsLT->SetObjectDims(m_hObject, &g_vPlayerMin, &g_vPlayerMax, 0);
	HLOCALOBJ hClient = g_pClientDE->GetClientObject();
	if(hClient)
		g_pPhysicsLT->SetObjectDims(hClient, &g_vPlayerMin, &g_vPlayerMax, 0);
}


void MoveMgr::ApplyVelocity()
{
	MoveInfo info;
	info.m_hObject = m_hObject;
	info.m_dt = m_fFrameTime;
	((CPhysicsLT*)g_pPhysicsLT)->UpdateMovement(&info);

#ifdef KISSSRC_MODERN
	// Retail drops a move of less than 0.1 units in a frame. At a high frame
	// rate a slow move is less than that in each frame.
	float fLeast = m_fFrameTime * MODERN_REFERENCE_FPS * 0.1f;
	if(fLeast > 0.1f)
		fLeast = 0.1f;
	if(VEC_MAGSQR(info.m_Offset) > fLeast * fLeast)
#else
	if(VEC_MAGSQR(info.m_Offset) > 0.01f)
#endif
	{
		DVector vPos, vMove;
		g_pClientDE->GetObjectPos(m_hObject, &vPos);
		vMove = vPos + info.m_Offset;
		g_pPhysicsLT->MoveObject(m_hObject, &vMove, 0);
	}
}


void MoveMgr::ApplyOffset()
{
	if(!m_bOffset)
		return;

	DVector vPos;
	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	VEC_ADD(vPos, vPos, m_vOffset);
	g_pPhysicsLT->MoveObject(m_hObject, &vPos, MOVEOBJECT_TELEPORT);
	m_bOffset = false;
	m_bTeleported = true;
}


void MoveMgr::MoveTo(DVector *pPos)
{
	g_pPhysicsLT->MoveObject(m_hObject, pPos, 0);
	m_bTeleported = true;
}


void MoveMgr::SendUpdate()
{
	if(!g_pClientDE)
		return;

	float fRate;
	if(g_pClientShell->IsNetClient())
		fRate = GetVarFloat("UpdateRate");
	else
		fRate = 100.0f;

	m_fSendTime += g_pClientDE->GetFrameTime();
	if(m_fSendTime < 1.0f / fRate)
		return;

	DVector vPos, vVel;
	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	g_pPhysicsLT->GetVelocity(m_hObject, &vVel);

	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(0x10);
	g_pClientDE->WriteToMessageByte(hWrite, m_nPosCode);
	g_pClientDE->WriteToMessageVector(hWrite, &vPos);

	short nVel[3];
	nVel[0] = (short)vVel.x;
	nVel[1] = (short)vVel.y;
	nVel[2] = (short)vVel.z;
	g_pClientDE->WriteToMessageWord(hWrite, nVel[0]);
	g_pClientDE->WriteToMessageWord(hWrite, nVel[1]);
	g_pClientDE->WriteToMessageWord(hWrite, nVel[2]);

	DBYTE nFlags = GetPlayerFlags(m_hObject);
	if(m_bTeleported == true)
	{
		nFlags |= 0x08;
		m_bTeleported = false;
	}
	if(m_bDuck == true)
		nFlags |= 0x10;
	if(m_bOnGround == true)
		nFlags |= 0x20;
	g_pClientDE->WriteToMessageByte(hWrite, nFlags);
	g_pClientDE->EndMessage2(hWrite, 0);
	m_fSendTime = 0.0f;
}


void MoveMgr::UpdateShellSpeed()
{
	if(g_pPhysicsLT && g_pClientShell && m_hObject)
	{
		DVector vVel;
		g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
		g_pClientShell->SetPlayerSpeed(VEC_MAG(vVel));
	}
}


void MoveMgr::UpdateClientObject()
{
	HLOCALOBJ hClient = g_pClientDE->GetClientObject();
	if(hClient)
		AddObjectFlags(hClient, FLAG_CLIENTNONSOLID);
}


// Without a command, the player on the ground stops.
void MoveMgr::SlowDown()
{
	if((m_dwFlags & (CONTROL_JUMP | CONTROL_FORWARD | CONTROL_BACKWARD | CONTROL_STRAFERIGHT | CONTROL_STRAFELEFT)) ||
		!m_bOnGround || m_dwAxes)
		return;

	DVector vVel;
	g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
	float fY = vVel.y;
	vVel.y = 0.0f;
	if(VEC_MAG(vVel) > 1.0f)
	{
		DVector vDir, vSlow, vNew;
		vDir = vVel;
		vDir *= VEC_INVMAG(vDir);
		float fSlow = g_pClientDE->GetFrameTime() * (m_fWalkSpeed + m_fWalkSpeed);
		VEC_MULSCALAR(vSlow, vDir, fSlow);

		if(VEC_MAG(vVel) > VEC_MAG(vSlow))
		{
			VEC_SUB(vNew, vVel, vSlow);
		}
		else
		{
			vNew.z = 0.0f;
			vNew.x = 0.0f;
		}
		vNew.y = fY;
		g_pPhysicsLT->SetVelocity(m_hObject, &vNew);
	}
}


void MoveMgr::Update()
{
	HLOCALOBJ hClient = g_pClientDE->GetClientObject();
	if(!m_hObject || !hClient)
		return;

	m_fFrameTime = g_pClientDE->GetFrameTime();
	if(m_fFrameTime > 0.1f)
		m_fFrameTime = 0.1f;
	m_fTime = g_pClientDE->GetTime();

	UpdateClientObject();
	ReadCommands();
	UpdateDuck();
	UpdateModel(false);
	Move();
	SlowDown();
	UpdateStepSounds();
	g_pPhysicsLT->GetVelocity(m_hObject, &m_vVelocity);
	ApplyOffset();
	ApplyPendingPos();
	ApplyVelocity();

	DVector vVel;
	g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
	UpdateGround(&vVel);
	SendUpdate();
	Unknownbde80();
	UpdateShellSpeed();
}


void MoveMgr::SendView()
{
	if(m_dwFlags & CONTROL_USE)
	{
		HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(0x1f);
		DVector vPos;
		Rotation rRot;
		GetCameraStatePos(&vPos);
		GetCameraStateRotation(&rRot);
		g_pClientDE->WriteToMessageVector(hWrite, &vPos);
		g_pClientDE->WriteToMessageRotation(hWrite, &rRot);
		g_pClientDE->EndMessage(hWrite);
	}
}


void MoveMgr::SetNoClip(bool bOn)
{
	m_bNoClip = bOn;
	if(bOn == true)
	{
		SetSpectator(false);
		if(m_hObject)
		{
			RemoveObjectFlags(m_hObject, FLAG_SOLID);
			AddObjectFlags(m_hObject, FLAG_GOTHRUWORLD);
		}
		m_bSwimming = false;
		m_bUnderWater = false;
	}
	else if(m_hObject)
	{
		AddObjectFlags(m_hObject, FLAG_SOLID | FLAG_GRAVITY);
		RemoveObjectFlags(m_hObject, FLAG_GOTHRUWORLD);
		m_bOnGround = false;
	}
}


void MoveMgr::SetSpectator(bool bOn)
{
	m_bSpectator = bOn;
	if(bOn == true)
	{
		SetNoClip(false);
		if(m_hObject)
			RemoveObjectFlags(m_hObject, FLAG_SOLID);
		m_bSwimming = false;
		m_bUnderWater = false;
	}
	else if(m_hObject)
	{
		AddObjectFlags(m_hObject, FLAG_SOLID | FLAG_GRAVITY);
		m_bOnGround = false;
	}
}


void MoveMgr::CreateModel(char *pModel, char *pSkin)
{
	bool bOld = false;
	DVector vOld;

	VEC_INIT(vOld);
	if(m_hObject)
	{
		g_pClientDE->GetObjectPos(m_hObject, &vOld);
		bOld = true;
		if(m_hObject)
			DeleteHooked(m_hObject);
	}

	if(!pModel)
		pModel = m_ModelName;
	if(!pSkin)
		pSkin = m_SkinName;

	ObjectCreateStruct create;
	INIT_OBJECTCREATESTRUCT(create);
	CopyFullPath(create.m_Filename, pModel);
	CopyFullPath(create.m_SkinName, pSkin);
	create.m_ObjectType = OT_MODEL;
	create.m_Flags = FLAG_GRAVITY | FLAG_STAIRSTEP | FLAG_MODELKEYS | FLAG_SOLID | FLAG_ANIMTRANSITION | 0x0a;
	if(g_pClientShell->IsNetClient())
		create.m_Flags |= FLAG_MODELTINT;

	if(!bOld)
	{
		HLOCALOBJ hClient = g_pClientDE->GetClientObject();
		if(hClient)
			g_pClientDE->GetObjectPos(hClient, &create.m_Pos);
	}
	else
		create.m_Pos = vOld;

	m_hObject = MakeObject(&create);
	if(m_hObject)
	{
		DVector vMin, vMax;
		g_pClientDE->SetObjectClientFlags(m_hObject, 7);
		g_pPhysicsLT->GetObjectDims(m_hObject, &vMin, &vMax);
		g_pPhysicsLT->SetClipToFlags(m_hObject, PLAYER_CLIP_TO);
		g_pPhysicsLT->SetClipFlags(m_hObject, 2);

		HLOCALOBJ hClient = g_pClientDE->GetClientObject();
		if(hClient)
		{
			g_pPhysicsLT->SetClipToFlags(hClient, PLAYER_CLIP_TO);
			g_pPhysicsLT->SetClipFlags(hClient, 2);
		}
		UpdateModel(true);
	}
}


void MoveMgr::ReadContainer(HMESSAGEREAD hRead, MoveContainer *pItem)
{
	pItem->m_nCode = g_pClientDE->ReadFromMessageByte(hRead);
	pItem->m_nID = g_pClientDE->ReadFromMessageWord(hRead);
	if(pItem->m_nCode != CC_LADDER)
	{
		g_pClientDE->ReadFromMessageVector(hRead, &pItem->m_vCurrent);
		pItem->m_nGravity = g_pClientDE->ReadFromMessageByte(hRead);
		pItem->m_nDrag = g_pClientDE->ReadFromMessageByte(hRead);
		*(DBYTE*)&pItem->m_bHidden = g_pClientDE->ReadFromMessageByte(hRead);
		pItem->m_nDepth = g_pClientDE->ReadFromMessageByte(hRead);
		pItem->m_hObject = g_pClientDE->ReadFromMessageObject(hRead);
	}
	else
	{
		pItem->m_bHidden = false;
		float fAngle = g_pClientDE->ReadFromMessageByte(hRead) * (MATH_CIRCLE/255.0f);
		s_vLadder.x = (float)sin(fAngle);
		s_vLadder.y = 0.0f;
		s_vLadder.z = (float)cos(fAngle);
		pItem->m_nGravity = 0;
		pItem->m_nDrag = 0;
		pItem->m_bHidden = false;
		pItem->m_hObject = 0;
	}
}


void MoveMgr::ReadNewContainers(HMESSAGEREAD hRead)
{
	DBYTE nCount = g_pClientDE->ReadFromMessageByte(hRead);
	for(int i=0; i < nCount; i++)
	{
		MoveContainer item;
		ReadContainer(hRead, &item);
		m_pContainers->Add(item);
	}
}


void MoveMgr::ReadOldContainers(HMESSAGEREAD hRead)
{
	DBYTE nCount = g_pClientDE->ReadFromMessageByte(hRead);
	for(int i=0; i < nCount; i++)
	{
		g_pClientDE->ReadFromMessageByte(hRead);
		m_pContainers->Remove(g_pClientDE->ReadFromMessageWord(hRead));
	}
}


// The number of errors that retail counts, for each list. Nothing reads it.
static int s_nModelErrors = 1;		// 0x20116974
static int s_nSkinErrors = 1;		// 0x20116978
char g_EmptyText[1];		// 0x20128134

static inline char* GetIndexName(IndexFile *pFile, DBYTE nName, int &nErrors)
{
	if(nName >= pFile->m_nNames)
	{
		nErrors--;
		return g_EmptyText;
	}
	return pFile->m_ppNames[nName];
}


void MoveMgr::ReadPhysics(HMESSAGEREAD hRead)
{
	s_vLadder.z = 0.0f;
	s_vLadder.y = 0.0f;
	s_vLadder.x = 0.0f;
	if(!g_pClientDE)
		return;

	DDWORD dwFlags = g_pClientDE->ReadFromMessageWord(hRead);
	if(dwFlags & 0x01)
	{
		DBYTE nModel = g_pClientDE->ReadFromMessageByte(hRead);
		DBYTE nSkin = g_pClientDE->ReadFromMessageByte(hRead);
		CopyPathName(m_ModelName, GetIndexName(g_pModelIndices, nModel, s_nModelErrors));
		CopyPathName(m_SkinName, GetIndexName(g_pSkinIndices, nSkin, s_nSkinErrors));
		CreateModel(m_ModelName, m_SkinName);
		g_pClientDE->ReadFromMessageByte(hRead);
	}
	if(dwFlags & 0x04)
	{
		DVector vForce;
		g_pClientDE->ReadFromMessageVector(hRead, &vForce);
		g_pPhysicsLT->SetGlobalForce(vForce);
	}
	if(dwFlags & 0x80)
		m_pContainers->RemoveAll();
	if(dwFlags & 0x08)
		ReadNewContainers(hRead);
	if(dwFlags & 0x40)
		ReadOldContainers(hRead);
	if(dwFlags & 0x10)
	{
		m_fRunSpeed = g_pClientDE->ReadFromMessageFloat(hRead);
		m_fWalkSpeed = g_pClientDE->ReadFromMessageFloat(hRead);
		m_Unknown6c = g_pClientDE->ReadFromMessageFloat(hRead);
		m_fJumpSpeed = g_pClientDE->ReadFromMessageFloat(hRead);
		m_fAccelScale = m_Unknown7c = g_pClientDE->ReadFromMessageFloat(hRead);
		m_fAccel = g_pClientDE->ReadFromMessageFloat(hRead);
		m_fJumpScale = g_pClientDE->ReadFromMessageFloat(hRead);
		float fFriction = g_pClientDE->ReadFromMessageFloat(hRead);
		g_pPhysicsLT->SetFrictionCoefficient(m_hObject, fFriction);
	}
}


void MoveMgr::ReadPos(HMESSAGEREAD hRead)
{
	DVector vPos;

	ClearTarget();
	if(!g_pClientDE || !g_pPhysicsLT)
		return;

	m_nPosCode = g_pClientDE->ReadFromMessageByte(hRead);
	g_pClientDE->ReadFromMessageVector(hRead, &vPos);

	if(m_hObject)
	{
		DVector vNow, vMin, vMax;
		UpdateClientObject();
		SetStandDims(0);
		g_pPhysicsLT->MoveObject(m_hObject, &vPos, MOVEOBJECT_TELEPORT);
		g_pPhysicsLT->SetVelocity(m_hObject, &g_vZero);
		g_pPhysicsLT->SetAcceleration(m_hObject, &g_vZero);
		UpdateModel(true);
		g_pClientDE->GetObjectPos(m_hObject, &vNow);
		g_pPhysicsLT->GetObjectDims(m_hObject, &vMin, &vMax);
	}

	HLOCALOBJ hClient = g_pClientDE->GetClientObject();
	if(hClient)
		g_pClientDE->SetObjectPos(hClient, &vPos);

	if(m_hObject && hClient)
	{
		if(m_bPendingPos)
			SetPendingPos(vPos);
	}
	else
		SetPendingPos(vPos);
}


void MoveMgr::SetPendingPos(DVector vPos)
{
	m_bPendingPos = true;
	m_vPendingPos = vPos;
}


void MoveMgr::ApplyPendingPos()
{
	if(m_bPendingPos)
	{
		g_pPhysicsLT->MoveObject(m_hObject, &m_vPendingPos, MOVEOBJECT_TELEPORT);
		m_bPendingPos = false;
	}
}


void MoveMgr::ReadImpulse(HMESSAGEREAD hRead)
{
	if(!m_hObject)
		return;

	DVector vVel, vAdd;
	g_pClientDE->ReadFromMessageVector(hRead, &vAdd);
	g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
	VEC_ADD(vVel, vAdd, vVel);
	g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
	m_bOnGround = false;
}


void MoveMgr::ReadVelocity(HMESSAGEREAD hRead)
{
	if(!m_hObject)
		return;

	DVector vNew, vVel;
	g_pClientDE->ReadFromMessageVector(hRead, &vNew);
	g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
}


void MoveMgr::Unknownbde80()
{
}


DRESULT MoveMgr::OnObjectMove(HLOCALOBJ hObj, bool bTeleport, DVector *pNewPos)
{
	if(!m_hObject || !g_pClientDE)
		return DE_OK;

	HLOCALOBJ hClient = g_pClientDE->GetClientObject();
	if(!bTeleport && hObj != hClient && hObj != m_hObject)
	{
		// A solid world model pushes the player.
		if(g_pClientDE->GetObjectType(hObj) == OT_WORLDMODEL && (g_pClientDE->GetObjectFlags(hObj) & FLAG_SOLID))
			((CPhysicsLT*)g_pPhysicsLT)->MovePushObjects(hObj, *pNewPos, &m_hObject, 1);
	}
	return DE_OK;
}


DRESULT MoveMgr::OnObjectRotate(HLOCALOBJ hObj, bool bTeleport, DRotation *pNewRot)
{
	if(!m_hObject || !g_pClientDE)
		return DE_OK;

	HLOCALOBJ hClient = g_pClientDE->GetClientObject();
	if(!bTeleport && hObj != hClient && hObj != m_hObject)
	{
		if(g_pClientDE->GetObjectType(hObj) == OT_WORLDMODEL && (g_pClientDE->GetObjectFlags(hObj) & FLAG_SOLID))
			((CPhysicsLT*)g_pPhysicsLT)->RotatePushObjects(hObj, *pNewRot, &m_hObject, 1);
	}
	return DE_OK;
}


void MoveMgr::OnObjectRemove(HLOCALOBJ hObj)
{
	if(hObj == m_hObject)
		m_hObject = 0;
}


void MoveMgr::OnModelKey(HLOCALOBJ hObj, ArgList *pArgs)
{
	if(hObj == m_hObject)
	{
		volatile int nArgs = pArgs->argc;		// not used
	}
}


void MoveMgr::AddOffset(DVector *pOffset)
{
	if(m_bOffset == true)
	{
		VEC_ADD(m_vOffset, m_vOffset, *pOffset);
	}
	else
	{
		m_bOffset = true;
		VEC_COPY(m_vOffset, *pOffset);
	}
}


void MoveMgr::UpdateStepSounds()
{
	DVector vVel;

	g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
	if(VEC_MAG(vVel) < 180.0f)
	{
		m_bLeftStep = true;
		m_fStepTime = m_fTime;
		return;
	}

	float fInterval = 0.6f;
	if(m_bRun != true)
		fInterval = 0.33f;
	if(m_bDuck == true)
	{
		fInterval = 0.8f;
		if(m_bRun != true)
			fInterval = 0.6f;
	}

	if(m_bInLiquid == true)
	{
		int nSounds = GetWaterSounds(m_nLiquid);
		if(m_nDepth > 0 && m_nDepth <= 2)
		{
			if(!(m_fTime - m_fStepTime < fInterval))
			{
				char *pSound = g_WaterSounds[nSounds].m_Step[RandomInt(0, 99) >= 50];
				m_fStepTime = g_pClientDE->GetTime();
				SoundInfo sound;
				sound.PlayLocal(pSound, 1, 0);
			}
		}
		else if((m_nDepth >= 3 && m_nDepth <= 4) || m_bSwimming == true)
		{
			if(m_bOnGround && m_bSwimming != true)
			{
				float fTime = (m_bRun == true) ? 1.0f : 0.5f;
				if(!(m_fTime - m_fStepTime < fTime))
				{
					char *pSound = g_WaterSounds[nSounds].m_Wade[RandomInt(0, 99) >= 50];
					m_fStepTime = g_pClientDE->GetTime();
					SoundInfo sound;
					sound.PlayLocal(pSound, 1, 0);
				}
			}
			else
			{
				float fTime = (m_bRun == true) ? 1.8f : 1.25f;
				if(!(m_fTime - m_fStepTime < fTime))
				{
					char *pSound = g_WaterSounds[nSounds].m_Swim[RandomInt(0, 99) >= 50];
					m_fStepTime = g_pClientDE->GetTime();
					SoundInfo sound;
					sound.PlayLocal(pSound, 1, 0);
				}
			}
		}
	}
	else if(m_bOnGround && m_bRun != true)
	{
		char *pLeft = 0;
		char *pRight = 0;
		GetStepSounds(&pLeft, &pRight);
		if(!(m_fTime - m_fStepTime < fInterval))
		{
			if(m_bLeftStep == true)
			{
				m_bLeftStep = false;
				m_fStepTime = g_pClientDE->GetTime();
				SoundInfo sound;
				sound.PlayLocal(pRight, 1, 0);
			}
			else
			{
				m_bLeftStep = true;
				m_fStepTime = g_pClientDE->GetTime();
				SoundInfo sound;
				sound.PlayLocal(pLeft, 1, 0);
			}
		}
	}
}


// The surface is the first bit of the flags of the texture.
static inline int GetSurface(HPOLY hPoly)
{
	DDWORD dwFlags = 8;
	if(hPoly != (HPOLY)INVALID_HPOLY)
		g_pClientDE->GetPolyTextureFlags(hPoly, &dwFlags);

	int nSurface = 0;
	for(int i=0; i < 32; i++)
	{
		if(dwFlags & (1 << i))
		{
			nSurface = i;
			break;
		}
	}
	return nSurface;
}


void MoveMgr::GetStepSounds(char **ppLeft, char **ppRight)
{
	int nSurface = GetSurface(m_hGround);
	int nRandom = RandomInt(0, 100) >= 50;

	if(m_bDuck == true)
	{
		if(m_bRun == true)
		{
			*ppLeft = g_StepSounds[nSurface].m_Walk[0];
			*ppRight = g_StepSounds[nSurface].m_Walk[1];
		}
		else
		{
			*ppLeft = g_StepSounds[nSurface].m_Walk[2];
			*ppRight = g_StepSounds[nSurface].m_Walk[3];
		}
	}
	else if(m_bRun == true)
	{
		*ppLeft = g_StepSounds[nSurface].m_Run[nRandom];
		*ppRight = g_StepSounds[nSurface].m_Run[nRandom + 2];
	}
	else
	{
		*ppLeft = g_StepSounds[nSurface].m_Other[nRandom];
		*ppRight = g_StepSounds[nSurface].m_Other[nRandom + 2];
	}
}


char* MoveMgr::GetLandSound()
{
	int nSurface = GetSurface(m_hGround);
	int nRandom = RandomInt(0, 100) >= 50;
	return g_LandSounds[nSurface].m_Land[nRandom];
}


bool MoveMgr::StartDuck()
{
	g_pPhysicsLT->SetObjectDims(m_hObject, &g_vPlayerMin, &s_vDuckMax, 0);
	HLOCALOBJ hClient = g_pClientDE->GetClientObject();
	g_pPhysicsLT->SetObjectDims(hClient, &g_vPlayerMin, &s_vDuckMax, 0);
	g_EyeDrop.Start();
	return true;
}


bool MoveMgr::StopDuck()
{
	DVector vPos;

	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	if(g_pPhysicsLT->TestBoxInWorld(&vPos, &g_vPlayerMin, &g_vPlayerMax) == 0x40)
		return false;
	g_EyeDrop.Stop();
	return true;
}


void MoveMgr::UpdateDuck()
{
	m_bOldDuck = m_bDuck;
	if((m_dwFlags & CONTROL_DUCK) && !(m_dwOldFlags & CONTROL_DUCK) && !m_bDuck)
	{
		m_fDuckStart = m_fTime + 0.5f;
		m_bDuck = false;
		return;
	}
	if(!(m_dwFlags & CONTROL_DUCK) && (m_dwOldFlags & CONTROL_DUCK) && m_bDuck == true)
	{
		m_fDuckEnd = m_fTime + 0.5f;
		return;
	}

	if(m_dwFlags & CONTROL_DUCK)
	{
		if(g_EyeDrop.m_nState == EyeDrop::UP)
			m_bDuck = StartDuck();
	}
	else if(g_EyeDrop.m_nState == EyeDrop::DOWN)
		m_bDuck = !StopDuck();
}


void MoveMgr::SetTarget(DVector vPos)
{
	m_bTarget = true;
	m_vTarget = vPos;
}


void MoveMgr::ClearTarget()
{
	m_bTarget = false;
}


bool MoveMgr::IsBlocked()
{
	DVector vVel;

	g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
	float fSpeed = VEC_MAG(vVel);
	if(fSpeed > m_fTargetSpeed * 1.3f)
		return true;
	if(fSpeed < m_fTargetSpeed - m_fTargetSpeed * 0.3f)
		return true;
	return false;
}


void MoveMgr::SetTargetSpeed(float fSpeed)
{
	m_fTargetSpeed = fSpeed;
	m_fMaxTargetSpeed = fSpeed + fSpeed;
}


bool MoveMgr::IsAtTarget(float fDist, bool bMove)
{
	DVector vPos, vTarget, vWay;

	g_pClientDE->GetObjectPos(m_hObject, &vPos);
	vTarget = m_vTarget;
	VEC_SUB(vWay, vPos, vTarget);
	if(VEC_MAG(vWay) <= fDist)
	{
		if(bMove)
			g_pClientDE->SetObjectPos(m_hObject, &m_vTarget);
		return true;
	}
	return false;
}
