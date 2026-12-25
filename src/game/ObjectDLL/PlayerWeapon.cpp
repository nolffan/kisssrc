// PlayerWeapon.cpp -- the base class of the weapons of a player.
//
// object.lto 0x1005fbd0 to 0x10060590. The names are ours, but for the
// strings of ExternalData.

#include <stdlib.h>
#include "PlayerWeapon.h"
#include "BaseAI.h"
#include "ExternalData.h"
#include "ItemTypes.h"
#include "LevelStats.h"
#include "../Shared/MsgIds.h"
#include "PlayerObj.h"
#include "Print.h"
#include "ServerShell.h"

extern DVector	g_vUp;						// 0x1016de48

bool	g_bFreeAmmo;						// 0x10156784: a console command sets it
float	g_fShoulderplateMultiplier = 2.0f;	// 0x10133520


PlayerWeapon::PlayerWeapon()
{
	g_ExternalData.GetFloat("Weapons", "ShoulderplateMultiplier", &g_fShoulderplateMultiplier);
}


PlayerWeapon::~PlayerWeapon()
{
	if(m_DamageList.m_pEntries)
		delete[] m_DamageList.m_pEntries;
}


void PlayerWeapon::SetPlayer(CPlayerObj *pPlayer)
{
	m_Unknown14 = -1;
	m_pPlayer = pPlayer;
	m_DamageList.m_pEntries = 0;
	m_Unknown70 = false;
}


bool PlayerWeapon::Select(int nWeapon, bool bSend)
{
	if(!m_pPlayer->m_pInventory->Find(nWeapon))
		return false;

	if(bSend)
		SendSelect(nWeapon);
	m_pPlayer->m_pWeapon = 0;
	return true;
}


bool PlayerWeapon::SelectReady(bool bSend)
{
	m_Unknown10 = 0;
	if(bSend)
		SendSelect(m_pType->m_nID);
	m_pPlayer->m_pWeapon = this;
	m_Unknown70 = false;
	return true;
}


bool PlayerWeapon::Attack(WeaponAttack *pAttack)
{
	// Only a multiplayer game tests the time between the shots.
	if(g_pServerShell->m_GameInfo.m_nType)
	{
		if(m_RefireTimer.IsActive())
			return false;
		m_RefireTimer.Start(m_pType->m_fRefireTime);
		m_RefireTimer.SetMaxStep(9999.0f);
	}

	if(IsOutOfAmmo())
		return false;

	UseAmmo(m_pType->m_nAmmoPerShot);

	if(pAttack->m_nFlags & ATTACK_OBJECT)
	{
		HOBJECT hTarget = pAttack->m_hTarget;
		CBaseClass *pTarget = CBaseClass::FromHandle(hTarget);
		if(pTarget)
		{
			DVector vPos, vMin, vMax;
			g_pServerDE->GetObjectPos(pTarget->m_hObject, &vPos);
			g_pServerDE->Physics()->GetObjectDims(pTarget->m_hObject, &vMin, &vMax);
			vPos.y += vMax.y * 0.8f;

			DVector vDir;
			vDir = vPos - pAttack->m_Aim.m_vPos;
			pAttack->m_Aim.m_rRot.Align(&vDir, &g_vUp);
			g_pServerDE->GetRotationVectors(&pAttack->m_Aim.m_rRot, &pAttack->m_Aim.m_vUp,
				&pAttack->m_Aim.m_vRight, &pAttack->m_Aim.m_vForward);
		}
	}

	return true;
}


void PlayerWeapon::StopAttack()
{
	m_Unknown70 = false;
}


void PlayerWeapon::Update(float fTime)
{
	m_RefireTimer.Update(fTime);
}


bool PlayerWeapon::IsOutOfAmmo()
{
	if(!g_bFreeAmmo && GetAmmo() < m_pType->m_nAmmoPerShot && !m_pPlayer->m_RageTimer.IsActive())
		return true;
	return false;
}


CBaseClass* PlayerWeapon::Launch(CPlayerObj *pPlayer, WeaponAttack *pAttack, DBYTE nFlags)
{
	CBaseClass *pProjectile = 0;

	switch(m_pType->m_nID)
	{
		case ITEM_ZEROCANNON:
			pProjectile = LaunchZeroCannon(pPlayer, pAttack, nFlags, m_pPlayer->m_hObject);
			break;
		case ITEM_WINDBLADE:
			pProjectile = LaunchWindBlade(pPlayer, pAttack, nFlags);
			break;
		case ITEM_STARGAZE:
			pProjectile = LaunchStargaze(pPlayer, pAttack, nFlags);
			break;
		case ITEM_GALAXION:
			pProjectile = LaunchGalaxion(pPlayer, pAttack, nFlags);
			break;
		default:
			DebugPrintf("I don't know how to launch this projectile, ass!");
	}

	return pProjectile;
}


void PlayerWeapon::DoDamage(CBaseClass *pObject, DamageInfo *pDamage)
{
	if(m_pType->m_nAmmoPerShot == 0)
	{
		if(m_pPlayer->HasArmor(ITEM_SHOULDERPLATES) || m_pPlayer->m_RageTimer.IsActive())
			pDamage->m_fDamage *= g_fShoulderplateMultiplier;
	}

	switch(m_pType->m_nAmmo)
	{
		case ITEM_MAGMAAMMO:	pDamage->m_Unknown28 = 0x10;	break;
		case ITEM_WATERAMMO:	pDamage->m_Unknown28 = 2;		break;
		case ITEM_AIRAMMO:	pDamage->m_Unknown28 = 8;		break;
		case ITEM_EARTHAMMO:	pDamage->m_Unknown28 = 4;		break;
	}

	// A character with armor does more damage with the ammo of the element of the character.
	if(m_pPlayer->m_dwArmor & 0xfc000000)
	{
		if((m_pPlayer->m_nCharacter == 0 && pDamage->m_Unknown28 == 2)
			|| (m_pPlayer->m_nCharacter == 1 && pDamage->m_Unknown28 == 4)
			|| (m_pPlayer->m_nCharacter == 2 && pDamage->m_Unknown28 == 8)
			|| (m_pPlayer->m_nCharacter == 3 && pDamage->m_Unknown28 == 0x10))
			pDamage->m_fDamage *= 1.25f;
	}

	AddChaosHeart(pDamage);

	if(m_bDamageList && m_DamageList.m_pEntries)
		m_DamageList.Add(pObject, pDamage);
	else
		pObject->Unknown20(pDamage);
}


void PlayerWeapon::AddChaosHeart(DamageInfo *pDamage)
{
	if(m_pPlayer->m_ChaosHeartTimer.IsActive())
		pDamage->m_fDamage *= m_pPlayer->m_fCharge * 2.0f + 1.0f;
}


void PlayerWeapon::SetDamageList(int nMax)
{
	if(nMax)
	{
		m_bDamageList = true;
		m_DamageList.m_pEntries = new DamageEntry[nMax];
		m_DamageList.m_nMax = nMax;
	}
	else
		m_bDamageList = false;
}


int PlayerWeapon::UseAmmo(int nCount)
{
	if(!m_pPlayer->m_RageTimer.IsActive())
		m_pPlayer->m_pInventory->Remove(m_pType->m_nAmmo, nCount);
	return GetAmmo();
}


int PlayerWeapon::GetAmmo()
{
	return m_pPlayer->m_pInventory->GetCount(m_pType->m_nAmmo);
}


void PlayerWeapon::SendSelect(int nWeapon)
{
	HCLIENT hClient = m_pPlayer->m_hClient;
	HMESSAGEWRITE hMessage = g_pServerDE->StartMessage(hClient, MID_WEAPON_SELECT);
	g_pServerDE->WriteToMessageByte(hMessage, nWeapon);
	g_pServerDE->EndMessage(hMessage);
}


void SendExplosion(DBYTE nType, DVector vPos, DVector vNormal)
{
	HMESSAGEWRITE hMessage = g_pServerDE->StartInstantSpecialEffectMessage(&vPos, 0, 0);
	g_pServerDE->WriteToMessageByte(hMessage, 0x42);
	g_pServerDE->WriteToMessageByte(hMessage, nType);
	g_pServerDE->WriteToMessageVector(hMessage, &vPos);
	g_pServerDE->WriteToMessageVector(hMessage, &vNormal);
	g_pServerDE->EndMessage(hMessage);
}


void DamageList::Clear()
{
	m_nCount = 0;
	for(int i = 0; i < m_nMax; i++)
	{
		m_pEntries[i].m_Damage.m_fDamage = 0.0f;
		m_pEntries[i].m_Damage.m_vDir = g_vZero;
		m_pEntries[i].m_Damage.m_vPos = g_vZero;
		m_pEntries[i].m_Damage.m_hInflictor = 0;
		m_pEntries[i].m_Damage.m_hAttacker = 0;
		m_pEntries[i].m_Damage.m_nType = 0;
		m_pEntries[i].m_nHits = 0;
	}
}


void DamageList::Add(CBaseClass *pObject, DamageInfo *pDamage)
{
	if(m_nCount == m_nMax)
		return;

	for(int i = 0; i < m_nCount; i++)
	{
		if(pObject == m_pEntries[i].m_pObject)
			break;
	}
	if(i == m_nCount)
		m_nCount++;

	DamageInfo *pSum = &m_pEntries[i].m_Damage;
	pSum->m_fDamage += pDamage->m_fDamage;
	pSum->m_vDir.x += pDamage->m_vDir.x;
	pSum->m_vDir.y += pDamage->m_vDir.y;
	pSum->m_vDir.z += pDamage->m_vDir.z;
	pSum->m_vPos.x += pDamage->m_vPos.x;
	pSum->m_vPos.y += pDamage->m_vPos.y;
	pSum->m_vPos.z += pDamage->m_vPos.z;
	pSum->m_hInflictor = pDamage->m_hInflictor;
	pSum->m_hAttacker = pDamage->m_hAttacker;
	pSum->m_nType |= pDamage->m_nType;
	pSum->m_Unknown28 = pDamage->m_Unknown28;
	m_pEntries[i].m_pObject = pObject;
	m_pEntries[i].m_nHits++;
}


// The direction and the position are the average of the hits. The damage is the sum.
void DamageList::Send()
{
	for(int i = 0; i < m_nCount; i++)
	{
		DamageInfo *pDamage = &m_pEntries[i].m_Damage;
		pDamage->m_vDir.x /= m_pEntries[i].m_nHits;
		pDamage->m_vDir.y /= m_pEntries[i].m_nHits;
		pDamage->m_vDir.z /= m_pEntries[i].m_nHits;
		pDamage->m_vPos.x /= m_pEntries[i].m_nHits;
		pDamage->m_vPos.y /= m_pEntries[i].m_nHits;
		pDamage->m_vPos.z /= m_pEntries[i].m_nHits;
		m_pEntries[i].m_pObject->Unknown20(pDamage);
	}
}


ShotCounter::ShotCounter()
{
	m_hWorld = 0;
	Reset();
}


void ShotCounter::Reset()
{
	m_fShots = 0.0f;
	m_fHits = 0.0f;
	m_bOn = false;
	m_pHit = 0;
	m_bHit = false;
}


void ShotCounter::Start()
{
	if(!m_bOn)
	{
		m_bOn = true;
		m_pHit = 0;
		m_bHit = false;
		g_pPhysicsLT->GetWorldObject(&m_hWorld);
	}
}


void ShotCounter::Stop()
{
	if(m_bOn)
	{
		m_bOn = false;
		if(!m_pHit)
			AddShots(1);
		else if(m_bHit)
		{
			AddShots(1);
			AddHits(1);
		}
	}
}


void ShotCounter::AddShots(int nShots)
{
	m_fShots += nShots;
	g_LevelStats.m_nShotsFired += nShots;
}


void ShotCounter::OnHit(CBaseClass *pObject)
{
	if(pObject->m_hObject != m_hWorld && pObject && pObject->Unknown22())
	{
		CBaseAI *pMonster = CBaseAI::FromObject(pObject);
		if(m_bOn)
		{
			if(!m_bHit)
			{
				if(!pMonster)
				{
					m_pHit = pObject;
					m_bHit = true;
				}
				else
				{
					bool bDead = pMonster->Unknown24();
					m_pHit = pObject;
					if(!bDead)
						m_bHit = true;
				}
			}
		}
		else if(!pMonster || !pMonster->Unknown24())
			AddHits(1);
	}
}


void ShotCounter::AddHits(int nHits)
{
	m_fHits += nHits;
	g_LevelStats.m_nShotsHit += nHits;
}
