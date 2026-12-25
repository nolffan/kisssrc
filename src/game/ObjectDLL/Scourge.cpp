// Scourge.cpp -- the whip.
//
// object.lto 0x1005aad0 to 0x1005b550. The names are ours.

#include "Scourge.h"
#include "BallBuster.h"
#include "ExternalData.h"
#include "PlayerObj.h"
#include "RayCast.h"
#include "ServerShell.h"
#include "Sound.h"

static int	s_nAmmoPerShot = 2;		// 0x101328bc

static WeaponModel g_ScourgeModels[] =
{
	{
		"models/weapons/scourge/scourge.abc",
		"skins/weapons/scourge/scourge.dtx",
		{
			{"ready"}, {"away"}, {"attacka"}, {"amba"}, {"ambc"},
			{"grapplepull"}, {"attackb"}, {"attackc"}, {"attackd"}, {WEAPONLIST_END}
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

static char *g_ScourgeSprites[] =
{
	"",
	"sprites/weapons/scourge/whip.spr",
	"sprites/weapons/scourge/scourgehit.spr",
	"sprites/weapons/scourge/scourgetrail.spr",
	WEAPONLIST_END
};

static char *g_ScourgeSounds[] =
{
	0,
	0,
	"sounds/weapons/scourge/swish.wav",
	0,
	0,
	"sounds/weapons/scourge/crack.wav",
	"sounds/weapons/scourge/noammo.wav",
	"sounds/weapons/scourge/grapple1.wav",
	"sounds/weapons/scourge/grapple2.wav",
	"sounds/weapons/scourge/swish.wav",
	"sounds/weapons/scourge/reload.wav",
	WEAPONLIST_END
};


ScourgeType g_Scourge;


// The constructor writes to the global object, not to this.
ScourgeType::ScourgeType()
{
	g_Scourge.m_nID = ITEM_SCOURGE;
	g_Scourge.m_nAmmo = 20;
	g_Scourge.m_Unknown08 = -1;
	g_Scourge.m_Unknown0c = true;
	g_Scourge.m_Unknown10 = 0;
	g_Scourge.m_Unknown20 = DVector(2.0f, 2.0f, 2.0f);
	g_Scourge.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_Scourge.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_Scourge.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_Scourge.m_Unknown44 = 0.1f;
	g_Scourge.m_Unknown4c = 0.0f;
	g_Scourge.m_Unknown50 = DVector(1.0f, 0.549f, 0.0196f);
	g_Scourge.m_Unknown74 = 0.0f;
	g_Scourge.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_Scourge.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_Scourge.m_Unknown90 = 0.25f;
	g_Scourge.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_Scourge.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_Scourge.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_Scourge.m_Unknownb8 = 0.1f;
	g_Scourge.m_Unknownbc = 1;
	g_Scourge.m_Unknownc0 = 0;
	g_Scourge.m_Unknownc4 = 0;
	g_Scourge.m_nAmmoPerShot = 0;
	g_Scourge.m_nShots = 10;
	g_Scourge.m_fStepTime = 0.01f;
	g_Scourge.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_Scourge.m_fReach = 100.0f;
	g_Scourge.m_fMinDamage = 5.0f;
	g_Scourge.m_fMaxDamage = 20.0f;
	g_Scourge.m_Unknownf0 = false;
	g_Scourge.m_Unknownf1 = true;
	g_Scourge.m_fRefireTime = 0.657f;
	g_Scourge.m_pModels = g_ScourgeModels;
	g_Scourge.m_pSprites = g_ScourgeSprites;
	g_Scourge.m_pSounds = g_ScourgeSounds;
	ClearAnims();
}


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

	RayHit hit;
	DVector vDir = pAim->m_vForward;
	DVector vPos = pAim->m_vPos;
	hit.Cast(vPos, vDir, 4000.0f, INTERSECT_OBJECTS | 0x0c, FilterObject, hIgnore, 0x40c3);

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
