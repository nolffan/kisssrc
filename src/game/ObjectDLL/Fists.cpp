// Fists.cpp -- the fists.
//
// object.lto 0x10056170 to 0x10056970. The names are ours.

#include <stdio.h>
#include "Fists.h"
#include "BaseAI.h"
#include "PlayerObj.h"
#include "Random.h"
#include "Trace.h"
#include "Sound.h"


FistsWeapon::FistsWeapon(CPlayerObj *pPlayer)
{
	m_pType = &g_Fists;
	SetPlayer(pPlayer);
	m_nAttacks = 0;
}


bool FistsWeapon::Attack(WeaponAttack *pAttack)
{
	CBaseClass *pIgnore = (CBaseClass*)m_pPlayer;
	TraceInfo hit;
	CBaseClass *pHit = 0;
	DVector vPos = pAttack->m_Aim.m_vPos;
	float fReach = m_pType->m_fReach;

	if(!PlayerWeapon::Attack(pAttack))
		return false;

	m_Counter.Start();
	m_nAttacks++;

	// The second ray is above the first ray.
	for(int i = 0; i < 2; i++)
	{
		HOBJECT hIgnore = pIgnore ? pIgnore->m_hObject : m_pPlayer->m_hObject;
		hit.TraceDir(vPos, pAttack->m_Aim.m_vForward, fReach, INTERSECT_OBJECTS | 0x0e, FilterObject, hIgnore, 0x4043);

		HOBJECT hHit = hit.m_hObject;
		pHit = (CBaseClass*)CBaseAI::FromHandle(hHit);
		if(!pHit)
		{
			hHit = hit.m_hObject;
			pHit = (CBaseClass*)CPlayerObj::FromHandle(hHit);
		}
		if(pHit)
			break;
		vPos.y += 10.0f;
	}

	if(pHit)
	{
		float fDamage = m_pType->GetDamage();
		m_Counter.OnHit(pHit);
		DamageInfo damage(fDamage, pAttack->m_Aim.m_vForward, hit.m_vPoint, 0, m_pPlayer->m_hObject, 1, 0);
		DoDamage(pHit, &damage);

		SoundInfo sound;
		char name[128];
		sprintf(name, "%s", m_pType->m_pSounds[RandomInt(3) + 5]);
		DVector vSound;
		g_pServerDE->GetObjectPos(pHit->m_hObject, &vSound);
		sound.Play3D(name, &vSound, 0, SOUNDRADIUS_LARGE, 0);
	}

	m_Counter.Stop();
	return true;
}
