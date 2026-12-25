// Stargaze.cpp -- the star weapon of the Starbearer.
//
// object.lto 0x1005c840 to 0x1005e040. The names are ours, but for
// stargazeProjectile_t.

#include <math.h>
#include "Stargaze.h"
#include "BaseAI.h"
#include "ClassName.h"
#include "ExternalData.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"
#include "Sound.h"
#include "SphereList.h"
#include "VectorNorm.h"

#define STARGAZE_UPDATE			0.05f
#define STARGAZE_NO_TARGET		99999.0f
#define USRFLG2_STARGAZE		0x4000000	// a star falls on the object; the client clears the flag (not checked)

// From the external data.
static float	s_fDamageDist = 1000.0f;		// 0x10132ca8
static float	s_fMaxToDamage = 5.0f;			// 0x10132cac: not more than 20

static WeaponModel g_StargazeModels[] =
{
	{
		"models/weapons/stargaze/stargaze.abc",
		"skins/weapons/spiritlance/spiritlance.dtx",
		{
			{"ready"}, {"away"}, {"attack"}, {0}, {"ambc"},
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

static char *g_StargazeSprites[] =
{
	"sprites/weapons/zerocannon/zeroflash.spr",
	"sprites/weapons/stargaze/center.spr",
	"sprites/weapons/stargaze/star.spr",
	"sprites/weapons/stargaze/firefly.spr",
	"sprites/weapons/stargaze/shockwave.spr",
	"sprites/weapons/stargaze/blast.spr",
	WEAPONLIST_END
};

static char *g_StargazeSounds[] =
{
	0,
	0,
	"sounds/weapons/stargaze/attack.wav",
	0,
	"sounds/weapons/stargaze/ambient.wav",
	"sounds/weapons/stargaze/explode.wav",
	WEAPONLIST_END
};


StargazeType g_Stargaze;


// The constructor writes to the global object, not to this.
StargazeType::StargazeType()
{
	g_Stargaze.m_nID = ITEM_STARGAZE;
	g_Stargaze.m_nAmmo = 18;
	g_Stargaze.m_Unknown08 = 0;
	g_Stargaze.m_Unknown0c = false;
	g_Stargaze.m_Unknown10 = 0;
	g_Stargaze.m_Unknown20 = DVector(4.0f, 4.0f, 4.0f);
	g_Stargaze.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_Stargaze.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_Stargaze.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_Stargaze.m_Unknown44 = 0.1f;
	g_Stargaze.m_Unknown4c = 0.3f;
	g_Stargaze.m_Unknown50 = DVector(0.2284f, 0.1019f, 0.2039f);
	g_Stargaze.m_Unknown5c = DVector(-3.0f, 0.0f, -2.0f);
	g_Stargaze.m_Unknown68 = DVector(-6.0f, 0.0f, 2.0f);
	g_Stargaze.m_Unknown74 = 0.0f;
	g_Stargaze.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_Stargaze.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_Stargaze.m_Unknown90 = 0.25f;
	g_Stargaze.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_Stargaze.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_Stargaze.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_Stargaze.m_Unknownb8 = 0.1f;
	g_Stargaze.m_Unknownbc = 1;
	g_Stargaze.m_Unknownc0 = 0;
	g_Stargaze.m_Unknownc4 = 200;
	g_Stargaze.m_nAmmoPerShot = 20;
	g_Stargaze.m_nShots = 9;
	g_Stargaze.m_fStepTime = 0.1f;
	g_Stargaze.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_Stargaze.m_fReach = 100.0f;
	g_Stargaze.m_fMinDamage = 2.0f;
	g_Stargaze.m_fMaxDamage = 8.0f;
	g_Stargaze.m_Unknownf0 = false;
	g_Stargaze.m_Unknownf1 = false;
	g_Stargaze.m_fRefireTime = 1.557f;
	g_Stargaze.m_pModels = g_StargazeModels;
	g_Stargaze.m_pSprites = g_StargazeSprites;
	g_Stargaze.m_pSounds = g_StargazeSounds;
	ClearAnims();
}


StargazeWeapon::StargazeWeapon(CPlayerObj *pPlayer)
{
	m_pType = &g_Stargaze;
	SetPlayer(pPlayer);

	g_ExternalData.GetFloat("Stargaze", "DamageDist", &s_fDamageDist);
	g_ExternalData.GetFloat("Stargaze", "MaxToDamaged", &s_fMaxToDamage);
	if(s_fMaxToDamage > MAX_STARGAZE_TARGETS)
		s_fMaxToDamage = MAX_STARGAZE_TARGETS;
}


// Galaxion, Stargaze and ZeroCannon have the same function.
bool StargazeWeapon::Attack(WeaponAttack *pAttack)
{
	if(!PlayerWeapon::Attack(pAttack))
		return false;

	Launch(m_pPlayer, pAttack, 1);
	return true;
}


BEGIN_CLASS(stargazeProjectile_t)
END_CLASS_DEFAULT_FLAGS(stargazeProjectile_t, CBaseClass, NULL, NULL, CF_HIDDEN)

IMPLEMENT_GAMECLASS(stargazeProjectile_t)


stargazeProjectile_t::stargazeProjectile_t() : CBaseClass(OT_MODEL)
{
}


CBaseClass* LaunchStargaze(CPlayerObj *pPlayer, WeaponAttack *pAttack, DBYTE nFlags)
{
	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_NORMAL;
	stargazeProjectile_t *pStars = stargazeProjectile_t::Create(&create);

	if(pStars)
	{
		g_pServerDE->SetNextUpdate(pStars->m_hObject, STARGAZE_UPDATE);
		pStars->m_Aim = pAttack->m_Aim;
		pStars->m_Timer.Start(10.0f);
		pStars->m_pWeapon = pPlayer->m_pWeapon;
		pStars->m_pWeapon->m_Counter.Start();
		pStars->m_hOwner.Set(pPlayer);
		pStars->m_nTargets = 0;
		pStars->m_fLastTime = g_pServerDE->GetTime();
		pStars->FindTargets(false);
		pStars->m_AimTimer.Start(1.0f);
	}

	return pStars;
}


// The first search finds the objects that are not alive. The second search is
// one second later. It keeps the objects that are still in front of the
// player, and adds the nearest characters.
void stargazeProjectile_t::FindTargets(bool bSecond)
{
	float fMinDot = (float)cos(DEG_TO_RAD(45.0f));
	int nTargets = 0;
	int nNew = 0;
	int nKeep = 0;
	StargazeTarget targets[MAX_STARGAZE_TARGETS];
	SphereList list(&m_Aim.m_vPos, s_fDamageDist);
	ObjectLink *pLink;
	HOBJECT hObject = 0;
	int i;

	while(pLink = list.GetNext())
	{
		bool bCharacter = false;
		hObject = pLink->m_hObject;
		CBaseClass *pObject = CBaseClass::FromHandle(hObject);

		if(CBaseAI::FromHandle(hObject) || IsClassName("CBossCharacter", hObject) ||
			IsClassName("CBaseSpawner", hObject) || CPlayerObj::FromHandle(hObject))
		{
			if(pObject->Unknown24())
				bCharacter = true;
		}
		else
		{
			if(!pObject)
				continue;
			bCharacter = true;
		}
		if(!pObject->Unknown22())
			continue;

		DVector vObject;
		g_pServerDE->GetObjectPos(hObject, &vObject);
		DVector vDir = vObject - m_Aim.m_vPos;
		float fDist = VEC_MAG(vDir);
		if(fDist > s_fDamageDist)
			continue;
		if(g_pServerDE->GetObjectUserFlags2(hObject) & USRFLG2_STARGAZE)
			continue;
		if(!bCharacter && pObject->Unknown24())
			continue;

		Normalize(&vDir);
		float fDot = VEC_DOT(vDir, m_Aim.m_vForward);
		if(fDot < fMinDot)
			continue;
		if(hObject == m_hOwner.m_hObject)
			continue;
		if(g_Stargaze.IsBlocked(m_Aim.m_vPos, vObject, hObject))
			continue;

		if(bCharacter)
		{
			if(!bSecond)
				continue;

			// Replace the farthest object.
			float fFar = 0.0f;
			int nFar = -1;
			for(i = 0; i < s_fMaxToDamage; i++)
			{
				if(fFar < targets[i].m_fDist)
				{
					fFar = targets[i].m_fDist;
					nFar = i;
				}
			}
			if(nFar == -1)
				continue;
			if(fDist < targets[nFar].m_fDist)
			{
				if(fFar == STARGAZE_NO_TARGET)
					nNew++;
				targets[nFar].m_hObject.Set(hObject);
				targets[nFar].m_fDist = fDist;
			}
		}
		else
		{
			float fFar = 0.0f;
			int nFar = -1;
			for(i = 0; i < s_fMaxToDamage; i++)
			{
				if(fFar < m_Targets[i].m_fDist)
				{
					fFar = m_Targets[i].m_fDist;
					nFar = i;
				}
			}
			if(nFar == -1)
				continue;
			if(fDist < m_Targets[nFar].m_fDist)
			{
				if(fFar == STARGAZE_NO_TARGET)
					nTargets++;

				if(bSecond)
				{
					for(i = 0; i < s_fMaxToDamage; i++)
					{
						if(m_Targets[i].m_hObject.m_hObject == hObject)
						{
							m_Targets[i].m_bKeep = true;
							nKeep++;
							break;
						}
					}
				}
				else
				{
					m_Targets[nFar].m_hObject.Set(hObject);
					m_Targets[nFar].m_fDist = fDist;
					m_Targets[nFar].m_bLate = false;
					if(fDot < 0.0f)
						m_Targets[nFar].m_fScale = 0.5f;
				}
			}
		}
	}

	if(bSecond)
	{
		// Move the objects to keep to the start of the list.
		int nOut = 0;
		for(i = 0; i < s_fMaxToDamage; i++)
		{
			if(nOut >= nKeep)
			{
				m_Targets[nOut].m_hObject.Clear();
				nOut++;
			}
			else if(m_Targets[i].m_bKeep)
			{
				if(i != nOut)
				{
					m_Targets[nOut].m_hObject.Set(m_Targets[i].m_hObject.m_hObject);
					m_Targets[nOut].m_fDist = m_Targets[i].m_fDist;
					m_Targets[nOut].m_bLate = m_Targets[i].m_bLate;
					m_Targets[nOut].m_bKeep = m_Targets[i].m_bKeep;
					m_Targets[nOut].m_fScale = m_Targets[i].m_fScale;
				}
				nOut++;
			}
		}
	}

	if(nNew && nKeep < s_fMaxToDamage)
	{
		// Add the new objects. The nearest is the first.
		for(i = nKeep; i < s_fMaxToDamage; i++)
		{
			float fNear = STARGAZE_NO_TARGET;
			int nNear = -1;
			for(int j = 0; j < nNew; j++)
			{
				if(fNear > targets[j].m_fDist)
				{
					fNear = targets[j].m_fDist;
					nNear = j;
				}
			}
			if(nNear == -1)
				break;

			m_Targets[i].m_fDist = fNear;
			m_Targets[i].m_hObject.Set(targets[nNear].m_hObject.m_hObject);
			m_Targets[i].m_bLate = true;
			m_Targets[i].m_bKeep = true;
			nTargets++;
			nKeep++;
			targets[nNear].m_fDist = STARGAZE_NO_TARGET;
		}
	}

	if(bSecond)
	{
		if(nKeep)
		{
			HMESSAGEWRITE hMessage = g_pServerDE->StartInstantSpecialEffectMessage(&m_Aim.m_vPos);
			g_pServerDE->WriteToMessageByte(hMessage, 0x40);
			g_pServerDE->WriteToMessageByte(hMessage, 4);
			g_pServerDE->WriteToMessageVector(hMessage, &m_Aim.m_vPos);
			g_pServerDE->WriteToMessageVector(hMessage, &m_Aim.m_vForward);
			g_pServerDE->WriteToMessageByte(hMessage, nKeep);
			for(i = 0; i < nKeep; i++)
			{
				if(!m_Targets[i].m_bKeep)
					m_Targets[i].m_hObject.Clear();
				else
				{
					HOBJECT hTarget = m_Targets[i].m_hObject.m_hObject;
					g_pServerDE->WriteToMessageObject(hMessage, hTarget);
					g_pServerDE->SetObjectUserFlags2(hTarget, g_pServerDE->GetObjectUserFlags2(hTarget) | USRFLG2_STARGAZE);
				}
			}
			g_pServerDE->EndMessage(hMessage);
		}
		m_nSent = nKeep;
	}
	else
		m_nTargets = nTargets;
}


void stargazeProjectile_t::Update()
{
	float fNow = g_pServerDE->GetTime();
	float fTime = fNow - m_fLastTime;
	m_fLastTime = fNow;

	if(m_AimTimer.IsActive())
	{
		if(m_AimTimer.IsDone(fTime))
		{
			CPlayerObj *pPlayer = CPlayerObj::FromHandle(m_hOwner.m_hObject);
			if(pPlayer)
				m_Aim.Set(&pPlayer->m_vAimPos, &pPlayer->m_rAimRot);
			FindTargets(true);
		}
		else
		{
			g_pServerDE->SetNextUpdate(m_hObject, STARGAZE_UPDATE);
			return;
		}
	}

	if(!m_pWeapon)
	{
		// This is the first update after a load.
		CPlayerObj *pOwner = CPlayerObj::FromHandle(m_hOwner.m_hObject);
		g_pServerDE->SetNextUpdate(m_hObject, STARGAZE_UPDATE);
		if(!pOwner)
			return;
		m_pWeapon = pOwner->m_pWeapon;
		if(!m_pWeapon)
			return;
		if(fTime > 0.01f)
			fTime = 0.01f;

		if(m_nTargets)
		{
			HMESSAGEWRITE hMessage = g_pServerDE->StartInstantSpecialEffectMessage(&m_Aim.m_vPos);
			g_pServerDE->WriteToMessageByte(hMessage, 0x40);
			g_pServerDE->WriteToMessageByte(hMessage, 4);
			g_pServerDE->WriteToMessageVector(hMessage, &m_Aim.m_vPos);
			g_pServerDE->WriteToMessageVector(hMessage, &m_Aim.m_vForward);
			g_pServerDE->WriteToMessageByte(hMessage, (DBYTE)m_nSent);
			for(int i = 0; i < m_nTargets; i++)
			{
				HOBJECT hTarget = m_Targets[i].m_hObject.m_hObject;
				if(hTarget)
				{
					g_pServerDE->WriteToMessageObject(hMessage, hTarget);
					g_pServerDE->SetObjectUserFlags2(hTarget, g_pServerDE->GetObjectUserFlags2(hTarget) | USRFLG2_STARGAZE);
				}
			}
			g_pServerDE->EndMessage(hMessage);
		}
	}

	float fDone = m_Timer.GetFraction(fTime);
	bool bEmpty = true;
	for(int i = 0; i < s_fMaxToDamage; i++)
	{
		if(!m_Targets[i].m_hObject.m_hObject)
			continue;

		HOBJECT hObject = m_Targets[i].m_hObject.m_hObject;
		bEmpty = false;
		if(g_pServerDE->GetObjectUserFlags2(hObject) & USRFLG2_STARGAZE)
			continue;

		CBaseClass *pObject = CBaseClass::FromHandle(hObject);
		if(!m_Targets[i].m_bLate && pObject->Unknown24())
			continue;

		float fScale = 1.0f - m_Targets[i].m_fDist / s_fDamageDist;
		float fDamage = m_pWeapon->m_pType->m_fMaxDamage * fScale * fScale * m_Targets[i].m_fScale;
		DVector vObject;
		g_pServerDE->GetObjectPos(hObject, &vObject);
		m_pWeapon->m_Counter.OnHit(pObject);
		DamageInfo damage(fDamage, DVector(0.0f, 1.0f, 0.0f), vObject, m_hOwner.m_hObject, m_hOwner.m_hObject, 0x20, 2);
		m_pWeapon->DoDamage(pObject, &damage);

		CPlayerObj *pTarget = CPlayerObj::FromHandle(hObject);
		if(pTarget && pTarget->Unknown21())
		{
			DVector vPush = DVector(0.0f, fScale * 1000.0f, 0.0f);
			if(vPush.y < 0.01f)
				vPush.y = 0.01f;
			pTarget->AddVelocity(&vPush);
		}

		m_Targets[i].m_hObject.Clear();

		SoundInfo sound;
		sound.Play3D(g_Stargaze.m_pSounds[5], &vObject, 1, SOUNDRADIUS_LARGE, 0);
	}

	if(fDone == 1.0f || bEmpty)
	{
		m_pWeapon->m_Counter.Stop();
		g_pServerDE->RemoveObject(m_hObject);
	}
	else
		g_pServerDE->SetNextUpdate(m_hObject, STARGAZE_UPDATE);
}


void stargazeProjectile_t::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	m_Aim.Save(hWrite);
	m_Timer.Save(hWrite);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hOwner.m_hObject);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nTargets);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nSent);

	for(int i = 0; i < m_nTargets; i++)
	{
		g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_Targets[i].m_hObject.m_hObject);
		g_pServerDE->WriteToMessageFloat(hWrite, m_Targets[i].m_fDist);
		g_pServerDE->WriteToMessageByte(hWrite, m_Targets[i].m_bLate);
	}
}


// Retail bug: this function writes m_nSent to the message, and does not read it.
void stargazeProjectile_t::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	HOBJECT hObject;

	m_Aim.Load(hRead);
	m_Timer.Load(hRead);
	hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	m_hOwner.m_hObject = hObject;
	m_nTargets = g_pServerDE->ReadFromMessageDWord(hRead);
	g_pServerDE->WriteToMessageDWord((HMESSAGEWRITE)hRead, m_nSent);

	for(int i = 0; i < m_nTargets; i++)
	{
		hObject = 0;
		g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
		m_Targets[i].m_hObject.Set(hObject);
		m_Targets[i].m_fDist = g_pServerDE->ReadFromMessageFloat(hRead);
		m_Targets[i].m_bLate = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	}

	m_pWeapon = 0;
}
