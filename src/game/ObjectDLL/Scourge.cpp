// Scourge.cpp -- the whip.
//
// object.lto 0x1005aad0 to 0x1005b550. The names are ours.

#include "Scourge.h"
#include "BallBuster.h"
#include "ExternalData.h"
#include "PlayerObj.h"
#include "Trace.h"
#include "ServerShell.h"
#include "Sound.h"

static int	s_nAmmoPerShot = 2;		// 0x101328bc


ScourgeWeapon::ScourgeWeapon(CPlayerObj *pPlayer)
{
	m_pType = &g_Scourge;
	SetPlayer(pPlayer);

	float fAmmoPerShot;
	g_ExternalData.GetFloat("Scourge", "AmmoPerShot", &fAmmoPerShot);
	s_nAmmoPerShot = (int)fAmmoPerShot;
}


bool ScourgeWeapon::Attack(WeaponAttack *pAttack)
{
	if(!PlayerWeapon::Attack(pAttack))
		return false;

	Lash(&pAttack->m_Aim, m_pPlayer->m_hObject);
	return true;
}


void ScourgeWeapon::Lash(AimFrame *pAim, HOBJECT hIgnore)
{
	DBYTE nHitFlags = 0;
	bool bUseAmmo = false;
	bool bHit = false;

	m_Counter.Start();

	TraceInfo hit;
	DVector vDir = pAim->m_vForward;
	DVector vPos = pAim->m_vPos;
	hit.TraceDir(vPos, vDir, 4000.0f, INTERSECT_OBJECTS | 0x0c, FilterObject, hIgnore, 0x40c3);

	CBaseClass *pHit = GetObjectOf(hit.m_hObject);
	CBallBuster *pBall = CBallBuster::FromObject(pHit);
	if(pBall)
	{
		AimFrame aim = *pAim;
		aim.m_vPos = hit.m_vPoint;
		if(pBall->ReflectShot(&aim))
		{
			Lash(&aim, pBall->m_hObject);
			pHit = 0;
			nHitFlags = 1;
			if(GetAmmo() >= s_nAmmoPerShot)
				bUseAmmo = true;
		}
	}

	HOBJECT hWorld = 0;
	g_pPhysicsLT->GetWorldObject(&hWorld);

	// Without ammo, the whip is short and weak.
	float fScale = 1.0f;
	if(pHit || hit.m_hObject == hWorld)
	{
		if(GetAmmo() >= s_nAmmoPerShot)
		{
			bHit = true;
			bUseAmmo = true;
		}
		else if(hit.m_fDist <= m_pType->m_fReach)
		{
			bHit = true;
			fScale = 0.1f;
		}
	}

	if(hit.m_hObject != hWorld && bHit)
	{
		m_Counter.OnHit(pHit);
		DamageInfo damage(m_pType->GetDamage() * fScale, pAim->m_vForward, hit.m_vPoint, 0, m_pPlayer->m_hObject, 1, 0);
		DoDamage(pHit, &damage);
		nHitFlags |= 1;
	}

	if(bUseAmmo)
	{
		UseAmmo(s_nAmmoPerShot);

		HMESSAGEWRITE hMessage;
		if(!g_pServerShell->m_GameInfo.m_nType)
			hMessage = g_pServerDE->StartInstantSpecialEffectMessage(&pAim->m_vPos);
		else
			hMessage = g_pServerDE->StartInstantSpecialEffectMessage(&pAim->m_vPos, m_pPlayer->m_hClient, DTRUE);
		g_pServerDE->WriteToMessageByte(hMessage, 0x40);
		g_pServerDE->WriteToMessageByte(hMessage, 2);
		DBYTE nClient = (DBYTE)g_pServerDE->GetClientID(m_pPlayer->m_hClient);
		g_pServerDE->WriteToMessageByte(hMessage, nClient);
		DVector vStart = pAim->m_vRight * 10.0f + pAim->m_vPos;
		g_pServerDE->WriteToMessageVector(hMessage, &vStart);
		DVector vPoint = hit.m_vPoint;
		g_pServerDE->WriteToMessageVector(hMessage, &vPoint);
		DVector vNormal = hit.m_Plane.m_Normal;
		g_pServerDE->WriteToMessageVector(hMessage, &vNormal);
		g_pServerDE->WriteToMessageDWord(hMessage, (DDWORD)hit.m_hPoly);
		g_pServerDE->WriteToMessageByte(hMessage, nHitFlags);
		g_pServerDE->EndMessage(hMessage);
	}
	else
	{
		SoundInfo sound;
		sound.Play3D(m_pType->m_pSounds[6], &hit.m_vPoint, 1, SOUNDRADIUS_LARGE, 0);
	}

	m_Counter.Stop();
}
