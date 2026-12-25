// StrutterIce.cpp -- CStrutterIce, who shoots its spikes with ice.
//
// object.lto 0x100a35f0 to 0x100a6930.

#include "StrutterIce.h"
#include "BossCommon.h"
#include "CharMgr.h"
#include "IndexFile.h"
#include "MonsterData.h"
#include "ObjectMessage.h"
#include "../Shared/MsgIds.h"

#define MODEL_STRUTTER	"models/creatures/Strutter.abc"
#define SKIN_STRUTTER	"skins/creatures/Strutter2.dtx"

static float	s_fMeleeDamage = 12.0f;					// 0x1013a400
static float	s_fRangedDamage = 5.0f;					// 0x1013a404
static float	s_fMinFireTime = 1.0f;					// 0x1013a408
static float	s_fMaxFireTime = 3.0f;					// 0x1013a40c

static char	*s_SightSounds[] =						// 0x1013a410
{
	"sounds/monsters/Strutter/Strutsight1.wav",
	"sounds/monsters/Strutter/Strutsight2.wav"
};

static char	*s_DeathSounds[] =						// 0x1013a418
{
	"sounds/monsters/Strutter/Strutdeath1.wav",
	"sounds/monsters/Strutter/Strutdeath2.wav",
	"sounds/monsters/Strutter/Strutdeath3.wav"
};

static char	*s_AmbientSounds[] =						// 0x1013a424
{
	"sounds/monsters/Strutter/Strutambient1.wav",
	"sounds/monsters/Strutter/Strutambient2.wav",
	"sounds/monsters/Strutter/Strutambient3.wav"
};

static char	*s_PainSounds[] =						// 0x1013a430
{
	"sounds/monsters/Strutter/Strutpain1.wav",
	"sounds/monsters/Strutter/Strutpain2.wav"
};

static char	*s_AttackSounds[] =						// 0x1013a438
{
	"sounds/monsters/Strutter/Strutattack1.wav",
	"sounds/monsters/Strutter/Strutattack2.wav",
	"sounds/monsters/Strutter/Strutattack3.wav",
	"sounds/monsters/Strutter/Strutattack4.wav"
};

static char	*s_MoveSounds[] =						// 0x1013a448
{
	"sounds/monsters/headless/scrape1.wav",
	"sounds/monsters/headless/scrape2.wav",
	"sounds/monsters/headless/scrape3.wav",
	"sounds/monsters/headless/scrape4.wav",
	"sounds/monsters/headless/step1.wav",
	"sounds/monsters/headless/step2.wav",
	"sounds/monsters/headless/step3.wav",
	"sounds/monsters/headless/step4.wav",
	"sounds/monsters/Strutter/StrutTaunt.wav"
};

static char	*s_Sprites[] =						// 0x1013a46c
{
	"sprites/particles/redfire.spr"
};

static char	*s_SpikeNodes[] =						// 0x1013a470
{
	"Spike1",
	"Spike2",
	"Spike3",
	"Spike4",
	"Spike5",
	"Spike6",
	"Spike7",
	"Spike8",
	"Spike9",
	"Spike10",
	"Spike11",
	"Spike12",
	"Spike13"
};


BEGIN_CLASS(CStrutterIce)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 42.5f, 31.25f, 42.5f, PF_HIDDEN | PF_DIMS)
	ADD_BOOLPROP_FLAG(AutomaticFire, 0, 0)
END_CLASS_DEFAULT_FLAGS(CStrutterIce, CBaseMonster, NULL, NULL, 0)

static DamageBar	s_DamageBar(0, 75.0f, "Ice Strutter", 2.0f);		// 0x10158fd0


static MonsterData	s_Data;							// 0x10158e48


void LoadStrutterIceData()
{
	s_Data.m_MaxHealth.Load("Hailbug", "MaxHealth", 75.0f);
	s_Data.m_DamageToGib.Load("Hailbug", "DamageToGib", 40.0f);
	s_Data.m_SightRange.Load("Hailbug", "SightRange", 2048.0f);
	s_Data.m_InfraVision.Load("Hailbug", "InfraVision", 1.0f);
	s_Data.m_FieldOfView.Load("Hailbug", "FieldOfView", 0.0f);
	s_Data.m_YawRate.Load("Hailbug", "YawRate", MATH_CIRCLE);
	s_Data.m_InnerZone.Load("Hailbug", "InnerZone", 80.0f);
	s_Data.m_MiddleZone.Load("Hailbug", "MiddleZone", 256.0f);
	s_Data.m_OuterZone.Load("Hailbug", "OuterZone", 1024.0f);
	s_Data.m_RunSpeed.Load("Hailbug", "RunSpeed", 280.0f);
	s_Data.m_WalkSpeed.Load("Hailbug", "WalkSpeed", 100.0f);
	s_Data.m_AirResistance.Load("Hailbug", "AirResistance", 1.0f);
	s_Data.m_WaterResistance.Load("Hailbug", "WaterResistance", 1.0f);
	s_Data.m_EarthResistance.Load("Hailbug", "EarthResistance", 1.0f);
	s_Data.m_FireResistance.Load("Hailbug", "FireResistance", 0.5f);
	s_Data.m_PainChance.Load("Hailbug", "PainChance", 90.0f);
	s_Data.m_MinPainTime.Load("Hailbug", "MinPainTime", 2.0f);
	s_Data.m_DropItemType.Load("Hailbug", "DropItemType", 0.0f);
	s_Data.m_DropItemChance.Load("Hailbug", "DropItemChance", 0.0f);
	s_Data.m_DropItemCount.Load("Hailbug", "DropItemCount", 0.0f);
	s_Data.m_MeleeDamage.Load("Hailbug", "MeleeDamage", 5.0f);
	s_Data.m_RangedDamage.Load("Hailbug", "RangedDamage", 5.0f);
	s_Data.m_MinFireTime.Load("Hailbug", "MinFireTime", 1.0f);
	s_Data.m_MaxFireTime.Load("Hailbug", "MaxFireTime", 3.0f);
	s_Data.m_PointValue.Load("Hailbug", "PointValue", 100.0f);
	s_Data.m_GibHealth.Load("Hailbug", "GibHealth", 150.0f);

	s_fMeleeDamage = s_Data.m_MeleeDamage;
	s_fRangedDamage = s_Data.m_RangedDamage;
	s_fMinFireTime = s_Data.m_MinFireTime;
	s_fMaxFireTime = s_Data.m_MaxFireTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrutterIce::CStrutterIce   [0x100a3c40]
// ----------------------------------------------------------------------- //

CStrutterIce::CStrutterIce(DBYTE nType) : CBaseMonster(nType)
{
	m_nState = MSTATE_AGGRESSIVE;
	SET_MONSTERDATA(s_Data)
	m_fNextAttack = 0.0f;
	m_fAttackRange = 80.0f;
	m_bHitting = false;
	m_fNextMoveTime = 0.0f;
	m_fNextShot = 0.0f;
	m_bAiming = false;
	m_bShooting = false;
	m_fNextSpike = 0.0f;
	m_nSpike = 0;
	m_dwFlags = AIF_ACCELERATE;
	m_fAmbientMin = 10.0f;
	m_fAmbientMax = 30.0f;
	m_fAmbientTime = Random(10.0f, 30.0f);
	VEC_SET(m_vEye, 0.0f, 16.0f, 0.0f);
	m_dwType = 0x2000;
	m_dwEnemyTypes &= ~0x2000;
	m_nSpecial = STSP_NONE;
}


CStrutterIce::~CStrutterIce()
{
	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}
	if(g_pCharMgr)
		g_pCharMgr->Remove(m_hObject, CHAR_TYPE1);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrutterIce::InitAnims   [0x100a3f70]
// ----------------------------------------------------------------------- //

void CStrutterIce::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_STRUTTER);
	if(pAnims)
	{
		m_pAnims = pAnims;
		return;
	}

	m_pAnims = new MonsterAnims;
	m_pAnims->Set(MA_RUN, "Run");
	m_pAnims->Set(MA_WALK, "Run");
	m_pAnims->Set(MA_AMBIENT, "AmbA");
	m_pAnims->Set(MA_AMBIENT2, "AmbB");
	m_pAnims->Set(MA_AMBIENT3, "AmbA");
	m_pAnims->Set(MA_ATTACK, "AttackA");
	m_pAnims->Set(MA_ATTACK2, "AttackB");
	m_pAnims->Set(MA_ATTACK3, "AttackC");
	m_pAnims->Set(MA_DEATH, "DeathA");
	m_pAnims->Set(MA_DEATH2, "DeathA");
	m_pAnims->Set(MA_DEATH3, "DeathA");
	m_pAnims->Set(MA_PAIN, "HitA");
	m_pAnims->Set(MA_PAIN2, "HitA");
	m_pAnims->Set(MA_JUMP, "Run");
	m_pAnims->Set(MA_FALL, "Run");
	m_pAnims->Set(MA_LAND, "Run");
	m_pAnims->Init(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrutterIce::PreCreate   [0x100a42d0]
// ----------------------------------------------------------------------- //

void CStrutterIce::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseMonster::PreCreate(pCreate, nType);
	m_pGibInfo = g_ModelMgr.AddKnown(22);

	if(nType != 3)
	{
		pCreate->SetFilename(MODEL_STRUTTER);
		pCreate->SetSkinName(SKIN_STRUTTER);
	}

	CACHE_SOUNDS(s_SightSounds)
	CACHE_SOUNDS(s_DeathSounds)
	CACHE_SOUNDS(s_AmbientSounds)
	CACHE_SOUNDS(s_PainSounds)
	CACHE_SOUNDS(s_AttackSounds)
	CACHE_SOUNDS(s_MoveSounds)
	CACHE_SPRITES(s_Sprites)
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrutterIce::Update   [0x100a4440]
//	PURPOSE:	Turns more slowly while it aims.
// ----------------------------------------------------------------------- //

void CStrutterIce::Update()
{
	CBaseMonster::Update();
	if(m_bAiming == true)
	{
		float fPart = (m_fNextAttack - m_fTime) * 1.4285715f;
		if(fPart < 0.0f)
			m_bFaceGoal = false;
		else
			m_vTurnRate.y = fPart * m_fYawRate;
	}
	else if(m_fTime >= m_fNextSpike && m_bShooting == true)
		ShootSpike();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrutterIce::ModelStringKey   [0x100a44b0]
// ----------------------------------------------------------------------- //

void CStrutterIce::ModelStringKey(void *pData)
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
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrutterIce::InitialUpdate   [0x100a45e0]
// ----------------------------------------------------------------------- //

void CStrutterIce::InitialUpdate(int nType)
{
	CBaseMonster::InitialUpdate(nType);
	g_pCharMgr->Add(m_hObject, CHAR_TYPE1);
	s_DamageBar.m_fMax = s_Data.m_MaxHealth;

	if(nType != 3)
	{
		m_fYawRate = m_vTurnRate.y;

		// Each one has a different size and color.
		float fScale = Random(1.0f, 1.25f);
		g_pServerDE->GetModelAnimUserDims(m_hObject, &m_vMin, &m_vMax, g_pServerDE->GetModelAnimation(m_hObject));
		VEC_MULSCALAR(m_vMin, m_vMin, fScale);
		VEC_MULSCALAR(m_vMax, m_vMax, fScale);
		g_pPhysicsLT->SetObjectDims(m_hObject, &m_vMin, &m_vMax, 0);
		CalcDims();

		DVector vScale;
		VEC_SET(vScale, fScale, fScale, fScale);
		g_pServerDE->ScaleObject(m_hObject, &vScale);

		float f, a;
		DVector vColor;
		vColor.x = Random(0.0f, 0.25f) * fScale;
		vColor.y = vColor.x / Random(1.0f, 10.0f);
		vColor.z = vColor.y / Random(1.0f, 10.0f);
		g_pServerDE->GetObjectColor(m_hObject, &f, &f, &f, &a);
		g_pServerDE->SetObjectColor(m_hObject, vColor.x, vColor.y, vColor.z, a);

		g_pPhysicsLT->SetObjectMass(m_hObject, fScale * 30.0f);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrutterIce::Unknown20   [0x100a4810]
//	PURPOSE:	Damage.
// ----------------------------------------------------------------------- //

void CStrutterIce::Unknown20(DamageInfo *pDamage)
{
	DVector vVel;

	bool bDead = (m_nState == MSTATE_DEAD);
	if(!bDead)
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

	CBaseMonster::Unknown20(pDamage);

	if(!bDead && m_nState == MSTATE_DEAD)
	{
		m_Sound.Stop();
		Unknown47();
		StopAttack();
		SetAnim(MA_DEATH, false);

		// The dead body is not high.
		g_pPhysicsLT->GetObjectDims(m_hObject, &m_vMin, &m_vMax);
		m_vMax.y = 1.0f;
		g_pPhysicsLT->SetObjectDims(m_hObject, &m_vMin, &m_vMax, 0);
		CalcDims();
		ShowDamageBar(&m_hObject, 0.0f, &s_DamageBar);
		HideDamageBar(&m_hObject);
	}
	else
		StartPain(pDamage);

	if(!bDead && m_nState != MSTATE_DEAD)
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

	if(DamageLimb(*pDamage, m_fHealth * 0.25f, m_fHealth * 0.05f, 50, !m_bDeadDone && m_nState == MSTATE_DEAD) == true)
		AddKillScore(pDamage->m_hAttacker, m_nScore);

	if(Unknown28() == true)
	{
		DVector vPush;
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


void CStrutterIce::Unknown45()		// 0x100a4ae0
{
	SoundInfo sound;
	if(!m_Unknown2bc)
	{
		m_Unknown2bc = true;
		char *pName = s_SightSounds[RandomInt(0, 1)];
		sound.PlayVolume(pName, &m_vPos, 0, SOUNDRADIUS_LARGE, 50, 0);
	}
}


void CStrutterIce::Unknown47()		// 0x100a4b40
{
	PlayRandomSound(s_DeathSounds, 0, 2, &m_vPos, SOUNDRADIUS_LARGE, 50);
}


void CStrutterIce::PlayPainSound()		// 0x100a4b90
{
	PlayRandomSound(s_PainSounds, 0, 1, &m_vPos, SOUNDRADIUS_LARGE, 50);
}


void CStrutterIce::PlayAmbientSound()		// 0x100a4be0
{
	PlayRandomSound(s_AmbientSounds, 0, 2, &m_vPos, SOUNDRADIUS_LARGE, 50);
}


void CStrutterIce::PlayScrapeSound(bool bLeft)		// 0x100a4c30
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


void CStrutterIce::PlayStepSound(bool bLeft)		// 0x100a4cf0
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
			sound.Play3D(s_MoveSounds[nSound], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrutterIce::MeleeAttack   [0x100a4db0]
// ----------------------------------------------------------------------- //

void CStrutterIce::MeleeAttack()
{
	SoundInfo sound;
	sound.Play3D(s_AttackSounds[RandomInt(1, 2)], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);

	TraceInfo trace;
	trace.TraceDir(m_vPos, m_vForward, m_fAttackRange, INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY,
		TraceFilterObject, m_hObject, 0x4443);

	if(trace.m_hObject)
	{
		DamageInfo damage(s_fMeleeDamage, m_vForward, trace.m_vPoint, 0, m_hObject, 1, 0);
		DamageObject(trace.m_hObject, &damage);
		PlayHitSound();
	}
}


bool CStrutterIce::CanHitEnemy()		// 0x100a18f0
{
	if(IsBusy() == true || !m_hEnemy || m_fTime < m_fNextAttack)
		return false;
	return CanHit(m_hEnemy);
}


void CStrutterIce::SetNextMove()		// 0x100a1930
{
	m_fNextMoveTime = Random(0.5f, 2.0f) + m_fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrutterIce::ShootSpike   [0x100a5140]
//	PURPOSE:	Shoots one spike of the back at the enemy.
// ----------------------------------------------------------------------- //

void CStrutterIce::ShootSpike()
{
	if(!m_hEnemy)
		return;

	DVector vCenter, vStart, vTarget, vDir, vMin, vMax;
	DRotation rRot;
	g_pServerDE->GetModelNodeTransform(m_hObject, s_SpikeNodes[6], &vCenter, &rRot);
	g_pServerDE->GetModelNodeTransform(m_hObject, s_SpikeNodes[m_nSpike], &vStart, &rRot);
	g_pServerDE->SetModelNodeHideStatus(m_hObject, s_SpikeNodes[m_nSpike], true);
	m_nSpike++;
	if(m_nSpike >= 13)
		m_nSpike = 0;

	// It aims forward, at the height of the enemy.
	DVector vEnemy;
	g_pServerDE->GetObjectPos(m_hEnemy, &vEnemy);
	vTarget.y = vEnemy.y;
	float fDist = VEC_DIST(vEnemy, vCenter);
	vTarget.x = fDist * m_vForward.x + vCenter.x;
	vTarget.z = fDist * m_vForward.z + vCenter.z;
	g_pServerDE->GetObjectDims(m_hEnemy, &vMin, &vMax);
	vTarget.y += vMax.y * 0.5f;
	VEC_SUB(vDir, vTarget, vCenter);
	VEC_NORM(vDir);

	TraceInfo trace;
	trace.TraceDir(vStart, vDir, 2048.0f, INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY,
		TraceFilterObject, m_hObject, 0x4443);
	if(trace.m_hObject)
	{
		DamageInfo damage;
		damage.Reset();
		damage.m_fDamage = Random(s_fRangedDamage * 0.5f, s_fRangedDamage);
		damage.m_hAttacker = m_hObject;
		VEC_COPY(damage.m_vDir, vDir);
		VEC_COPY(damage.m_vPos, trace.m_vPoint);
		damage.m_nType = 0x800;
		damage.m_hInflictor = 0;
		damage.m_Unknown28 = 2;
		DamageObject(trace.m_hObject, &damage);
	}

	ObjectMessage msg(0);
	msg.WriteObject(m_hObject);
	msg.WriteByte(0x29);
	msg.WriteByte(g_pSpriteIndices->Find("sprites/weapons/zerocannon/zerotrail.spr"));
	msg.WriteByte(1);
	msg.WriteVector(vStart);
	msg.WriteVector(trace.m_vPoint);
	msg.SendToAll(MID_SFX);
	m_fNextSpike = m_fTime + 0.155f;
}


void CStrutterIce::StartSpikes()		// 0x100a57d0
{
	SetAnim(MA_ATTACK2, true);
	m_fNextAttack = m_fTime + 0.467f;
	m_Sound.PlayLoop(s_AttackSounds[1], m_hObject, 0, SOUNDRADIUS_LARGE);
	ShootSpike();
}


void CStrutterIce::ShowSpikes()		// 0x100a5820
{
	for(int i=1; i < 13; i++)
		g_pServerDE->SetModelNodeHideStatus(m_hObject, s_SpikeNodes[i], false);
	m_nSpike = 0;
}


void CStrutterIce::Unknown53()		// 0x100a5860
{
	if(m_fTime >= m_fNextAttack)
	{
		SetAnim(MA_ATTACK, true);
		m_bAiming = true;
		m_fNextAttack = m_fTime + 0.7f;
		ShowSpikes();
		SoundInfo sound;
		sound.Play3D(s_AttackSounds[0], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
		m_vTurnRate.y = m_fYawRate;
	}
}


void CStrutterIce::SetNextShot()		// 0x100a58e0
{
	m_fNextShot = Random(s_fMinFireTime, s_fMaxFireTime) + m_fTime;
}


bool CStrutterIce::CanShootEnemy()		// 0x100a5910
{
	if(IsBusy() == true || !m_hEnemy || m_fTime < m_fNextShot || m_bAiming == true || m_bShooting == true || m_fTime < m_fNextAttack)
		return false;
	return CanShoot(m_hEnemy);
}


void CStrutterIce::StopAttack()		// 0x100a5970
{
	m_bAiming = false;
	m_bShooting = false;
	m_bFaceGoal = true;
	m_vTurnRate.y = m_fYawRate;
	m_fNextAttack = m_fTime - 0.1f;
	m_fTurnTime = g_pServerDE->GetTime();
	m_Sound.Stop();
	SetAnim(MA_WALK, true);
}


bool CStrutterIce::IsBusy()		// 0x100a2300
{
	if(m_bAiming == true || m_bShooting == true || m_bHitting == true || m_fTime < m_fNextAttack)
		return true;
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrutterIce::DoSpecialMove   [0x100a59d0]
//	PURPOSE:	Goes to the side for a short time, or taunts.
// ----------------------------------------------------------------------- //

void CStrutterIce::DoSpecialMove()
{
	if(!m_bOnGround)
		return;

	if(RandomInt(0, 99) < 90)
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
		VEC_ADD(vPos, m_vPos, vSide);
		m_Goal.Set(MOVEGOAL_TEMP, vPos, 0, 32.0f);
		SetAnim(MA_WALK, true);
	}
	else
		StartSpecial(STSP_TAUNT);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrutterIce::UpdateAI_Aggressive   [0x100a5c00]
// ----------------------------------------------------------------------- //

void CStrutterIce::UpdateAI_Aggressive()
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
			PathingFailed(FindPath(true));
		}
	}

	if(IsEnemyDead() == true)
	{
		StopAttack();
		SetNextMove();
		SetNextShot();
		SetAnim(MA_AMBIENT, true);
	}
	if(!m_hEnemy)
	{
		AIPrintf(this, "  CheckForPlayerTarget");
		CheckForPlayerTarget(true);
		if(m_hEnemy)
		{
			SetNextMove();
			SetNextShot();
			if(RandomInt(0, 99) < 30)
			{
				StartSpecial(STSP_TAUNT);
				return;
			}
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
			StopAttack();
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
			if(CanShootEnemy() == true)
			{
				AIPrintf(this, "    RangedAttack");
				Unknown53();
				return;
			}
			if(m_fTime > m_fNextAttack)
			{
				if(m_bAiming == true)
				{
					StartSpikes();
					m_bAiming = false;
					m_bFaceGoal = false;
					m_bShooting = true;
				}
				else if(m_bShooting == true)
				{
					if(Random(0.0f, 100.0f) < 75.0f && m_nSpike < 13)
					{
						if(CanSeeObject(m_hEnemy, true) != -1.0f)
						{
							m_bShooting = true;
							m_fNextAttack = m_fTime + 0.467f;
							return;
						}
					}
					m_bShooting = false;
					SetAnim(MA_ATTACK3, true);
					m_Sound.Stop();
					SoundInfo sound;
					sound.Play3D(s_AttackSounds[2], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
					SetNextMove();
					SetNextShot();
					StopAttack();
					m_fNextAttack = m_fTime + 0.3f;
				}
				else
				{
					AIPrintf(this, "    Attack Finished");
					SetAnim(MA_WALK, true);
					if(m_fTime > m_fNextMoveTime)
					{
						AIPrintf(this, "    DoSpecialMove");
						SetNextMove();
						DoSpecialMove();
					}
					m_bHitting = false;
				}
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


void CStrutterIce::TouchNotify(ObjectRef hObject, float fForce)		// 0x100a6470
{
	if(IsBusy() != true)
		CBaseMonster::TouchNotify(hObject, fForce);
}


void CStrutterIce::EndPain()		// 0x100a64a0
{
	CBaseMonster::EndPain();
	StopAttack();
}


void CStrutterIce::StartSpecial(int nSpecial)		// 0x100a64c0
{
	if(nSpecial == STSP_TAUNT)
	{
		SetAnim(MA_AMBIENT2, false);
		SoundInfo sound;
		sound.Play3D(s_MoveSounds[8], &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
		m_Unknown2c4 = m_nState;
		m_nState = MSTATE_SPECIAL;
		m_nSpecial = STSP_TAUNT;
		m_fSpecialEnd = m_fTime + 2.0f;
	}
}


void CStrutterIce::UpdateSpecial()		// 0x100a6540
{
	switch(m_nSpecial)
	{
		case STSP_NONE:
			DebugPrintf("In state AI_SPECIAL with STSP_NONE!!");
			break;
		case STSP_TAUNT:
			if(m_fTime >= m_fSpecialEnd)
			{
				m_nState = m_Unknown2c4;
				SetAnim(MA_RUN, true);
			}
			break;
		default:
			DebugPrintf("In state AI_SPECIAL with unhandled StrutterSpecial state!!");
	}
}


void CStrutterIce::SetDifficulty(int nDifficulty)		// 0x100a65a0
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


void CStrutterIce::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x100a6650
{
	CBaseMonster::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_bHitting);
	SaveFloat(hWrite, m_fNextShot);
	SaveFloat(hWrite, m_fAttackRange);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAiming);
	g_pServerDE->WriteToMessageByte(hWrite, m_bShooting);
	SaveFloat(hWrite, m_fNextSpike);
	SaveFloat(hWrite, m_fNextMoveTime);
	SaveFloat(hWrite, m_fSpecialEnd);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nSpike);
	SaveFloat(hWrite, m_fYawRate);
	g_pServerDE->WriteToMessageByte(hWrite, m_nSpecial);
	m_Sound.Save(hWrite);
}


void CStrutterIce::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x100a6760
{
	CBaseMonster::LoadObject(hRead, dwParam);
	m_bHitting = g_pServerDE->ReadFromMessageByte(hRead);
	m_fNextShot = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAttackRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAiming = g_pServerDE->ReadFromMessageByte(hRead);
	m_bShooting = g_pServerDE->ReadFromMessageByte(hRead);
	m_fNextSpike = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextMoveTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSpecialEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nSpike = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fYawRate = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nSpecial = g_pServerDE->ReadFromMessageByte(hRead);
	m_Sound.Load(hRead);
}


void CStrutterIce::Unknown54()		// 0x100a5110
{
	SetAnim(MA_ATTACK2, true);
	m_bHitting = true;
	m_fNextAttack = m_fTime + 0.7f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrutterIce::UpdateMovement_Aggressive   [0x100a2d70]
// ----------------------------------------------------------------------- //

void CStrutterIce::UpdateMovement_Aggressive()
{
	AIPrintf(this, "UpdateMovement_Aggressive: ");
	if(m_Goal.m_bSet == true && !m_bAiming && !m_bShooting && m_fTime > m_fSpecialEnd)
	{
		AIPrintf(this, "  HasGoal == DTRUE");
		if(m_bOnGround == true)
		{
			GROUND_MOVEMENT(m_fRunSpeed, m_fTime < m_fNextAttack)
		}
	}
	else
	{
		SLOW_DOWN()
	}
}


void CStrutterIce::Gib(DamageInfo *pDamage)		// 0x10079cf0
{
	GIB_MONSTER(pDamage)
}


void CStrutterIce::UpdateAI_Dead()		// 0x1007b540
{
	if(!m_bDeadDone)
		IsAnimDone(m_hObject);
	CBaseMonster::UpdateAI_Dead();
}
