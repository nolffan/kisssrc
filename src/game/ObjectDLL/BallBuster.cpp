// BallBuster.cpp -- CBallBuster, who shoots balls (CCannonBall).
//
// object.lto 0x10067bd0 to 0x1006b390.

#include "BallBuster.h"
#include "BossCommon.h"
#include "CannonBall.h"
#include "MonsterData.h"
#include "MotionMath.h"

#define MODEL_BALLBUSTER	"models/creatures/ballbuster.abc"
#define SKIN_BALLBUSTER		"skins/creatures/ballbuster.dtx"

extern char		*g_GibModels[4];						// 0x10141924
extern char		*g_GibSkins[4];							// 0x10141934

static float	s_fMeleeDamage = 12.0f;					// 0x10134880
static float	s_fRangedDamage = 5.0f;					// 0x10134884
static float	s_fMinFireTime = 1.0f;					// 0x10134888
static float	s_fMaxFireTime = 3.0f;					// 0x1013488c
float			g_fCannonBallDamage = 10.0f;			// 0x10134890

static char	*s_GibModels[] =						// 0x10134894
{
	"models/gibs/BBuster_Head.abc",
	"models/gibs/BBuster_Cannon.abc",
	"models/gibs/BBuster_Foot.abc"
};

static char	*s_GibSkins[] =						// 0x101348a0
{
	"skins/creatures/ball_gibs.dtx",
	"skins/creatures/ball_gibs.dtx",
	"skins/creatures/ball_gibs.dtx"
};

static char	*s_SightSounds[] =						// 0x101348ac
{
	"sounds/monsters/ballbuster/ballsight1.wav",
	"sounds/monsters/ballbuster/ballsight2.wav",
	"sounds/monsters/ballbuster/ballsight3.wav"
};

static char	*s_DeflectSounds[] =						// 0x101348b8
{
	"sounds/monsters/ballbuster/balldeflect3.wav",
	"sounds/monsters/ballbuster/balldeflect4.wav"
};

static char	*s_DeathSounds[] =						// 0x101348c0
{
	"sounds/monsters/ballbuster/balldeath2.wav",
	"sounds/monsters/ballbuster/balldeath3.wav",
	"sounds/monsters/ballbuster/balldeath4.wav"
};

static char	*s_AmbientSounds[] =						// 0x101348cc
{
	"sounds/monsters/ballbuster/ballambient1.wav",
	"sounds/monsters/ballbuster/ballambient2.wav",
	"sounds/monsters/ballbuster/ballambient3.wav"
};

static char	*s_PainSounds[] =						// 0x101348d8
{
	"sounds/monsters/ballbuster/ballpain1.wav",
	"sounds/monsters/ballbuster/ballpain2.wav",
	"sounds/monsters/ballbuster/ballpain3.wav",
	"sounds/monsters/ballbuster/ballpain4.wav"
};

static char	*s_AttackSounds[] =						// 0x101348e8
{
	"sounds/monsters/ballbuster/attack1.wav",
	"sounds/monsters/ballbuster/attack2.wav",
	"sounds/monsters/ballbuster/ballhit1.wav",
	"sounds/monsters/ballbuster/ballhit1.wav",
	"sounds/damage/metalhit.wav"
};

static char	*s_StepSounds[] =						// 0x101348fc
{
	"sounds/monsters/common/step1.wav",
	"sounds/monsters/common/step2.wav",
	"sounds/monsters/common/step3.wav",
	"sounds/monsters/common/step4.wav"
};

static char	*s_Sprites[] =						// 0x1013490c
{
	"sprites/particles/smoke.spr",
	"sprites/weapons/muzzleflash1.spr"
};


BEGIN_CLASS(CBallBuster)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 34.0f, 50.0f, 34.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(CBallBuster, CBaseMonster, NULL, NULL, 0)

static char	*s_Models[] =						// 0x10156e78
{
	s_GibModels[0],
	s_GibModels[1],
	s_GibModels[2],
	g_GibModels[0],
	g_GibModels[1],
	g_GibModels[2],
	g_GibModels[3]
};

static char	*s_Skins[] =						// 0x10156e94
{
	s_GibSkins[0],
	s_GibSkins[1],
	s_GibSkins[2],
	g_GibSkins[0]
};

static DamageBar	s_DamageBar(1, 300.0f, "Ballbuster", 4.0f);		// 0x10156df8

IMPLEMENT_FROMHANDLE(CBallBuster)		// 0x10067d10


CBallBuster* CBallBuster::FromObject(CBaseClass *pObject)		// 0x10067d90
{
	if(pObject)
	{
		static HCLASS hClass = g_pServerDE->GetClass("CBallBuster");
		HCLASS hObjectClass = g_pServerDE->GetObjectClass(pObject->m_hObject);
		if(g_pServerDE->IsKindOf(hObjectClass, hClass))
			return (CBallBuster*)pObject;
	}
	return 0;
}


static MonsterData	s_Data;							// 0x10156c70


void LoadBallBusterData()
{
	s_Data.m_MaxHealth.Load("BallBuster", "MaxHealth", 300.0f);
	s_Data.m_DamageToGib.Load("BallBuster", "DamageToGib", 220.0f);
	s_Data.m_SightRange.Load("BallBuster", "SightRange", 2048.0f);
	s_Data.m_InfraVision.Load("BallBuster", "InfraVision", 1.0f);
	s_Data.m_FieldOfView.Load("BallBuster", "FieldOfView", 0.0f);
	s_Data.m_YawRate.Load("BallBuster", "YawRate", MATH_CIRCLE);
	s_Data.m_InnerZone.Load("BallBuster", "InnerZone", 128.0f);
	s_Data.m_MiddleZone.Load("BallBuster", "MiddleZone", 1024.0f);
	s_Data.m_OuterZone.Load("BallBuster", "OuterZone", 2048.0f);
	s_Data.m_RunSpeed.Load("BallBuster", "RunSpeed", 320.0f);
	s_Data.m_WalkSpeed.Load("BallBuster", "WalkSpeed", 70.0f);
	s_Data.m_AirResistance.Load("BallBuster", "AirResistance", 1.0f);
	s_Data.m_WaterResistance.Load("BallBuster", "WaterResistance", 1.0f);
	s_Data.m_EarthResistance.Load("BallBuster", "EarthResistance", 0.5f);
	s_Data.m_FireResistance.Load("BallBuster", "FireResistance", 1.0f);
	s_Data.m_PainChance.Load("BallBuster", "PainChance", 90.0f);
	s_Data.m_MinPainTime.Load("BallBuster", "MinPainTime", 2.0f);
	s_Data.m_DropItemType.Load("BallBuster", "DropItemType", 17.0f);
	s_Data.m_DropItemChance.Load("BallBuster", "DropItemChance", 1.0f);
	s_Data.m_DropItemCount.Load("BallBuster", "DropItemCount", 10.0f);
	s_Data.m_MeleeDamage.Load("BallBuster", "MeleeDamage", 12.0f);
	s_Data.m_RangedDamage.Load("BallBuster", "RangedDamage", 5.0f);
	s_Data.m_MinFireTime.Load("BallBuster", "MinFireTime", 1.0f);
	s_Data.m_MaxFireTime.Load("BallBuster", "MaxFireTime", 3.0f);
	s_Data.m_PointValue.Load("BallBuster", "PointValue", 750.0f);
	s_Data.m_GibHealth.Load("BallBuster", "GibHealth", 100.0f);

	s_fMeleeDamage = s_Data.m_MeleeDamage;
	s_fRangedDamage = s_Data.m_RangedDamage;
	s_fMinFireTime = s_Data.m_MinFireTime;
	s_fMaxFireTime = s_Data.m_MaxFireTime;
	g_fCannonBallDamage = s_Data.m_RangedDamage;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBallBuster::CBallBuster   [0x100683b0]
// ----------------------------------------------------------------------- //

CBallBuster::CBallBuster(DBYTE nType) : CBaseMonster(nType)
{
	m_nState = MSTATE_AGGRESSIVE;
	SET_MONSTERDATA(s_Data)
	m_vTurnRate.x = MATH_PI;
	m_vTurnRate.z = MATH_PI;
	m_fNextAttack = 0.0f;
	m_fAttackRange = 128.0f;
	m_fNextShot = 0.0f;
	m_fDeflectEnd = 0.0f;
	m_fLastShot = 0.0f;
	m_vTurnRate.y = MATH_CIRCLE;
	m_dwFlags = AIF_ACCELERATE;
	m_bAttacking = false;
	VEC_SET(m_vEye, 0.0f, 40.0f, 0.0f);
	m_dwType = 4;
}


CBallBuster::~CBallBuster()
{
	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBallBuster::InitAnims   [0x10068650]
// ----------------------------------------------------------------------- //

void CBallBuster::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_BALLBUSTER);
	if(pAnims)
	{
		m_pAnims = pAnims;
		return;
	}

	m_pAnims = new MonsterAnims;
	m_pAnims->Set(MA_RUN, "Run");
	m_pAnims->Set(MA_WALK, "Walk");
	m_pAnims->Set(MA_AMBIENT, "AmbA");
	m_pAnims->Set(MA_AMBIENT2, "AmbA");
	m_pAnims->Set(MA_AMBIENT3, "AmbA");
	m_pAnims->Set(MA_ATTACK, "AttackA");
	m_pAnims->Set(MA_ATTACK2, "AttackB");
	m_pAnims->Set(MA_ATTACK3, "AttackA");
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
//	ROUTINE:	CBallBuster::PreCreate   [0x100689b0]
// ----------------------------------------------------------------------- //

void CBallBuster::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseMonster::PreCreate(pCreate, nType);

	g_ModelMgr.AddKnown(8);
	g_ModelMgr.AddKnown(9);
	m_pGibInfo = g_ModelMgr.AddKnown(5);

	if(nType != 3)
	{
		pCreate->SetFilename(MODEL_BALLBUSTER);
		pCreate->SetSkinName(SKIN_BALLBUSTER);
	}

	CACHE_SOUNDS(s_SightSounds)
	CACHE_SOUNDS(s_DeathSounds)
	CACHE_SOUNDS(s_AmbientSounds)
	CACHE_SOUNDS(s_PainSounds)
	CACHE_SOUNDS(s_AttackSounds)
	CACHE_SOUNDS(s_DeflectSounds)
	CACHE_SOUNDS(s_StepSounds)
	CACHE_MODELS(s_Models)
	CACHE_SKINS(s_Skins)
	CACHE_SPRITES(s_Sprites)
}


void CBallBuster::Think()		// 0x10068bb0
{
	if(m_fTime >= m_fDeflectEnd)
		CBaseMonster::Think();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBallBuster::ModelStringKey   [0x10068bd0]
// ----------------------------------------------------------------------- //

void CBallBuster::ModelStringKey(void *pData)
{
	ArgList *pArgs = (ArgList*)pData;
	if(!pArgs || !pArgs->argv || !pArgs->argc)
		return;

	for(int i=0; i < pArgs->argc; i++)
	{
		char *pKey = pArgs->argv[i];
		if(!pKey)
			continue;

		if(stricmp(pKey, "shoot_left") == 0)
			Shoot();
		if(stricmp(pKey, "melee") == 0)
			MeleeAttack();
		else if(stricmp(pKey, "sound") == 0)
		{
			PlaySound(pArgs->argv[i+1]);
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
		else if(stricmp(pKey, "step_left") == 0)
		{
			SoundInfo sound;
			if(RandomInt(0, 99) < 50)
				sound.Play3D(s_StepSounds[0], &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
			else
				sound.Play3D(s_StepSounds[2], &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
		}
		else if(stricmp(pKey, "step_right") == 0)
		{
			SoundInfo sound;
			if(RandomInt(0, 99) < 50)
				sound.Play3D(s_StepSounds[1], &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
			else
				sound.Play3D(s_StepSounds[3], &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
		}
		else if(stricmp(pKey, "end_attack") == 0)
			EndAttack();
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBallBuster::InitialUpdate   [0x10068e80]
// ----------------------------------------------------------------------- //

void CBallBuster::InitialUpdate(int nType)
{
	CBaseMonster::InitialUpdate(nType);
	s_DamageBar.m_fMax = s_Data.m_MaxHealth;
	g_pServerDE->SetModelNodeHideStatus(m_hObject, "NODE_normals", true);

	if(nType != 3)
	{
		g_pPhysicsLT->SetObjectMass(m_hObject, 100.0f);
		g_pPhysicsLT->SetClipToFlags(m_hObject, 0x4013);
		g_pPhysicsLT->SetClipFlags(m_hObject, 2);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBallBuster::Unknown20   [0x10068f00]
//	PURPOSE:	Damage.
// ----------------------------------------------------------------------- //

void CBallBuster::Unknown20(DamageInfo *pDamage)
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

	bool bDead = (m_nState == MSTATE_DEAD);
	if(!bDead)
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

	CBaseMonster::Unknown20(pDamage);

	if(m_nState == MSTATE_DEAD && !bDead)
	{
		if(RandomInt(0, 100) < 50)
			SetAnim(MA_DEATH2, false);
		Unknown47();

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

	if(Unknown28() == true)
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


void CBallBuster::TouchNotify(ObjectRef hObject, float fForce)		// 0x100691d0
{
	if(m_fTime >= m_fNextAttack && m_bAttacking != 1)
		CBaseMonster::TouchNotify(hObject, fForce);
}


void CBallBuster::Unknown45()		// 0x10069210
{
	SoundInfo sound;
	if(!m_Unknown2bc)
	{
		m_Unknown2bc = true;
		char *pName = s_SightSounds[RandomInt(0, 2)];
		sound.Play3D(pName, &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


void CBallBuster::Unknown46()		// 0x10069270
{
	PlayRandomSound3D(s_DeflectSounds, 0, 1, &m_vPos, SOUNDRADIUS_MEDIUM);
}


void CBallBuster::Unknown47()		// 0x100692c0
{
	PlayRandomSound3D(s_DeathSounds, 0, 2, &m_vPos, SOUNDRADIUS_LARGE);
}


void CBallBuster::PlayPainSound()		// 0x10069310
{
	PlayRandomSound3D(s_PainSounds, 0, 3, &m_vPos, SOUNDRADIUS_LARGE);
}


void CBallBuster::PlayAmbientSound()		// 0x10069360
{
	PlayRandomSound3D(s_AmbientSounds, 0, 2, &m_vPos, SOUNDRADIUS_MEDIUM);
}


void CBallBuster::Unknown54()		// 0x100693b0
{
	if(m_fTime >= m_fNextAttack)
	{
		m_fNextAttack = m_fTime + 0.967f;
		SetAnim(MA_ATTACK2, true);
		m_bAttacking = true;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBallBuster::MeleeAttack   [0x100693f0]
// ----------------------------------------------------------------------- //

void CBallBuster::MeleeAttack()
{
	TraceInfo trace;
	DVector vPos, vDir;

	if(!m_hEnemy)
		return;

	g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
	AimAtHeight(&m_vForward, &m_vPos, &vPos, &vDir);
	trace.TraceDir(m_vPos, vDir, m_fAttackRange, INTERSECT_OBJECTS | INTERSECT_HPOLY,
		FilterObject, m_hObject, 0x4043);

	if(trace.m_hObject)
	{
		DamageInfo damage(s_fMeleeDamage, m_vForward, trace.m_vPoint, 0, m_hObject, 1, 0);
		DamageObject(trace.m_hObject, &damage);

		SoundInfo sound;
		sound.Play3D(s_AttackSounds[4], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
	SetNextShot();
}


void CBallBuster::StartShot()		// 0x100697a0
{
	m_fNextAttack = m_fTime + 0.967f;
	SetAnim(MA_ATTACK, true);
	m_bFaceGoal = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBallBuster::Shoot   [0x100697d0]
//	PURPOSE:	Shoots a ball at the enemy, or forward if the enemy is not in front.
// ----------------------------------------------------------------------- //

void CBallBuster::Shoot()
{
	if(m_fTime - m_fLastShot < 0.967f || !m_hEnemy)
	{
		SetNextShot();
		return;
	}
	m_fLastShot = m_fTime;

	SoundInfo sound;
	sound.Play3D(s_AttackSounds[0], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);

	ObjectCreate create;
	CCannonBall *pBall = CCannonBall::Create(&create);
	SetNextShot();
	if(!pBall)
		return;

	pBall->SetDamage(s_fRangedDamage);
	pBall->m_hOwner.Set(m_hObject);

	DVector vPos, vSide, vTarget, vDir, vVel;
	VEC_COPY(vPos, m_vPos);
	VEC_MULSCALAR(vDir, m_vForward, 32.0f);
	VEC_ADD(vPos, vPos, vDir);
	VEC_SET(vSide, m_vForward.z, 0.0f, -m_vForward.x);
	VEC_MULSCALAR(vSide, vSide, -28.0f);
	VEC_ADD(vPos, vPos, vSide);
	vPos.y += 32.0f;
	g_pServerDE->SetObjectPos(pBall->m_hObject, &vPos);

	g_pServerDE->GetObjectPos(m_hEnemy, &vTarget);
	if(CPlayerObj::FromHandle(m_hEnemy.m_hObject))
		vTarget.y += 24.0f;
	VEC_SUB(vDir, vTarget, vPos);
	VEC_NORM(vDir);
	if(VEC_DOT(vDir, m_vForward) >= 0.7071f)
	{
		VEC_MULSCALAR(vVel, vDir, pBall->m_fSpeed);
		g_pPhysicsLT->SetVelocity(pBall->m_hObject, &vVel);
	}
	else
	{
		VEC_MULSCALAR(vVel, m_vForward, pBall->m_fSpeed);
		g_pPhysicsLT->SetVelocity(pBall->m_hObject, &vVel);
	}

	VEC_MULSCALAR(vDir, m_vForward, 24.0f);
	VEC_ADD(vPos, vPos, vDir);
	AddMuzzleFlash(&vPos, &m_vForward, s_Sprites[1], 0.25f, 5.0f);
}


void CBallBuster::SetNextShot()		// 0x10069ad0
{
	m_fNextShot = Random(s_fMinFireTime, s_fMaxFireTime) + m_fTime;
}


void CBallBuster::EndAttack()		// 0x10069b00
{
	m_bFaceGoal = true;
	m_fTurnTime = m_fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBallBuster::UpdateAI_Aggressive   [0x10069b20]
// ----------------------------------------------------------------------- //

void CBallBuster::UpdateAI_Aggressive()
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
			SetNextShot();
			Unknown45();
		}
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

			if(CanHitEnemy())
				Unknown54();
			else if(CanShootEnemy() == true)
				StartShot();
			else if(m_fTime > m_fNextAttack)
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
		m_bFaceGoal = true;
		if(m_hEnemy)
		{
			DVector vPos;

			g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
			if((vPos - m_vPos).MagSqr() < 262144.0f && CanSeePoint(m_hEnemy, vPos) != -1.0f)
			{
				SetNextShot();
				m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
			}
		}
		if(m_Stuck.m_bStuck == true)
			m_Goal.Clear();
		SetAnim(MA_RUN, true);
	}

	if(m_fTime > m_fNextAttack)
		m_bFaceGoal = true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBallBuster::UpdateMovement_Aggressive   [0x1006a310]
// ----------------------------------------------------------------------- //

void CBallBuster::UpdateMovement_Aggressive()
{
	AIPrintf(this, "UpdateMovement_Aggressive: ");
	if(m_Goal.m_bSet == true && !m_bAttacking)
	{
		AIPrintf(this, "  HasGoal == DTRUE");
		if(m_bOnGround == true)
		{
			GROUND_MOVEMENT(m_fRunSpeed, m_fTime < m_fNextAttack || m_fTime < m_fDeflectEnd)
		}
	}
	else
	{
		SLOW_DOWN()
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBallBuster::Gib   [0x1006a710]
// ----------------------------------------------------------------------- //

void CBallBuster::Gib(DamageInfo *pDamage)
{
	THROW_GIBS(pDamage)
}


void CBallBuster::SetDifficulty(int nDifficulty)		// 0x1006ab80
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


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBallBuster::ReflectShot   [0x1006ac30]
//	PURPOSE:	Turns a shot back that comes from the front and hits the metal plate.
// ----------------------------------------------------------------------- //

// The same as an AimFrame, with the functions for the shot that goes back.
struct ReflectFrame
{
	void		Spread(DVector vSize, float fAngle, DVector vOffset);	// 0x1006af90

	DVector		m_vPos;				// +0x00
	Rotation	m_rRot;				// +0x0c
	DVector		m_vForward;			// +0x1c
	DVector		m_vRight;			// +0x28
	DVector		m_vUp;				// +0x34
};

bool LineHitsSphere(DVector *pStart, DVector *pEnd, DVector *pCenter, float fRadius);	// 0x1006b140


bool CBallBuster::ReflectShot(AimFrame *pAim)
{
	if(m_nState == MSTATE_PAIN || Unknown24() == true)
		return false;

	ReflectFrame frame;
	g_pServerDE->GetObjectRotation(m_hObject, &frame.m_rRot);
	g_pServerDE->GetObjectPos(m_hObject, &frame.m_vPos);
	g_pServerDE->GetRotationVectors(&frame.m_rRot, &frame.m_vUp, &frame.m_vRight, &frame.m_vForward);
	if(VEC_DOT(frame.m_vForward, pAim->m_vForward) > -0.1736f)
		return false;

	DVector vCenter, vEnd;
	vCenter = frame.m_vPos + frame.m_vForward * 20.0f + frame.m_vUp * 10.0f;
	vEnd = pAim->m_vPos + pAim->m_vForward * 128.0f;
	if(!LineHitsSphere(&pAim->m_vPos, &vEnd, &vCenter, 16.0f))
		return false;

	float fAngle = (float)acos(VEC_DOT(frame.m_vForward, pAim->m_vForward));
	frame.Spread(DVector(4.0f, 4.0f, 4.0f), (180.0f - DEG_TO_RAD(fAngle)) * 0.25f, DVector(0.0f, 0.0f, 0.0f));
	pAim->m_vPos = frame.m_vPos;
	(Rotation&)pAim->m_rRot = frame.m_rRot;
	pAim->m_vForward = frame.m_vForward;
	pAim->m_vRight = frame.m_vRight;
	pAim->m_vUp = frame.m_vUp;

	m_fDeflectEnd = g_pServerDE->GetTime() + 0.467f;
	m_hAnim = (HMODELANIM)-1;
	SetAnim("Deflect", false);
	Unknown46();
	return true;
}


// Moves the frame to a random position in a box, and turns it by the same part of the angle.
void ReflectFrame::Spread(DVector vSize, float fAngle, DVector vOffset)		// 0x1006af90
{
	DVector vForward = m_vForward;
	DVector vRight = m_vRight;
	DVector vUp = m_vUp;
	float x = Random(0.0f, vSize.x) - vSize.x * 0.5f;
	float y = Random(0.0f, vSize.y) - vSize.y * 0.5f;

	g_pServerDE->EulerRotateX(&m_rRot, DEG_TO_RAD(-(y * fAngle)));
	g_pServerDE->EulerRotateY(&m_rRot, DEG_TO_RAD(x * fAngle));
	g_pServerDE->GetRotationVectors(&m_rRot, &m_vUp, &m_vRight, &m_vForward);

	x += vOffset.x;
	VEC_ADDSCALED(m_vPos, m_vPos, vRight, x);
	y += vOffset.y;
	VEC_ADDSCALED(m_vPos, m_vPos, vUp, y);
	VEC_ADDSCALED(m_vPos, m_vPos, vForward, vOffset.z);
}


bool LineHitsSphere(DVector *pStart, DVector *pEnd, DVector *pCenter, float fRadius)		// 0x1006b140
{
	DVector vLine, vDir;
	VEC_SUB(vLine, *pEnd, *pStart);
	VEC_SUB(vDir, *pStart, *pCenter);
	float a = VEC_MAGSQR(vLine);
	float b = 2.0f * VEC_DOT(vLine, vDir);
	float c = VEC_MAGSQR(vDir) - fRadius * fRadius;
	if(b * b - 4.0f * a * c < 0.0f)
		return false;
	return true;
}


void CBallBuster::StartPain(DamageInfo *pDamage)		// 0x1006b210
{
	if(g_pServerDE->GetTime() >= m_fDeflectEnd)
		CBaseMonster::StartPain(pDamage);
}


void CBallBuster::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x1006b240
{
	CBaseMonster::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fAttackRange);
	SaveFloat(hWrite, m_fNextShot);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAttacking);
	SaveFloat(hWrite, m_fDeflectEnd);
	SaveFloat(hWrite, m_fLastShot);
}


void CBallBuster::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x1006b2d0
{
	CBaseMonster::LoadObject(hRead, dwParam);
	m_fAttackRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextShot = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAttacking = g_pServerDE->ReadFromMessageByte(hRead);
	m_fDeflectEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLastShot = g_pServerDE->ReadFromMessageFloat(hRead);
}


bool CBallBuster::CanShootEnemy()		// 0x10081d90
{
	if(m_fTime >= m_fNextShot && m_hEnemy && m_fTime >= m_fNextAttack)
		return CanShoot(m_hEnemy);
	return false;
}


void CBallBuster::UpdateAI_Dead()		// 0x1007b540
{
	if(!m_bDeadDone)
		IsAnimDone(m_hObject);
	CBaseMonster::UpdateAI_Dead();
}
