// ClientWeapon.cpp -- the base class of the weapons that the player sees in the hand.
//
// cshell.dll 0x20094e60 to 0x200975b0. The names are ours.

#include <math.h>
#include <stdio.h>
#include <string.h>
#include "ClientWeapon.h"
#include "ClientShell.h"
#include "DisplayMgr.h"
#include "HudMgr.h"
#include "Inventory.h"
#include "MsgIds.h"
#include "PlayerEffects.h"
#include "Random.h"
#include "Settings.h"
#include "Sound.h"
#include "SpriteControl.h"
#include "VectorNorm.h"
#include "WeaponMgr.h"

typedef char CheckWeapon[sizeof(ClientWeapon) == 0x31c ? 1 : -1];

extern char	g_bWeaponAttach;	// ConsoleCommands.cpp
float	g_fWeaponScale = 0.0f;		// 0x201c8890: 0 for the scale of the weapon's type


ClientWeapon::ClientWeapon()
{
	g_pCommonLT->SetConVar2("mike_debug_weapon", "0", 0);

	m_pShell = 0;
	m_Flash.m_hObject = 0;
	m_Model2.m_hObject = 0;
	m_fBobSize = 0.0f;
	m_fBobAngle = 0.0f;
	m_nNextWeapon = 0;
	m_fIdleTime = Random(12.0f, 25.0f);
	m_nFlashModel = 1;
	m_nAwayAnim = 1;
	m_bShow = false;
	m_nAttacks = 0;
	m_pType = 0;
	m_nModel = 0;
	m_nReadyAnim = 0;
	m_nAttackAnim = 2;
	m_nIdleAnim = 3;
	for(int i=0; i < MAX_WEAPON_SOUNDS; i++)
		m_Sounds[i].m_Name[0] = 0;
	m_nKeyFlags = 0;
}


ClientWeapon::~ClientWeapon()
{
	ClientWeapon::Remove();
}


void ClientWeapon::HideLight()
{
	m_Light.RemoveFlags(FLAG_VISIBLE);
}


void ClientWeapon::SetShell(CClientShell *pShell)
{
	m_pShell = pShell;
	m_nAnim = NO_ANIM;
	m_fFlashEnd = -1.0f;
	m_nFlashFrame = g_nFrame - 1;
}


// True if the weapon starts to go away. If it is busy, it remembers the next weapon.
bool ClientWeapon::Select(int nWeapon, bool bSend)
{
	if(!m_pType || !m_pShell)
		return false;

	if(m_pType->m_nID == nWeapon)
	{
		if(m_nNextWeapon)
		{
			m_nNextWeapon = 0;
			return false;
		}

		// A second selection of a weapon that hits gives the fists.
		if(m_pType->m_nID < ITEM_BEASTCLAWS || m_pType->m_nID > ITEM_TWISTER)
			return false;

		if(m_nAnim != NO_ANIM && m_nAnim != m_nIdleAnim && m_nAnim != ANIM_IDLE2)
		{
			m_nNextWeapon = nWeapon;
			return false;
		}

		m_nNextWeapon = 0;
		PlayAnim(m_Model.m_hObject, false, m_nModel, m_nAwayAnim);
		if(bSend)
		{
			SendSelect(nWeapon);
			return true;
		}
	}
	else
	{
		m_nNextWeapon = nWeapon;
		if(m_nAnim != NO_ANIM && m_nAnim != m_nIdleAnim && m_nAnim != ANIM_IDLE2)
			return false;

		if(bSend)
			SendSelect(nWeapon);
		PlayAnim(m_Model.m_hObject, false, m_nModel, m_nAwayAnim);
		m_fFlashEnd = g_pClientDE->GetTime() - 1.0f;
		m_nFlashFrame = g_nFrame;
	}

	return true;
}


bool ClientWeapon::SelectReady(bool bSend)
{
	m_nNextWeapon = 0;

	if(m_pType && m_pShell)
	{
		m_pShell->m_pWeaponMgr->m_pCurrent = this;
		if(!Create())
			return false;

		Show(true);
		PlayAnim(m_Model.m_hObject, false, m_nModel, m_nReadyAnim);
		if(bSend)
			SendSelectReady(m_pType->m_nID);

		m_bAttack = false;
		m_bAttacking = false;

		char *pLoop = m_pType->m_pSounds[4];
		if(pLoop && !FindSound(pLoop))
			AddSound(m_pType->m_pSounds[4], PlaySound(4, 0, PLAYSOUND_LOOP));

		m_Unknown58 = 0.0f;
		m_Unknown5c = 0.0f;
		m_Unknown60 = 0.0f;
		m_Unknown310 = false;
		return true;
	}

	m_nAnim = NO_ANIM;
	g_pClientShell->m_pWeaponMgr->m_pCurrent = 0;
	return false;
}


bool ClientWeapon::Attack()
{
	if(!m_pType || !m_pShell)
		return false;

	bool bFreeAmmo = false;
	m_nAttackFrame = g_nFrame;
	HudTimers *pTimers = m_pShell->m_pHudMgr->GetTimers();
	if(pTimers && pTimers->m_Timers[HUDTIMER_FREEAMMO].IsActive())
		bFreeAmmo = true;

	int nAmmo = GetAmmo();
	if(nAmmo < m_pType->m_nAmmoPerShot && !bFreeAmmo)
	{
		if(m_bAttacking)
			StopAttack(true);
		SelectOther();
		return false;
	}

	if(m_nAnim != NO_ANIM && !CanAttack())
		return false;

	if(!m_pType->m_Unknownf0 || !m_bAttacking)
		PlayAnim(m_Model.m_hObject, m_pType->m_Unknownf0, m_nModel, m_nAttackAnim);
	m_bAttack = true;
	m_bAttacking = true;

	if(m_pShell && m_pShell->m_pHudMgr)
	{
		HudTimers *pTimers = m_pShell->m_pHudMgr->GetTimers();
		if(pTimers)
		{
			Timer *pTimer = &pTimers->m_Timers[HUDTIMER_CHARGE];
			if(pTimer->IsActive())
				m_nCharge = (int)(pTimer->GetFraction() * 65535.0f);
		}
	}
	return true;
}


bool ClientWeapon::Attack(bool bAnim)
{
	int nAnim = m_nAttackAnim;
	if(!bAnim)
		m_nAttackAnim = -1;
	bool bResult = ClientWeapon::Attack();
	if(!bAnim)
		m_nAttackAnim = nAnim;
	return bResult;
}


void ClientWeapon::Fire(int nIndex, DVector vPos, Rotation rRot)
{
	SendAttack(nIndex, vPos, rRot, 0);
}


bool ClientWeapon::Create()
{
	if(!m_pType || !m_pShell)
		return false;
	if(m_Model)
		return true;

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_MODEL;
	create.m_Flags = 0x80040;
	create.m_Flags |= m_pType->m_Unknown10;
	create.m_Scale = m_pType->m_Unknown20;
	strcpy(create.m_Filename, m_pType->m_pModels[m_nModel].m_pModel);
	if(m_pType->m_pModels[m_nModel].m_pSkin)
		strcpy(create.m_SkinName, m_pType->m_pModels[m_nModel].m_pSkin);

	m_Model.m_hObject = MakeObject(&create);
	if(!m_Model)
		return false;

	Show(true);
	g_pClientDE->SetObjectClientFlags(m_Model, CF_NOTIFYMODELKEYS);
	HideMuzzle();
	return CreateFlash();
}


void ClientWeapon::Remove()
{
	DELETE_OBJECT(m_Model);
	DELETE_OBJECT(m_Flash);
	DELETE_OBJECT(m_Light);
	DELETE_OBJECT(m_Model2);
}


void ClientWeapon::HideMuzzle()
{
	m_Model.HideNode("hide_muzzle", true);
}


bool ClientWeapon::CreateFlash()
{
	if(!m_pType || !m_pShell)
		return false;

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = (unsigned short)m_pType->m_Unknown48;
	switch(m_pType->m_Unknown48)
	{
		case OT_MODEL:
			create.m_Flags = 0x40;
			// Retail bug: the name of the skin is the name of the model.
			strcpy(create.m_Filename, m_pType->m_pModels[m_nFlashModel].m_pModel);
#ifdef KISSSRC_MODERN
			if(m_pType->m_pModels[m_nFlashModel].m_pSkin)
				strcpy(create.m_SkinName, m_pType->m_pModels[m_nFlashModel].m_pSkin);
#else
			strcpy(create.m_SkinName, m_pType->m_pModels[m_nFlashModel].m_pModel);
#endif
			break;

		case OT_SPRITE:
			create.m_Flags = 0x58;
			strcpy(create.m_Filename, m_pType->m_pSprites[0]);
			break;
	}

	m_Flash = ObjectHandle(MakeObject(&create));
	if(!m_Flash)
	{
		Remove();
		return false;
	}

	switch(m_pType->m_Unknown48)
	{
		case OT_MODEL:
			g_pClientDE->SetObjectColor(m_Flash, 1.0f, 1.0f, 1.0f, 0.25f);
			break;

		case OT_SPRITE:
		{
			SpriteControl *pControl;
			DDWORD dwFlags;

			g_pClientDE->GetSpriteControl(m_Flash, pControl);
			if(pControl)
			{
				pControl->GetFlags(dwFlags);
				pControl->SetFlags(dwFlags | SPRITEFLAG_LOOP);
			}
			g_pClientDE->SetObjectColor(m_Flash, 1.0f, 1.0f, 1.0f, 0.65f);
			break;
		}
	}

	g_pClientDE->SetObjectScale(m_Flash, &m_pType->m_Unknown38);
	return CreateLight();
}


bool ClientWeapon::CreateLight()
{
	if(!m_pType || !m_pShell)
		return false;

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_LIGHT;
	create.m_Flags = 0;
	m_Light = ObjectHandle(MakeObject(&create));
	if(!m_Light)
		return false;

	g_pClientDE->SetLightRadius(m_Light, m_pType->m_Unknown74);
	g_pClientDE->SetObjectColor(m_Light, m_pType->m_Unknown78.x, m_pType->m_Unknown78.y, m_pType->m_Unknown78.z, 0.0f);
	return true;
}


int ClientWeapon::GetAnim(int nModel, int nAnim)
{
	if(m_pType && m_pShell)
	{
		WeaponAnim *pAnim = &m_pType->m_pModels[nModel].m_Anims[nAnim];
		if(pAnim->m_pName)
		{
			if(pAnim->m_nIndex == -1)
				pAnim->m_nIndex = g_pClientDE->GetAnimIndex(m_Model, pAnim->m_pName);
			return pAnim->m_nIndex;
		}
	}
	return -1;
}


int ClientWeapon::GetAnim(ObjectRef object, int nModel, int nAnim)
{
	if(m_pType && m_pShell)
	{
		WeaponAnim *pAnim = &m_pType->m_pModels[nModel].m_Anims[nAnim];
		if(pAnim->m_pName)
		{
			if(pAnim->m_nIndex == -1)
				pAnim->m_nIndex = g_pClientDE->GetAnimIndex(object, pAnim->m_pName);
			return pAnim->m_nIndex;
		}
	}
	return -1;
}


void ClientWeapon::Update(float fTime, DVector *pPos, Rotation *pRot)
{
	if(!m_pType || !m_pShell || !m_Model)
		return;

	if(m_nAttackFrame < g_nFrame)
	{
		m_bAttack = false;
		if(m_nAttackFrame == g_nFrame - 1)
			StopAttack(false);
	}

	UpdateBob(fTime);
	SetPos(pPos, pRot);
	if(m_bShow)
		Show(true);

	if(m_nAnim == NO_ANIM || m_nAnim == ANIM_IDLE2)
	{
		m_fIdleTime -= fTime;
		if(m_fIdleTime <= 0.0f)
			PlayAnim(m_Model.m_hObject, false, m_nModel, m_nIdleAnim);
	}

	if(m_nAnim == NO_ANIM && m_pType->m_pModels[m_nModel].m_Anims[ANIM_IDLE2].m_pName && CanIdle())
		PlayAnim(m_Model.m_hObject, true, m_nModel, ANIM_IDLE2);

	for(; m_nAttacks; m_nAttacks--)
		Fire(-1, m_vMuzzle, *pRot);

	m_KickTimer.Update(fTime);
}


#define KICK_TOP	0.15f		// the part of the time with the largest kick

void ClientWeapon::UpdateAlways(float fTime)
{
}


void ClientWeapon::SetPos(DVector *pPos, Rotation *pRot)
{
	if(!m_pType || !m_pShell)
		return;

	m_Aim.Set(pPos, pRot);
	if(g_bWeaponAttach)
		g_pClientDE->SetObjectRotation(m_Model, &m_Aim.m_rRot);

	DVector vPos = m_Aim.m_vPos;
	vPos += m_Aim.m_vRight * (m_pType->m_Unknown14.x + m_fBobX);
	vPos += m_Aim.m_vUp * (m_pType->m_Unknown14.y + m_fBobY);
	vPos += m_Aim.m_vForward * m_pType->m_Unknown14.z;

	float fKick = 0.0f;
	if(m_KickTimer.IsActive())
	{
		float fPart = m_KickTimer.GetFraction();
		if(fPart < KICK_TOP)
		{
			fPart = (float)(fPart * (1.0f / KICK_TOP));
			fKick = fPart * m_pType->m_Unknown20.x * KICK_TOP;
		}
		else
		{
			fPart = (1.0f - fPart) * (1.0f / (1.0f - KICK_TOP));
			fKick = fPart * m_pType->m_Unknown20.x * fPart * KICK_TOP;
		}
	}
	vPos += m_Aim.m_vForward * (fKick + m_Unknown58);
	vPos += m_Aim.m_vRight * m_Unknown5c;
	vPos += m_Aim.m_vUp * m_Unknown60;

	if(g_bWeaponAttach)
		g_pClientDE->SetObjectPos(m_Model, &vPos);
	if(m_Model2)
	{
		g_pClientDE->SetObjectPos(m_Model2, &vPos);
		g_pClientDE->SetObjectRotation(m_Model2, &m_Aim.m_rRot);
	}

	if(g_fWeaponScale != 0.0f)
	{
		DVector vScale; vScale.Init(g_fWeaponScale, g_fWeaponScale, g_fWeaponScale);
		g_pClientDE->SetObjectScale(m_Model, &vScale);
		g_pClientDE->SetObjectScale(m_Model2, &vScale);
	}

	UpdateFlash();
}


void ClientWeapon::UpdateFlash()
{
	if(!m_pType || !m_pShell)
		return;

	DVector vPos;
	Rotation rRot;

	char *pNode = m_Model.FindNode("hide_muzzle");
	if(!pNode)
		pNode = m_Model.FindNode("#muzzle");
	if(pNode)
		g_pClientDE->GetModelNodeTransform(m_Model, pNode, &vPos, &rRot);
	else
	{
		vPos = m_Aim.m_vPos;
		rRot = m_Aim.m_rRot;
	}

	m_vMuzzle = vPos;
	m_vMuzzle += m_Aim.m_vRight * m_pType->m_Unknown2c.x;
	m_vMuzzle += m_Aim.m_vUp * m_pType->m_Unknown2c.y;
	m_vMuzzle += m_Aim.m_vForward * m_pType->m_Unknown2c.z;

	if(m_Light && m_LightTimer.IsActive())
	{
		// Retail bug: the offset of the light goes to the muzzle, not to the light.
		DVector vLight = m_vMuzzle;
		m_vMuzzle += m_Aim.m_vRight * m_pType->m_Unknown84.x;
		m_vMuzzle += m_Aim.m_vUp * m_pType->m_Unknown84.y;
		m_vMuzzle += m_Aim.m_vForward * m_pType->m_Unknown84.z;
		g_pClientDE->SetObjectPos(m_Light, &vLight);

		m_LightTimer.Update(g_pClientDE->GetFrameTime());
		if(!m_LightTimer.IsActive())
			m_Light.RemoveFlags(FLAG_VISIBLE);
	}

	if(m_fFlashEnd != -1.0f && m_Flash)
	{
		g_pClientDE->SetObjectPos(m_Flash, &m_vMuzzle);
		g_pClientDE->EulerRotateZ(&rRot, DEG_TO_RAD(RandomInt(359)));
		g_pClientDE->SetObjectRotation(m_Flash, &rRot);
		if(g_pClientDE->GetTime() >= m_fFlashEnd && g_nFrame > m_nFlashFrame)
		{
			ShowFlash(false);
			m_fFlashEnd = -1.0f;
		}
	}
}


int ClientWeapon::GetAmmo()
{
	if(m_pType && m_pShell && m_pShell->m_pInventory)
		return ((Inventory*)m_pShell->m_pInventory)->GetCount(m_pType->m_nAmmo);
	return 0;
}


// Selects the nearest weapon that has ammo: first a lower slot, then a higher one.
void ClientWeapon::Unknown9()
{
}


bool ClientWeapon::SelectOther()
{
	if(!m_pType || !m_pShell)
		return false;

	bool bFreeAmmo = false;
	HudTimers *pTimers = m_pShell->m_pHudMgr->GetTimers();
	if(pTimers && pTimers->m_Timers[HUDTIMER_FREEAMMO].IsActive())
		bFreeAmmo = true;

	int nHigher = 100;
	int nLower = 100;
	ClientWeapon *pHigher = this;
	ClientWeapon *pLower = this;

	for(DDWORD i=0; i < NUM_WEAPONS; i++)
	{
		ClientWeapon *pWeapon = m_pShell->m_pWeaponMgr->m_pWeapons[i];
		if(!pWeapon || !pWeapon->m_pType)
			continue;
		if(!((Inventory*)m_pShell->m_pInventory)->Find(pWeapon->m_pType->m_nID))
			continue;
		if(!pWeapon->m_pType->m_nSlot)
			continue;
		if(pWeapon->m_pType->m_nCharacter != m_pShell->m_pWeaponMgr->GetCharacter() && !pWeapon->m_pType->m_Unknown0c)
			continue;
		if(pWeapon->GetAmmo() < pWeapon->m_pType->m_nAmmoPerShot && !bFreeAmmo)
			continue;

		int nDiff = m_pType->m_nSlot - pWeapon->m_pType->m_nSlot;
		if(nDiff > 0 && nDiff < nLower)
		{
			nLower = nDiff;
			pLower = pWeapon;
		}
		nDiff = pWeapon->m_pType->m_nSlot - m_pType->m_nSlot;
		if(nDiff > 0 && nDiff < nHigher)
		{
			nHigher = nDiff;
			pHigher = pWeapon;
		}
	}

	ClientWeapon *pBest = pLower;
	if(pBest == this)
	{
		pBest = pHigher;
		if(pBest == this)
			return false;
	}

	Select(pBest->m_pType->m_nID, true);
	return true;
}


void ClientWeapon::PlayAnim(ObjectRef object, bool bLoop, int nModel, int nAnim)
{
	g_pClientDE->SetModelLooping(object, bLoop);
	int nIndex = GetAnim(object, nModel, nAnim);
	if(nIndex == -1)
	{
		m_nAnim = nAnim;
		OnAnimDoneKey(0, 0, 0);
		return;
	}

	g_pClientDE->SetModelAnimation(object, nIndex);
	m_nAnim = nAnim;
	if(m_Model2)
	{
		g_pClientDE->SetModelLooping(m_Model2, bLoop);
		g_pClientDE->SetModelAnimation(m_Model2, nIndex);
	}
	OnAnimStart();
}


void ClientWeapon::OnAnimStart()
{
}


void ClientWeapon::OnAnimEnd()
{
}


void ClientWeapon::Show(bool bShow)
{
	if(!m_pShell)
		return;

	if(m_pShell->m_pWeaponMgr->m_bShow && bShow)
	{
		m_Model.AddFlags(FLAG_VISIBLE);
		if(m_Model2)
			m_Model2.AddFlags(FLAG_VISIBLE);
		return;
	}
	{
		m_Model.RemoveFlags(FLAG_VISIBLE);
		if(m_Model2)
			m_Model2.RemoveFlags(FLAG_VISIBLE);
	}
}


void ClientWeapon::ShowFlash(bool bShow)
{
	if(!m_pShell || !m_Flash)
		return;

	if(bShow)
	{
		if(!m_pShell->m_pWeaponMgr->m_bShow)
			return;
		if(g_pClientDE->GetTime() < m_fFlashEnd || g_nFrame == m_nFlashFrame)
			m_Flash.AddFlags(FLAG_VISIBLE);
		if(m_Light && m_LightTimer.IsActive())
			m_Light.AddFlags(FLAG_VISIBLE);
	}
	else
		m_Flash.RemoveFlags(FLAG_VISIBLE);
}


void ClientWeapon::AddRecoil(float x, float y, float z)
{
	if(m_pShell)
	{
		m_pShell->m_pWeaponMgr->m_vRecoil.x += x;
		m_pShell->m_pWeaponMgr->m_vRecoil.y += y;
		m_pShell->m_pWeaponMgr->m_vRecoil.z += z;
	}
}


void ClientWeapon::StopAttack(bool b)
{
	m_bAttacking = false;
}


// Turns to the object that the player looks at, if the player wants this help.
bool ClientWeapon::AimAtTarget(DVector vFrom, Rotation *pRot)
{
	if(!(DBOOL)g_pSettings->m_Group0444[14].m_fValue)
		return false;

	DisplayMgr *pDisplay = g_pClientShell->m_pDisplay;
	if(pDisplay->m_nTarget != 3)
		return false;

	HLOCALOBJ hObject = pDisplay->m_hTarget;
	if(g_pClientDE->GetObjectUserFlags2(hObject) & 0x20000000)
		return false;

	DVector vPos, vMin, vMax;
	g_pClientDE->GetObjectPos(hObject, &vPos);
	g_pPhysicsLT->GetObjectDims(hObject, &vMin, &vMax);
	vPos.y += vMax.y * 0.8f;

	DVector vDir;
	vDir = vPos - vFrom;
	pRot->Align(&vDir, &g_vUp);
	return true;
}


bool ClientWeapon::CanAttack()
{
	if(m_pType && m_pShell && m_nAnim != m_nReadyAnim && m_nAnim != m_nAwayAnim && (m_nAnim != m_nAttackAnim || m_pType->m_Unknownf0))
		return true;
	return false;
}


void ClientWeapon::ResetAnim()
{
	g_pClientDE->SetModelLastFrame(m_Model);
}


bool ClientWeapon::CanIdle()
{
	return true;
}


void ClientWeapon::OnModelKey(HLOCALOBJ hObject, ArgList *pArgs)
{
	int i = 0;
	char **ppArgs = pArgs->argv;

	if(m_Model != hObject)
		return;

	while(i < pArgs->argc)
	{
		if(!stricmp(ppArgs[i], "flash"))
		{
			i++;
			i = OnFlashKey(i, ppArgs, pArgs->argc);
		}
		else if(!stricmp(ppArgs[i], "attack"))
		{
			i++;
			if(!(m_nKeyFlags & KEYFLAG_NOATTACK))
				m_nAttacks++;
		}
		else if(!stricmp(ppArgs[i], "sound"))
		{
			i++;
			i = OnSoundKey(i, ppArgs, pArgs->argc);
		}
		else if(!stricmp(ppArgs[i], "animdone"))
		{
			i++;
			i = OnAnimDoneKey(i, ppArgs, pArgs->argc);
		}
		else if(!stricmp(ppArgs[i], "recoil"))
		{
			i++;
			i = OnRecoilKey(i, ppArgs, pArgs->argc);
		}
		else
		{
			i++;
			i = OnOtherKey(i, ppArgs, pArgs->argc);
		}
	}
}


int ClientWeapon::OnOtherKey(int i, char **ppArgs, int nArgs)
{
	return i;
}


int ClientWeapon::OnFlashKey(int i, char **ppArgs, int nArgs)
{
	if(!m_pType || !m_pShell)
		return i;

	float fTime = m_pType->m_Unknown4c;
	if(fTime != 0.0f)
		m_pShell->m_pCameraSway->StartFlash(fTime, m_pType->m_Unknown50);

	if(!m_Flash || (m_nKeyFlags & KEYFLAG_NOFLASH))
		return i;
	{
		if(m_pType->m_Unknown48 == OT_SPRITE)
		{
			SpriteControl *pControl;
			g_pClientDE->GetSpriteControl(m_Flash, pControl);
			if(pControl)
				pControl->SetCurPos(0, 0);
		}

		if(m_fFlashEnd == -1.0f)
		{
			m_fFlashEnd = m_pType->m_Unknown44 + g_pClientDE->GetTime();
			m_nFlashFrame = g_nFrame;
		}

		m_LightTimer.Start(m_pType->m_Unknown90);
		ShowFlash(true);
		UpdateFlash();
	}
	return i;
}


// "sound [loop...] name" or "sound loopoff name".
int ClientWeapon::OnSoundKey(int i, char **ppArgs, int nArgs)
{
	char name[128];
	DDWORD dwFlags = 0;

	while(i < nArgs)
	{
		if(!stricmp(ppArgs[i], "loop"))
		{
			i++;
			dwFlags |= PLAYSOUND_LOOP;
		}
		else if(!stricmp(ppArgs[i], "loopoff"))
		{
			i++;
			sprintf(name, "sounds/weapons/%s.wav", ppArgs[i++]);
			HSOUNDDE hSound = FindSound(name);
			if(hSound)
			{
				StopSound(hSound);
				RemoveSound(name);
			}
			return i;
		}
		else
		{
			if(m_nKeyFlags & KEYFLAG_NOSOUND)
				return i;
			sprintf(name, "sounds/weapons/%s.wav", ppArgs[i++]);
			if((dwFlags & PLAYSOUND_LOOP) && FindSound(name))
				return i;
			HSOUNDDE hSound = PlaySound(name, 1, dwFlags);
			if(dwFlags & PLAYSOUND_LOOP)
				AddSound(name, hSound);
			return i;
		}
	}
	return i;
}


int ClientWeapon::OnAnimDoneKey(int i, char **ppArgs, int nArgs)
{
	if(!m_pType || !m_pShell)
		return i;
	if(m_nKeyFlags & KEYFLAG_NOANIMDONE)
		return i;

	OnAnimEnd();
	m_fIdleTime = Random(12.0f, 25.0f);

	if(m_nAnim == m_nAwayAnim)
	{
		char *pLoop = m_pType->m_pSounds[4];
		if(pLoop)
		{
			HSOUNDDE hSound = FindSound(pLoop);
			if(hSound)
			{
				StopSound(hSound);
				RemoveSound(m_pType->m_pSounds[4]);
			}
		}

		Show(false);
		if(!m_nNextWeapon)
		{
			m_pShell->m_pWeaponMgr->Get(ITEM_FISTS)->SelectReady(true);
			m_nAnim = NO_ANIM;
		}
		else
			m_pShell->m_pWeaponMgr->Get(m_nNextWeapon)->SelectReady(true);
	}
	else
	{
		int nNext = m_nNextWeapon;
		if(nNext)
		{
			m_nAnim = NO_ANIM;
			Select(nNext, true);
		}
		else
			m_nAnim = NO_ANIM;
	}
	return i;
}


int ClientWeapon::OnRecoilKey(int i, char **ppArgs, int nArgs)
{
	if(!m_pType || !m_pShell)
		return 0;
	if(m_nKeyFlags & KEYFLAG_NORECOIL)
		return i;

	AddRecoil(Random(m_pType->m_Unknown5c.x, m_pType->m_Unknown68.x),
		Random(m_pType->m_Unknown5c.y, m_pType->m_Unknown68.y),
		Random(m_pType->m_Unknown5c.z, m_pType->m_Unknown68.z));
	return i;
}


void ClientWeapon::SendSelect(int nWeapon)
{
	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_WEAPON_SELECT);
	g_pClientDE->WriteToMessageByte(hWrite, (DBYTE)nWeapon);
	g_pClientDE->EndMessage(hWrite);
}


void ClientWeapon::SendSelectReady(int nWeapon)
{
	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_WEAPON_SELECTREADY);
	g_pClientDE->WriteToMessageByte(hWrite, (DBYTE)nWeapon);
	g_pClientDE->EndMessage(hWrite);
}


void ClientWeapon::SendAttack(int nIndex, DVector vPos, Rotation rRot, DDWORD dwFlags)
{
	if(!m_pType || !m_pShell)
		return;

	HLOCALOBJ hTarget = 0;
	if((DBOOL)g_pSettings->m_Group0444[14].m_fValue && !m_Unknown310)
	{
		DisplayMgr *pDisplay = g_pClientShell->m_pDisplay;
		if(pDisplay->m_nTarget == 3)
		{
			hTarget = pDisplay->m_hTarget;
			dwFlags |= 0x80;
		}
	}

	if(m_pShell->m_pHudMgr)
	{
		HudTimers *pTimers = m_pShell->m_pHudMgr->GetTimers();
		if(pTimers && pTimers->m_Timers[HUDTIMER_CHARGE].IsActive())
			dwFlags |= 0x40;
	}

	DVector vDir;
	rRot.GetForward(&vDir);

	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_WEAPON_ATTACK);
	g_pClientDE->WriteToMessageByte(hWrite, (DBYTE)nIndex);
	g_pClientDE->WriteToMessageVector(hWrite, &vPos);
	g_pClientDE->WriteToMessageVector(hWrite, &vDir);
	g_pClientDE->WriteToMessageByte(hWrite, (DBYTE)dwFlags);
	if(dwFlags & 0x80)
		g_pClientDE->WriteToMessageObject(hWrite, hTarget);
	if(dwFlags & 0x40)
		g_pClientDE->WriteToMessageWord(hWrite, (D_WORD)m_nCharge);
	WriteAttack(hWrite);
	g_pClientDE->EndMessage(hWrite);
}


// Turns to the point in the center of the screen.
void ClientWeapon::WriteAttack(HMESSAGEWRITE hWrite)
{
}


void ClientWeapon::Unknown21(int p1)
{
}


void ClientWeapon::AimAtPoint(DVector vFrom, Rotation *pRot)
{
	DVector vPos = m_Aim.m_vPos;
	DVector vDir = g_pClientShell->m_pWeaponMgr->m_vAimPoint - vPos;
	Normalize(&vDir);

	if(vDir.Dot(m_Aim.m_vForward) < 0.707f)
	{
		g_ScreenText.Print("MIS-ALIGNED SHOT!!!!!!!!!! THIS IS BAD!!!!!!", 30.0f, 0, 4);
		vDir = m_Aim.m_vForward;
	}
	pRot->Align(&vDir, &g_vUp);
}


// Moves the weapon when the player walks.
void ClientWeapon::UpdateBob(float fTime)
{
	if(!m_pShell)
		return;

	float fSpeed = 0.0f;
	bool bInAir = false;
	m_pShell->GetMoveState(&fSpeed, &bInAir);
	float fDist = fSpeed * fTime;

	m_fBobAngle += (bInAir == true ? 2.51327419f : 2.61795211f) * fTime;
	floor(m_fBobAngle * (1.0f / MATH_CIRCLE));

	m_fBobSize -= fTime * 100.0f;
	if(m_fBobSize < 0.0f)
		m_fBobSize = 0.0f;
	m_fBobSize += fDist;
	if(m_fBobSize > 10.0f)
		m_fBobSize = 10.0f;

	m_fBobX = (float)sin(m_fBobAngle + m_fBobAngle) * m_fBobSize * -0.008f;
	m_fBobY = (float)sin(m_fBobAngle - 1.04719758f) * m_fBobSize * 0.02f;
}


HSOUNDDE ClientWeapon::PlaySound(char *pName, int nPriority, DDWORD dwFlags)
{
	SoundInfo info;
	info.PlayLocalVolume(pName, nPriority, 100, dwFlags);
	return info.m_hSound;
}


HSOUNDDE ClientWeapon::PlaySound(int nSound, int nPriority, DDWORD dwFlags)
{
	if(m_pType && m_pShell)
		return PlaySound(m_pType->m_pSounds[nSound], nPriority, dwFlags);
	return 0;
}


void ClientWeapon::StopSound(HSOUNDDE hSound)
{
	g_pClientDE->KillSound(hSound);
}


void ClientWeapon::StopSound(char *pName)
{
	HSOUNDDE hSound = FindSound(pName);
	if(hSound)
	{
		StopSound(hSound);
		RemoveSound(pName);
	}
}


void ClientWeapon::AddSound(char *pName, HSOUNDDE hSound)
{
	for(int i=0; i < MAX_WEAPON_SOUNDS; i++)
	{
		if(!m_Sounds[i].m_Name[0])
		{
			strcpy(m_Sounds[i].m_Name, pName);
			m_Sounds[i].m_hSound = hSound;
			return;
		}
	}
}


HSOUNDDE ClientWeapon::FindSound(char *pName)
{
	for(int i=0; i < MAX_WEAPON_SOUNDS; i++)
	{
		if(!stricmp(m_Sounds[i].m_Name, pName))
			return m_Sounds[i].m_hSound;
	}
	return 0;
}


void ClientWeapon::RemoveSound(char *pName)
{
	for(int i=0; i < MAX_WEAPON_SOUNDS; i++)
	{
		if(!stricmp(m_Sounds[i].m_Name, pName))
			m_Sounds[i].m_Name[0] = 0;
	}
}


void ClientWeapon::Unknown22()
{
}


void ClientWeapon::Unknown23()
{
}


bool ClientWeapon::IsMelee()
{
	if(m_pType && m_pShell && m_pType->m_nID >= ITEM_BEASTCLAWS && m_pType->m_nID <= ITEM_TWISTER)
		return true;
	return false;
}
