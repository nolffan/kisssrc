// Fists.cpp -- the fists.
//
// object.lto 0x10056170 to 0x10056970. The names are ours.

#include <stdio.h>
#include "Fists.h"
#include "BaseAI.h"
#include "PlayerObj.h"
#include "Random.h"
#include "RayCast.h"
#include "Sound.h"

static WeaponModel g_FistsModels[] =
{
	{
		"models/weapons/fists/fists.abc",
		"skins/weapons/fists/fists.dtx",
		{
			{"ready"}, {"away"}, {"attacka"}, {"amba"}, {0},
			{WEAPONLIST_END}
		}
	},
	{
		0,
		0,
		{
			{WEAPONLIST_END}
		}
	},
	{WEAPONLIST_END}
};

static char *g_FistsSprites[] =
{
	"",
	WEAPONLIST_END
};

static char *g_FistsSounds[] =
{
	0,
	0,
	"sounds/weapons/fists/attack.wav",
	0,
	0,
	"sounds/weapons/fists/fisthit1.wav",
	"sounds/weapons/fists/fisthit2.wav",
	"sounds/weapons/fists/fisthit3.wav",
	"sounds/weapons/fists/fisthit4.wav",
	WEAPONLIST_END
};


FistsType g_Fists;


// The constructor writes to the global object, not to this.
FistsType::FistsType()
{
	g_Fists.m_nID = ITEM_FISTS;
	g_Fists.m_nAmmo = 0;
	g_Fists.m_Unknown08 = -1;
	g_Fists.m_Unknown0c = true;
	g_Fists.m_Unknown10 = 0;
	g_Fists.m_Unknown20 = DVector(8.0f, 8.0f, 8.0f);
	g_Fists.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_Fists.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_Fists.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_Fists.m_Unknown44 = 0.1f;
	g_Fists.m_Unknown4c = 0.0f;
	g_Fists.m_Unknown50 = DVector(1.0f, 0.549f, 0.0196f);
	g_Fists.m_Unknown74 = 0.0f;
	g_Fists.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_Fists.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_Fists.m_Unknown90 = 0.25f;
	g_Fists.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_Fists.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_Fists.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_Fists.m_Unknownb8 = 0.1f;
	g_Fists.m_Unknownbc = 2;
	g_Fists.m_Unknownc0 = 0;
	g_Fists.m_Unknownc4 = 0;
	g_Fists.m_nAmmoPerShot = 0;
	g_Fists.m_nShots = 1;
	g_Fists.m_fStepTime = 0.01f;
	g_Fists.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_Fists.m_fReach = 100.0f;
	g_Fists.m_fMinDamage = 2.0f;
	g_Fists.m_fMaxDamage = 8.0f;
	g_Fists.m_Unknownf0 = false;
	g_Fists.m_Unknownf1 = false;
	g_Fists.m_fRefireTime = 0.157f;
	g_Fists.m_pModels = g_FistsModels;
	g_Fists.m_pSprites = g_FistsSprites;
	g_Fists.m_pSounds = g_FistsSounds;
	ClearAnims();
}


FistsWeapon::FistsWeapon(CPlayerObj *pPlayer)
{
	m_pType = &g_Fists;
	SetPlayer(pPlayer);
	m_nAttacks = 0;
}


bool FistsWeapon::Attack(WeaponAttack *pAttack)
{
	CBaseClass *pIgnore = (CBaseClass*)m_pPlayer;
	RayHit hit;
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
		hit.Cast(vPos, pAttack->m_Aim.m_vForward, fReach, INTERSECT_OBJECTS | 0x0e, FilterObject, hIgnore, 0x4043);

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
