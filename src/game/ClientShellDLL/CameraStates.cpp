// CameraStates.cpp -- what moves the camera: the player, a death, a chase, a scene.
//
// cshell.dll 0x200a8280 to 0x200abc60. The names are ours.

#include "CameraStates.h"
#include "ClientShell.h"
#include "ContainerEffects.h"
#include "DisplayMgr.h"
#include "ExternalData.h"
#include "MouseLook.h"
#include "MoveMgr.h"
#include "NetClient.h"
#include "Print.h"
#include "Random.h"
#include "RayCast.h"
#include "Settings.h"
#include "ShellParts.h"
#include "TrigTable.h"

#define CHASE_DIST			128.0f
#define EYE_HEIGHT			34.0f
#define NUM_DEATH_PATHS		5

#define SWAY_FOV			0.122173049f		// 7 degrees
#define SWAY_ROLL			0.0628318489f
#define SWAY_RATE_X			1.16937065f
#define SWAY_RATE_Y			0.680678427f
#define SWAY_RATE_ROLL		0.994837701f

#define DEGREES(a)			((a) * MATH_PI * (1.0f/180.0f))


CameraState::CameraState()
{
	m_fShiftX = m_fShiftY = m_fShiftZ = 0.0f;
}


CameraState::~CameraState()
{
}


void CameraState::Start()
{
}


void CameraState::Update(float fTime, DVector *pPos, Rotation *pRot, float *pFovX, float *pFovY)
{
}


void CameraState::Stop()
{
}


void CameraState::ShowPlayer()
{
	g_pClientShell->HidePlayer(false);
}


void CameraState::HidePlayer()
{
	g_pClientShell->HidePlayer(true);
}


void CameraState::GetRotation(DRotation *pRot)
{
	g_pClientShell->GetCameraRotation(pRot);
}


void CameraState::GetPos(DVector *pPos)
{
	g_pClientShell->GetCameraPos(pPos);
}


void CameraState::LimitPitch(bool bLimit)
{
	SetPitchLimit(bLimit);
}


void CameraState::HideWeapon()
{
	if(g_pClientShell && g_pClientShell->m_pWeaponMgr)
		g_pClientShell->m_pWeaponMgr->Show(false);
}


void CameraState::ShowWeapon()
{
	if(g_pClientShell && g_pClientShell->m_pWeaponMgr)
		g_pClientShell->m_pWeaponMgr->Show(true);
}


void CameraState::HideHud()
{
	if(g_pClientShell && g_pClientShell->m_pHudMgr)
	{
		g_pClientShell->m_pHudMgr->SetOn(false);
		HideCrosshair();
	}
}


void CameraState::ShowHud()
{
	if(g_pClientShell && g_pClientShell->m_pHudMgr)
	{
		g_pClientShell->m_pHudMgr->SetOn(true);
		ShowCrosshair();
	}
}


void CameraState::SetShift(float x, float y, float z)
{
	m_fShiftX = x;
	m_fShiftY = y;
	m_fShiftZ = z;
}


void CameraState::GetShift(float *pX, float *pY, float *pZ)
{
	*pX = m_fShiftX;
	*pY = m_fShiftY;
	*pZ = m_fShiftZ;
}


void CameraState::Save(HMESSAGEWRITE hWrite)
{
	g_pClientDE->WriteToMessageVector(hWrite, (DVector*)&m_fShiftX);
}


void CameraState::Load(HMESSAGEREAD hRead)
{
	g_pClientDE->ReadFromMessageVector(hRead, (DVector*)&m_fShiftX);
}


ChaseCamera::ChaseCamera()
{
	m_hTarget = 0;
	m_nSide = 0;
	m_fSwayX = 1.0f;
	m_fSwayY = 1.0f;
	m_fSwayRoll = 0.0f;
	m_bSway = false;
}


ChaseCamera::~ChaseCamera()
{
}


void ChaseCamera::Start()
{
	HidePlayer();
	HideWeapon();
	ShowHud();
	LimitPitch(true);
	g_pClientDE->SetListener(DTRUE, 0, 0);
}


// The field of view of the settings, for the size of the screen.
static inline void GetDefaultView(float *pFovX, float *pFovY)
{
	DisplayMgr *pDisplay = g_pClientShell->m_pDisplay;
	DDWORD nWidth = pDisplay->m_nWidth;
	DDWORD nHeight = pDisplay->m_nHeight;
	float fFov = DEGREES(g_pSettings->m_Group2220[10].m_fValue);
	*pFovX = fFov;
	*pFovY = fFov * nHeight / nWidth;
}


void ChaseCamera::Update(float fTime, DVector *pPos, Rotation *pRot, float *pFovX, float *pFovY)
{
	if(IsCameraFrozen() == true)
		return;

	HLOCALOBJ hTarget = m_hTarget;
	if(!hTarget)
	{
		hTarget = g_pClientShell->GetMoveMgr()->m_hObject;
		if(!hTarget)
			return;
	}

	DVector vPos;
	float fYaw, fPitch;
	g_pClientDE->GetObjectPos(hTarget, &vPos);
	GetLookAngles(&fYaw, &fPitch);

	Rotation rRot;
	rRot.SetEuler(fYaw, fPitch, 0.0f);
	if(m_nSide == 1)
		rRot.RotateAroundAxis(&g_vUp, MATH_PI);
	else if(m_nSide == 3)
		rRot.RotateAroundAxis(&g_vUp, MATH_HALFPI);
	else if(m_nSide == 2)
		rRot.RotateAroundAxis(&g_vUp, MATH_PI + MATH_HALFPI);

	DVector vForward, vUp, vRight;
	rRot.GetVectors(&vForward, &vUp, &vRight);
	vForward *= -1.0f;

	DVector vEnd;
	VEC_ADDSCALED(vEnd, vPos, vForward, CHASE_DIST);

	RayHit hit;
	hit.CastTo(vPos, vEnd, 3, FilterOtherWorld, hTarget, 0x6003);

	float fDist = CHASE_DIST;
	if(hit.m_fFraction < 1.0f)
	{
		// The camera must not be nearer than the box of the target.
		DVector vMin, vMax;
		float fHit = hit.m_fFraction * CHASE_DIST - 24.0f;
		g_pPhysicsLT->GetObjectDims(hTarget, &vMin, &vMax);

		float fX = -vMin.x > vMax.x ? -vMin.x : vMax.x;
		float fZ = -vMin.z > vMax.z ? -vMin.z : vMax.z;

		DVector vTop, vWay;
		vTop.x = vPos.x + fX;
		vTop.y = vPos.y + vMin.y;
		vTop.z = vPos.z + fZ;
		VEC_MULSCALAR(vWay, vForward, hit.m_fFraction);

		float fDot = VEC_DOT(vWay, vPos);
		if(VEC_DOT(vPos, vTop) > fDot)
		{
			float fSize = fX > fZ ? fX : fZ;
			float fMin = fSize / fDot;
			if(fHit < fMin)
				fHit = fMin - 1.0f;
		}
		else
		{
			float fMin = (-vMin.y) / (vWay.y * vTop.y + vWay.z * vPos.z + vWay.x * vPos.x);
			if(fHit < fMin)
				fHit = fMin - 1.0f;
		}
		fDist = fHit;
	}

	vForward *= fDist;
	vPos += vForward;
	*pPos = vPos;

	if(g_pClientShell->IsInWater() == true)
	{
		float fRoll = Sway(0.0f, pFovX, pFovY);
		pRot->SetEuler(fYaw, fPitch, fRoll);
	}
	else
	{
		if(m_bSway == true)
			GetDefaultView(pFovX, pFovY);
		m_bSway = false;
		*pRot = rRot;
	}
}


void ChaseCamera::Stop()
{
}


void ChaseCamera::SetTarget(const HLOCALOBJ &hObject)
{
	m_hTarget = hObject;
}


void ChaseCamera::ClearTarget()
{
	m_hTarget = 0;
}


void ChaseCamera::NextSide()
{
	if(++m_nSide >= 4)
		m_nSide = 0;
}


float ChaseCamera::Sway(float fTime, float *pFovX, float *pFovY)
{
	m_bSway = true;
	GetDefaultView(pFovX, pFovY);

	float fFrameTime = g_pClientDE->GetFrameTime();
	*pFovX += (float)sin(m_fSwayX) * SWAY_FOV;
	*pFovY += (float)sin(m_fSwayY) * SWAY_FOV;

	float fRoll = m_fSwayRoll;
	m_fSwayX += fFrameTime * SWAY_RATE_X;
	m_fSwayY += fFrameTime * SWAY_RATE_Y;
	m_fSwayRoll += fFrameTime * SWAY_RATE_ROLL;
	return (float)sin(fRoll) * SWAY_ROLL;
}


void ChaseCamera::Save(HMESSAGEWRITE hWrite)
{
	CameraState::Save(hWrite);
	g_pClientDE->WriteToLoadSaveMessageObject(hWrite, m_hTarget);
	g_pClientDE->WriteToMessageByte(hWrite, m_nSide);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fSwayX);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fSwayY);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fSwayRoll);
	g_pClientDE->WriteToMessageByte(hWrite, m_bSway);
}


void ChaseCamera::Load(HMESSAGEREAD hRead)
{
	HLOCALOBJ hTarget;

	CameraState::Load(hRead);
	g_pClientDE->ReadFromLoadSaveMessageObject(hRead, &hTarget);
	m_hTarget = hTarget;
	m_nSide = g_pClientDE->ReadFromMessageByte(hRead);
	m_fSwayX = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fSwayY = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fSwayRoll = g_pClientDE->ReadFromMessageFloat(hRead);
	*(DBYTE*)&m_bSway = g_pClientDE->ReadFromMessageByte(hRead);
}


SceneCamera::SceneCamera()
{
	m_fFov = MATH_HALFPI;
}


SceneCamera::~SceneCamera()
{
}


void SceneCamera::Start()
{
	HidePlayer();
	HideWeapon();
	HideHud();
	LimitPitch(false);
}


void SceneCamera::Update(float fTime, DVector *pPos, Rotation *pRot, float *pFovX, float *pFovY)
{
	*pPos = m_vPos;
	*pRot = m_rRot;

	float fScale = m_fFov / *pFovX;
	*pFovX = m_fFov;
	*pFovY *= fScale;

	ClearAxisOffsets();
	g_pClientDE->SetListener(DFALSE, pPos, pRot);
}


void SceneCamera::Stop()
{
}


void SceneCamera::SetPos(DVector *pPos, Rotation *pRot)
{
	m_vPos = *pPos;
	m_rRot = *pRot;
}


void SceneCamera::SetFOV(float fFov)
{
	if(fFov < 0.0174532924f)
		m_fFov = 0.0174532924f;
	else if(fFov > 2.09439516f)
		m_fFov = 2.09439516f;
	else
		m_fFov = fFov;
}


void SceneCamera::Save(HMESSAGEWRITE hWrite)
{
	CameraState::Save(hWrite);
	g_pClientDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pClientDE->WriteToMessageRotation(hWrite, &m_rRot);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fFov);
}


void SceneCamera::Load(HMESSAGEREAD hRead)
{
	CameraState::Load(hRead);
	g_pClientDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pClientDE->ReadFromMessageRotation(hRead, &m_rRot);
	m_fFov = g_pClientDE->ReadFromMessageFloat(hRead);
}


static KeyFramePath s_DeathPaths[NUM_DEATH_PATHS];		// 0x201c4928


// 0x200a90b0
static void LoadDeathPaths()
{
	s_DeathPaths[0].Load("models/NodeKeyFrames/death1.nkf");
	s_DeathPaths[1].Load("models/NodeKeyFrames/death2.nkf");
	s_DeathPaths[2].Load("models/NodeKeyFrames/death3.nkf");
	s_DeathPaths[3].Load("models/NodeKeyFrames/death4.nkf");
	s_DeathPaths[4].Load("models/NodeKeyFrames/death5.nkf");
}


DeathCamera::DeathCamera()
{
	m_nPath = 0;
}


DeathCamera::~DeathCamera()
{
}


void DeathCamera::Start()
{
	m_bFirst = true;
	ShowPlayer();
	HideWeapon();
	ShowHud();
	LimitPitch(false);
	g_pClientDE->SetListener(DTRUE, 0, 0);
	m_nPath = RandomInt(0, NUM_DEATH_PATHS-1);
	s_DeathPaths[m_nPath].Start();
}


void DeathCamera::Update(float fTime, DVector *pPos, Rotation *pRot, float *pFovX, float *pFovY)
{
	HLOCALOBJ hPlayer = 0;
	g_pClientShell->GetPlayerObject(&hPlayer);

	Rotation rRot;
	DVector vPos;
	KeyFramePath *pPath = &s_DeathPaths[m_nPath];
	pPath->Update(fTime, &vPos, &rRot);

	vPos += m_vStart;
	vPos.y -= 46.0f;

	float fStartYaw = m_rStart.GetYaw();
	g_pClientDE->RotateAroundAxis(&rRot, &g_vUp, fStartYaw);

	bool bPlaying = pPath->m_bPlaying;
	if(bPlaying == true)
	{
		// The first half second goes from the last view to the path.
		float fPart = g_pClientDE->GetTime() - m_fStartTime;
		if(fPart < 0.5f)
		{
			vPos.x = (vPos.x - m_vStart.x) * fPart + m_vStart.x;
			vPos.y = (vPos.y - m_vStart.y) * fPart + m_vStart.y;
			vPos.z = (vPos.z - m_vStart.z) * fPart + m_vStart.z;

			Rotation rNew;
			g_pClientDE->InterpolateRotation(&rNew, &m_rStart, &rRot, fPart + fPart);
			rRot = rNew;
		}
	}

	DVector vPlayer, vDir;
	g_pClientDE->GetObjectPos(hPlayer, &vPlayer);
	RayHit hit;
	VEC_SUB(vDir, vPos, vPlayer);
	float fDist = VEC_MAG(vDir);
	vDir *= 1.0f / fDist;
	hit.Cast(vPlayer, vDir, fDist + 12.0f, 6, FilterObject, 0, hPlayer != 0);

	if(hit.m_fFraction < 1.0f)
	{
		float fHit = hit.m_fFraction * fDist - 12.0f;
		vDir *= fHit;
		VEC_ADD(*pPos, vPlayer, vDir);
	}
	else
		*pPos = vPos;

	*pRot = rRot;

	if(!bPlaying)
	{
		float fYaw, fPitch;

		if(m_bFirst == true)
		{
			SetLookAngles(0.0f, 0.0f);
			m_bFirst = false;
			g_pClientShell->m_nPlayerState = 2;
			g_pClientShell->OnDeathCameraEnd();
		}
		GetLookAngles(&fYaw, &fPitch);
		g_pClientDE->RotateAroundAxis(pRot, &g_vUnitX, fPitch);
		g_pClientDE->RotateAroundAxis(pRot, &g_vAxisY, fYaw);
	}

	if(g_pClientShell->IsInWater() == true)
	{
		float fYaw, fPitch;
		pRot->GetYawPitch(&fYaw, &fPitch);
		float fRoll = Sway(0.0f, pFovX, pFovY);
		pRot->SetEuler(fYaw, fPitch, fRoll);
	}
	else
	{
		if(m_bSway == true)
			GetDefaultView(pFovX, pFovY);
		m_bSway = false;
	}
}


void DeathCamera::Stop()
{
}


void DeathCamera::Begin(int p1)
{
	m_fStartTime = g_pClientDE->GetTime();
	GetRotation(&m_rStart);
	GetPos(&m_vStart);
}


float DeathCamera::Sway(float fTime, float *pFovX, float *pFovY)
{
	m_bSway = true;
	GetDefaultView(pFovX, pFovY);

	float fFrameTime = g_pClientDE->GetFrameTime();
	*pFovX += (float)sin(m_fSwayX) * SWAY_FOV;
	*pFovY += (float)sin(m_fSwayY) * SWAY_FOV;

	float fRoll = m_fSwayRoll;
	m_fSwayX += fFrameTime * SWAY_RATE_X;
	m_fSwayY += fFrameTime * SWAY_RATE_Y;
	m_fSwayRoll += fFrameTime * SWAY_RATE_ROLL;
	return (float)sin(fRoll) * SWAY_ROLL;
}


void DeathCamera::Save(HMESSAGEWRITE hWrite)
{
	CameraState::Save(hWrite);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fStartTime);
	g_pClientDE->WriteToMessageRotation(hWrite, &m_rStart);
	g_pClientDE->WriteToMessageVector(hWrite, &m_vStart);
	g_pClientDE->WriteToMessageByte(hWrite, m_bFirst);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fSwayX);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fSwayY);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fSwayRoll);
	g_pClientDE->WriteToMessageByte(hWrite, m_bSway);
	for(int i=0; i < NUM_DEATH_PATHS; i++)
		s_DeathPaths[i].Save(hWrite);
}


void DeathCamera::Load(HMESSAGEREAD hRead)
{
	CameraState::Load(hRead);
	m_fStartTime = g_pClientDE->ReadFromMessageFloat(hRead);
	g_pClientDE->ReadFromMessageRotation(hRead, &m_rStart);
	g_pClientDE->ReadFromMessageVector(hRead, &m_vStart);
	*(DBYTE*)&m_bFirst = g_pClientDE->ReadFromMessageByte(hRead);
	m_fSwayX = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fSwayY = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fSwayRoll = g_pClientDE->ReadFromMessageFloat(hRead);
	*(DBYTE*)&m_bSway = g_pClientDE->ReadFromMessageByte(hRead);
	for(int i=0; i < NUM_DEATH_PATHS; i++)
		s_DeathPaths[i].Load(hRead);
}


PlayerCamera::PlayerCamera()
{
	float fSpeed;

	m_Unknown6c = 1;
	m_bBob = false;
	g_ExternalData.GetFloat("Player", "ElderRunVel", &fSpeed);
	float fSize = (float)g_TrigTable.m_nSize;
	m_Bob.Init(6.0f, fSize * 2.5f, 6.0f, fSize * 1.25f, 0.125f, 0.9f, 0.125f, 0.9f, 0.0f, fSpeed * 0.75f);
}


PlayerCamera::~PlayerCamera()
{
}


void PlayerCamera::Start()
{
	m_fStepFrom = 0.0f;
	m_fStepSize = 0.0f;
	m_fStepStart = 0.0f;
	m_fStepTime = 0.0f;
	m_bStep = false;
	m_Unknown24.x = m_Unknown24.y = m_Unknown24.z = 0.0f;
	m_vLast.x = m_vLast.y = m_vLast.z = 0.0f;

	ShowPlayer();
	ShowWeapon();
	ShowHud();
	LimitPitch(true);

	m_bRollRight = false;
	m_bRollLeft = false;
	m_fRollStart = 0.0f;
	m_fRollStop = 0.0f;
	m_fRoll = 0.0f;
	m_bMouseRight = false;
	m_bMouseLeft = false;
	m_Unknown50 = 0.0f;
	m_Unknown54 = 0.0f;
	memset(m_fMouse, 0, sizeof(m_fMouse));
	m_fSwayRoll = 0.0f;
	m_fSwayX = 1.0f;
	m_fSwayY = 1.0f;
	m_bSway = false;
	m_Unknown6c = 1;
	m_bBob = false;
	ClearAxisOffsets();
	g_pClientDE->SetListener(DTRUE, 0, 0);
}


void PlayerCamera::GetEyePos(DVector *pPos, Rotation *pRot, bool bBob)
{
	g_pClientDE->GetObjectPos(g_pClientShell->GetMoveMgr()->m_hObject, pPos);
	pPos->y += EYE_HEIGHT;
	pRot->m_Vec.x = pRot->m_Vec.y = pRot->m_Vec.z = 0.0f;
	pRot->m_Spin = 1.0f;

	if(bBob == true)
	{
		DVector vBob = m_Bob.m_vOffset;
		*pPos += vBob;
	}
}


#define BOB_TIME	0.25f

void PlayerCamera::Update(float fTime, DVector *pPos, Rotation *pRot, float *pFovX, float *pFovY)
{
	g_pClientShell->HidePlayer(false);
	if(IsCameraFrozen() == true)
		return;

	HLOCALOBJ hPlayer = g_pClientShell->GetMoveMgr()->m_hObject;

	bool bBob = false;
	if(!g_pClientShell->IsNoClip() && !g_pClientShell->IsSpectator() &&
		(DBYTE)(int)g_pSettings->m_Group0a2c[3].m_fValue == 1 &&
		(!g_pClientShell->GetMoveMgr()->IsInLiquid() || g_pClientShell->GetMoveMgr()->m_nDepth < 3))
		bBob = true;

	float fNow = g_pClientDE->GetTime();
	DVector vVel;
	g_pPhysicsLT->GetVelocity(hPlayer, &vVel);
	m_Bob.Update(fTime, pRot, VEC_MAG(vVel));

	DVector vPos;
	Rotation rUnused;
	GetEyePos(&vPos, &rUnused, bBob);

	if(bBob == true)
	{
		if(!m_bBob)
		{
			if(!(m_fBobTime > fNow))
				m_fBobTime = fNow + BOB_TIME;
			else
				m_fBobTime = BOB_TIME - (m_fBobTime - fNow);
		}
		m_bBob = true;
	}
	else
	{
		if(m_bBob == true)
		{
			if(!(m_fBobTime > fNow))
				m_fBobTime = fNow + BOB_TIME;
			else
				m_fBobTime = BOB_TIME - (m_fBobTime - fNow);
		}
		m_bBob = false;
	}

	if(m_fBobTime > fNow)
	{
		DVector vOther;
		Rotation rOther;
		float fPart = 1.0f - (m_fBobTime - fNow) * (1.0f/BOB_TIME);
		GetEyePos(&vOther, &rOther, m_bBob == false);
		vPos.x = (vPos.x - vOther.x) * fPart + vOther.x;
		vPos.y = (vPos.y - vOther.y) * fPart + vOther.y;
		vPos.z = (vPos.z - vOther.z) * fPart + vOther.z;
	}

	DVector vDrop;
	g_EyeDrop.Update(fTime, &vDrop);
	vPos += vDrop;
	DVector vEye = vPos;

	// The engine moved the player up a stair: the camera follows with a delay.
	if(g_pClientDE->GetObjectUserFlags(hPlayer) & 1)
	{
		m_fStepFrom = m_vLast.y;
		m_fStepSize = vEye.y - m_vLast.y;
		m_fStepStart = g_pClientDE->GetTime();
		m_bStep = true;
		m_fStepTime = m_fStepSize * 0.00562500022f;
	}

	if(m_bStep)
	{
		float fStep = g_pClientDE->GetTime() - m_fStepStart;
		if(fStep > m_fStepTime)
			m_bStep = false;
		else if(m_fStepTime > 0.0f)
			vEye.y = fStep / m_fStepTime * m_fStepSize + m_fStepFrom;
	}

	*pPos = vEye;
	m_vLast = vPos;

	float fYaw, fPitch;
	GetLookAngles(&fYaw, &fPitch);
	m_fRoll = GetRoll(m_fRoll, pFovX, pFovY);
	g_pClientShell->m_pWeaponMgr->m_Zoom.Update(fTime, pFovX, pFovY);

	Rotation rRot;
	fYaw += m_fShiftX;
	fPitch += m_fShiftY;
	float fRoll = m_fRoll + m_fShiftZ;
	rRot.SetEuler(fYaw, fPitch, fRoll);
	SetViewRotation(rRot);

	fYaw += DEGREES(g_pClientShell->m_pWeaponMgr->m_vRecoil.y);
	fPitch += DEGREES(g_pClientShell->m_pWeaponMgr->m_vRecoil.x);
	fRoll += DEGREES(g_pClientShell->m_pWeaponMgr->m_vRecoil.z);
	pRot->SetEuler(fYaw, fPitch, fRoll);
}


void PlayerCamera::Stop()
{
}


// The keys to the left and to the right roll the camera.
float PlayerCamera::GetRoll(float fRoll, float *pFovX, float *pFovY)
{
	DDWORD dwFlags = g_pClientShell->GetControlFlags();
	MoveMgr *pMoveMgr = g_pClientShell->GetMoveMgr();
	if(!pMoveMgr)
		return 0.0f;

	if(pMoveMgr->m_bSpectator)
		return GetSpectatorRoll(fRoll);

	if(g_pClientShell->IsInWater() == true && !pMoveMgr->m_bNoClip)
		return Sway(fRoll, pFovX, pFovY);

	if(m_bSway == true)
		GetDefaultView(pFovX, pFovY);
	m_bSway = false;

	float fRate = 0.523598790f;
	float fMax = 0.0279999990f;
	bool bLeft = (dwFlags & CONTROL_STRAFELEFT) != 0;
	bool bRight = (dwFlags & CONTROL_STRAFERIGHT) != 0;
	if(!(dwFlags & CONTROL_RUN))
	{
		fRate = 0.785398185f;
		fMax = 0.0350000001f;
	}

	bool bNewLeft = bLeft;
	bool bNewRight = bRight;
	if(!bNewLeft && !bNewRight)
	{
		if(m_bRollRight == true || m_bRollLeft == true)
			m_fRollStop = g_pClientDE->GetTime();
		if(fRoll == 0.0f)
			return 0.0f;

		float fPart = g_pClientDE->GetTime() - m_fRollStop;
		if(fPart > 1.0f)
			fPart = 1.0f;
		fPart = (1.0f - fPart) * MATH_HALFPI;
		if(fRoll < 0.0f)
		{
			fRoll += (float)cos(fPart) * fRate * g_pClientDE->GetFrameTime();
			if(!(fRoll < 0.0f))
				fRoll = 0.0f;
		}
		else
		{
			fRoll -= (float)cos(fPart) * fRate * g_pClientDE->GetFrameTime();
			if(!(fRoll > 0.0f))
				fRoll = 0.0f;
		}
	}
	else
	{
		if((bNewLeft == true && !m_bRollRight) || (bNewRight == true && !m_bRollLeft))
			m_fRollStart = g_pClientDE->GetTime();

		float fSpeed = 0.0f;
		float fPart = (1.0f - (g_pClientDE->GetTime() - m_fRollStart) * 0.5f) * MATH_HALFPI;
		if(fPart < 0.0f)
			fPart = 0.0f;
		else if(fPart > MATH_HALFPI)
			fPart = MATH_HALFPI;

		// The last key is the one that counts.
		if(bNewLeft == true && bNewRight == true)
		{
			if(m_bRollRight == true)
				bNewLeft = false;
			else if(m_bRollLeft == true)
				bNewRight = false;
		}
		if(bNewLeft == true)
			fSpeed = (float)cos(fPart) * fRate;
		if(bNewRight == true)
			fSpeed = (float)cos(fPart) * fRate * -1.0f;

		fRoll += g_pClientDE->GetFrameTime() * fSpeed;
		if(fRoll < -fMax)
			fRoll = -fMax;
		if(fRoll > fMax)
			fRoll = fMax;
	}

	m_bRollLeft = bNewRight;
	m_bRollRight = bNewLeft;
	return fRoll;
}


// The movement of the mouse rolls the camera.
float PlayerCamera::GetSpectatorRoll(float fRoll)
{
	DDWORD dwFlags = g_pClientShell->GetControlFlags();
	float fMouse = GetAxisOffset(0);
	float fPart = fMouse;
	int i;

	for(i=0; i < NUM_MOUSE_MOVES; i++)
		fPart += m_fMouse[i];
	fPart *= 1.0f/(NUM_MOUSE_MOVES+1);

	bool bRight = false;
	bool bLeft = false;
	if(fPart < 0.0f)
		bLeft = true;
	else if(fPart > 0.0f)
		bRight = true;

	float fRate = 0.523598790f;
	float fMax = 0.0279999990f;
	if(!(dwFlags & CONTROL_RUN))
	{
		fRate = 0.785398185f;
		fMax = 0.349999994f;
	}

	if(!bLeft && !bRight)
	{
		if(m_bMouseRight == true || m_bMouseLeft == true)
			m_fRollStop = g_pClientDE->GetTime();
		if(fRoll == 0.0f)
			return 0.0f;

		if(fRoll < 0.0f)
		{
			fRoll += (float)cos(fPart) * fRate * g_pClientDE->GetFrameTime();
			if(!(fRoll < 0.0f))
				fRoll = 0.0f;
		}
		else
		{
			fRoll -= (float)cos(fPart) * fRate * g_pClientDE->GetFrameTime();
			if(!(fRoll > 0.0f))
				fRoll = 0.0f;
		}
	}
	else
	{
		if((bLeft == true && !m_bMouseRight) || (bRight == true && !m_bMouseLeft))
			m_fRollStart = g_pClientDE->GetTime();

		float fSpeed = 0.0f;
		if(fPart < 0.0f)
			fPart = 0.0f;
		else if(fPart > MATH_HALFPI)
			fPart = MATH_HALFPI;

		if(bLeft == true && bRight == true)
		{
			if(m_bMouseRight == true)
				bLeft = false;
			else if(m_bMouseLeft == true)
				bRight = false;
		}
		if(bLeft == true)
			fSpeed = (float)cos(fPart) * fRate;
		if(bRight == true)
			fSpeed = (float)cos(fPart) * fRate * -1.0f;

		fRoll += g_pClientDE->GetFrameTime() * fSpeed;
		if(fRoll < -fMax)
			fRoll = -fMax;
		if(fRoll > fMax)
			fRoll = fMax;
	}

	m_bMouseLeft = bRight;
	m_bMouseRight = bLeft;
	for(i=NUM_MOUSE_MOVES-1; i > 0; i--)
		m_fMouse[i-1] = m_fMouse[i];
	m_fMouse[0] = fMouse;
	return fRoll;
}


float PlayerCamera::Sway(float fTime, float *pFovX, float *pFovY)
{
	m_bSway = true;

	float fFrameTime = g_pClientDE->GetFrameTime();
	*pFovX += (float)sin(m_fSwayX) * SWAY_FOV;
	*pFovY += (float)sin(m_fSwayY) * SWAY_FOV;

	float fRoll = m_fSwayRoll;
	m_fSwayX += fFrameTime * SWAY_RATE_X;
	m_fSwayY += fFrameTime * SWAY_RATE_Y;
	m_fSwayRoll += fFrameTime * SWAY_RATE_ROLL;
	return (float)sin(fRoll) * SWAY_ROLL;
}


void PlayerCamera::Save(HMESSAGEWRITE hWrite)
{
	CameraState::Save(hWrite);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fStepFrom);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fStepSize);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fStepStart);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fStepTime);
	g_pClientDE->WriteToMessageByte(hWrite, m_bStep);
	g_pClientDE->WriteToMessageVector(hWrite, &m_Unknown24);
	g_pClientDE->WriteToMessageVector(hWrite, &m_vLast);
	g_pClientDE->WriteToMessageByte(hWrite, m_bRollRight);
	g_pClientDE->WriteToMessageByte(hWrite, m_bRollLeft);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fRollStart);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fRollStop);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fRoll);
	g_pClientDE->WriteToMessageByte(hWrite, m_bMouseRight);
	g_pClientDE->WriteToMessageByte(hWrite, m_bMouseLeft);
	g_pClientDE->WriteToMessageFloat(hWrite, m_Unknown50);
	g_pClientDE->WriteToMessageFloat(hWrite, m_Unknown54);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fMouse[0]);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fMouse[1]);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fMouse[2]);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fMouse[3]);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fMouse[4]);
	g_pClientDE->WriteToMessageByte(hWrite, m_Unknown6c);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fBobTime);
	g_pClientDE->WriteToMessageByte(hWrite, m_bBob);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fSwayX);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fSwayY);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fSwayRoll);
	g_pClientDE->WriteToMessageByte(hWrite, m_bSway);
	g_EyeDrop.Save(hWrite);
}


void PlayerCamera::Load(HMESSAGEREAD hRead)
{
	CameraState::Load(hRead);
	m_fStepFrom = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fStepSize = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fStepStart = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fStepTime = g_pClientDE->ReadFromMessageFloat(hRead);
	*(DBYTE*)&m_bStep = g_pClientDE->ReadFromMessageByte(hRead);
	g_pClientDE->ReadFromMessageVector(hRead, &m_Unknown24);
	g_pClientDE->ReadFromMessageVector(hRead, &m_vLast);
	*(DBYTE*)&m_bRollRight = g_pClientDE->ReadFromMessageByte(hRead);
	*(DBYTE*)&m_bRollLeft = g_pClientDE->ReadFromMessageByte(hRead);
	m_fRollStart = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fRollStop = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fRoll = g_pClientDE->ReadFromMessageFloat(hRead);
	*(DBYTE*)&m_bMouseRight = g_pClientDE->ReadFromMessageByte(hRead);
	*(DBYTE*)&m_bMouseLeft = g_pClientDE->ReadFromMessageByte(hRead);
	m_Unknown50 = g_pClientDE->ReadFromMessageFloat(hRead);
	m_Unknown54 = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fMouse[0] = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fMouse[1] = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fMouse[2] = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fMouse[3] = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fMouse[4] = g_pClientDE->ReadFromMessageFloat(hRead);
	m_Unknown6c = g_pClientDE->ReadFromMessageByte(hRead);
	m_fBobTime = g_pClientDE->ReadFromMessageFloat(hRead);
	*(DBYTE*)&m_bBob = g_pClientDE->ReadFromMessageByte(hRead);
	m_fSwayX = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fSwayY = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fSwayRoll = g_pClientDE->ReadFromMessageFloat(hRead);
	*(DBYTE*)&m_bSway = g_pClientDE->ReadFromMessageByte(hRead);
	g_EyeDrop.Load(hRead);
}


// The active state, and what it gave in the last frame.
static DVector		s_vPos;					// 0x201c49c8
static Rotation		s_rRot;					// 0x201c49b8
static float		s_fFovX;				// 0x201c49b4
static float		s_fFovY;				// 0x201c49b0
static Rotation		s_rView;				// 0x201c49a0
static bool			s_bNewView;				// 0x201c49d4
static CameraState	*s_pPlayerCamera;		// 0x201c49d8
static SceneCamera	*s_pSceneCamera;		// 0x201c49dc
static ChaseCamera	*s_pChaseCamera;		// 0x201c49e0
static DeathCamera	*s_pDeathCamera;		// 0x201c49e4
static CameraState	*s_pState;				// 0x201c49e8
static bool			s_bInit;				// 0x201c49f0
static int			s_nState;				// 0x201c49f4
static int			s_nOldState;			// 0x201c49f8
static bool			s_bFrozen;				// 0x201c49fc

static float		s_fShiftX;				// 0x201c4a00
static float		s_fShiftY;				// 0x201c4a04
static float		s_fShiftZ;				// 0x201c4a08
static float		s_fShakeTime;			// 0x201c4a0c
static bool			s_bShake;				// 0x201c4a10
static float		s_fShakeSize;			// 0x201c4a14


void InitCamera()
{
	s_pPlayerCamera = new PlayerCamera;
	s_pSceneCamera = new SceneCamera;
	s_pChaseCamera = new ChaseCamera;
	s_pDeathCamera = new DeathCamera;
	s_bInit = true;
	SetCameraState(CAMERA_PLAYER);
	s_bFrozen = false;
	LoadDeathPaths();
}


void UpdateCameraState(DVector *pPos, Rotation *pRot, float *pFovX, float *pFovY)
{
	if(s_pState && s_bInit)
	{
		float fTime = g_pClientDE->GetFrameTime();
		if(fTime > 0.2f)
			fTime = 0.2f;

		UpdateCameraShift(fTime);
		s_bNewView = false;
		s_pState->Update(fTime, pPos, pRot, pFovX, pFovY);
		s_vPos = *pPos;
		s_rRot = *pRot;
		s_fFovX = *pFovX;
		s_fFovY = *pFovY;
		if(!s_bNewView)
			SetViewRotation(*pRot);
	}
}


void TermCamera()
{
	if(s_pPlayerCamera)
	{
		delete s_pPlayerCamera;
		s_pPlayerCamera = 0;
	}
	if(s_pSceneCamera)
	{
		delete s_pSceneCamera;
		s_pSceneCamera = 0;
	}
	if(s_pChaseCamera)
	{
		delete s_pChaseCamera;
		s_pChaseCamera = 0;
	}
	if(s_pDeathCamera)
	{
		delete s_pDeathCamera;
		s_pDeathCamera = 0;
	}
	s_pState = 0;
	s_bInit = false;
}


void GetCameraStatePos(DVector *pPos)
{
	*pPos = s_vPos;
}


void GetCameraStateRotation(Rotation *pRot)
{
	*pRot = s_rRot;
}


void GetViewRotation(Rotation *pRot)
{
	*pRot = s_rView;
}


void SetViewRotation(Rotation rRot)
{
	s_rView = rRot;
	s_bNewView = true;
}


void GetCameraStateFOV(float *pFovX, float *pFovY)
{
	*pFovX = s_fFovX;
	*pFovY = s_fFovY;
}


int IsPlayerCamera()
{
	return s_pState == s_pPlayerCamera;
}


void StartPlayerCamera()
{
	if(s_pPlayerCamera)
		SetCameraState(CAMERA_PLAYER);
}


void StartSceneCamera()
{
	if(!s_pSceneCamera)
		return;

	if(g_pClientShell)
	{
		g_pClientShell->m_bReadyToDraw = true;
		g_pClientShell->StartSavePicture();
	}

	if(s_nState != CAMERA_SCENE)
	{
		s_nOldState = s_nState;
		SetCameraState(CAMERA_SCENE);

		PlayerView *pView = g_NetClient.m_Views.Find(g_NetClient.m_nID);
		if(pView)
			pView->PlayAnim(g_pClientDE->GetAnimIndex(pView->m_hTorso, "Stand"), true, true, false);
	}
}


void SetSceneCamera(DVector *pPos, Rotation *pRot)
{
	if(s_pSceneCamera)
		s_pSceneCamera->SetPos(pPos, pRot);
}


void SetSceneFOV(float fFov)
{
	if(s_pSceneCamera)
		s_pSceneCamera->SetFOV(fFov);
}


void StopSceneCamera()
{
	if(s_nState == CAMERA_SCENE && s_nOldState != CAMERA_NONE)
		SetCameraState(s_nOldState);
}


bool ToggleChaseCamera(int nSide)
{
	if(!s_pChaseCamera)
		return true;

	if(nSide < 4)
	{
		s_pChaseCamera->m_nSide = nSide;
		if(s_pState == s_pPlayerCamera)
		{
			s_pChaseCamera->ClearTarget();
			SetCameraState(CAMERA_CHASE);
		}
	}
	else
	{
		s_pChaseCamera->m_nSide = 0;
		if(s_pState == s_pChaseCamera)
			SetCameraState(CAMERA_PLAYER);
	}
	return s_nState == CAMERA_PLAYER;
}


void ReadChaseCamera(HMESSAGEREAD hRead)
{
	if(!s_pChaseCamera)
		return;

	DVector vPos;
	HLOCALOBJ hTarget = g_pClientDE->ReadFromMessageObject(hRead);
	g_pClientDE->ReadFromMessageCompPosition(hRead, &vPos);
	int nSide = g_pClientDE->ReadFromMessageByte(hRead);

	if(!hTarget)
	{
		ConsolePrintf("Got NULL camera target.");
		g_pClientDE->EndMessage(g_pClientDE->StartMessage(0x3c));
	}
	s_pChaseCamera->SetTarget(hTarget);
	SetCameraState(CAMERA_CHASE);
	s_pChaseCamera->m_nSide = nSide;
}


void StartDeathCamera(int p1)
{
	if(s_pDeathCamera)
	{
		s_pDeathCamera->Begin(p1);
		SetCameraState(CAMERA_DEATH);
	}
}


void SetStateShift(float x, float y, float z)
{
	if(s_pState && s_bInit)
		s_pState->SetShift(x, y, z);
}


void GetStateShift(float *pX, float *pY, float *pZ)
{
	if(s_pState && s_bInit)
		s_pState->GetShift(pX, pY, pZ);
}


void ResetCameraShift()
{
	s_fShiftX = 0.0f;
	s_fShiftY = 0.0f;
	s_fShiftZ = 0.0f;
	s_fShakeTime = 0.0f;
	s_bShake = false;
	s_fShakeSize = 0.0f;
}


void UpdateCameraShift(float fTime)
{
	if(!s_bInit)
		return;

	float fSize = 0.0f;
	s_fShakeTime += fTime;
	if(s_bShake == true)
	{
		fSize = s_fShakeSize;
		s_fShakeSize -= fTime * 0.4f;
		if(s_fShakeSize < 0.0f)
		{
			s_fShakeSize = 0.0f;
			s_bShake = false;
		}
		else if(!(s_fShakeSize > 0.0f))
			s_bShake = false;
	}

	s_pState->SetShift((float)sin(s_fShakeTime * 63.6071968f) * fSize * 0.0327249244f + s_fShiftX,
						(float)sin(s_fShakeTime * 44.7576447f) * fSize * 0.0392699093f + s_fShiftY,
						(float)sin(s_fShakeTime * 25.9080887f) * fSize * 0.0196349546f + s_fShiftZ);
}


void ShakeCamera(DVector *pPos, float fSize)
{
	if(!s_bInit)
		return;

	DVector vPos, vDist;
	GetCameraStatePos(&vPos);
	VEC_SUB(vDist, *pPos, vPos);

	float fDist = VEC_MAGSQR(vDist);
	if(fDist > 0.00001)
		fDist = (float)sqrt(fDist);
	else
		fDist = 0.0f;

	fSize = (fSize - fDist * (1.0f/1024.0f)) * 0.5f;
	if(fSize < s_fShakeSize)
		fSize = s_fShakeSize;
	if(fSize > 0.0f)
	{
		s_bShake = true;
		s_fShakeSize = fSize;
	}
}


void SetCameraShift(float x, float y, float z)
{
	s_fShiftX = x;
	s_fShiftY = y;
	s_fShiftZ = z;
}


void SaveCamera(HMESSAGEWRITE hWrite)
{
	g_pClientDE->WriteToMessageByte(hWrite, s_nState);
	g_pClientDE->WriteToMessageByte(hWrite, s_nOldState);
	g_pClientDE->WriteToMessageVector(hWrite, &s_vPos);
	g_pClientDE->WriteToMessageRotation(hWrite, &s_rRot);
	g_pClientDE->WriteToMessageFloat(hWrite, s_fFovX);
	g_pClientDE->WriteToMessageFloat(hWrite, s_fFovY);
	g_pClientDE->WriteToMessageByte(hWrite, s_bInit);
	g_pClientDE->WriteToMessageFloat(hWrite, s_fShakeTime);
	g_pClientDE->WriteToMessageFloat(hWrite, s_fShiftX);
	g_pClientDE->WriteToMessageFloat(hWrite, s_fShiftY);
	g_pClientDE->WriteToMessageFloat(hWrite, s_fShiftZ);
	g_pClientDE->WriteToMessageByte(hWrite, s_bShake);
	g_pClientDE->WriteToMessageFloat(hWrite, s_fShakeSize);
	SaveCameraState(hWrite, s_pPlayerCamera);
	SaveCameraState(hWrite, s_pDeathCamera);
	SaveCameraState(hWrite, s_pChaseCamera);
	SaveCameraState(hWrite, s_pSceneCamera);
}


void LoadCamera(HMESSAGEREAD hRead)
{
	s_nState = g_pClientDE->ReadFromMessageByte(hRead);
	SetCameraState(s_nState);
	s_nOldState = g_pClientDE->ReadFromMessageByte(hRead);
	g_pClientDE->ReadFromMessageVector(hRead, &s_vPos);
	g_pClientDE->ReadFromMessageRotation(hRead, &s_rRot);
	s_fFovX = g_pClientDE->ReadFromMessageFloat(hRead);
	s_fFovY = g_pClientDE->ReadFromMessageFloat(hRead);
	*(DBYTE*)&s_bInit = g_pClientDE->ReadFromMessageByte(hRead);
	s_fShakeTime = g_pClientDE->ReadFromMessageFloat(hRead);
	s_fShiftX = g_pClientDE->ReadFromMessageFloat(hRead);
	s_fShiftY = g_pClientDE->ReadFromMessageFloat(hRead);
	s_fShiftZ = g_pClientDE->ReadFromMessageFloat(hRead);
	*(DBYTE*)&s_bShake = g_pClientDE->ReadFromMessageByte(hRead);
	s_fShakeSize = g_pClientDE->ReadFromMessageFloat(hRead);
	LoadCameraState(hRead, s_pPlayerCamera);
	LoadCameraState(hRead, s_pDeathCamera);
	LoadCameraState(hRead, s_pChaseCamera);
	LoadCameraState(hRead, s_pSceneCamera);
}


void SetCameraState(int nState)
{
	if(!s_bInit)
		return;

	CameraState *pState = 0;
	switch(nState)
	{
		case CAMERA_PLAYER:
			pState = s_pPlayerCamera;
			break;

		case CAMERA_SCENE:
			pState = s_pSceneCamera;
			break;

		case CAMERA_CHASE:
			pState = s_pChaseCamera;
			break;

		case CAMERA_DEATH:
			pState = s_pDeathCamera;
			break;
	}

	if(pState != s_pState && s_pState)
		s_pState->Stop();
	s_nState = nState;
	s_pState = pState;
	if(pState)
		pState->Start();
}


void SaveCameraState(HMESSAGEWRITE hWrite, CameraState *pState)
{
	if(pState)
	{
		g_pClientDE->WriteToMessageByte(hWrite, 1);
		pState->Save(hWrite);
	}
	else
		g_pClientDE->WriteToMessageByte(hWrite, 0);
}


void LoadCameraState(HMESSAGEREAD hRead, CameraState *pState)
{
	if(g_pClientDE->ReadFromMessageByte(hRead))
		pState->Load(hRead);
}


void FreezeCamera()
{
	s_bFrozen = true;
}


void UnfreezeCamera()
{
	s_bFrozen = false;
}


bool IsCameraFrozen()
{
	return s_bFrozen;
}


KeyFrame::KeyFrame()
{
	m_vPos.x = m_vPos.y = m_vPos.z = 0.0f;
	m_fTime = 0.0f;
}


void KeyFrame::Save(HMESSAGEWRITE hWrite)
{
	g_pClientDE->WriteToMessageFloat(hWrite, m_fTime);
	g_pClientDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pClientDE->WriteToMessageRotation(hWrite, &m_rRot);
}


void KeyFrame::Load(HMESSAGEREAD hRead)
{
	m_fTime = g_pClientDE->ReadFromMessageFloat(hRead);
	g_pClientDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pClientDE->ReadFromMessageRotation(hRead, &m_rRot);
}


KeyFramePath::KeyFramePath()
{
	m_pFrames = 0;
	m_nFrames = 0;
	m_Unknown04 = 0;
	m_fTime = 0.0f;
	m_nFrame = 0;
	m_bPlaying = false;
}


KeyFramePath::~KeyFramePath()
{
	Free();
}


bool KeyFramePath::Load(char *pFilename)
{
	DStream *pStream;

	Free();
	if(g_pClientDE->OpenFile(pFilename, &pStream) != DE_OK)
		return false;
	if(pStream->Read(&m_nFrames, sizeof(m_nFrames)) != DE_OK)
		return false;
	if(pStream->Read(&m_Unknown04, sizeof(m_Unknown04)) != DE_OK)
		return false;

	m_pFrames = new KeyFrame[m_nFrames];
	for(int i=0; i < m_nFrames; i++)
	{
		if(pStream->Read(&m_pFrames[i], sizeof(KeyFrame)) != DE_OK)
			return false;
	}
	pStream->Release();
	return false;
}


void KeyFramePath::Free()
{
	if(m_pFrames)
	{
		delete[] m_pFrames;
		m_pFrames = 0;
	}
	m_nFrames = 0;
	m_bPlaying = false;
}


void KeyFramePath::Start()
{
	m_bPlaying = true;
	m_fTime = 0.0f;
	m_nFrame = 0;
}


void KeyFramePath::Update(float fTime, DVector *pPos, Rotation *pRot)
{
	KeyFrame *pFrame = &m_pFrames[m_nFrame];
	if(m_nFrame >= m_nFrames-1)
	{
		*pPos = pFrame->m_vPos;
		*pRot = pFrame->m_rRot;
		m_bPlaying = false;
		return;
	}

	KeyFrame *pNext = &m_pFrames[m_nFrame+1];
	m_fTime += fTime;
	if(!(m_fTime < pNext->m_fTime))
	{
		m_nFrame++;
		pFrame = pNext;
		if(m_nFrame >= m_nFrames-1)
		{
			*pPos = pFrame->m_vPos;
			*pRot = pFrame->m_rRot;
			m_bPlaying = false;
			return;
		}
		pNext = &m_pFrames[m_nFrame+1];
	}

	float fPart = (m_fTime - pFrame->m_fTime) / (pNext->m_fTime - pFrame->m_fTime);
	g_pClientDE->InterpolateRotation(pRot, &pFrame->m_rRot, &pNext->m_rRot, fPart);
	pPos->x = (pNext->m_vPos.x - pFrame->m_vPos.x) * fPart + pFrame->m_vPos.x;
	pPos->y = (pNext->m_vPos.y - pFrame->m_vPos.y) * fPart + pFrame->m_vPos.y;
	pPos->z = (pNext->m_vPos.z - pFrame->m_vPos.z) * fPart + pFrame->m_vPos.z;
}


void KeyFramePath::Save(HMESSAGEWRITE hWrite)
{
	g_pClientDE->WriteToMessageFloat(hWrite, m_fTime);
	g_pClientDE->WriteToMessageDWord(hWrite, m_nFrame);
	g_pClientDE->WriteToMessageByte(hWrite, m_bPlaying);
}


void KeyFramePath::Load(HMESSAGEREAD hRead)
{
	m_fTime = g_pClientDE->ReadFromMessageFloat(hRead);
	m_nFrame = g_pClientDE->ReadFromMessageDWord(hRead);
	*(DBYTE*)&m_bPlaying = g_pClientDE->ReadFromMessageByte(hRead);
}
