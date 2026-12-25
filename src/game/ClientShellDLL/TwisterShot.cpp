// TwisterShot.cpp -- the lightning weapon of the Celestial, and its shot.
//
// cshell.dll 0x20094050 to 0x20094e60. The names are ours.

#include <stdarg.h>
#include "TwisterShot.h"
#include "ClientShell.h"
#include "ClientUtil.h"
#include "ExternalData.h"
#include "Random.h"
#include "MsgIds.h"
#include "PlayerDecls.h"
#include "PlayerEffects.h"
#include "Sound.h"
#include "WeaponMgr.h"

typedef char CheckTwister[sizeof(TwisterClientWeapon) == 0x538 ? 1 : -1];
typedef char CheckTwisterShot[sizeof(TwisterShot) == 0x23c ? 1 : -1];

#define MIN_MAX_DAMAGE_LIST		5.0f

float g_fTwisterDamageRange = 256.0f;		// 0x20112918: only Twister.cpp of the server uses the value
float g_fTwisterMaxDamageList = 4.0f;		// 0x2011291c


// A function and not the macro AddObjectFlags: the compiler keeps the handle.
static inline void AddFlags(HLOCALOBJ hObject, DDWORD dwFlags)
{
	DDWORD dwOld = g_pClientDE->GetObjectFlags(hObject);
	g_pClientDE->SetObjectFlags(hObject, dwOld | dwFlags);
}


TwisterClientWeapon::TwisterClientWeapon(CClientShell *pShell)
{
	m_pType = &g_Twister;
	SetShell(pShell);
	g_ExternalData.GetFloat("Twister", "DamageRange", &g_fTwisterDamageRange);
	g_ExternalData.GetFloat("Twister", "MaxDamageList", &g_fTwisterMaxDamageList);
	if(g_fTwisterMaxDamageList > MIN_MAX_DAMAGE_LIST)
		g_fTwisterMaxDamageList = MIN_MAX_DAMAGE_LIST;
}


TwisterClientWeapon::~TwisterClientWeapon()
{
	HideLight();
}


void TwisterClientWeapon::HideLight()
{
	ClientWeapon::HideLight();
	StopSound(m_pType->m_pSounds[2]);
	RemoveSpheres();
}


bool TwisterClientWeapon::Select(int nWeapon, bool bSend)
{
	if(!ClientWeapon::Select(nWeapon, bSend))
		return false;
	HideLight();
	return true;
}


bool TwisterClientWeapon::SelectReady(bool bSend)
{
	if(!ClientWeapon::SelectReady(bSend))
		return false;
	m_FlashTimer.Start(0.0f);
	m_bFiring = false;
	CreateSpheres();
	return true;
}


bool TwisterClientWeapon::Attack()
{
	if(!ClientWeapon::Attack())
		return false;
	if(!m_bFiring)
		m_nAttacks = 1;
	return true;
}


void TwisterClientWeapon::Fire(int nIndex, DVector vPos, Rotation rRot)
{
	ClientWeapon::Fire(-1, vPos, rRot);
	StartSound();
	m_bFiring = true;
}


void TwisterClientWeapon::Update(float fTime, DVector *pPos, Rotation *pRot)
{
	m_FlashTimer.Update(fTime);
	ClientWeapon::Update(fTime, pPos, pRot);

	char *pNode = m_Model.FindNode("#right");
	if(pNode)
		g_pClientDE->GetModelNodeTransform(m_Model, pNode, &m_vRight, &m_rRight);
	pNode = m_Model.FindNode("#left");
	if(pNode)
		g_pClientDE->GetModelNodeTransform(m_Model, pNode, &m_vLeft, &m_rLeft);

	if(m_bFiring)
	{
		if(m_bAttack)
			UpdateSpheres(fTime);
		else
			StopAttack(false);

		if(!m_FlashTimer.IsActive() && (g_pClientDE->GetObjectFlags(m_Model.m_hObject) & FLAG_VISIBLE))
		{
			m_pShell->m_pCameraSway->StartFlash(0.9f, DVector(0.9609f * 0.08f, 0.8627f * 0.08f, 0.5019f * 0.08f));
			m_FlashTimer.Start(0.1f);
		}
	}
}


void TwisterClientWeapon::StopAttack(bool b)
{
	ClientWeapon::StopAttack(b);
	if(m_bFiring)
	{
		PlayAnim(m_Model.m_hObject, false, m_nModel, 2);
		m_bFiring = false;
		StopSound(m_pType->m_pSounds[2]);
		ClearSpheres();
		HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_WEAPON_STOP_ATTACK);
		g_pClientDE->EndMessage(hWrite);
	}
}


void TwisterClientWeapon::CreateSpheres()
{
	m_RightSphere.Create(4, 6, g_Twister.m_pSprites[1]);
	AddFlags(m_RightSphere.m_hObject, 0x10 | FLAG_REALLYCLOSE);
	m_LeftSphere.Create(4, 6, g_Twister.m_pSprites[1]);
	AddFlags(m_LeftSphere.m_hObject, 0x10 | FLAG_REALLYCLOSE);
}


void TwisterClientWeapon::RemoveSpheres()
{
	m_RightSphere.Remove();
	m_LeftSphere.Remove();
}


void TwisterClientWeapon::StartSound()
{
	AddSound(m_pType->m_pSounds[2], PlaySound(2, 0, PLAYSOUND_LOOP));
}


void TwisterClientWeapon::ClearSpheres()
{
	m_RightSphere.DeletePolys();
	m_LeftSphere.DeletePolys();
}


void TwisterClientWeapon::UpdateSpheres(float fTime)
{
	if(!(g_pClientDE->GetObjectFlags(m_Model.m_hObject) & FLAG_VISIBLE))
	{
		ClearSpheres();
		return;
	}

	AimFrame frame = m_Aim;
	Rotation rRot;
	g_pClientDE->GetObjectRotation(m_Model.m_hObject, &rRot);
	g_pClientDE->GetRotationVectors(&rRot, &frame.m_vUp, &frame.m_vRight, &frame.m_vForward);
	frame.m_rRot = rRot;

	float fMove = fTime * 10.0f;
	m_RightSphere.m_Color = StripColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_RightSphere.m_fRepeatU = 6.0f;
	m_RightSphere.m_fRepeatV = 6.0f;
	m_RightSphere.m_fU -= fMove;
	if(m_RightSphere.m_fU < 0.0f)
		m_RightSphere.m_fU += 1.0f;
	fTime *= 128.0f;
	m_RightSphere.m_fTurn -= fTime;
	while(m_RightSphere.m_fTurn < 0.0f)
		m_RightSphere.m_fTurn += 360.0f;
	frame.m_vPos = m_vRight;
	m_RightSphere.Update(frame, DVector(15.0f, 5.0f, 15.0f));

	m_LeftSphere.m_Color = StripColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_LeftSphere.m_fRepeatU = 6.0f;
	m_LeftSphere.m_fRepeatV = 6.0f;
	m_LeftSphere.m_fU -= fMove;
	if(m_LeftSphere.m_fU < 0.0f)
		m_LeftSphere.m_fU += 1.0f;
	m_LeftSphere.m_fTurn += fTime;
	while(m_LeftSphere.m_fTurn >= 360.0f)
		m_LeftSphere.m_fTurn -= 360.0f;
	frame.m_vPos = m_vLeft;
	m_LeftSphere.Update(frame, DVector(15.0f, 5.0f, 15.0f));
}


TwisterShot::TwisterShot()
	: Shot(m_Object)
{
	m_Lightning.m_bEndFlare = false;
	m_Lightning.m_bStartFlare = false;
	m_Lightning.m_fMinLength = 32.0f;
	m_Lightning.SetOffset(0.01f, 0.05f);
	DVector vPos(0.0f, 0.0f, 0.0f);
	m_Lightning.Create(&vPos, &vPos);
	m_Lightning.Show(false);
	m_hTarget = 0;
	m_hSound = 0;
}


TwisterShot::~TwisterShot()
{
	m_Lightning.Remove();
}


void TwisterShot::Init(va_list args)
{
	m_nIndex = va_arg(args, char);
	m_hTarget = va_arg(args, HLOCALOBJ);
	DDWORD dwFlags = g_pClientDE->GetObjectClientFlags(m_hTarget);
	g_pClientDE->SetObjectClientFlags(m_hTarget, dwFlags | CF_NOTIFYREMOVE);
	m_MinTimer.Start(0.1f);
	m_bTargetGone = false;
}


bool TwisterShot::Start(bool bServer)
{
	return m_hTarget ? true : false;
}


void TwisterShot::UpdateShot(float fTime)
{
	if(m_MinTimer.IsDone(fTime) && m_bTargetGone)
	{
		m_bDone = true;
		return;
	}

	DVector vHands[2];
	if(m_nIndex == (char)g_NetClient.m_nID && IsPlayerCamera())
		GetOwnNodes(&vHands[0], &vHands[1]);
	else
		GetViewNodes(&vHands[0], &vHands[1]);

	DVector vEnd;
	if(m_MinTimer.IsActive() && m_bTargetGone)
		vEnd = m_vLast;
	else
		g_pClientDE->GetObjectPos(m_hTarget, &vEnd);
	vEnd += DVector(Random(-10.0f, 10.0f), Random(-10.0f, 10.0f), Random(-10.0f, 10.0f));

	int nHand = RandomInt(1);
	m_Lightning.Update(fTime, &vHands[nHand], &vEnd);
	m_Lightning.Show(true);

	if(g_pClientDE->IsDone(m_hSound))
	{
		int nSound = RandomInt(2);
		SoundInfo sound;
		sound.Play3D(g_Twister.m_pSounds[5 + nSound], &vEnd, 0, SOUNDRADIUS_MEDIUM, 0);
		m_hSound = sound.m_hSound;
	}
}


void TwisterShot::GetOwnNodes(DVector *pLeft, DVector *pRight)
{
	WeaponMgr *pMgr = g_pClientShell->m_pWeaponMgr;
	if(pMgr && pMgr->m_pCurrent && pMgr->m_pCurrent->m_pType->m_nID == ITEM_TWISTER)
	{
		ClientWeapon *pWeapon = pMgr->m_pCurrent;
		Rotation rRot;
		g_pClientShell->GetCameraRotation(&rRot);
		char *pNode = pWeapon->m_Model.FindNode("#left");
		if(pNode)
			g_pClientDE->GetModelNodeTransform(pWeapon->m_Model, pNode, pLeft, &rRot);
		pNode = pWeapon->m_Model.FindNode("#right");
		if(pNode)
			g_pClientDE->GetModelNodeTransform(pWeapon->m_Model, pNode, pRight, &rRot);
	}
}


void TwisterShot::GetViewNodes(DVector *pLeft, DVector *pRight)
{
	PlayerView *pView = g_NetClient.m_Views.Find(m_nIndex);
	if(!pView)
		return;

	WeaponEffect *pEffect = pView->m_pWeapons[4];
	if(pEffect && pEffect->m_pParts)
	{
		Rotation rRot;
		ObjectHandle left(pEffect->m_pParts[2]);
		char *pNode = left.FindNode("#lnode");
		if(pNode)
			g_pClientDE->GetModelNodeTransform(left, pNode, pLeft, &rRot);
		ObjectHandle right(pEffect->m_pParts[0]);
		pNode = right.FindNode("#rnode");
		if(pNode)
			g_pClientDE->GetModelNodeTransform(right, pNode, pRight, &rRot);
	}
	else
	{
		g_pClientDE->GetObjectPos(pView->m_hObject, pLeft);
		*pRight = *pLeft;
	}
}


void TwisterShot::OnObjectRemove(ObjectRef &object)
{
	if(m_MinTimer.IsActive())
	{
		m_bTargetGone = true;
		g_pClientDE->GetObjectPos(object, &m_vLast);
	}
	else if(object == m_hTarget)
		m_bDone = true;
}
