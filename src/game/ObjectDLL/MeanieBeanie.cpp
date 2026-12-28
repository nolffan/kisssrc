// MeanieBeanie.cpp -- CMeanieBeanie, who flies and throws pins (CMeaniePin).
//
// object.lto 0x1008f540 to 0x10092ca0.

#include "BossCommon.h"
#include "Flying.h"
#include "MeanieBeanie.h"
#include "MeaniePin.h"
#include "MonsterData.h"
#include "MsgIds.h"
#include "ObjectMessage.h"

#define MODEL_BEANIE	"models/creatures/MeanieBeanie.abc"
#define SKIN_BEANIE		"skins/creatures/MeanieBeanie.dtx"

#define SFX_BEANIE		0x32

#define BEANIE_SCALE	1.0f

extern char		*g_GibModels[4];						// 0x10141924

static float	s_fMeleeDamage = 12.0f;					// 0x10137368
static float	s_fRangedDamage = 5.0f;					// 0x1013736c
static float	s_fMinFireTime = 1.0f;					// 0x10137370
static float	s_fMaxFireTime = 3.0f;					// 0x10137374
static float	s_fPinSpeed = 1000.0f;					// 0x10137378
static float	s_fPinRadius = 192.0f;					// 0x1013737c
static int		s_nStrafeChance = 50;					// 0x10137380: in percent
static float	s_fMinStrafeTime = 1.0f;				// 0x10137384
static float	s_fMaxStrafeTime = 3.0f;				// 0x10137388
static float	s_fStrafeSpeed = 320.0f;				// 0x1013738c
static float	s_fStrafeAccel = 2048.0f;				// 0x10137390

static char	*s_SightSounds[] =						// 0x10137394
{
	"sounds/monsters/Beanie/Beaniesight1.wav",
	"sounds/monsters/Beanie/Beaniesight2.wav",
	0
};

static char	*s_AmbientSounds[] =						// 0x101373a0
{
	"sounds/monsters/Beanie/Beanieambient1.wav",
	"sounds/monsters/Beanie/Beanieambient2.wav",
	0
};

static char	*s_DeathSounds[] =						// 0x101373ac
{
	"sounds/monsters/Beanie/BeanieDeath1.wav",
	"sounds/monsters/Beanie/BeanieDeath2.wav",
	0
};

static char	*s_PainSounds[] =						// 0x101373b8
{
	"sounds/monsters/Beanie/Beaniepain1.wav",
	"sounds/monsters/Beanie/Beaniepain2.wav",
	0
};

static char	*s_AttackSounds[] =						// 0x101373c4
{
	"sounds/monsters/Beanie/Beanieattack1.wav",
	"sounds/monsters/Beanie/Beanieattack2.wav",
	0
};

static char	*s_ExplodeSounds[] =						// 0x101373d0
{
	"sounds/explosions/explosion1.wav",
	"sounds/explosions/explosion2.wav",
	0
};

static char	*s_Skins[] =						// 0x101373dc
{
	"skins/creatures/meanie_gibs.dtx",
	"skins/creatures/pin.dtx",
	"skins/creatures/gas_gibs.dtx",
	0
};

static char	*s_Sprites[] =						// 0x101373ec
{
	"sprites/particles/PipeFireFast.spr",
	0
};


BEGIN_CLASS(CMeanieBeanie)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 24.0f, 30.0f, 24.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(CMeanieBeanie, CBaseMonster, NULL, NULL, 0)

static char	*s_Models[] =						// 0x101583c8
{
	g_GibModels[0],
	g_GibModels[1],
	g_GibModels[2],
	g_GibModels[3],
	"models/creatures/pin.abc",
	0
};

static DamageBar	s_DamageBar(1, 250.0f, "Beanie", 4.0f);		// 0x10158348

IMPLEMENT_FROMHANDLE(CMeanieBeanie)		// 0x1008f8c0


static MonsterData	s_Data;							// 0x101581c0


void LoadMeanieBeanieData()
{
	s_Data.m_MaxHealth.Load("MeanieBeanie", "MaxHealth", 250.0f);
	s_Data.m_DamageToGib.Load("MeanieBeanie", "DamageToGib", 150.0f);
	s_Data.m_SightRange.Load("MeanieBeanie", "SightRange", 2048.0f);
	s_Data.m_InfraVision.Load("MeanieBeanie", "InfraVision", 1.0f);
	s_Data.m_FieldOfView.Load("MeanieBeanie", "FieldOfView", 0.0f);
	s_Data.m_YawRate.Load("MeanieBeanie", "YawRate", MATH_CIRCLE);
	s_Data.m_InnerZone.Load("MeanieBeanie", "InnerZone", 128.0f);
	s_Data.m_MiddleZone.Load("MeanieBeanie", "MiddleZone", 1024.0f);
	s_Data.m_OuterZone.Load("MeanieBeanie", "OuterZone", 2048.0f);
	s_Data.m_RunSpeed.Load("MeanieBeanie", "RunSpeed", 240.0f);
	s_Data.m_WalkSpeed.Load("MeanieBeanie", "WalkSpeed", 120.0f);
	s_Data.m_AirResistance.Load("MeanieBeanie", "AirResistance", 0.95f);
	s_Data.m_WaterResistance.Load("MeanieBeanie", "WaterResistance", 1.1f);
	s_Data.m_EarthResistance.Load("MeanieBeanie", "EarthResistance", 1.25f);
	s_Data.m_FireResistance.Load("MeanieBeanie", "FireResistance", 0.9f);
	s_Data.m_PainChance.Load("MeanieBeanie", "PainChance", 25.0f);
	s_Data.m_MinPainTime.Load("MeanieBeanie", "MinPainTime", 1.0f);
	s_Data.m_DropItemType.Load("MeanieBeanie", "DropItemType", 0.0f);
	s_Data.m_DropItemChance.Load("MeanieBeanie", "DropItemChance", 0.0f);
	s_Data.m_DropItemCount.Load("MeanieBeanie", "DropItemCount", 0.0f);
	s_Data.m_MeleeDamage.Load("MeanieBeanie", "MeleeDamage", 7.0f);
	s_Data.m_RangedDamage.Load("MeanieBeanie", "RangedDamage", 25.0f);
	s_Data.m_MinFireTime.Load("MeanieBeanie", "MinFireTime", 1.0f);
	s_Data.m_MaxFireTime.Load("MeanieBeanie", "MaxFireTime", 5.5f);
	s_Data.m_PointValue.Load("MeanieBeanie", "PointValue", 375.0f);
	s_Data.m_GibHealth.Load("MeanieBeanie", "GibHealth", 150.0f);
	s_Data.m_PinSpeed.Load("MeanieBeanie", "PinSpeed", 1000.0f);
	s_Data.m_PinRadius.Load("MeanieBeanie", "PinRadius", 192.0f);

	s_fMeleeDamage = s_Data.m_MeleeDamage;
	s_fRangedDamage = s_Data.m_RangedDamage;
	s_fMinFireTime = s_Data.m_MinFireTime;
	s_fMaxFireTime = s_Data.m_MaxFireTime;
	s_fPinSpeed = s_Data.m_PinSpeed;
	s_fPinRadius = s_Data.m_PinRadius;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeanieBeanie::CMeanieBeanie   [0x1008fc40]
// ----------------------------------------------------------------------- //

CMeanieBeanie::CMeanieBeanie(DBYTE nType) : CBaseMonster(nType)
{
	m_nState = MSTATE_AGGRESSIVE;
	SET_MONSTERDATA(s_Data)
	m_vTurnRate.x = MATH_PI;
	m_vTurnRate.z = MATH_PI;
	m_fNextAttack = 0.0f;
	m_fAttackRange = 128.0f;
	m_fNextShot = 0.0f;
	m_vTurnRate.y = MATH_CIRCLE;
	m_dwFlags = AIF_ACCELERATE | AIF_FLY;
	m_bAttacking = false;
	m_fNextHeight = 0.0f;
	m_fHeight = 0.0f;
	VEC_SET(m_vEye, 0.0f, 24.0f, 0.0f);
	m_dwType = 0x8000;
	m_nStrafe = 0;
	m_fNextStrafe = 0.0f;
	m_fStrafeEnd = 0.0f;
	m_bCanHit = true;
	m_fLookInterval = 0.5f;
}


CMeanieBeanie::~CMeanieBeanie()
{
	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeanieBeanie::InitAnims   [0x1008ff00]
// ----------------------------------------------------------------------- //

void CMeanieBeanie::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_BEANIE);
	if(pAnims)
	{
		m_pAnims = pAnims;
		return;
	}

	m_pAnims = new MonsterAnims;
	m_pAnims->Set(MA_RUN, "AmbA");
	m_pAnims->Set(MA_WALK, "AmbA");
	m_pAnims->Set(MA_AMBIENT, "AmbA");
	m_pAnims->Set(MA_AMBIENT2, "AmbA");
	m_pAnims->Set(MA_AMBIENT3, "AmbA");
	m_pAnims->Set(MA_ATTACK, "AttackA");
	m_pAnims->Set(MA_ATTACK2, "AttackB");
	m_pAnims->Set(MA_DEATH, "DeathA");
	m_pAnims->Set(MA_PAIN, "Pain");
	m_pAnims->Set(MA_PAIN2, "Pain");
	m_pAnims->Set(MA_JUMP, "AmbA");
	m_pAnims->Set(MA_FALL, "DeathA");
	m_pAnims->Set(MA_LAND, "AmbA");
	m_pAnims->Init(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeanieBeanie::PreCreate   [0x10090240]
// ----------------------------------------------------------------------- //

void CMeanieBeanie::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseMonster::PreCreate(pCreate, nType);
	m_pGibInfo = g_ModelMgr.AddKnown(28);

	if(nType != 3)
	{
		*pCreate->m_pFlags &= ~FLAG_GRAVITY;
		pCreate->SetFilename(MODEL_BEANIE);
		pCreate->SetSkinName(SKIN_BEANIE);
	}

	CacheTable(FT_SOUND, s_SightSounds);
	CacheTable(FT_SOUND, s_AmbientSounds);
	CacheTable(FT_SOUND, s_PainSounds);
	CacheTable(FT_SOUND, s_DeathSounds);
	CacheTable(FT_SOUND, s_AttackSounds);
	CacheTable(FT_SOUND, s_ExplodeSounds);
	CacheTable(FT_MODEL, s_Models);
	CacheTable(FT_TEXTURE, s_Skins);
	CacheTable(FT_SPRITE, s_Sprites);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeanieBeanie::ModelStringKey   [0x10090440]
// ----------------------------------------------------------------------- //

void CMeanieBeanie::ModelStringKey(void *pData)
{
	ArgList *pArgs = (ArgList*)pData;
	if(!pArgs || !pArgs->argv || !pArgs->argc)
		return;

	for(int i=0; i < pArgs->argc; i++)
	{
		char *pKey = pArgs->argv[i];
		if(!pKey)
			continue;

		if(stricmp(pKey, "shoot") == 0)
			Shoot();
		else if(stricmp(pKey, "melee") == 0)
			MeleeAttack();
		else if(stricmp(pKey, "sound") == 0)
		{
			PlaySound(pArgs->argv[i+1]);
			i++;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeanieBeanie::InitialUpdate   [0x100904e0]
// ----------------------------------------------------------------------- //

void CMeanieBeanie::InitialUpdate(int nType)
{
	CBaseMonster::InitialUpdate(nType);
	s_DamageBar.m_fMax = s_Data.m_MaxHealth;

	if(nType != 3)
	{
		DVector vPos, vScale, vMin, vMax;

		g_pPhysicsLT->SetObjectMass(m_hObject, 100.0f);
		g_pPhysicsLT->SetFrictionCoefficient(m_hObject, 0.0f);

		VEC_SET(vScale, BEANIE_SCALE, BEANIE_SCALE, BEANIE_SCALE);
		g_pServerDE->ScaleObject(m_hObject, &vScale);
		g_pPhysicsLT->GetObjectDims(m_hObject, &vMin, &vMax);
		VEC_MULSCALAR(vMin, vMin, BEANIE_SCALE);
		VEC_MULSCALAR(vMax, vMax, BEANIE_SCALE);
		g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
		CalcDims();

		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		m_fHeight = vPos.y;
		SetAnim(MA_AMBIENT, true);
		StartEffects();
	}
}


void CMeanieBeanie::StartEffects()		// 0x10090670
{
	ObjectMessage msg(this);
	msg.WriteByte(SFX_BEANIE);
	msg.WriteByte(0);
	msg.SetSFXMessage();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeanieBeanie::DamageLimb   [0x100906e0]
// ----------------------------------------------------------------------- //

bool CMeanieBeanie::DamageLimb(DamageInfo damage, float fMin, float fMinDead, int nChance, bool bGib)
{
	char bHidden, bNoRotor, bNoLeftFoot, bNoRightFoot;

	g_pServerDE->GetModelNodeHideStatus(m_hObject, "rotor", &bHidden);
	bool bDead = (m_nState == MSTATE_DEAD);
	int nRandom = RandomInt(0, 99);

	if(m_nState == MSTATE_DEAD && bGib == true && damage.m_fDamage > m_fBodyHealth && nRandom < nChance)
	{
		Gib(&damage);
		return true;
	}

	if(bGib == true && bDead == true)
	{
		RemoveLimbs(m_hObject, m_pGibInfo, true, m_bDeadDone, &damage, g_GibDetail.m_nGibs, m_nBlood);
		return false;
	}

	if((damage.m_fDamage > fMin && !bDead) || (damage.m_fDamage > fMinDead && bDead == true))
	{
		m_fBodyHealth -= damage.m_fDamage;
		if((!RemoveLimb(m_hObject, m_pGibInfo, bDead, m_bDeadDone, &damage, m_nBlood) || m_fBodyHealth <= 0.0f)
			&& m_nState == MSTATE_DEAD)
		{
			DVector vVel;
			g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
			AddBlood(&damage.m_vPos, &damage.m_vDir, &vVel, m_nBlood, damage.m_nType);
			Gib(&damage);
			return true;
		}
	}

	g_pServerDE->GetModelNodeHideStatus(m_hObject, "l_foot", &bNoLeftFoot);
#ifdef KISSSRC_MODERN
	g_pServerDE->GetModelNodeHideStatus(m_hObject, "r_foot", &bNoRightFoot);
#else
	g_pServerDE->GetModelNodeHideStatus(m_hObject, "l_foot", &bNoRightFoot);
#endif
	if(bNoRightFoot == true || bNoLeftFoot == true)
		m_bCanHit = false;

	g_pServerDE->GetModelNodeHideStatus(m_hObject, "rotor", &bNoRotor);
	if(bNoRotor == true)
		StopEffects();
	return false;
}


void CMeanieBeanie::StopEffects()		// 0x10090900
{
	ObjectMessage msg(this);
	msg.WriteByte(SFX_BEANIE);
	msg.WriteByte(2);
	msg.SetSFXMessage();

	ObjectMessage all(0);
	all.WriteObject(m_hObject);
	all.WriteByte(SFX_BEANIE);
	all.WriteByte(2);
	all.SendToAll(MID_SFX);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeanieBeanie::Unknown20   [0x100909c0]
//	PURPOSE:	Damage.
// ----------------------------------------------------------------------- //

void CMeanieBeanie::Unknown20(DamageInfo *pDamage)
{
	bool bPush = true;
	bool bDead = (m_nState == MSTATE_DEAD);
	if(!bDead)
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

	CBaseMonster::Unknown20(pDamage);

	if(m_nState == MSTATE_DEAD && !bDead)
	{
		ShowDamageBar(&m_hObject, 0.0f, &s_DamageBar);
		HideDamageBar(&m_hObject);
		Die(pDamage);
		bPush = false;
	}
	else
		StartPain(pDamage);

	if(!bDead && m_nState != MSTATE_DEAD)
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

	if(DamageLimb(*pDamage, m_fHealth * 0.25f, m_fHealth * 0.05f, 50, !m_bDeadDone && m_nState == MSTATE_DEAD) == true)
		AddKillScore(pDamage->m_hAttacker, m_nScore);

	if(bPush == true && Unknown28() == true)
	{
		DVector vPush, vVel;
		VEC_COPY(vPush, pDamage->m_vDir);
		vPush.y = 0.0f;
		VEC_NORM(vPush);
		float fPush = pDamage->m_fDamage * 5.0f;
		VEC_MULSCALAR(vPush, vPush, fPush);
		g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
		VEC_ADD(vVel, vVel, vPush);
		g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
	}
}


void CMeanieBeanie::Unknown45()		// 0x10090bd0
{
	SoundInfo sound;
	if(!m_Unknown2bc)
	{
		m_Unknown2bc = true;
		char *pName = s_SightSounds[RandomInt(0, 1)];
		sound.Play3D(pName, &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


void CMeanieBeanie::Unknown47()		// 0x10090c30
{
	PlayRandomSound3D(s_DeathSounds, 0, 1, &m_vPos, SOUNDRADIUS_LARGE);
}


void CMeanieBeanie::PlayPainSound()		// 0x10090c80
{
	PlayRandomSound3D(s_PainSounds, 0, 1, &m_vPos, SOUNDRADIUS_LARGE);
}


void CMeanieBeanie::PlayAmbientSound()		// 0x10090cd0
{
	PlayRandomSound3D(s_AmbientSounds, 0, 1, &m_vPos, SOUNDRADIUS_MEDIUM);
}


void CMeanieBeanie::Unknown54()		// 0x10090d20
{
	m_fNextAttack = m_fTime + 1.467f;
	SetAnim(MA_ATTACK2, true);
	m_bAttacking = true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeanieBeanie::MeleeAttack   [0x10090d50]
// ----------------------------------------------------------------------- //

void CMeanieBeanie::MeleeAttack()
{
	TraceInfo trace;
	trace.TraceDir(m_vPos, m_vForward, m_fAttackRange * 0.5f, INTERSECT_OBJECTS | IGNORE_NONSOLID,
		FilterObject, m_hObject, 0x4043);

	if(trace.m_hObject)
	{
		CBaseClass *pObject = CBaseClass::Get(trace.m_hObject);
		if(pObject)
		{
			DamageInfo damage(s_fMeleeDamage, m_vForward, trace.m_vPoint, 0, m_hObject, 1, 0);
			pObject->Unknown20(&damage);
			PlayHitSound();
		}
	}
	SetNextShot(false);
}


bool CMeanieBeanie::CanHitEnemy()		// 0x100910a0
{
	if(!m_hEnemy || m_fTime < m_fNextShot || m_bCanHit != true || m_fTime < m_fNextAttack)
		return false;
	return CanHit(m_hEnemy);
}


void CMeanieBeanie::Unknown53()		// 0x100910e0
{
	m_fNextAttack = m_fTime + 1.233f;
	SetAnim(MA_ATTACK, true);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeanieBeanie::Shoot   [0x10091100]
//	PURPOSE:	Throws a pin.
// ----------------------------------------------------------------------- //

void CMeanieBeanie::Shoot()
{
	SetNextShot(false);
	if(!m_hEnemy)
		return;

	SoundInfo sound;
	sound.Play3D(s_AttackSounds[0], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);

	ObjectCreate create;
	CMeaniePin *pPin = CMeaniePin::Create(&create);
	if(!pPin)
		return;

	pPin->SetDamage(s_fRangedDamage);
	pPin->m_hOwner.Set(m_hObject);

	DVector vTarget, vMin, vMax, vDir, vVel, vPos;
	DRotation rRot;
	g_pServerDE->GetObjectPos(m_hEnemy, &vTarget);
	g_pServerDE->GetObjectDims(m_hEnemy, &vMin, &vMax);
	vTarget.y -= Random(0.0f, vMin.y * -2.0f);
	VEC_SUB(vDir, vTarget, m_vPos);
	VEC_NORM(vDir);

	float fSpeed = s_fPinSpeed;
	pPin->SetSpeed(fSpeed);
	VEC_MULSCALAR(vVel, vDir, fSpeed);
	g_pPhysicsLT->SetVelocity(pPin->m_hObject, &vVel);

	g_pServerDE->GetModelNodeTransform(m_hObject, "pin", &vPos, &rRot);
	g_pServerDE->SetObjectPos(pPin->m_hObject, &vPos);
	g_pServerDE->SetObjectRotation(pPin->m_hObject, &rRot);
}


void CMeanieBeanie::SetNextShot(bool bSoon)		// 0x100912f0
{
	if(bSoon == true)
		m_fNextShot = Random(0.25f, s_fMinFireTime) + m_fTime;
	else
		m_fNextShot = Random(s_fMinFireTime, s_fMaxFireTime) + m_fTime;
}


bool CMeanieBeanie::IsEnemyHidden()		// 0x10091330
{
	if(m_Goal.m_nType == MOVEGOAL_ENEMY && m_hEnemy)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
		if(CanSeePoint(m_hEnemy, vPos) == -1.0f)
			return true;
	}
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeanieBeanie::UpdateAI_Aggressive   [0x100913a0]
// ----------------------------------------------------------------------- //

void CMeanieBeanie::UpdateAI_Aggressive()
{
	AIPrintf(this, "UpdateAI_Aggressive: ");
	UpdateStuck();

	if(m_Stuck.m_bStuck == true)
	{
		AIPrintf(this, "  m_bStuck == DTRUE");
		if(m_Goal.m_nType == MOVEGOAL_TEMP && m_fTime - m_Goal.m_fTime > 0.5f)
		{
			m_Goal.Pop();
			AIPrintf(this, "    Restored from MOVEGOAL_TEMP");
		}
		if(m_Goal.m_Object && m_Goal.m_nType != MOVEGOAL_LINKSTART && m_Goal.m_nType != MOVEGOAL_LINKEND)
		{
			ResetStuck();
			AIPrintf(this, "    Unstuck, pathing.");
			StopStrafe();
			PathingFailed(FindPath(true));
		}
	}

	if(IsEnemyDead() == true)
	{
		m_fNextAttack = m_fTime;
		m_fNextShot = m_fTime;
		m_bAttacking = false;
		SetAnim(MA_AMBIENT, true);
	}
	if(!m_hEnemy)
	{
		AIPrintf(this, "  CheckForPlayerTarget");
		CheckForPlayerTarget(true);
		if(m_hEnemy)
		{
			SetNextStrafe();
			SetNextShot(false);
			Unknown45();
		}
		else
			m_Goal.ClearAll();
	}

	if(m_Goal.m_nType != MOVEGOAL_LINKSTART && m_Goal.m_nType != MOVEGOAL_LINKEND)
	{
		if(m_Goal.m_nType == MOVEGOAL_TEMP)
		{
			AIPrintf(this, "  handling MOVEGOAL_TEMP");
			SetAnim(MA_RUN, true);
		}
		else if(m_hEnemy)
		{
			DVector vPos;

			AIPrintf(this, "  handling m_hEnemy != DNULL");
			g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
			if(m_Goal.m_nType != MOVEGOAL_ENEMY)
				m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
			m_Goal.UpdateDir(m_vPos);

			if(m_bLook == true && IsEnemyHidden() == true)
			{
				PathingFailed(FindPath(true));
				return;
			}
			if(CanHitEnemy())
			{
				Unknown54();
				return;
			}
			if(CanShootEnemy() == true)
			{
				Unknown53();
				return;
			}
			if(m_fTime >= m_fNextAttack)
			{
				m_bAttacking = false;
				SetAnim(MA_RUN, true);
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
		if(CanReachEnemy() == true)
		{
			DVector vPos;

			SetNextShot(true);
			SetNextStrafe();
			g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
			m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
		}
		else if(m_Stuck.m_bStuck == true)
			m_Goal.Clear();
		SetAnim(MA_RUN, true);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMeanieBeanie::UpdateMovement_Aggressive   [0x10091a60]
// ----------------------------------------------------------------------- //

void CMeanieBeanie::UpdateMovement_Aggressive()
{
	DVector vOld, vVel, vMove;

	AIPrintf(this, "UpdateMovement_Aggressive: ");
	if(m_Goal.m_bSet == true && !m_bAttacking)
	{
		AIPrintf(this, "  HasGoal == DTRUE");
		m_Goal.UpdateDirInline(m_vPos);
		if(m_Goal.GetDist() < m_Goal.GetRadius())
		{
			AIPrintf(this, "  Reached Goal");
			AIPrintf(this, "    m_Goal.GetDistance = %.2f", m_Goal.m_fDist);
			AIPrintf(this, "    m_fReachedGoalDist = %.2f", m_Goal.m_fRadius);
			GoalReached();
		}

		UpdateStrafe();
		g_pPhysicsLT->GetVelocity(m_hObject, &vOld);
		if(m_fTime < m_fNextAttack)
		{
			vVel = vOld;
			ApplyFriction(&vVel, 256.0f, m_fMoveInterval);
		}
		else if(m_Goal.m_nType == MOVEGOAL_ENEMY && m_Goal.m_fDist > m_fMeleeRange && m_Goal.m_fDist < m_Unknown1e8)
		{
			vVel = vOld;
			ApplyFriction(&vVel, 256.0f, m_fMoveInterval);
		}
		else if(m_Goal.m_nType == MOVEGOAL_ENEMY && m_Goal.m_fDist < m_fMeleeRange)
		{
			// It is too near.
			float fBack = -m_fRunSpeed;
			VEC_MULSCALAR(vMove, m_vForward, fBack);
			vVel = vOld;
			AccelerateLimited(vMove, m_fRunSpeed, &vVel, 256.0f, m_fMoveInterval);
		}
		else if(m_Goal.m_nType == MOVEGOAL_LINKSTART || m_Goal.m_nType == MOVEGOAL_LINKEND)
		{
			vVel = vOld;
			VEC_MULSCALAR(vMove, m_Goal.GetDir(), m_fRunSpeed);
			AccelerateLimited(vMove, m_fRunSpeed, &vVel, 1024.0f, m_fMoveInterval);
		}
		else
		{
			vVel = vOld;
			if(m_Goal.m_nType != MOVEGOAL_TEMP)
			{
				VEC_MULSCALAR(vMove, m_vForward, m_fRunSpeed);
				AccelerateLimited(vMove, m_fRunSpeed, &vVel, 256.0f, m_fMoveInterval);
			}
			else
			{
				VEC_MULSCALAR(vMove, m_Goal.GetDir(), m_fRunSpeed);
				AccelerateLimited(vMove, m_fRunSpeed, &vVel, 256.0f, m_fMoveInterval);
			}
		}

		if(m_nStrafe)
			Strafe(&vVel);
		SelectHeight();
		FlyToHeight(&vVel);
		FollowVolumeHeight(&vVel);
		m_Stuck.SetVel(m_hObject, &vVel);
	}
	else
	{
		AIPrintf(this, "  HasGoal == DFALSE");
		g_pPhysicsLT->GetVelocity(m_hObject, &vOld);
		vVel = vOld;
		ApplyFriction(&vVel, 256.0f, m_fMoveInterval);
		vVel.y = vOld.y;
		m_Stuck.SetVelReset(m_hObject, &vVel, &m_vPos, &m_vForward, m_fTime);
	}
}


void CMeanieBeanie::UpdateMovement_Dead()		// 0x10092000
{
	FLY_STOP(g_pServerDE, 1024.0f)
}


void CMeanieBeanie::Die(DamageInfo *pDamage)		// 0x100921a0
{
	if(Random(0.0f, 100.0f) < 5.0f)
	{
		StopEffects();
		Gib(pDamage);
		return;
	}
	FallEffects();
	Fall();
}


void CMeanieBeanie::FallEffects()		// 0x100921f0
{
	ObjectMessage msg(this);
	msg.WriteByte(SFX_BEANIE);
	msg.WriteByte(1);
	msg.SetSFXMessage();

	ObjectMessage all(0);
	all.WriteObject(m_hObject);
	all.WriteByte(SFX_BEANIE);
	all.WriteByte(1);
	all.SendToAll(MID_SFX);
}


void CMeanieBeanie::Fall()		// 0x100922b0
{
	SetAnim(MA_DEATH, false);
	SetFlags(m_hObject, GetFlags(m_hObject) | FLAG_GRAVITY);

	g_pPhysicsLT->GetObjectDims(m_hObject, &m_vMin, &m_vMax);
	m_vMax.y = 1.0f;
	g_pPhysicsLT->SetObjectDims(m_hObject, &m_vMin, &m_vMax, 0);
	CalcDims();
	Unknown47();
}


void CMeanieBeanie::SelectHeight()		// 0x10092390
{
	FLY_SELECT_HEIGHT()
}


void CMeanieBeanie::FlyToHeight(DVector *pVel)		// 0x100927e0
{
	FLY_TO_HEIGHT(pVel)
}


void CMeanieBeanie::SetDifficulty(int nDifficulty)		// 0x10092840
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


bool CMeanieBeanie::CanStrafe()		// 0x100928f0
{
	if(m_nStrafe)
		return false;
	if(m_Goal.m_nType == MOVEGOAL_LINKSTART)
		return false;
	if(m_Goal.m_nType == MOVEGOAL_LINKEND)
		return false;
	if(m_Goal.m_nType == MOVEGOAL_TEMP)
		return false;

	float fTime = g_pServerDE->GetTime();
	if(fTime < m_fStrafeEnd)
		return false;
	if(fTime < m_fNextStrafe)
		return false;
	return RandomInt(0, 99) < s_nStrafeChance;
}


void CMeanieBeanie::StartStrafe()		// 0x10092970
{
	m_nStrafe = (RandomInt(0, 99) < 50) ? 1 : 2;
	float fTime = g_pServerDE->GetTime();
	m_fStrafeEnd = Random(s_fMinStrafeTime, s_fMaxStrafeTime) + fTime;
}


void CMeanieBeanie::StopStrafe()		// 0x100929c0
{
	SetNextStrafe();
	m_nStrafe = 0;
}


void CMeanieBeanie::SetNextStrafe()		// 0x100929e0
{
	m_fStrafeEnd = 0.0f;
	m_fNextStrafe = Random(s_fMinStrafeTime, s_fMaxStrafeTime) + g_pServerDE->GetTime();
}


void CMeanieBeanie::Strafe(DVector *pVel)		// 0x10092a20
{
	DVector vMove;
	VEC_SET(vMove, m_vForward.z, 0.0f, -m_vForward.x);
	if(m_nStrafe == 1)
	{
		VEC_MULSCALAR(vMove, vMove, s_fStrafeSpeed);
	}
	else
	{
		VEC_MULSCALAR(vMove, vMove, -s_fStrafeSpeed);
	}
	AccelerateLimited(vMove, s_fStrafeSpeed, pVel, s_fStrafeAccel, m_fMoveInterval);
}


void CMeanieBeanie::UpdateStrafe()		// 0x10092ac0
{
	if(CanStrafe() == true)
		StartStrafe();
	else if(m_nStrafe && g_pServerDE->GetTime() >= m_fStrafeEnd)
		StopStrafe();
}


void CMeanieBeanie::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x10092b00
{
	CBaseMonster::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fAttackRange);
	SaveFloat(hWrite, m_fNextShot);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAttacking);
	SaveFloat(hWrite, m_fNextHeight);
	SaveFloat(hWrite, m_fHeight);
	g_pServerDE->WriteToMessageByte(hWrite, m_nStrafe);
#ifdef KISSSRC_MODERN
	SaveFloat(hWrite, m_fNextStrafe);
	SaveFloat(hWrite, m_fStrafeEnd);
#else
	SaveFloat(hWrite, m_fNextStrafe);
	SaveFloat(hWrite, m_fNextStrafe);
#endif
	g_pServerDE->WriteToMessageByte(hWrite, m_bCanHit);
}


void CMeanieBeanie::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x10092be0
{
	CBaseMonster::LoadObject(hRead, dwParam);
	m_fAttackRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextShot = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAttacking = g_pServerDE->ReadFromMessageByte(hRead);
	m_fNextHeight = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fHeight = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nStrafe = g_pServerDE->ReadFromMessageByte(hRead);
#ifdef KISSSRC_MODERN
	m_fNextStrafe = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fStrafeEnd = g_pServerDE->ReadFromMessageFloat(hRead);
#else
	m_fNextStrafe = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextStrafe = g_pServerDE->ReadFromMessageFloat(hRead);
#endif
	m_bCanHit = g_pServerDE->ReadFromMessageByte(hRead);
}


void CMeanieBeanie::TouchNotify(ObjectRef hObject, float fForce)		// 0x100691d0
{
	if(m_fTime >= m_fNextAttack && m_bAttacking != 1)
		CBaseMonster::TouchNotify(hObject, fForce);
}


void CMeanieBeanie::Gib(DamageInfo *pDamage)		// 0x10079cf0
{
	GIB_MONSTER(pDamage)
}


bool CMeanieBeanie::CanShootEnemy()		// 0x10081d90
{
	if(m_fTime >= m_fNextShot && m_hEnemy && m_fTime >= m_fNextAttack)
		return CanShoot(m_hEnemy);
	return false;
}


void CMeanieBeanie::UpdateMovement_Pain()		// 0x100ae150
{
	FLY_STOP(g_pPhysicsLT, 256.0f)
}
