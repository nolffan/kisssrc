// BeastClaws.cpp -- the claws of the Beast King.
//
// object.lto 0x10053f40 to 0x10054c80. The names are ours.

#include <stdio.h>
#include "BeastClaws.h"
#include "BaseAI.h"
#include "Door.h"
#include "PlayerObj.h"
#include "Random.h"
#include "RayCast.h"
#include "Sound.h"
#include "Spawner.h"
#include "VectorNorm.h"
#include "Window.h"

#define SWING_ANGLE		30.0f

static WeaponModel g_BeastClawsModels[] =
{
	{
		"models/weapons/beastclaws/beastclaws.abc",
		"skins/weapons/beastclaws/beastclaws.dtx",
		{
			{"ready"}, {"away"}, {"attack"}, {"amba"}, {"ambc"},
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

static char *g_BeastClawsSprites[] =
{
	"",
	WEAPONLIST_END
};

static char *g_BeastClawsSounds[] =
{
	0,
	0,
	"sounds/weapons/beastclaws/attack.wav",
	0,
	0,
	"sounds/weapons/beastclaws/hit1.wav",
	"sounds/weapons/beastclaws/hit2.wav",
	"sounds/weapons/beastclaws/hit3.wav",
	"sounds/weapons/beastclaws/hit4.wav",
	"sounds/weapons/beastclaws/clawwallhit1.wav",
	"sounds/weapons/beastclaws/clawwallhit2.wav",
	"sounds/weapons/beastclaws/clawwallhit3.wav",
	WEAPONLIST_END
};


BeastClawsType g_BeastClaws;


// The constructor writes to the global object, not to this.
BeastClawsType::BeastClawsType()
{
	g_BeastClaws.m_nID = ITEM_BEASTCLAWS;
	g_BeastClaws.m_nAmmo = 0;
	g_BeastClaws.m_Unknown08 = 1;
	g_BeastClaws.m_Unknown0c = false;
	g_BeastClaws.m_Unknown10 = 0;
	g_BeastClaws.m_Unknown20 = DVector(8.0f, 8.0f, 8.0f);
	g_BeastClaws.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_BeastClaws.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_BeastClaws.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_BeastClaws.m_Unknown44 = 0.1f;
	g_BeastClaws.m_Unknown4c = 0.0f;
	g_BeastClaws.m_Unknown50 = DVector(1.0f, 0.549f, 0.0196f);
	g_BeastClaws.m_Unknown74 = 0.0f;
	g_BeastClaws.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_BeastClaws.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_BeastClaws.m_Unknown90 = 0.25f;
	g_BeastClaws.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_BeastClaws.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_BeastClaws.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_BeastClaws.m_Unknownb8 = 0.1f;
	g_BeastClaws.m_Unknownbc = 1;
	g_BeastClaws.m_Unknownc0 = 0;
	g_BeastClaws.m_Unknownc4 = 0;
	g_BeastClaws.m_nAmmoPerShot = 0;
	g_BeastClaws.m_nShots = 10;
	g_BeastClaws.m_fStepTime = 0.01f;
	g_BeastClaws.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_BeastClaws.m_fReach = 100.0f;
	g_BeastClaws.m_fMinDamage = 2.0f;
	g_BeastClaws.m_fMaxDamage = 8.0f;
	g_BeastClaws.m_Unknownf0 = false;
	g_BeastClaws.m_Unknownf1 = false;
	g_BeastClaws.m_fRefireTime = 0.2f;
	g_BeastClaws.m_pModels = g_BeastClawsModels;
	g_BeastClaws.m_pSprites = g_BeastClawsSprites;
	g_BeastClaws.m_pSounds = g_BeastClawsSounds;
	ClearAnims();
}


BeastClawsWeapon::BeastClawsWeapon(CPlayerObj *pPlayer)
{
	m_pType = &g_BeastClaws;
	SetPlayer(pPlayer);
}


bool BeastClawsWeapon::SelectReady(bool bSend)
{
	if(!PlayerWeapon::SelectReady(bSend))
		return false;

	m_bSwing = false;
	m_bSide = true;
	return true;
}


bool BeastClawsWeapon::Attack(WeaponAttack *pAttack)
{
	if(!PlayerWeapon::Attack(pAttack))
		return false;

	m_bSwing = true;
	m_nHits = 0;
	m_fSwingLeft = m_pType->m_nShots * m_pType->m_fStepTime;
	m_fNextStep = 0.0f;
	m_fAngle = SWING_ANGLE;
	m_bSide ^= 1;
	if(m_bSide)
		m_fAngle = -SWING_ANGLE;
	else
		m_Counter.Start();
	m_bWallSound = false;
	return true;
}


void BeastClawsWeapon::Update(float fTime)
{
	PlayerWeapon::Update(fTime);
	if(m_bSwing)
		Swing(fTime);
}


void BeastClawsWeapon::Swing(float fTime)
{
	m_fNextStep -= fTime;

	while(m_fNextStep <= 0.0f)
	{
		AimFrame aim;
		aim.Set(&m_pPlayer->m_vAimPos, &m_pPlayer->m_rAimRot);
		g_pServerDE->EulerRotateY(&aim.m_rRot, DEG_TO_RAD(m_fAngle));
		g_pServerDE->GetRotationVectors(&aim.m_rRot, &aim.m_vUp, &aim.m_vRight, &aim.m_vForward);
		Hit(aim, 0);

		float fStep = (float)((int)(SWING_ANGLE * 2.0f) / m_pType->m_nShots);
		if(m_bSide)
			fStep = -fStep;
		m_fAngle -= fStep;
		m_fNextStep += m_pType->m_fStepTime;
		m_fSwingLeft -= m_pType->m_fStepTime;
		if(m_fSwingLeft < m_pType->m_fStepTime)
		{
			m_bSwing = false;
			if(m_bSide)
				m_Counter.Stop();
			return;
		}
	}
}


bool BeastClawsWeapon::Hit(AimFrame aim, int nDepth)
{
	RayHit hit;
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
		hit.Cast(vPos, aim.m_vForward, fLeft, INTERSECT_OBJECTS | 0x0c, FilterObject, hIgnore, 0x40c3);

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
		if(m_bSide)
			vDir = -vDir;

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
