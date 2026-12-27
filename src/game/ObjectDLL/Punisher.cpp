// Punisher.cpp -- the axe of the Demon.
//
// object.lto 0x10059e30 to 0x1005aad0. The names are ours.

#include <stdio.h>
#include "Punisher.h"
#include "BaseAI.h"
#include "Door.h"
#include "PlayerObj.h"
#include "Random.h"
#include "Trace.h"
#include "Sound.h"
#include "Spawner.h"
#include "VectorNorm.h"
#include "Window.h"

#define SWING_ANGLE		50.0f


PunisherWeapon::PunisherWeapon(CPlayerObj *pPlayer)
{
	m_pType = &g_Punisher;
	SetPlayer(pPlayer);
}


bool PunisherWeapon::SelectReady(bool bSend)
{
	if(!PlayerWeapon::SelectReady(bSend))
		return false;

	m_bSwing = false;
	return true;
}


bool PunisherWeapon::Attack(WeaponAttack *pAttack)
{
	if(!PlayerWeapon::Attack(pAttack))
		return false;

	m_bSwing = true;
	m_nHits = 0;
	m_fSwingLeft = m_pType->m_nShots * m_pType->m_fStepTime;
	m_fNextStep = 0.0f;
	m_fAngle = SWING_ANGLE;
	m_Counter.Start();
	m_bWallSound = false;
	return true;
}


void PunisherWeapon::Update(float fTime)
{
	PlayerWeapon::Update(fTime);
	if(m_bSwing)
		Swing(fTime);
}


void PunisherWeapon::Swing(float fTime)
{
	m_fNextStep -= fTime;

	while(m_fNextStep <= 0.0f)
	{
		AimFrame aim(&m_pPlayer->m_vAimPos, &m_pPlayer->m_rAimRot);
		g_pServerDE->EulerRotateY(&aim.m_rRot, DEG_TO_RAD(m_fAngle));
		g_pServerDE->GetRotationVectors(&aim.m_rRot, &aim.m_vUp, &aim.m_vRight, &aim.m_vForward);
		Hit(aim, 0);

		float fStep = (float)((int)(SWING_ANGLE * 2.0f) / m_pType->m_nShots);
		m_fAngle -= fStep;
		m_fNextStep += m_pType->m_fStepTime;
		m_fSwingLeft -= m_pType->m_fStepTime;
		if(m_fSwingLeft < m_pType->m_fStepTime)
		{
			m_bSwing = false;
			m_Counter.Stop();
			return;
		}
	}
}


bool PunisherWeapon::Hit(AimFrame aim, int nDepth)
{
	TraceInfo hit;
	CBaseClass *pIgnore = (CBaseClass*)m_pPlayer;
	CBaseClass *pHit = 0;
	DVector vPos = aim.m_vPos;
	float fLeft = m_pType->m_fReach;
	int nTries = 0;
	bool bWorld = false;
	bool bDoor = false;
	bool bFlesh = false;

	// The ray goes through an object that this swing hit before.
	do
	{
		HOBJECT hIgnore = pIgnore ? pIgnore->m_hObject : m_pPlayer->m_hObject;
		nTries++;
		hit.TraceDir(vPos, aim.m_vForward, fLeft, INTERSECT_OBJECTS | 0x0c, FilterObject, hIgnore, 0x4443);

		HOBJECT hHit = hit.m_hObject;
		pHit = CBaseClass::FromHandle(hHit);
		if(hit.m_hObject != m_pPlayer->m_hObject)
		{
			if(CDoor::FromObject(pHit) || CWindow::FromObject(pHit))
				break;

			if(g_pServerDE->GetWorldObject() == hit.m_hObject)
			{
				bWorld = true;
				break;
			}

			for(int i = 0; i < m_nHits; i++)
			{
				if(pHit == m_pHits[i])
					break;
			}
			if(i == m_nHits && pHit)
			{
				m_pHits[m_nHits] = pHit;
				m_nHits++;
				break;
			}

			fLeft -= hit.m_fDist;
			vPos = hit.m_vPoint;
			pIgnore = pHit;
			pHit = 0;
		}
		else
		{
			pHit = 0;
			break;
		}
	}
	while(nTries < 2 && fLeft > 0.0f);

	if(pHit)
	{
		float fDamage = m_pType->GetDamage();
		DVector vDir;
		vDir = -aim.m_vRight;
		vDir += aim.m_vForward * Random(0.1f, 0.3f);
		Normalize(&vDir);
		m_Counter.OnHit(pHit);
		DamageInfo damage(fDamage, vDir, hit.m_vPoint, 0, m_pPlayer->m_hObject, 1, 0);
		DoDamage(pHit, &damage);

		HOBJECT hObject = hit.m_hObject;
		if(CBaseAI::FromHandle(hObject))
			bFlesh = true;
		hObject = hit.m_hObject;
		if(CDoor::FromHandle(hObject))
			bDoor = true;
		hObject = hit.m_hObject;
		if(CSpawner::FromHandle(hObject))
			bFlesh = true;

		if(!bDoor)
			goto Flesh;
	}
	else
	{
		if(nDepth < 1)
		{
			// Try one time more, below the first ray.
			aim.m_vPos.y -= 25.0f;
			Hit(aim, nDepth + 1);
			return true;
		}
		if(!bWorld)
			return true;
	}

	if(!m_bWallSound)
	{
		SoundInfo sound;
		char name[128];
		sprintf(name, "%s", m_pType->m_pSounds[RandomInt(2) + 9]);
		DVector vSound = hit.m_vPoint;
		sound.Play3D(name, &vSound, 0, SOUNDRADIUS_LARGE, 0);
		m_bWallSound = true;
		return true;
	}

Flesh:
	if(bFlesh)
	{
		SoundInfo sound;
		char name[128];
		sprintf(name, "%s", m_pType->m_pSounds[RandomInt(3) + 5]);
		DVector vSound;
		g_pServerDE->GetObjectPos(pHit->m_hObject, &vSound);
		sound.Play3D(name, &vSound, 0, SOUNDRADIUS_LARGE, 0);
	}

	return true;
}
