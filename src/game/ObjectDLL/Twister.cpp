// Twister.cpp -- the lightning weapon of the Celestial.
//
// object.lto 0x1005ed50 to 0x1005fbd0. The names are ours.

#include <math.h>
#include "Twister.h"
#include "BaseAI.h"
#include "ExternalData.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "SphereList.h"
#include "VectorNorm.h"

#define TWISTER_NO_TARGET		99999.0f

// From the external data.
static float	s_fDamageRange = 256.0f;		// 0x101333e8
static float	s_fMaxDamageList = 4.0f;		// 0x101333ec: not more than 5

static WeaponModel g_TwisterModels[] =
{
	{
		"models/weapons/twister/twister.abc",
		"skins/weapons/twister/twister.dtx",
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

static char *g_TwisterSprites[] =
{
	"",
	"sprites/weapons/twister/twisterline.spr",
	WEAPONLIST_END
};

static char *g_TwisterSounds[] =
{
	0,
	0,
	"sounds/weapons/twister/attack.wav",
	0,
	0,
	"sounds/weapons/twister/twisterzap1.wav",
	"sounds/weapons/twister/twisterzap2.wav",
	"sounds/weapons/twister/twisterzap3.wav",
	WEAPONLIST_END
};


TwisterType g_Twister;


// The constructor writes to the global object, not to this.
TwisterType::TwisterType()
{
	g_Twister.m_nID = ITEM_TWISTER;
	g_Twister.m_nAmmo = 0;
	g_Twister.m_Unknown08 = 2;
	g_Twister.m_Unknown0c = false;
	g_Twister.m_Unknown10 = 32;
	g_Twister.m_Unknown20 = DVector(8.0f, 8.0f, 8.0f);
	g_Twister.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_Twister.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_Twister.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_Twister.m_Unknown44 = 0.1f;
	g_Twister.m_Unknown4c = 0.0f;
	g_Twister.m_Unknown50 = DVector(1.0f, 0.549f, 0.0196f);
	g_Twister.m_Unknown74 = 0.0f;
	g_Twister.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_Twister.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_Twister.m_Unknown90 = 0.25f;
	g_Twister.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_Twister.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_Twister.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_Twister.m_Unknownb8 = 0.1f;
	g_Twister.m_Unknownbc = 1;
	g_Twister.m_Unknownc0 = 0;
	g_Twister.m_Unknownc4 = 0;
	g_Twister.m_nAmmoPerShot = 0;
	g_Twister.m_nShots = 10;
	g_Twister.m_fStepTime = 0.01f;
	g_Twister.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_Twister.m_fReach = 100.0f;
	g_Twister.m_fMinDamage = 2.0f;
	g_Twister.m_fMaxDamage = 8.0f;
	g_Twister.m_Unknownf0 = true;
	g_Twister.m_Unknownf1 = false;
	g_Twister.m_fRefireTime = 0.1f;
	g_Twister.m_pModels = g_TwisterModels;
	g_Twister.m_pSprites = g_TwisterSprites;
	g_Twister.m_pSounds = g_TwisterSounds;
	ClearAnims();
}


TwisterWeapon::TwisterWeapon(CPlayerObj *pPlayer)
{
	m_pType = &g_Twister;
	SetPlayer(pPlayer);

	g_ExternalData.GetFloat("Twister", "DamageRange", &s_fDamageRange);
	g_ExternalData.GetFloat("Twister", "MaxDamageList", &s_fMaxDamageList);
	if(s_fMaxDamageList > MAX_TWISTER_TARGETS)
		s_fMaxDamageList = MAX_TWISTER_TARGETS;
}


void TwisterWeapon::Unknown0()
{
	ReleaseTargets();
	m_bFire = m_bFired = false;
}


// Draco has the same function.
bool TwisterWeapon::Select(int nWeapon, bool bSend)
{
	if(!PlayerWeapon::Select(nWeapon, bSend))
		return false;

	Unknown0();
	return true;
}


bool TwisterWeapon::SelectReady(bool bSend)
{
	if(!PlayerWeapon::SelectReady(bSend))
		return false;

	m_bFire = false;
	m_bFired = false;
	for(int i = 0; i < MAX_TWISTER_TARGETS; i++)
		m_hTargets[i].Clear();
	return true;
}


bool TwisterWeapon::Attack(WeaponAttack *pAttack)
{
	if(!PlayerWeapon::Attack(pAttack))
		return false;

	if(!m_bFire)
	{
		m_Counter.Start();
		m_ShotTimer.Start(0.5f);
	}
	m_bFire = true;
	return true;
}


void TwisterWeapon::StopAttack()
{
	m_bFire = false;
}


void TwisterWeapon::Update(float fTime)
{
	PlayerWeapon::Update(fTime);

	if(m_bFire)
	{
		if(!g_bFreeAmmo)
		{
			int nAmmo = m_pType->m_nAmmoPerShot;
			if(GetAmmo() < nAmmo)
				return;
			UseAmmo(nAmmo);
		}

		double fWhole;
		m_pPlayer->m_fCharge = (float)modf(m_pPlayer->m_ChaosHeartTimer.GetElapsed(), &fWhole);
		DamageTargets(fTime);
		m_bFired = true;
	}
	else if(m_bFired)
	{
		Unknown0();
		m_bFired = false;
	}
}


// Puts an object in a list. The nearest object is the first.
#define INSERT_TARGET(list, count) \
	{ \
		for(i = 0; i < s_fMaxDamageList; i++) \
		{ \
			if(fDist < list[i].m_fDist) \
				break; \
		} \
		if(i < s_fMaxDamageList) \
		{ \
			for(int j = (int)s_fMaxDamageList - 1; j > i; j--) \
				list[j] = list[j - 1]; \
			list[i].m_fDist = fDist; \
			list[i].m_vPos = vObject; \
			list[i].m_vDir = vDir; \
			list[i].m_pObject = pObject; \
			if(count < s_fMaxDamageList) \
				count++; \
		} \
	}


void TwisterWeapon::DamageTargets(float fTime)
{
	if(m_ShotTimer.IsDone(fTime))
	{
		m_ShotTimer.Start(0.5f - m_ShotTimer.m_fOver);
		m_Counter.Stop();
		m_Counter.Start();
	}

	DBYTE nClient = (DBYTE)g_pServerDE->GetClientID(m_pPlayer->m_hClient);
	TwisterTarget late[MAX_TWISTER_TARGETS];
	int nLate = 0;
	int nTargets = 0;
	int i, j;
	for(i = 0; i < MAX_TWISTER_TARGETS; i++)
	{
		m_Targets[i].m_fDist = TWISTER_NO_TARGET;
		late[i].m_fDist = TWISTER_NO_TARGET;
		m_Targets[i].m_pObject = 0;
		late[i].m_pObject = 0;
	}

	DVector vPos = m_pPlayer->m_vAimPos;
	DVector vForward;
	((Rotation*)&m_pPlayer->m_rAimRot)->GetForward(&vForward);
	float fRange = s_fDamageRange;
	if(m_pPlayer->m_Unknown19c == 1 || m_pPlayer->m_Unknown19c == 2)
		fRange = s_fDamageRange * 4.0f;

	SphereList list(&vPos, fRange);
	HOBJECT hObject = 0;
	while(list.Next(&hObject))
	{
		if(hObject == m_pPlayer->m_hObject)
			continue;
		CBaseClass *pObject = CBaseClass::FromHandle(hObject);
		if(!pObject || !pObject->Unknown22())
			continue;

		DVector vObject;
		g_pServerDE->GetObjectPos(pObject->m_hObject, &vObject);
		DVector vDir;
		vDir = vObject - vPos;
		float fDist = VEC_MAG(vDir);
		Normalize(&vDir);
		if(g_Twister.IsBlocked(vPos, vObject, hObject))
			continue;
		if(VEC_DOT(vForward, vDir) < 0.707f)
			continue;

		CBaseAI *pAI = CBaseAI::FromHandle(hObject);
		if(pAI && pAI->Unknown24())
			INSERT_TARGET(late, nLate)
		else
			INSERT_TARGET(m_Targets, nTargets)
	}

	// The second list gets the places that are free.
	for(i = 0; i < nLate && nTargets < s_fMaxDamageList; i++)
	{
		m_Targets[nTargets] = late[i];
		nTargets++;
	}

	for(i = 0; i < nTargets; i++)
	{
		float fDamage = g_Twister.GetDamage() * fTime;
		m_Counter.OnHit(m_Targets[i].m_pObject);
		DamageInfo damage(fDamage, m_Targets[i].m_vDir, m_Targets[i].m_vPos, 0, m_pPlayer->m_hObject, 8, 0);
		DoDamage(m_Targets[i].m_pObject, &damage);
	}

	// Tell the clients the objects that are not targets now, and the new targets.
	for(i = 0; i < MAX_TWISTER_TARGETS; i++)
	{
		for(j = 0; j < MAX_TWISTER_TARGETS; j++)
		{
			if(m_Targets[j].m_pObject && m_Targets[j].m_pObject->m_hObject == m_hTargets[i].m_hObject)
				break;
		}
		if(j == MAX_TWISTER_TARGETS && m_hTargets[i].m_hObject)
		{
			ObjectMessage msg(0);
			msg.WriteByte(0x40);
			msg.WriteByte(0x0a);
			msg.WriteByte(nClient);
			msg.WriteObject(m_hTargets[i].m_hObject);
			msg.SendSFX(vPos);
		}

		CBaseClass *pTarget = m_Targets[i].m_pObject;
		for(j = 0; j < MAX_TWISTER_TARGETS; j++)
		{
			if(pTarget && m_hTargets[j].m_hObject == pTarget->m_hObject)
				break;
		}
		if(j == MAX_TWISTER_TARGETS && pTarget)
		{
			ObjectMessage msg(0);
			msg.WriteByte(0x40);
			msg.WriteByte(9);
			msg.WriteByte(nClient);
			msg.WriteObject(m_Targets[i].m_pObject->m_hObject);
			msg.SendSFX(vPos);
		}
	}

	for(i = 0; i < MAX_TWISTER_TARGETS; i++)
	{
		if(m_Targets[i].m_pObject)
			m_hTargets[i].Set(m_Targets[i].m_pObject);
		else
			m_hTargets[i].Clear();
	}
}


void TwisterWeapon::ReleaseTargets()
{
	DVector vPos = m_pPlayer->m_vAimPos;
	DBYTE nClient = (DBYTE)g_pServerDE->GetClientID(m_pPlayer->m_hClient);

	for(int i = 0; i < MAX_TWISTER_TARGETS; i++)
	{
		if(m_hTargets[i].m_hObject)
		{
			ObjectMessage msg(0);
			msg.WriteByte(0x40);
			msg.WriteByte(0x0a);
			msg.WriteByte(nClient);
			msg.WriteObject(m_hTargets[i].m_hObject);
			msg.SendSFX(vPos);
			m_hTargets[i].Clear();
		}
	}
}
