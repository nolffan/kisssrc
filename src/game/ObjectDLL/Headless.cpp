// Headless.cpp -- CHeadless, a monster without a head.
//
// object.lto 0x1008bb60 to 0x1008ede0.

#include "BossCommon.h"
#include "Headless.h"
#include "MonsterData.h"

#define MODEL_HEADLESS		"models/creatures/headless.abc"

static float	s_fMeleeDamage = 10.0f;					// 0x10136cf0

static char	*s_SightSounds[] =							// 0x10136cf4
{
	"sounds/monsters/headless/headsight2.wav",
	"sounds/monsters/headless/headsight4.wav"
};

static char	*s_DeathSounds[] =							// 0x10136cfc
{
	"sounds/monsters/headless/headdeath2.wav",
	"sounds/monsters/headless/headdeath5.wav"
};

static char	*s_DeathSounds2[] =							// 0x10136d04
{
	"sounds/monsters/headless/headdeath2.wav",
	"sounds/monsters/headless/headdeath5.wav"
};

static char	*s_AmbientSounds[] =						// 0x10136d0c
{
	"sounds/monsters/headless/headambient3.wav",
	"sounds/monsters/headless/headambient4.wav"
};

static char	*s_PainSounds[] =							// 0x10136d14
{
	"sounds/monsters/headless/headpain2.wav",
	"sounds/monsters/headless/headpain4.wav"
};

static char	*s_pAttackSound = "sounds/monsters/headless/attack1.wav";	// 0x10136d1c

static char	*s_MoveSounds[] =							// 0x10136d20
{
	"sounds/monsters/headless/scrape1.wav",
	"sounds/monsters/headless/scrape2.wav",
	"sounds/monsters/headless/scrape3.wav",
	"sounds/monsters/headless/scrape4.wav",
	"sounds/monsters/headless/step1.wav",
	"sounds/monsters/headless/step2.wav",
	"sounds/monsters/headless/step3.wav",
	"sounds/monsters/headless/step4.wav",
	"sounds/monsters/headless/headdance1.wav",
	"sounds/monsters/headless/headdance2.wav",
	"sounds/monsters/headless/deathland.wav"
};

static char	*s_pUnknown10136d4c = "nothing";			// 0x10136d4c

static char	*s_Skins[] =								// 0x10136d50: one for each realm
{
	"skins/creatures/waterhead.dtx",
	"skins/creatures/head.dtx",
	"skins/creatures/airhead.dtx",
	"skins/creatures/firehead.dtx",
	"skins/creatures/nighthead.dtx"
};


BEGIN_CLASS(CHeadless)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 43.2f, 36.0f, 43.2f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(CHeadless, CBaseMonster, NULL, NULL, 0)

static DamageBar	s_DamageBar(0, 25.0f, "Headless", 2.0f);		// 0x10158000

IMPLEMENT_FROMHANDLE(CHeadless)			// 0x1008bc00

static MonsterData	s_Data;							// 0x10157e78
static float		s_fMinFireTime;					// 0x10158080
static float		s_fMaxFireTime;					// 0x10158084
static float		s_fRangedDamage;				// 0x10158088


void LoadHeadlessData()
{
	s_Data.m_MaxHealth.Load("Headless", "MaxHealth", 25.0f);
	s_Data.m_DamageToGib.Load("Headless", "DamageToGib", 100.0f);
	s_Data.m_SightRange.Load("Headless", "SightRange", 2048.0f);
	s_Data.m_InfraVision.Load("Headless", "InfraVision", 1.0f);
	s_Data.m_FieldOfView.Load("Headless", "FieldOfView", 0.0f);
	s_Data.m_YawRate.Load("Headless", "YawRate", MATH_CIRCLE);
	s_Data.m_InnerZone.Load("Headless", "InnerZone", 128.0f);
	s_Data.m_MiddleZone.Load("Headless", "MiddleZone", 1024.0f);
	s_Data.m_OuterZone.Load("Headless", "OuterZone", 2048.0f);
	s_Data.m_RunSpeed.Load("Headless", "RunSpeed", 120.0f);
	s_Data.m_WalkSpeed.Load("Headless", "WalkSpeed", 120.0f);
	s_Data.m_AirResistance.Load("Headless", "AirResistance", 0.5f);
	s_Data.m_WaterResistance.Load("Headless", "WaterResistance", 1.0f);
	s_Data.m_EarthResistance.Load("Headless", "EarthResistance", 1.25f);
	s_Data.m_FireResistance.Load("Headless", "FireResistance", 1.0f);
	s_Data.m_PainChance.Load("Headless", "PainChance", 90.0f);
	s_Data.m_MinPainTime.Load("Headless", "MinPainTime", 2.0f);
	s_Data.m_DropItemType.Load("Headless", "DropItemType", 17.0f);
	s_Data.m_DropItemChance.Load("Headless", "DropItemChance", 1.0f);
	s_Data.m_DropItemCount.Load("Headless", "DropItemCount", 10.0f);
	s_Data.m_MeleeDamage.Load("Headless", "MeleeDamage", 12.0f);
	s_Data.m_RangedDamage.Load("Headless", "RangedDamage", 5.0f);
	s_Data.m_MinFireTime.Load("Headless", "MinFireTime", 1.0f);
	s_Data.m_MaxFireTime.Load("Headless", "MaxFireTime", 3.0f);
	s_Data.m_PointValue.Load("Headless", "PointValue", 750.0f);
	s_Data.m_GibHealth.Load("Headless", "GibHealth", 100.0f);

	s_fMeleeDamage = s_Data.m_MeleeDamage;
	s_fRangedDamage = s_Data.m_RangedDamage;
	s_fMinFireTime = s_Data.m_MinFireTime;
	s_fMaxFireTime = s_Data.m_MaxFireTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CHeadless::CHeadless   [0x1008c240]
// ----------------------------------------------------------------------- //

CHeadless::CHeadless(DBYTE nType) : CBaseMonster(nType)
{
	m_nState = MSTATE_AGGRESSIVE;
	SET_MONSTERDATA(s_Data)
	m_fNextAttack = 0.0f;
	m_fAttackRange = 192.0f;
	m_fNextSpecial = 0.0f;
	m_bHopping = false;
	m_dwFlags = AIF_ACCELERATE;
	m_fAmbientMin = 10.0f;
	m_fAmbientMax = 30.0f;
	m_fAmbientTime = Random(10.0f, 30.0f);
	m_nBlood = 1;
	m_dwType = 1;
	m_bNoLeftArm = false;
	m_bNoRightArm = false;
	m_bCanAttack = true;
	m_bFar = true;
}


CHeadless::~CHeadless()
{
	DELETE_MONSTERSCRIPT()
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CHeadless::InitAnims   [0x1008c530]
// ----------------------------------------------------------------------- //

void CHeadless::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_HEADLESS);
	if(pAnims)
	{
		m_pAnims = pAnims;
		return;
	}

	m_pAnims = new MonsterAnims;
	m_pAnims->Set(MA_RUN, "Walk");
	m_pAnims->Set(MA_WALK, "Walk");
	m_pAnims->Set(MA_AMBIENT, "AmbA");
	m_pAnims->Set(MA_AMBIENT2, "AmbB");
	m_pAnims->Set(MA_AMBIENT3, "AmbA");
	m_pAnims->Set(MA_ATTACK, "AttackA");
	m_pAnims->Set(MA_ATTACK2, "AttackB");
	m_pAnims->Set(MA_ATTACK3, "AttackC");
	m_pAnims->Set(MA_DEATH, "DeathA");
	m_pAnims->Set(MA_DEATH2, "DeathB");
	m_pAnims->Set(MA_DEATH3, "DeathA");
	m_pAnims->Set(MA_PAIN, "PainA");
	m_pAnims->Set(MA_PAIN2, "PainA");
	m_pAnims->Set(MA_JUMP, "Jump");
	m_pAnims->Set(MA_FALL, "Fall");
	m_pAnims->Set(MA_LAND, "Land");
	m_pAnims->Init(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CHeadless::PreCreate   [0x1008c890]
// ----------------------------------------------------------------------- //

void CHeadless::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseMonster::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->SetFilename(MODEL_HEADLESS);
		pCreate->SetSkinName(s_Skins[g_Unknown1015b4f0]);
		*pCreate->m_pFlags &= ~(FLAG_SHADOW | FLAG_MODELGOURAUDSHADE);
	}

	if(g_Unknown1015b4f0 == 0)
		m_pGibInfo = g_ModelMgr.AddKnown(0);
	else if(g_Unknown1015b4f0 == 1)
		m_pGibInfo = g_ModelMgr.AddKnown(1);
	else if(g_Unknown1015b4f0 == 2)
		m_pGibInfo = g_ModelMgr.AddKnown(2);
	else if(g_Unknown1015b4f0 == 3)
		m_pGibInfo = g_ModelMgr.AddKnown(3);
	else if(g_Unknown1015b4f0 == 4)
		m_pGibInfo = g_ModelMgr.AddKnown(4);

	CACHE_SOUNDS(s_SightSounds)
	CACHE_SOUNDS(s_DeathSounds2)
	CACHE_SOUNDS(s_AmbientSounds)
	CACHE_SOUNDS(s_PainSounds)
	g_CacheList.Add(FT_SOUND, s_pAttackSound);
	CACHE_SOUNDS(s_MoveSounds)
	g_CacheList.Add(FT_MODEL, s_pUnknown10136d4c);
	CACHE_SKINS(s_Skins)
}


// These play a sound if the first player is not more than 512 units away.
void CHeadless::PlayScrapeSound(bool bLeft)		// 0x1008ca70
{
	HOBJECT hPlayer = g_pCharMgr->GetFirst(0);
	if(hPlayer)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(hPlayer, &vPos);
		if(VEC_DISTSQR(vPos, m_vPos) < 262144.0f)
		{
			int nSound;
			if(bLeft == true)
				nSound = RandomInt(0, 1);
			else
				nSound = RandomInt(2, 3);
			SoundInfo sound;
			sound.Play3D(s_MoveSounds[nSound], &m_vPos, 0, SOUNDRADIUS_SMALL, 0);
		}
	}
}


void CHeadless::PlayStepSound(bool bLeft)		// 0x1008cb30
{
	HOBJECT hPlayer = g_pCharMgr->GetFirst(0);
	if(hPlayer)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(hPlayer, &vPos);
		if(VEC_DISTSQR(vPos, m_vPos) < 262144.0f)
		{
			int nSound;
			if(bLeft == true)
				nSound = RandomInt(4, 5);
			else
				nSound = RandomInt(6, 7);
			SoundInfo sound;
			sound.Play3D(s_MoveSounds[nSound], &m_vPos, 0, SOUNDRADIUS_SMALL, 0);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CHeadless::ModelStringKey   [0x1008cbf0]
// ----------------------------------------------------------------------- //

void CHeadless::ModelStringKey(void *pData)
{
	ArgList *pArgs = (ArgList*)pData;
	if(!pArgs || !pArgs->argv || !pArgs->argc)
		return;

	for(int i=0; i < pArgs->argc; i++)
	{
		char *pKey = pArgs->argv[i];
		if(!pKey)
			continue;

		if(stricmp(pKey, "melee") == 0)
			MeleeAttack();
		else if(stricmp(pKey, "melee_right") == 0 && !m_bNoRightArm)
			MeleeAttack();
		else if(stricmp(pKey, "melee_left") == 0 && !m_bNoLeftArm)
			MeleeAttack();
		else if(stricmp(pKey, "step_left") == 0)
			PlayStepSound(true);
		else if(stricmp(pKey, "scrape_left") == 0)
			PlayScrapeSound(true);
		else if(stricmp(pKey, "step_right") == 0)
			PlayStepSound(false);
		else if(stricmp(pKey, "scrape_right") == 0)
			PlayScrapeSound(false);
		else if(stricmp(pKey, "sound") == 0)
		{
			char *pSound = pArgs->argv[i+1];
			if(pSound)
			{
				SoundInfo sound;
				sound.Play3D(pSound, &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
			}
			i++;
		}
		else if(m_bOnGround == true && stricmp(pKey, "jump") == 0)
		{
			DVector vVel;
			g_pServerDE->GetVelocity(m_hObject, &vVel);
			vVel.y += 250.0f;
			m_Stuck.SetVel(m_hObject, &vVel);
			m_bOnGround = false;
		}
		else if(m_bOnGround == true && stricmp(pKey, "standingjump") == 0)
		{
			DVector vVel;
			g_pServerDE->GetVelocity(m_hObject, &vVel);
			vVel.y += 250.0f;
			m_Stuck.SetVel(m_hObject, &vVel);
			m_bOnGround = false;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CHeadless::InitialUpdate   [0x1008ce70]
//	NOTE:		Each monster has a different size and speed.
// ----------------------------------------------------------------------- //

void CHeadless::InitialUpdate(int nType)
{
	CBaseMonster::InitialUpdate(nType);
	g_pCharMgr->Add(m_hObject, 1);
	s_DamageBar.m_fMax = s_Data.m_MaxHealth;

	if(nType != 3)
	{
		float fScale = Random(0.8f, 1.2f);
		m_fRunSpeed *= fScale;
		m_fWalkSpeed *= fScale;

		g_pServerDE->GetModelAnimUserDims(m_hObject, &m_vMin, &m_vMax, g_pServerDE->GetModelAnimation(m_hObject));
		VEC_MULSCALAR(m_vMin, m_vMin, fScale);
		VEC_MULSCALAR(m_vMax, m_vMax, fScale);
		g_pPhysicsLT->SetObjectDims(m_hObject, &m_vMin, &m_vMax, 0);
		CalcDims();

		DVector vScale;
		VEC_SET(vScale, fScale, fScale, fScale);
		g_pServerDE->ScaleObject(m_hObject, &vScale);

		float fR = Random(0.0f, 0.25f) * fScale;
		float fG = fR / Random(1.0f, 10.0f);
		float fB = fG / Random(1.0f, 10.0f);
		float fUnused, fAlpha;
		g_pServerDE->GetObjectColor(m_hObject, &fUnused, &fUnused, &fUnused, &fAlpha);
		g_pServerDE->SetObjectColor(m_hObject, fR, fG, fB, fAlpha);
		g_pPhysicsLT->SetObjectMass(m_hObject, fScale * 30.0f);
		g_pPhysicsLT->SetClipToFlags(m_hObject, 0x400b);
		g_pPhysicsLT->SetClipFlags(m_hObject, 2);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CHeadless::DamageLimb   [0x1008d0d0]
// ----------------------------------------------------------------------- //

bool CHeadless::DamageLimb(DamageInfo damage, float fMin, float fMinDead, int nChance, bool bGib)
{
	bool bDead = (m_nState == MSTATE_DEAD);
	int nRandom = RandomInt(0, 99);

	if(m_nState == MSTATE_DEAD && bGib == true && damage.m_fDamage > m_fBodyHealth && nRandom < nChance)
	{
		Gib(&damage);
		DebugPrintf("  RandomLimbLoss 1");
		return true;
	}

	if(bGib == true && bDead == true)
	{
		RemoveLimbs(m_hObject, m_pGibInfo, true, m_bDeadDone, &damage, g_nGibs, m_nBlood);
		DebugPrintf("  RandomLimbLoss 2");
		return false;
	}

	if((damage.m_fDamage > fMin && !bDead) || (damage.m_fDamage > fMinDead && bDead == true))
	{
		m_fBodyHealth -= damage.m_fDamage;
		if((m_fBodyHealth <= 0.0f && bDead == true)
			|| (!RemoveLimb(m_hObject, m_pGibInfo, bDead, m_bDeadDone, &damage, m_nBlood) && bDead == true))
		{
			DVector vVel;
			g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
			AddBlood(&damage.m_vPos, &damage.m_vDir, &vVel, m_nBlood, damage.m_nType);
			Gib(&damage);
			DebugPrintf("  DoLimbLoss 1");
			return true;
		}
		DebugPrintf("  DoLimbLoss 2");
	}

	if(!m_bNoLeftArm)
		g_pServerDE->GetModelNodeHideStatus(m_hObject, "L_Arm", (char*)&m_bNoLeftArm);
	if(!m_bNoRightArm)
		g_pServerDE->GetModelNodeHideStatus(m_hObject, "R_Arm", (char*)&m_bNoRightArm);
	if(m_bNoLeftArm == true && m_bNoRightArm == true)
		m_bCanAttack = false;
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CHeadless::Unknown20   [0x1008d300]
//	PURPOSE:	Damage.
// ----------------------------------------------------------------------- //

void CHeadless::Unknown20(DamageInfo *pDamage)
{
	if(CHeadless::Get(pDamage->m_hAttacker))
		pDamage->m_fDamage *= 0.5f;

	bool bDead = (m_nState == MSTATE_DEAD);
	if(!bDead)
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

	CBaseMonster::Unknown20(pDamage);

	if(!bDead && m_nState == MSTATE_DEAD)
	{
		if(RandomInt(0, 99) < 50)
			SetAnim(MA_DEATH2, false);
		Unknown47();

		// The dead body is small.
		g_pPhysicsLT->GetObjectDims(m_hObject, &m_vMin, &m_vMax);
		m_vMax.y = 1.0f;
		m_vMin.x *= 0.5f;
		m_vMin.z *= 0.5f;
		m_vMax.x *= 0.5f;
		m_vMax.z *= 0.5f;
		g_pPhysicsLT->SetObjectDims(m_hObject, &m_vMin, &m_vMax, 0);
		CalcDims();

		ShowDamageBar(&m_hObject, 0.0f, &s_DamageBar);
		HideDamageBar(&m_hObject);
		DebugPrintf("--- Headless Killed ---");
	}
	else
	{
		StartPain(pDamage);

		// Without arms, it usually stays away.
		if(!m_bCanAttack && m_nState != MSTATE_DEAD && m_nState != MSTATE_FADE)
		{
			if(RandomInt(0, 99) < 25)
				m_nState = MSTATE_HUNT;
		}
	}

	if(!bDead)
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

	if(DamageLimb(*pDamage, m_fHealth * 0.25f, m_fHealth * 0.05f, 50, !m_bDeadDone && m_nState == MSTATE_DEAD) == true)
	{
		AddKillScore(pDamage->m_hAttacker, m_nScore);
		DebugPrintf("  Added points for gibbing");
	}

	if(Unknown28() == true)
	{
		DVector vPush, vVel;
		VEC_COPY(vPush, pDamage->m_vDir);
		vPush.y = 0.0f;
		VEC_NORM(vPush);
		float fPush = pDamage->m_fDamage * 10.0f;
		VEC_MULSCALAR(vPush, vPush, fPush);
		g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
		VEC_ADD(vVel, vVel, vPush);
		g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
	}
}


void CHeadless::Unknown45()		// 0x1008d670
{
	if(!m_Unknown2bc)
	{
		SoundInfo sound;
		m_Unknown2bc = true;
		char *pName = s_SightSounds[RandomInt(0, 1)];
		sound.PlayVolume(pName, &m_vPos, 0, SOUNDRADIUS_LARGE, 50, 0);
	}
}


void CHeadless::Unknown47()		// 0x1008d6d0
{
	PlayRandomSound(s_DeathSounds2, 0, 1, &m_vPos, SOUNDRADIUS_LARGE, 50);
}


void CHeadless::PlayPainSound()		// 0x1008d720
{
	PlayRandomSound(s_PainSounds, 0, 1, &m_vPos, SOUNDRADIUS_LARGE, 50);
}


void CHeadless::PlayAmbientSound()		// 0x1008d770
{
	PlayRandomSound(s_AmbientSounds, 0, 1, &m_vPos, SOUNDRADIUS_MEDIUM, 50);
}


void CHeadless::PlayDanceSound()		// 0x1008d7c0
{
	PlayRandomSound(s_MoveSounds + 8, 0, 1, &m_vPos, SOUNDRADIUS_MEDIUM, 50);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CHeadless::MeleeAttack   [0x1008d810]
// ----------------------------------------------------------------------- //

void CHeadless::MeleeAttack()
{
	TraceInfo trace;
	TraceDir(m_vPos, m_vForward, m_fAttackRange * 0.5f, INTERSECT_OBJECTS | INTERSECT_HPOLY,
		TraceFilterObject, m_hObject, 0x4043, &trace);

	if(trace.m_hObject)
	{
		DamageInfo damage(s_fMeleeDamage, m_vForward, trace.m_vPoint, 0, m_hObject, 1, 0);
		DamageObject(trace.m_hObject, &damage);
		PlayHitSound();
	}
}


void CHeadless::Unknown54()		// 0x1008db50
{
	if(RandomInt(0, 100) < 50)
	{
		SetAnim(MA_ATTACK, true);
		m_fNextAttack = m_fTime + 0.75f;
	}
	else
	{
		SetAnim(MA_ATTACK3, true);
		m_fNextAttack = m_fTime + 0.9f;
	}
}


bool CHeadless::CanHit(HOBJECT hObject)		// 0x1008dbb0
{
	if(m_bHopping == 1)
		return false;
	if(!m_bCanAttack)
		return false;

	DVector vPos;
	g_pServerDE->GetObjectPos(hObject, &vPos);
	if(VEC_DISTSQR(vPos, m_vPos) < m_Unknown1e8 * m_Unknown1e8)
	{
		m_bFar = false;
		return true;
	}

	m_bFar = true;
	return false;
}


bool CHeadless::CanHitEnemy()		// 0x1008dc50
{
	if(m_hEnemy)
	{
		if(m_fTime >= m_fNextAttack || m_bFar == 1)
		{
			if(CanHit(m_hEnemy))
				return true;
		}
	}
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CHeadless::DoSpecialMove   [0x1008dca0]
//	PURPOSE:	A step to the side, or a dance.
// ----------------------------------------------------------------------- //

void CHeadless::DoSpecialMove()
{
	if(!m_bOnGround)
		return;

	int nRandom = RandomInt(0, 99);
	if(nRandom < 30)
	{
		DVector vSide, vPos;
		VEC_SET(vSide, m_vForward.z, 0.0f, -m_vForward.x);
		float fDist = Random(32.0f, 128.0f);
		if(RandomInt(0, 99) < 50)
		{
			VEC_MULSCALAR(vSide, vSide, fDist);
		}
		else
		{
			VEC_MULSCALAR(vSide, vSide, -fDist);
		}
		VEC_ADD(vPos, vSide, m_vPos);
		m_Goal.Set(MOVEGOAL_TEMP, vPos, 0, 32.0f);
		SetAnim(MA_WALK, true);
	}
	else if(nRandom < 60)
	{
		SetAnim(MA_AMBIENT2, false);
		nRandom = RandomInt(0, 100);
		if(nRandom < 20)
			PlayDanceSound();
		else if(nRandom < 40)
			PlayAmbientSound();
		else if(nRandom < 60)
			Unknown45();
		m_bHopping = true;
		m_fHopEnd = m_fTime + 1.3f;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CHeadless::UpdateAI_Aggressive   [0x1008df30]
// ----------------------------------------------------------------------- //

void CHeadless::UpdateAI_Aggressive()
{
	AIPrintf(this, "UpdateAI_Aggressive: ");
	UpdateStuck();

	if(m_Stuck.m_bStuck == true)
	{
		AIPrintf(this, "  m_bStuck == DTRUE");
		if(m_Goal.m_nType == MOVEGOAL_TEMP && m_fTime - m_Goal.m_fTime > 0.5f)
		{
			m_Goal.Pop();
			AIPrintf(this, "    Restored MOVEGOAL_TEMP");
		}
		if(m_Goal.m_Object && m_Goal.m_nType != MOVEGOAL_LINKSTART && m_Goal.m_nType != MOVEGOAL_LINKEND)
		{
			ResetStuck();
			AIPrintf(this, "    Unstuck, pathing.");
			PathingFailed(FindPath(true));
		}
	}

	if(IsEnemyDead() == true)
	{
		m_fNextAttack = m_fTime;
		SetAnim(MA_AMBIENT, true);
		m_bHopping = false;
		m_fHopEnd = m_fTime;
	}
	if(!m_hEnemy)
	{
		AIPrintf(this, "  CheckForPlayerTarget");
		CheckForPlayerTarget(true);
		if(m_hEnemy)
		{
			m_fNextSpecial = Random(1.0f, 4.0f) + m_fTime;
			Unknown45();
		}
	}

	if(m_bHopping == 1)
	{
		AIPrintf(this, "    m_bHopping == DTRUE");
		if(m_bHopping == 1 && m_fTime > m_fHopEnd)
		{
			AIPrintf(this, "    Hopping");
			SetAnim(MA_WALK, true);
			m_bHopping = false;
		}
	}

	if(m_Goal.m_nType != MOVEGOAL_LINKSTART && m_Goal.m_nType != MOVEGOAL_LINKEND)
	{
		if(m_Goal.m_nType == MOVEGOAL_TEMP)
		{
			AIPrintf(this, "  handling MOVEGOAL_TEMP");
			SetAnim(MA_WALK, true);
		}
		else if(m_hEnemy)
		{
			DVector vPos;

			AIPrintf(this, "  handling m_hEnemy != DNULL");
			g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
			if(m_Goal.m_nType != MOVEGOAL_ENEMY)
				m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
			m_Goal.UpdateDir(m_vPos);

			if(CanHitEnemy() == true)
			{
				AIPrintf(this, "    MeleeAttack");
				Unknown54();
				return;
			}

			if(m_fTime > m_fNextSpecial)
			{
				AIPrintf(this, "    DoSpecialMove");
				m_fNextSpecial = Random(1.0f, 4.0f) + m_fTime;
				DoSpecialMove();
			}

			if(m_fTime > m_fNextAttack && !m_bHopping)
			{
				AIPrintf(this, "    Attack Finished");
				SetAnim(MA_WALK, true);
			}
		}
		else
		{
			UpdateAmbientSound();
			if(m_Goal.m_nType != MOVEGOAL_NONE)
			{
				m_Goal.Clear();
				SetAnim(MA_AMBIENT, true);
			}
		}
	}
	else
	{
		AIPrintf(this, "  handling MOVEGOAL_LINKSTART or MOVEGOAL_LINKEND");
		if(CanReachEnemy())
		{
			AIPrintf(this, "    Aborted pathing.");
			m_Goal.Clear();
			return;
		}
		if(IsPathExpired() == true)
		{
			AIPrintf(this, "    Aborted enemy.");
			ClearEnemy();
			SetAnim(MA_AMBIENT, true);
			return;
		}
		RetryPath();
		SetAnim(MA_WALK, true);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CHeadless::UpdateMovement_Aggressive   [0x1008e620]
// ----------------------------------------------------------------------- //

void CHeadless::UpdateMovement_Aggressive()
{
	AIPrintf(this, "UpdateMovement_Aggressive: ");
	if(m_Goal.m_bSet == true && !m_bHopping)
	{
		AIPrintf(this, "  HasGoal == DTRUE");
		if(m_bOnGround == true)
		{
			m_Goal.UpdateDir(m_vPos);
			if(m_Goal.GetDist() < m_Goal.GetRadius())
			{
				AIPrintf(this, "  Reached Goal");
				AIPrintf(this, "    m_Goal.GetDistance = %.2f", m_Goal.m_fDist);
				AIPrintf(this, "    m_fReachedGoalDist = %.2f", m_Goal.m_fRadius);
				GoalReached();
			}

			DVector vOld, vVel, vMove;
			g_pPhysicsLT->GetVelocity(m_hObject, &vOld);
			if(m_fTime < m_fNextAttack)
			{
				vVel = vOld;
				VEC_INIT(vMove);
				AccelerateTo(vMove, 0.0f, &vVel, FRICTION, m_fMoveInterval);
			}
			else
			{
				vVel = vOld;
				if(m_Goal.m_nType != MOVEGOAL_TEMP)
				{
					VEC_MULSCALAR(vMove, m_vForward, m_fRunSpeed);
				}
				else
				{
					VEC_MULSCALAR(vMove, m_Goal.GetDir(), m_fRunSpeed);
				}
				AccelerateTo(vMove, m_fRunSpeed, &vVel, FRICTION, m_fMoveInterval);
			}
			vVel.y = vOld.y;
			m_Stuck.SetVel(m_hObject, &vVel);
		}
	}
	else
	{
		AIPrintf(this, "  HasGoal == DFALSE");

		DVector vOld, vVel;
		g_pPhysicsLT->GetVelocity(m_hObject, &vOld);
		vVel = vOld;
		AccelerateTo(DVector(0.0f, 0.0f, 0.0f), 0.0f, &vVel, FRICTION, m_fMoveInterval);
		vVel.y = vOld.y;
		m_Stuck.SetVel(m_hObject, &vVel);
	}
}


void CHeadless::SetDifficulty(int nDifficulty)		// 0x1008e9b0
{
	CBaseMonster::SetDifficulty(nDifficulty);
	if(nDifficulty == 0)
	{
		s_fMinFireTime = s_Data.m_MinFireTime * 1.25f;
		s_fMaxFireTime = s_Data.m_MaxFireTime * 1.25f;
		s_fMeleeDamage = s_Data.m_MeleeDamage * 0.5f;
		s_fRangedDamage = s_Data.m_RangedDamage * 0.5f;
	}
	else if(nDifficulty == 4)
	{
		s_fMinFireTime = s_Data.m_MinFireTime * 0.5f;
		s_fMaxFireTime = s_Data.m_MaxFireTime * 0.5f;
		s_fMeleeDamage = s_Data.m_MeleeDamage * 1.25f;
		s_fRangedDamage = s_Data.m_RangedDamage * 1.25f;
	}
}


void CHeadless::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x1008ea60
{
	CBaseMonster::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fAttackRange);
	SaveFloat(hWrite, m_fNextSpecial);
	SaveFloat(hWrite, m_fHopEnd);
	g_pServerDE->WriteToMessageByte(hWrite, m_bHopping);
	g_pServerDE->WriteToMessageByte(hWrite, m_bNoLeftArm);
	g_pServerDE->WriteToMessageByte(hWrite, m_bNoRightArm);
	g_pServerDE->WriteToMessageByte(hWrite, m_bCanAttack);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFar);
}


void CHeadless::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x1008eb20
{
	CBaseMonster::LoadObject(hRead, dwParam);
	m_fAttackRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextSpecial = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fHopEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bHopping = g_pServerDE->ReadFromMessageByte(hRead);
	LoadBool(hRead, &m_bNoLeftArm);
	LoadBool(hRead, &m_bNoRightArm);
	m_bCanAttack = g_pServerDE->ReadFromMessageByte(hRead);
	m_bFar = g_pServerDE->ReadFromMessageByte(hRead);
}


void CHeadless::Gib(DamageInfo *pDamage)		// 0x10079cf0
{
	GIB_MONSTER(pDamage)
}


void CHeadless::UpdateAI_Dead()		// 0x1007b540
{
	if(!m_bDeadDone)
		IsAnimDone(m_hObject);
	CBaseMonster::UpdateAI_Dead();
}
