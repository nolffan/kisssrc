// Tickler.cpp -- CTickler, who flies, shoots a cone of energy and rams its enemy.
//
// object.lto 0x100aa430 to 0x100aeb50.

#include "BossCommon.h"
#include "CharMgr.h"
#include "Flying.h"
#include "MonsterData.h"
#include "MotionMath.h"
#include "NodeVolume.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "Tickler.h"
#include "MsgIds.h"

#define MODEL_TICKLER	"models/creatures/Tickler.abc"
#define SKIN_TICKLER	"skins/creatures/Tickler.dtx"

#define TICKLER_SCALE	1.0f

#define SFX_TICKLERCHARGE	0x2d
#define SFX_TICKLERCONE		0x2e

#define CONE_ANGLE		0.19634954f
#define CONE_LENGTH		2048.0f

BEGIN_CLASS(CTickler)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 36.0f, 36.0f, 36.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(CTickler, CBaseMonster, NULL, NULL, 0)

extern char	*g_GibModels[4];						// 0x10141924

static float	s_fMeleeDamage = 12.0f;					// 0x1013aa08
static float	s_fRangedDamage = 100.0f;				// 0x1013aa0c
static float	s_fMinFireTime = 1.0f;					// 0x1013aa10
static float	s_fMaxFireTime = 3.0f;					// 0x1013aa14
static float	s_fMinChargeTime = 2.0f;				// 0x1013aa18
static float	s_fMaxChargeTime = 10.0f;				// 0x1013aa1c
static float	s_fChargeChance = 50.0f;				// 0x1013aa20
static float	s_fChargeMultiplier = 3.0f;				// 0x1013aa24

static char	*s_SightSounds[] =						// 0x1013aa28
{
	"sounds/monsters/Tickler/ticklersight1.wav",
	"sounds/monsters/Tickler/ticklersight2.wav"
};

static char	*s_AmbientSounds[] =						// 0x1013aa30
{
	"sounds/monsters/Tickler/ticklerambient1.wav",
	"sounds/monsters/Tickler/ticklerambient2.wav"
};

static char	*s_DeathSounds[] =						// 0x1013aa38
{
	"sounds/monsters/Tickler/ticklerdeath1.wav",
	"sounds/monsters/Tickler/ticklerdeath2.wav"
};

static char	*s_PainSounds[] =						// 0x1013aa40
{
	"sounds/monsters/Tickler/ticklerpain1.wav",
	"sounds/monsters/Tickler/ticklerpain2.wav"
};

static char	*s_AttackSounds[] =						// 0x1013aa48
{
	"sounds/monsters/Tickler/ticklerattack1.wav",
	"sounds/monsters/Tickler/ticklerattack2.wav",
	"sounds/monsters/Tickler/ticklerattack3.wav"
};

static char	*s_ChargeSounds[] =						// 0x1013aa54
{
	"sounds/monsters/Tickler/ticklercharge.wav",
	"sounds/monsters/Tickler/ticklerpowerup.wav"
};

static char	*s_Sprites[] =						// 0x1013aa5c
{
	"sprites/particles/acidball.spr"
};

static char	*s_Skins[] =						// 0x1013aa60
{
	"skins/creatures/gas_gibs.dtx"
};

static char	*s_Gibs[] =						// 0x101594b8
{
	g_GibModels[0],
	g_GibModels[1],
	g_GibModels[2],
	g_GibModels[3]
};

static char	*s_Models[] =						// 0x101594c8
{
	s_Gibs[0],
	s_Gibs[1],
	s_Gibs[2],
	s_Gibs[3]
};

static DamageBar	s_DamageBar(1, 300.0f, "Tickler", 4.0f);	// 0x10159438

IMPLEMENT_FROMHANDLE(CTickler)			// 0x100aa550

static MonsterData	s_Data;								// 0x101592b0


void LoadTicklerData()
{
	s_Data.m_MaxHealth.Load("Tickler", "MaxHealth", 300.0f);
	s_Data.m_DamageToGib.Load("Tickler", "DamageToGib", 150.0f);
	s_Data.m_SightRange.Load("Tickler", "SightRange", 2048.0f);
	s_Data.m_InfraVision.Load("Tickler", "InfraVision", 1.0f);
	s_Data.m_FieldOfView.Load("Tickler", "FieldOfView", 0.0f);
	s_Data.m_YawRate.Load("Tickler", "YawRate", MATH_CIRCLE);
	s_Data.m_InnerZone.Load("Tickler", "InnerZone", 128.0f);
	s_Data.m_MiddleZone.Load("Tickler", "MiddleZone", 1024.0f);
	s_Data.m_OuterZone.Load("Tickler", "OuterZone", 2048.0f);
	s_Data.m_RunSpeed.Load("Tickler", "RunSpeed", 320.0f);
	s_Data.m_WalkSpeed.Load("Tickler", "WalkSpeed", 160.0f);
	s_Data.m_AirResistance.Load("Tickler", "AirResistance", 0.75f);
	s_Data.m_WaterResistance.Load("Tickler", "WaterResistance", 1.0f);
	s_Data.m_EarthResistance.Load("Tickler", "EarthResistance", 1.25f);
	s_Data.m_FireResistance.Load("Tickler", "FireResistance", 1.0f);
	s_Data.m_PainChance.Load("Tickler", "PainChance", 90.0f);
	s_Data.m_MinPainTime.Load("Tickler", "MinPainTime", 2.0f);
	s_Data.m_DropItemType.Load("Tickler", "DropItemType", 17.0f);
	s_Data.m_DropItemChance.Load("Tickler", "DropItemChance", 1.0f);
	s_Data.m_DropItemCount.Load("Tickler", "DropItemCount", 10.0f);
	s_Data.m_MeleeDamage.Load("Tickler", "MeleeDamage", 12.0f);
	s_Data.m_RangedDamage.Load("Tickler", "RangedDamage", 100.0f);
	s_Data.m_MinFireTime.Load("Tickler", "MinFireTime", 1.0f);
	s_Data.m_MaxFireTime.Load("Tickler", "MaxFireTime", 2.5f);
	s_Data.m_PointValue.Load("Tickler", "PointValue", 375.0f);
	s_Data.m_GibHealth.Load("Tickler", "GibHealth", 300.0f);

	s_fMeleeDamage = s_Data.m_MeleeDamage;
	s_fRangedDamage = s_Data.m_RangedDamage;
	s_fMinFireTime = s_Data.m_MinFireTime;
	s_fMaxFireTime = s_Data.m_MaxFireTime;

	s_Data.m_ChargeMultiplier.Load("Tickler", "ChargeMultiplier", 2.0f);
	s_fChargeMultiplier = s_Data.m_ChargeMultiplier;

	s_Data.m_MinChargeTime.Load("Tickler", "MinChargeTime", 2.0f);
	s_fMinChargeTime = s_Data.m_MinChargeTime;

	s_Data.m_MaxChargeTime.Load("Tickler", "MaxChargeTime", 10.0f);
	s_fMaxChargeTime = s_Data.m_MaxChargeTime;

	s_Data.m_ChargeChance.Load("Tickler", "ChargeChance", 50.0f);
	s_fChargeChance = s_Data.m_ChargeChance;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::CTickler   [0x100aac20]
// ----------------------------------------------------------------------- //

CTickler::CTickler(DBYTE nType) : CBaseMonster(nType)
{
	m_nState = MSTATE_AGGRESSIVE;
	SET_MONSTERDATA(s_Data)
	m_fNextAttack = 0.0f;
	m_fAttackRange = 128.0f;
	m_fNextShot = 0.0f;
	m_vTurnRate.x = 3.14159265f;
	m_vTurnRate.y = 6.2831853f;
	m_vTurnRate.z = 3.14159265f;
	m_dwFlags = AIF_ACCELERATE | AIF_FLY;
	m_bAttacking = false;
	m_fNextHeight = 0.0f;
	m_fHeight = 0.0f;
	VEC_SET(m_vEye, 0.0f, 24.0f, 0.0f);
	m_dwType = 0x800;
	m_bShooting = false;
	m_fShotTime = 0.0f;
	m_fNextAim = 0.0f;
	m_bCone = false;
	m_fConeEnd = 0.0f;
	m_bCharging = false;
	m_fChargeEnd = 0.0f;
	m_fChargeStart = 0.0f;
	m_bPreparing = false;
	m_bChargeDone = false;
	m_fNextCharge = 0.0f;
	m_bNear = false;
	m_fLookInterval = 0.5f;
}


CTickler::~CTickler()
{
	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::InitAnims   [0x100aaf50]
// ----------------------------------------------------------------------- //

void CTickler::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_TICKLER);
	if(pAnims)
	{
		m_pAnims = pAnims;
		return;
	}

	m_pAnims = new MonsterAnims;
	m_pAnims->Set(MA_RUN, "Fly");
	m_pAnims->Set(MA_WALK, "Fly");
	m_pAnims->Set(MA_AMBIENT, "AmbA");
	m_pAnims->Set(MA_AMBIENT2, "AmbA");
	m_pAnims->Set(MA_AMBIENT3, "AmbA");
	m_pAnims->Set(MA_ATTACK, "AttackA");
	m_pAnims->Set(MA_ATTACK2, "AttackB1");
	m_pAnims->Set(MA_ATTACK3, "AttackB2");
	m_pAnims->Set(MA_ATTACK4, "AttackB3");
	m_pAnims->Set(MA_UNKNOWN11, "AttackC");
	m_pAnims->Set(MA_DEATH, "DeathA");
	m_pAnims->Set(MA_DEATH2, "DeathA");
	m_pAnims->Set(MA_DEATH3, "DeathA");
	m_pAnims->Set(MA_PAIN, "Pain");
	m_pAnims->Set(MA_PAIN2, "Pain");
	m_pAnims->Set(MA_JUMP, "AmbA");
	m_pAnims->Set(MA_FALL, "AmbA");
	m_pAnims->Set(MA_LAND, "AmbA");
	m_pAnims->Init(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::PreCreate   [0x100ab2e0]
// ----------------------------------------------------------------------- //

void CTickler::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseMonster::PreCreate(pCreate, nType);
	m_pGibInfo = g_ModelMgr.AddKnown(23);

	if(nType != 3)
	{
		*pCreate->m_pFlags &= ~FLAG_GRAVITY;
		pCreate->SetFilename(MODEL_TICKLER);
		pCreate->SetSkinName(SKIN_TICKLER);
	}

	CACHE_SOUNDS(s_SightSounds)
	CACHE_SOUNDS(s_AmbientSounds)
	CACHE_SOUNDS(s_PainSounds)
	CACHE_SOUNDS(s_DeathSounds)
	CACHE_SOUNDS(s_AttackSounds)
	CACHE_SOUNDS(s_ChargeSounds)
	CACHE_MODELS(s_Models)
	CACHE_SPRITES(s_Sprites)
	CACHE_SKINS(s_Skins)
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::Update   [0x100ab4a0]
// ----------------------------------------------------------------------- //

void CTickler::Update()
{
	if(m_bShooting == true && m_hEnemy)
	{
		UpdateAim();
		TurnToPoint(m_vAim);
	}
	else if(m_bCharging == true)
	{
		if(m_bPreparing == true)
		{
			ResetStuck();
			if(m_fTime >= m_fChargeStart)
				Charge();
		}
		else
		{
			bool bEnd = true;
			if(m_hEnemy)
			{
				DVector vPos, vDir;
				g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
				g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
				VEC_SUB(vDir, vPos, m_vPos);
				if((VEC_MAGSQR(vDir) >= 102400.0f || m_bNear) && m_fTime < m_fChargeEnd)
				{
					float fScale = 1.0f / VEC_MAG(vDir);
					VEC_MULSCALAR(m_vChargeDir, vDir, fScale);
					TurnToDir(m_vChargeDir);
					bEnd = false;
				}
			}
			if(bEnd)
				EndCharge();
		}
	}

	CBaseMonster::Update();

	if(m_bCone == true)
	{
		if(m_fTime < m_fConeEnd)
			UpdateCone();
		else
		{
			m_bCone = false;
			m_fConeEnd = 0.0f;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::ModelStringKey   [0x100ab680]
// ----------------------------------------------------------------------- //

void CTickler::ModelStringKey(void *pData)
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


void CTickler::InitialUpdate(int nType)		// 0x100ab720
{
	CBaseMonster::InitialUpdate(nType);
	s_DamageBar.m_fMax = s_Data.m_MaxHealth;
	if(nType != 3)
	{
		DVector vScale, vMin, vMax, vPos;

		g_pPhysicsLT->SetObjectMass(m_hObject, 100.0f);
		g_pPhysicsLT->SetFrictionCoefficient(m_hObject, 0.0f);
		VEC_SET(vScale, TICKLER_SCALE, TICKLER_SCALE, TICKLER_SCALE);
		g_pServerDE->ScaleObject(m_hObject, &vScale);
		g_pPhysicsLT->GetObjectDims(m_hObject, &vMin, &vMax);
		VEC_MULSCALAR(vMin, vMin, TICKLER_SCALE);
		VEC_MULSCALAR(vMax, vMax, TICKLER_SCALE);
		g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
		CalcDims();
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		m_fHeight = vPos.y;
		SetAnim(MA_AMBIENT, true);
		m_fYawRate = m_vTurnRate.y;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::Gib   [0x100ab8b0]
// ----------------------------------------------------------------------- //

void CTickler::Gib(DamageInfo *pDamage)
{
	DVector vVel, vPos, vMin, vMax, vGib;

	g_pServerDE->GetVelocity(m_hObject, &vVel);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax);

	if(g_GibDetail.m_nGibs > 0)
	{
		int nGibs = RandomInt(g_GibDetail.m_nGibs >> 1, g_GibDetail.m_nGibs);
		for(int i=0; i < nGibs; i++)
		{
			vGib.x = Random(0.0f, 2.0f) - 1.0f;
			vGib.y = Random(0.0f, 2.0f) - 1.0f;
			vGib.z = Random(0.0f, 2.0f) - 1.0f;
			VEC_NORM(vGib);
			vGib.x *= Random(50.0f, 500.0f);
			vGib.y *= Random(50.0f, 500.0f);
			vGib.z *= Random(50.0f, 500.0f);
			VEC_ADD(vGib, vVel, vGib);
			float fScale = Random(1.0f, 2.5f);
			AddGib(m_hObject, &vPos, &vMin, &vMax, &vGib, fScale, 5.0f, m_nBlood, true);
		}
	}

	AddGibEffect(&vPos, &vMin, &vMax, 1.0f);
	g_DeadList.Remove(m_hObject);
	g_pServerDE->RemoveObject(m_hObject);
	PlaySplatterSound();
	AddKillScore(pDamage->m_hAttacker, m_nScore);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::Unknown20   [0x100abb60]
//	PURPOSE:	Damage.
// ----------------------------------------------------------------------- //

void CTickler::Unknown20(DamageInfo *pDamage)
{
	DVector vVel;

	if(m_bDeadDone == true)
	{
		m_fBodyHealth -= pDamage->m_fDamage;
		if(m_fBodyHealth <= 0.0f)
		{
			Gib(pDamage);
			CPlayerObj *pPlayer = CPlayerObj::Get(pDamage->m_hAttacker);
			if(pPlayer)
				pPlayer->AddKillScore(250);
		}
		g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
		AddBlood(&pDamage->m_vPos, &pDamage->m_vDir, &vVel, m_nBlood, pDamage->m_nType);
		return;
	}

	bool bPush = true;
	if(CTickler::Get(pDamage->m_hAttacker))
		pDamage->m_fDamage *= 0.5f;

	bool bDead = (m_nState == MSTATE_DEAD);
	if(!bDead)
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

	CBaseMonster::Unknown20(pDamage);

	if(m_nState == MSTATE_DEAD && !bDead)
	{
		Unknown47();
		SetFlags(m_hObject, GetFlags(m_hObject) | FLAG_GRAVITY);
		ShowDamageBar(&m_hObject, 0.0f, &s_DamageBar);
		HideDamageBar(&m_hObject);
		StopAttacks(pDamage->m_fDamage);
		bPush = false;
	}
	else
		StartPain(pDamage);

	if(!bDead && m_nState != MSTATE_DEAD)
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

	if(bPush == true && Unknown28() == true)
	{
		DVector vPush;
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


void CTickler::TouchNotify(ObjectRef hObject, float fForce)		// 0x100abdd0
{
	if(IsBusy() != true)
		CBaseMonster::TouchNotify(hObject, fForce);
}


void CTickler::Unknown45()		// 0x100abe00
{
	SoundInfo sound;
	if(!m_Unknown2bc)
	{
		m_Unknown2bc = true;
		char *pName = s_SightSounds[RandomInt(0, 1)];
		sound.Play3D(pName, &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


void CTickler::Unknown47()		// 0x100abe60
{
	PlayRandomSound3D(s_DeathSounds, 0, 1, &m_vPos, SOUNDRADIUS_LARGE);
}


void CTickler::PlayPainSound()		// 0x100abeb0
{
	PlayRandomSound3D(s_PainSounds, 0, 1, &m_vPos, SOUNDRADIUS_LARGE);
}


void CTickler::PlayAmbientSound()		// 0x100abf00
{
	PlayRandomSound3D(s_AmbientSounds, 0, 1, &m_vPos, SOUNDRADIUS_MEDIUM);
}


void CTickler::Unknown54()		// 0x100abf50
{
	m_fNextAttack = m_fTime + 0.967f;
	SetAnim(MA_UNKNOWN11, true);
	m_bAttacking = true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::MeleeAttack   [0x100abf80]
// ----------------------------------------------------------------------- //

void CTickler::MeleeAttack()
{
	TraceInfo trace;
	trace.TraceDir(m_vPos, m_vForward, m_fAttackRange, INTERSECT_OBJECTS | IGNORE_NONSOLID,
		FilterObject, m_hObject, 0x4043);

	if(trace.m_hObject)
	{
		CBaseClass *pObject = CBaseClass::Get(trace.m_hObject);
		if(pObject)
		{
			DamageInfo damage(Random(s_fMeleeDamage * 0.5f, s_fMeleeDamage), m_vForward, trace.m_vPoint, 0, m_hObject, 1, 0);
			pObject->Unknown20(&damage);
			PlayHitSound();
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::CanHit   [0x100ac340]
// ----------------------------------------------------------------------- //

bool CTickler::CanHit(HOBJECT hObject)
{
	DVector vPos, vDir;
	g_pServerDE->GetObjectPos(hObject, &vPos);
	VEC_SUB(vPos, vPos, m_vPos);
	vDir = vPos;
	VEC_NORM(vDir);

	if(VEC_MAGSQR(vPos) < m_fMeleeRange * m_fMeleeRange && VEC_DOT(vDir, m_vForward) > 0.7071f)
		return true;
	return false;
}


bool CTickler::CanHitEnemy()		// 0x100ac440
{
	if(IsBusy() != true && m_hEnemy)
		return CanHit(m_hEnemy);
	return false;
}


void CTickler::StopHit()		// 0x100ac470
{
	m_bAttacking = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::DamageByCone   [0x100ac480]
// ----------------------------------------------------------------------- //

void CTickler::DamageByCone(HOBJECT hObject, float fTime)
{
	DVector vPos;
	DamageInfo damage;
	damage.Reset();
	damage.m_fDamage = s_fRangedDamage * fTime;
	VEC_COPY(damage.m_vDir, m_Cone.GetDir());
	damage.m_hAttacker = m_hObject;
	damage.m_nType = 0x2000;
	damage.m_Unknown28 = 8;

	g_pServerDE->GetObjectPos(hObject, &vPos);
	VEC_COPY(damage.m_vPos, vPos);

	CPlayerObj *pPlayer = CPlayerObj::Get(hObject);
	if(pPlayer)
	{
		int nState = pPlayer->m_nState;
		pPlayer->Unknown20(&damage);
		if(nState == 1 && (pPlayer->m_nState == 3 || pPlayer->m_nState == 2))
			m_bKilledPlayer = true;
		else
			m_bKilledPlayer = false;
	}
	else
	{
		CBaseClass *pObject = CBaseClass::Get(hObject);
		if(pObject)
			pObject->Unknown20(&damage);
	}
}


void CTickler::UpdateCone()		// 0x100ac5f0
{
	float fTime = g_pServerDE->GetFrameTime();

	HOBJECT hObject = g_pCharMgr->GetFirst(0);
	if(m_Cone.IsObjectIn(hObject, false) == true)
		DamageByCone(hObject, fTime);

	hObject = g_pCharMgr->GetFirst(2);
	while(hObject)
	{
		if(hObject != m_hObject && m_Cone.IsObjectIn(hObject, false) == true)
			DamageByCone(hObject, fTime);
		hObject = g_pCharMgr->GetNext(2);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::UpdateAim   [0x100ac680]
//	PURPOSE:	Aims at the point where the enemy will be when it shoots.
// ----------------------------------------------------------------------- //

void CTickler::UpdateAim()
{
	if(m_fTime >= m_fNextAim)
	{
		DVector vPos, vVel, vMove;
		g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
		g_pServerDE->GetVelocity(m_hEnemy, &vVel);
		float fTime = m_fShotTime - m_fTime;
		VEC_MULSCALAR(vMove, vVel, fTime);
		VEC_ADD(m_vAim, vPos, vMove);
		m_fNextAim = m_fTime + 0.5f;
	}
}


void CTickler::Unknown53()		// 0x100ac730
{
	m_bShooting = true;
	m_fNextAttack = m_fTime + 1.45f;
	SetAnim(MA_ATTACK, false);
	DebugPrintf("Time = %.2f, AttackTime = %.2f", m_fTime, m_fNextAttack);
	m_bFaceGoal = false;
	m_vTurnRate.y = 2.0734513f;
	m_fNextAim = 0.0f;
	m_fShotTime = m_fTime + 1.0f;
	UpdateAim();

	ObjectMessage msg(0);
	msg.WriteObject(m_hObject);
	msg.WriteByte(SFX_TICKLERCHARGE);
	msg.SendToAll(MID_SFX);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::Shoot   [0x100ac820]
//	PURPOSE:	Shoots the cone from the point between the eyes.
// ----------------------------------------------------------------------- //

void CTickler::Shoot()
{
	SetNextShot(false);
	if(!m_hEnemy)
		return;

	SoundInfo sound;
	sound.Play3D(s_AttackSounds[0], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);

	DVector vLeft, vRight, vStart, vLine, vEnemy, vMin, vMax, vDir;
	DRotation rRot;
	g_pServerDE->GetModelNodeTransform(m_hObject, "#leye", &vLeft, &rRot);
	g_pServerDE->GetModelNodeTransform(m_hObject, "#reye", &vRight, &rRot);
	VEC_SUB(vLine, vRight, vLeft);
	VEC_MULSCALAR(vLine, vLine, 0.5f);
	VEC_ADD(vStart, vLeft, vLine);

	g_pServerDE->GetObjectPos(m_hEnemy, &vEnemy);
	g_pServerDE->GetObjectDims(m_hEnemy, &vMin, &vMax);
	VEC_MULSCALAR(vMax, vMax, 0.5f);
	VEC_ADD(vEnemy, vEnemy, vMax);
	AimAtHeight(&m_vForward, &vStart, &vEnemy, &vDir);

	TraceInfo trace;
	trace.TraceDir(vStart, vDir, CONE_LENGTH, INTERSECT_HPOLY | IGNORE_NONSOLID, TraceFilterWorld, 0, 0x4443);
	VEC_SUB(vDir, trace.m_vPoint, vStart);
	float fDist = VEC_MAG(vDir);
	VEC_MULSCALAR(vDir, vDir, 1.0f / fDist);
	float fRadius = (float)(tan(CONE_ANGLE * 0.1) * fDist);
	m_Cone.Set(vStart, vDir, CONE_ANGLE, 0.0f, fRadius, fDist, fDist);
	m_bCone = true;
	m_fConeEnd = m_fTime + 0.5f;

	ObjectMessage msg(0);
	msg.WriteByte(SFX_TICKLERCONE);
	msg.WriteVector(vStart);
	msg.WriteVector(vDir);
	msg.SendSFX(vStart);
}


void CTickler::SetNextShot(bool bShort)		// 0x100acdb0
{
	if(bShort == true)
		m_fNextShot = Random(0.25f, s_fMinFireTime) + m_fTime;
	else
		m_fNextShot = Random(s_fMinFireTime, s_fMaxFireTime) + m_fTime;
}


void CTickler::StopShot()		// 0x100acdf0
{
	SetNextShot(false);
	m_bShooting = false;
	m_bFaceGoal = true;
	m_vTurnRate.y = m_fYawRate;
}


bool CTickler::CanShootEnemy()		// 0x100ace20
{
	if(IsBusy() != true && m_hEnemy && m_fTime >= m_fNextShot)
		return CanShoot(m_hEnemy);
	return false;
}


bool CTickler::IsBusy()		// 0x100ace60
{
	if(m_bShooting == true || m_bAttacking == true || m_bCharging == true || m_fTime < m_fNextAttack)
		return true;
	return false;
}


void CTickler::SetNextCharge(bool bShort)		// 0x100acea0
{
	if(bShort == true)
		m_fNextCharge = Random(0.25f, s_fMinChargeTime) + m_fTime;
	else
		m_fNextCharge = Random(s_fMinChargeTime, s_fMaxChargeTime) + m_fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::CanCharge   [0x100acee0]
// ----------------------------------------------------------------------- //

bool CTickler::CanCharge()
{
	if(m_fTime >= m_fNextCharge && m_hEnemy)
	{
#ifdef KISSSRC_MODERN
		if(Random(0.0f, 99.0f) >= s_fChargeChance)
#else
		if(Random(0.0f, 99.0f) < s_fChargeChance)
#endif
		{
			SetNextCharge(false);
			return false;
		}

		if(m_Goal.m_nType == MOVEGOAL_ENEMY && IsBusy() != true)
		{
			CNodeVolume *pVolume;
			CPlayerObj *pPlayer = CPlayerObj::FromHandle(m_hEnemy.m_hObject);
			if(pPlayer)
				pVolume = pPlayer->GetNodeVolume();
			else
			{
				CBaseMonster *pMonster = CBaseMonster::FromHandle(m_hEnemy.m_hObject);
				if(!pMonster)
					return false;
				pVolume = pMonster->m_pVolume;
			}

			if(pVolume)
			{
				DVector vPos;
				g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
				float fDist = VEC_DISTSQR(vPos, m_vPos);
				if(fDist < m_Unknown1e8 * m_Unknown1e8)
				{
					if(fDist < 262144.0f)
						m_bNear = true;
					else
						m_bNear = false;
					return true;
				}
			}
		}
	}
	return false;
}


void CTickler::StartCharge()		// 0x100ad020
{
	SetAnim(MA_ATTACK2, true);
	m_bCharging = true;
	m_bPreparing = true;
	m_fChargeStart = m_fTime + 0.5f;
}


void CTickler::Charge()		// 0x100ad050
{
	DVector vPos, vDir;

	m_bPreparing = false;
	m_fChargeStart = 0.0f;
	g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
	VEC_SUB(vDir, vPos, m_vPos);
	m_bFaceGoal = false;
	m_fChargeEnd = VEC_MAG(vDir) / (s_fChargeMultiplier * m_fRunSpeed) + m_fTime - 0.1f;
	float fScale = 1.0f / VEC_MAG(vDir);
	VEC_MULSCALAR(m_vChargeDir, vDir, fScale);
	SetAnim(MA_ATTACK3, true);
}


void CTickler::EndCharge()		// 0x100ad140
{
	SetAnim(MA_ATTACK4, true);
	SetNextCharge(false);
	ResetCharge();
	m_bChargeDone = true;
	m_bFaceGoal = true;
	m_bAttacking = true;
	m_fNextAttack = m_fTime + 0.967f;
}


void CTickler::ResetCharge()		// 0x100ad190
{
	m_bFaceGoal = true;
	m_bCharging = false;
	m_bPreparing = false;
	m_fChargeEnd = 0.0f;
	m_fChargeStart = 0.0f;
	m_bChargeDone = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::UpdateAI_Aggressive   [0x100ad1c0]
// ----------------------------------------------------------------------- //

void CTickler::UpdateAI_Aggressive()
{
	AIPrintf(this, "UpdateAI_Aggressive: ");
	UpdateStuck();

	if(m_Stuck.m_bStuck == true)
	{
		AIPrintf(this, "  m_bStuck == DTRUE");
		if(m_bCharging == true)
			EndCharge();
		else
		{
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
	}

	if(IsEnemyDead() == true)
	{
		m_fNextAttack = m_fTime;
		StopShot();
		StopHit();
		ResetCharge();
		SetAnim(MA_AMBIENT, true);
	}
	if(!m_hEnemy)
	{
		AIPrintf(this, "  CheckForPlayerTarget");
		CheckForPlayerTarget(true);
		if(m_hEnemy)
		{
			SetNextShot(false);
			SetNextCharge(false);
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

			bool bHidden = IsEnemyHidden();
			if(m_bLook == true && !IsBusy() && bHidden == true)
			{
				PathingFailed(FindPath(true));
				return;
			}
			if(CanHitEnemy() == true)
			{
				Unknown54();
				return;
			}
			if(CanShootEnemy() == true)
			{
				Unknown53();
				return;
			}
			if(!bHidden && CanCharge() == true)
			{
				StartCharge();
				return;
			}
			if(m_fTime >= m_fNextAttack && (m_bAttacking == true || m_bShooting == true))
			{
				DebugPrintf("Attack over at = %.2f", m_fTime);
				StopShot();
				ResetCharge();
				StopHit();
				g_pServerDE->GetObjectFlags(m_hObject);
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
			SetNextCharge(true);
			g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
			m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
		}
		else if(m_Stuck.m_bStuck == true)
			m_Goal.Clear();
		SetAnim(MA_RUN, true);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::UpdateMovement_Aggressive   [0x100ada70]
// ----------------------------------------------------------------------- //

void CTickler::UpdateMovement_Aggressive()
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

		g_pPhysicsLT->GetVelocity(m_hObject, &vOld);
		if(m_fTime < m_fNextAttack || m_bPreparing == true)
		{
			vVel = vOld;
			ApplyFriction(&vVel, 256.0f, m_fMoveInterval);
		}
		else if(m_bCharging == true && m_hEnemy)
		{
			float fSpeed = s_fChargeMultiplier * m_fRunSpeed;
			vVel = vOld;
			VEC_MULSCALAR(vMove, m_vChargeDir, fSpeed);
			AccelerateLimited(vMove, fSpeed, &vVel, 5120.0f, m_fMoveInterval);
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
			AccelerateLimited(vMove, m_fRunSpeed, &vVel, 1280.0f, m_fMoveInterval);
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

		if(!m_bCharging)
		{
			SelectHeight();
			FlyToHeight(&vVel);
			FollowVolumeHeight(&vVel);
		}
		m_Stuck.SetVel(m_hObject, &vVel);
	}
	else
	{
		AIPrintf(this, "  HasGoal == DFALSE");
		g_pPhysicsLT->GetVelocity(m_hObject, &vOld);
		vVel = vOld;
		if(m_bChargeDone == true)
			ApplyFriction(&vVel, 1280.0f, m_fMoveInterval);
		else
		{
			ApplyFriction(&vVel, 256.0f, m_fMoveInterval);
			vVel.y = vOld.y;
		}
		m_Stuck.SetVelReset(m_hObject, &vVel, &m_vPos, &m_vForward, m_fTime);
	}
}


void CTickler::StopAttacks(float fDamage)		// 0x100ae110
{
	ResetCharge();
	StopShot();
	StopHit();
}


void CTickler::StartPain(DamageInfo *pDamage)		// 0x100ae130
{
	if(m_bCharging != true)
		CBaseMonster::StartPain(pDamage);
}


void CTickler::UpdateMovement_Pain()		// 0x100ae150
{
	FLY_STOP(g_pPhysicsLT, 256.0f)
}


void CTickler::SelectHeight()		// 0x100ae2e0
{
	FLY_SELECT_HEIGHT()
}


void CTickler::SetDifficulty(int nDifficulty)		// 0x100ae730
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


void CTickler::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x100ae7e0
{
	CBaseMonster::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fAttackRange);
	SaveFloat(hWrite, m_fNextShot);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAttacking);
	g_pServerDE->WriteToMessageByte(hWrite, m_bShooting);
	SaveFloat(hWrite, m_fNextHeight);
	SaveFloat(hWrite, m_fHeight);
	SaveFloat(hWrite, m_fYawRate);
	SaveFloat(hWrite, m_fShotTime);
	SaveFloat(hWrite, m_fNextAim);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vAim);
	m_Cone.Save(hWrite);
	SaveFloat(hWrite, m_fConeEnd);
	g_pServerDE->WriteToMessageByte(hWrite, m_bCone);
	g_pServerDE->WriteToMessageByte(hWrite, m_bCharging);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vChargeDir);
	SaveFloat(hWrite, m_fChargeEnd);
	SaveFloat(hWrite, m_fChargeStart);
	g_pServerDE->WriteToMessageByte(hWrite, m_bPreparing);
	g_pServerDE->WriteToMessageByte(hWrite, m_bChargeDone);
	SaveFloat(hWrite, m_fNextCharge);
	g_pServerDE->WriteToMessageByte(hWrite, m_bNear);
}


void CTickler::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x100ae9b0
{
	CBaseMonster::LoadObject(hRead, dwParam);
	m_fAttackRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextShot = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAttacking = g_pServerDE->ReadFromMessageByte(hRead);
	m_bShooting = g_pServerDE->ReadFromMessageByte(hRead);
	m_fNextHeight = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fHeight = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fYawRate = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fShotTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextAim = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vAim);
	m_Cone.Load(hRead);
	m_fConeEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bCone = g_pServerDE->ReadFromMessageByte(hRead);
	m_bCharging = g_pServerDE->ReadFromMessageByte(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vChargeDir);
	m_fChargeEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fChargeStart = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bPreparing = g_pServerDE->ReadFromMessageByte(hRead);
	m_bChargeDone = g_pServerDE->ReadFromMessageByte(hRead);
	m_fNextCharge = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bNear = g_pServerDE->ReadFromMessageByte(hRead);
}


void CTickler::UpdateMovement_Dead()		// 0x10092000
{
	FLY_STOP(g_pServerDE, 1024.0f)
}


void CTickler::FlyToHeight(DVector *pVel)		// 0x100927e0
{
	FLY_TO_HEIGHT(pVel)
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CTickler::IsEnemyHidden   [0x10091330]
// ----------------------------------------------------------------------- //

bool CTickler::IsEnemyHidden()		// 0x10091330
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
