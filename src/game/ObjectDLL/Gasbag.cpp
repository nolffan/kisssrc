// Gasbag.cpp -- CGasbag, who flies and shoots balls of acid (CAcidBall).
//
// object.lto 0x100832b0 to 0x10086e50.

#include "AcidBall.h"
#include "BossCommon.h"
#include "CharMgr.h"
#include "Flying.h"
#include "Gasbag.h"
#include "GasbagCloud.h"
#include "IndexFile.h"
#include "MonsterData.h"
#include "NodeVolume.h"
#include "ObjectFlags.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "../Shared/MsgIds.h"

#define MODEL_GASBAG	"models/creatures/Gasbag.abc"
#define SKIN_GASBAG		"skins/creatures/Gasbag.dtx"
#define GASBAG_SCALE	1.0f

BEGIN_CLASS(CGasbag)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 22.5f, 42.0f, 22.5f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(CGasbag, CBaseMonster, NULL, NULL, 0)

extern DVector	g_vAxisX;							// 0x1016de38
extern DVector	g_vAxisY;							// 0x1016de28
extern DVector	g_vAxisZ;							// 0x1016de18
extern char	*g_GibModels[4];						// 0x10141924
extern char	*g_AcidHitSounds[3];					// 0x101340e0 (name ours): the table of AcidBall.cpp

static float	s_fMeleeDamage = 12.0f;					// 0x101362c8
static float	s_fRangedDamage = 5.0f;					// 0x101362cc
static float	s_fMinFireTime = 1.0f;					// 0x101362d0
static float	s_fMaxFireTime = 3.0f;					// 0x101362d4
static int		s_nUnknown = 300;						// 0x101362d8: not used
float			g_fAcidBallDamage = 30.0f;				// 0x101362dc
float			g_fGasbagCloudDamage = 2.0f;			// 0x101362e0

static char	*s_Gibs[] =						// 0x101362e4
{
	"models/gibs/gasbag_int1.abc",
	"models/gibs/gasbag_int2.abc",
	g_GibModels[0],
	g_GibModels[1],
	g_GibModels[2],
	g_GibModels[3]
};

static char	*s_JetNodes[] =						// 0x101362fc
{
	"#mouth",
	"#lshoulder",
	"#rshoulder"
};

static char	*s_SightSounds[] =						// 0x10136308
{
	"sounds/monsters/Gasbag/gasbagsight5.wav",
	"sounds/monsters/Gasbag/gasbagsight7.wav",
	"sounds/monsters/Gasbag/gasbagsight8.wav"
};

static char	*s_AmbientSounds[] =						// 0x10136314
{
	"sounds/monsters/Gasbag/gasbagambient1.wav",
	"sounds/monsters/Gasbag/gasbagambient2.wav",
	"sounds/monsters/Gasbag/gasbagambient3.wav"
};

static char	*s_PainSounds[] =						// 0x10136320
{
	"sounds/monsters/Gasbag/gasbagpain3.wav",
	"sounds/monsters/Gasbag/gasbagpain4.wav",
	"sounds/monsters/Gasbag/gasbagpain6.wav"
};

static char	*s_AttackSounds[] =						// 0x1013632c
{
	"sounds/monsters/Gasbag/gasbagattack1.wav",
	"sounds/monsters/Gasbag/gasbagattack3.wav"
};

static char	*s_PopSounds[] =						// 0x10136334
{
	"sounds/monsters/Gasbag/gasbagpop1.wav",
	"sounds/monsters/Gasbag/gasbagpop2.wav",
	"sounds/monsters/Gasbag/gasbagpop3.wav"
};

static char	*s_DeflateSounds[] =						// 0x10136340
{
	"sounds/monsters/Gasbag/gasbagdeflate.wav",
	"sounds/monsters/Gasbag/gasbagdeflateloop.wav"
};

static char	*s_AcidSounds[] =						// 0x10136348
{
	g_AcidHitSounds[0],
	g_AcidHitSounds[1],
	g_AcidHitSounds[2]
};

static char	*s_Sprites[] =						// 0x10136354
{
	"sprites/particles/acidball.spr"
};

static char	*s_Models[] =						// 0x10136358
{
	"models/gibs/gasbag_head.abc",
	"models/gibs/gasbag_torso.abc",
	s_Gibs[0],
	s_Gibs[1],
	s_Gibs[2],
	s_Gibs[3],
	s_Gibs[4],
	s_Gibs[5],
	"models/creatures/acidball.abc"
};

static char	*s_Skins[] =						// 0x1013637c
{
	"skins/creatures/gas_gibs.dtx"
};

static DamageBar	s_DamageBar(1, 150.0f, "Gasbag", 4.0f);	// 0x10157b50

IMPLEMENT_FROMHANDLE(CGasbag)			// 0x10083430

static MonsterData	s_Data;								// 0x101579c8


void LoadGasbagData()
{
	s_Data.m_MaxHealth.Load("GasBag", "MaxHealth", 150.0f);
	s_Data.m_DamageToGib.Load("GasBag", "DamageToGib", 40.0f);
	s_Data.m_SightRange.Load("GasBag", "SightRange", 2048.0f);
	s_Data.m_InfraVision.Load("GasBag", "InfraVision", 1.0f);
	s_Data.m_FieldOfView.Load("GasBag", "FieldOfView", 0.0f);
	s_Data.m_YawRate.Load("GasBag", "YawRate", MATH_CIRCLE);
	s_Data.m_InnerZone.Load("GasBag", "InnerZone", 128.0f);
	s_Data.m_MiddleZone.Load("GasBag", "MiddleZone", 1024.0f);
	s_Data.m_OuterZone.Load("GasBag", "OuterZone", 2048.0f);
	s_Data.m_RunSpeed.Load("GasBag", "RunSpeed", 120.0f);
	s_Data.m_WalkSpeed.Load("GasBag", "WalkSpeed", 120.0f);
	s_Data.m_AirResistance.Load("GasBag", "AirResistance", 0.5f);
	s_Data.m_WaterResistance.Load("GasBag", "WaterResistance", 1.0f);
	s_Data.m_EarthResistance.Load("GasBag", "EarthResistance", 1.25f);
	s_Data.m_FireResistance.Load("GasBag", "FireResistance", 1.0f);
	s_Data.m_PainChance.Load("GasBag", "PainChance", 90.0f);
	s_Data.m_MinPainTime.Load("GasBag", "MinPainTime", 2.0f);
	s_Data.m_DropItemType.Load("GasBag", "DropItemType", 17.0f);
	s_Data.m_DropItemChance.Load("GasBag", "DropItemChance", 1.0f);
	s_Data.m_DropItemCount.Load("GasBag", "DropItemCount", 10.0f);
	s_Data.m_MeleeDamage.Load("GasBag", "MeleeDamage", 12.0f);
	s_Data.m_RangedDamage.Load("GasBag", "RangedDamage", 5.0f);
	s_Data.m_MinFireTime.Load("GasBag", "MinFireTime", 1.0f);
	s_Data.m_MaxFireTime.Load("GasBag", "MaxFireTime", 3.0f);
	s_Data.m_PointValue.Load("GasBag", "PointValue", 750.0f);

	s_fMeleeDamage = s_Data.m_MeleeDamage;
	s_fRangedDamage = s_Data.m_RangedDamage;
	s_fMinFireTime = s_Data.m_MinFireTime;
	s_fMaxFireTime = s_Data.m_MaxFireTime;
	g_fAcidBallDamage = s_Data.m_RangedDamage;
	g_fGasbagCloudDamage = s_Data.m_MeleeDamage;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbag::CGasbag   [0x10083a60]
// ----------------------------------------------------------------------- //

CGasbag::CGasbag(DBYTE nType) : CBaseMonster(nType)
{
	m_nState = MSTATE_AGGRESSIVE;
	SET_MONSTERDATA(s_Data)
	m_fNextAttack = 0.0f;
	m_fAttackRange = 128.0f;
	m_fNextShot = 0.0f;
	m_vTurnRate.x = 3.14159265f;
	m_vTurnRate.y = 6.2831853f;
	m_vTurnRate.z = 3.14159265f;
	m_dwFlags = AIF_ACCELERATE | AIF_FLY | AIF_NOGIB;
	m_bAttacking = false;
	m_fNextHeight = 0.0f;
	m_fHeight = 0.0f;
	m_fDeflateTime = 0.0f;
	m_fDeflateEnd = 0.0f;
	m_fJetSpeed = 0.0f;
	VEC_SET(m_vEye, 0.0f, 24.0f, 0.0f);
	m_dwType = 0x200;
	m_fLookInterval = 0.5f;
}


CGasbag::~CGasbag()
{
	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbag::InitAnims   [0x10083d60]
// ----------------------------------------------------------------------- //

void CGasbag::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_GASBAG);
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
	m_pAnims->Set(MA_ATTACK2, "AttackA");
	m_pAnims->Set(MA_ATTACK3, "AttackA");
	m_pAnims->Set(MA_DEATH, "DeathA");
	m_pAnims->Set(MA_DEATH2, "DeathB");
	m_pAnims->Set(MA_DEATH3, "AmbA");
	m_pAnims->Set(MA_PAIN, "AmbA");
	m_pAnims->Set(MA_PAIN2, "AmbA");
	m_pAnims->Set(MA_JUMP, "AmbA");
	m_pAnims->Set(MA_FALL, "AmbA");
	m_pAnims->Set(MA_LAND, "AmbA");
	m_pAnims->Init(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbag::PreCreate   [0x100840c0]
// ----------------------------------------------------------------------- //

void CGasbag::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseMonster::PreCreate(pCreate, nType);
	m_pGibInfo = g_ModelMgr.AddKnown(18);

	if(nType != 3)
	{
		*pCreate->m_pFlags &= ~FLAG_GRAVITY;
		pCreate->SetFilename(MODEL_GASBAG);
		pCreate->SetSkinName(SKIN_GASBAG);
	}

	CACHE_SOUNDS(s_SightSounds)
	CACHE_SOUNDS(s_AmbientSounds)
	CACHE_SOUNDS(s_PainSounds)
	CACHE_SOUNDS(s_AttackSounds)
	CACHE_SOUNDS(s_PopSounds)
	CACHE_MODELS(s_Models)
	CACHE_SPRITES(s_Sprites)
	CACHE_SKINS(s_Skins)
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbag::ModelStringKey   [0x10084260]
// ----------------------------------------------------------------------- //

void CGasbag::ModelStringKey(void *pData)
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
		else if(stricmp(pKey, "gib") == 0)
			Pop();
		else if(stricmp(pKey, "sound") == 0)
		{
			PlaySound(pArgs->argv[i+1]);
			i++;
		}
	}
}


void CGasbag::InitialUpdate(int nType)		// 0x10084330
{
	CBaseMonster::InitialUpdate(nType);
	if(nType != 3)
	{
		DVector vScale, vMin, vMax, vPos;

		s_DamageBar.m_fMax = s_Data.m_MaxHealth;
		g_pPhysicsLT->SetObjectMass(m_hObject, 100.0f);
		g_pPhysicsLT->SetFrictionCoefficient(m_hObject, 0.0f);
		VEC_SET(vScale, GASBAG_SCALE, GASBAG_SCALE, GASBAG_SCALE);
		g_pServerDE->ScaleObject(m_hObject, &vScale);
		g_pPhysicsLT->GetObjectDims(m_hObject, &vMin, &vMax);
		VEC_MULSCALAR(vMin, vMin, GASBAG_SCALE);
		VEC_MULSCALAR(vMax, vMax, GASBAG_SCALE);
		g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
		CalcDims();
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		m_fHeight = vPos.y;
		SetAnim(MA_AMBIENT, true);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbag::Unknown20   [0x100844b0]
//	PURPOSE:	Damage.
// ----------------------------------------------------------------------- //

void CGasbag::Unknown20(DamageInfo *pDamage)
{
	DVector vVel;
	bool bPush = true;

	if(m_nState != MSTATE_SPECIAL)
	{
		bool bDead = (m_nState == MSTATE_DEAD);
		if(!bDead)
			ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

		CBaseMonster::Unknown20(pDamage);

		if(m_nState == MSTATE_DEAD && !bDead)
		{
			ShowDamageBar(&m_hObject, 0.0f, &s_DamageBar);
			HideDamageBar(&m_hObject);
			Die(pDamage->m_fDamage);
			bPush = false;
		}
		else
			StartPain(pDamage);

		if(!bDead && m_nState != MSTATE_DEAD)
			ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
	}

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


void CGasbag::Unknown45()		// 0x10084640
{
	SoundInfo sound;
	if(!m_Unknown2bc)
	{
		m_Unknown2bc = true;
		char *pName = s_SightSounds[RandomInt(0, 2)];
		sound.Play3D(pName, &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


void CGasbag::PlayPainSound()		// 0x100846a0
{
	PlayRandomSound3D(s_PainSounds, 0, 2, &m_vPos, SOUNDRADIUS_LARGE);
}


void CGasbag::PlayAmbientSound()		// 0x100846f0
{
	PlayRandomSound3D(s_AmbientSounds, 0, 2, &m_vPos, SOUNDRADIUS_MEDIUM);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbag::MeleeAttack   [0x10084740]
// ----------------------------------------------------------------------- //

void CGasbag::MeleeAttack()
{
	TraceInfo trace;
	trace.TraceDir(m_vPos, m_vForward, m_fAttackRange * 0.5f, INTERSECT_OBJECTS | IGNORE_NONSOLID,
		TraceFilterObject, m_hObject, 0x4043);

	if(trace.m_hObject)
	{
		CBaseClass *pObject = CBaseClass::Get(trace.m_hObject);
		if(pObject)
		{
			DamageInfo damage(s_fMeleeDamage, m_vForward, trace.m_vPoint, 0, m_hObject, 1, 0);
			pObject->Unknown20(&damage);
		}
	}
	SetNextShot(false);
}


bool CGasbag::CanHitEnemy()		// 0x10084a80
{
	if(m_hEnemy && m_fTime >= m_fNextShot && m_fMaxHealth * 0.25f > m_fHealth && m_fTime >= m_fNextAttack)
		return CanHit(m_hEnemy);
	return false;
}


void CGasbag::Unknown53()		// 0x10084ad0
{
	m_fNextAttack = m_fTime + 1.667f;
	SetAnim(MA_ATTACK, true);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbag::Shoot   [0x10084af0]
//	PURPOSE:	Shoots a ball of acid at the enemy, or forward if the enemy is not in front.
// ----------------------------------------------------------------------- //

void CGasbag::Shoot()
{
	SoundInfo sound;
	sound.Play3D(s_AttackSounds[0], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);

	ObjectCreate create;
	CAcidBall *pBall = CAcidBall::Create(&create);
	SetNextShot(false);

	if(pBall && m_hEnemy)
	{
		DVector vStart, vEnemy, vDir, vVel;
		DRotation rRot;

		pBall->m_hOwner.Set(m_hObject);
		pBall->SetDamage(s_fRangedDamage);
		g_pServerDE->GetModelNodeTransform(m_hObject, "#Mouth", &vStart, &rRot);
		g_pServerDE->SetObjectPos(pBall->m_hObject, &vStart);
		g_pServerDE->GetObjectPos(m_hEnemy, &vEnemy);
		vEnemy.y += 24.0f;
		VEC_SUB(vDir, vEnemy, vStart);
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

		SoundInfo sound2;
		sound2.Play3D(s_AttackSounds[RandomInt(0, 1)], &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
	}
}


void CGasbag::SetNextShot(bool bShort)		// 0x10084d10
{
	if(bShort == true)
		m_fNextShot = Random(0.25f, s_fMinFireTime) + m_fTime;
	else
		m_fNextShot = Random(s_fMinFireTime, s_fMaxFireTime) + m_fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbag::UpdateAI_Aggressive   [0x10084d50]
// ----------------------------------------------------------------------- //

void CGasbag::UpdateAI_Aggressive()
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
			SetNextShot(false);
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
			g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
			m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
		}
		else if(m_Stuck.m_bStuck == true)
			m_Goal.Clear();
		SetAnim(MA_RUN, true);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbag::UpdateMovement_Aggressive   [0x100853a0]
// ----------------------------------------------------------------------- //

void CGasbag::UpdateMovement_Aggressive()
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


void CGasbag::UpdateAI_Dead()		// 0x10085920
{
	if(m_nDeath == 2)
		CBaseMonster::UpdateAI_Dead();
}


void CGasbag::Die(float fDamage)		// 0x10085930
{
	if(m_fMaxHealth * 0.75f < fDamage || Random(0.0f, 100.0f) < 25.0f)
		StartPop();
	else
		StartDeflate();
}


void CGasbag::StartPop()		// 0x10085980
{
	SetAnim(MA_DEATH2, false);
	SoundInfo sound;
	sound.Play3D(s_PainSounds[0], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	m_nDeath = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbag::Pop   [0x100859d0]
//	PURPOSE:	The body becomes gas and some pieces.
// ----------------------------------------------------------------------- //

void CGasbag::Pop()
{
	DVector vPos, vGib, vVel, vDir, vUp, vRight, vForward;
	DRotation rRot;

	SetFlags(m_hObject, GetFlags(m_hObject) & ~(FLAG_VISIBLE | FLAG_SOLID | FLAG_TOUCH_NOTIFY));
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &vForward);

	VEC_MULSCALAR(vDir, vUp, 16.0f);
	VEC_ADD(vGib, vPos, vDir);
	vVel.x = Random(250.0f, 600.0f) * vUp.x;
	vVel.y = Random(250.0f, 600.0f) * vUp.y;
	vVel.z = Random(250.0f, 600.0f) * vUp.z;
	AddGibModel(s_Models[0], s_Skins[0], m_hObject, &vGib, &vVel, &rRot, 2.25f, 1, 10.0f, 1, true);

	if(RandomInt(0, 100) < 50)
	{
		DVector vSide;
		VEC_MULSCALAR(vDir, vUp, 8.0f);
		VEC_MULSCALAR(vSide, vRight, 8.0f);
		VEC_ADD(vGib, vPos, vDir);
		VEC_ADD(vGib, vGib, vSide);
		VEC_SUB(vDir, vGib, vPos);
		VEC_NORM(vDir);
		vVel.x = Random(250.0f, 600.0f) * vDir.x;
		vVel.y = Random(250.0f, 600.0f) * vDir.y;
		vVel.z = Random(250.0f, 600.0f) * vDir.z;
		AddGibModel(s_Models[1], s_Skins[0], m_hObject, &vGib, &vVel, &rRot, 2.0f, 1, 10.0f, 1, true);
	}

	int nGibs = RandomInt(3, 6);
	int i;
	for(i=0; i < nGibs; i++)
	{
		int nModel = RandomInt(0, 5);
		vGib.x = Random(0.0f, 10.0f) + vPos.x - 5.0f;
		vGib.y = Random(0.0f, 10.0f) + vPos.y - 5.0f;
		vGib.z = Random(0.0f, 10.0f) + vPos.z - 5.0f;
		VEC_SUB(vDir, vGib, vPos);
		VEC_NORM(vDir);
		vVel.x = Random(250.0f, 600.0f) * vDir.x;
		vVel.y = Random(250.0f, 600.0f) * vDir.y;
		vVel.z = Random(250.0f, 600.0f) * vDir.z;
		AddGibModel(s_Gibs[nModel], s_Skins[0], m_hObject, &vGib, &vVel, &rRot, 2.0f, 1, Random(5.0f, 10.0f), 1, true);
	}

	for(i=0; i < 10; i++)
		CGasbagCloud::CreateAt(&vPos, m_hObject);

	SoundInfo sound;
	sound.Play3D(s_PopSounds[RandomInt(0, 2)], &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
	g_pServerDE->RemoveObject(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBaseMonster::FollowVolumeHeight   [0x10085e70]
//	PURPOSE:	Goes up or down to the link with the next volume.
// ----------------------------------------------------------------------- //

void CBaseMonster::FollowVolumeHeight(DVector *pVel)
{
	if(m_Goal.m_nType != MOVEGOAL_LINKSTART && m_Goal.m_nType != MOVEGOAL_LINKEND)
		return;
	if(!m_pVolume || !m_pGoalVolume)
		return;

	int nNext = m_pVolume->m_pPaths[m_pGoalVolume->m_nIndex].m_nNext;
	for(int i=0; i < m_pVolume->m_nLinks; i++)
	{
		if(m_pVolume->m_pLinks[i]->m_nIndex == nNext)
		{
			CNodeVolume *pLink = m_pVolume->m_pLinks[i];
			if(pLink)
			{
				float fMin = pLink->m_vMin.y;
				float fMax = pLink->m_vMax.y;
				float fTop = m_vMax.y + m_vPos.y + 1.0f;
				float fBottom = m_vMin.y + m_vPos.y - 1.0f;
				if(fMax < fTop)
					pVel->y = -FLY_SPEED;
				else if(fBottom < fMin)
					pVel->y = FLY_SPEED;
				else
					pVel->y = 0.0f;
			}
			return;
		}
	}
}


void CGasbag::SelectHeight()		// 0x10085f70
{
	FLY_SELECT_HEIGHT()
}


void CGasbag::SetDifficulty(int nDifficulty)		// 0x100863c0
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
//	ROUTINE:	CGasbag::StartDeflate   [0x10086480]
//	PURPOSE:	The gas goes out of one or two holes and pushes the body.
// ----------------------------------------------------------------------- //

void CGasbag::StartDeflate()
{
	float fTime = RandomSpread(2.5f, 0.5f, 4.0f);

	m_nDeath = 1;
	m_Unknown2c4 = m_nState;
	m_fDeflateEnd = fTime + m_fTime;
	m_nState = MSTATE_SPECIAL;
	m_fJetSpeed = Random(120.0f, 300.0f);
	SetAnim(MA_AMBIENT, true);
	g_pPhysicsLT->SetVelocity(m_hObject, &g_vZero);
	m_fDeflateTime = g_pServerDE->GetTime();

	switch(RandomInt(1, 6))
	{
		case 1:
			m_nNumJets = 1;
			m_nJets[0] = 0;
			break;
		case 2:
			m_nNumJets = 1;
			m_nJets[0] = 1;
			break;
		case 3:
			m_nNumJets = 1;
			m_nJets[0] = 2;
			break;
		case 4:
			m_nNumJets = 2;
			m_nJets[0] = 0;
			m_nJets[1] = 1;
			break;
		case 5:
			m_nNumJets = 2;
			m_nJets[0] = 0;
			m_nJets[1] = 2;
			break;
		case 6:
			m_nNumJets = 2;
			m_nJets[0] = 0;
			m_nJets[1] = 1;
			m_nJets[2] = 2;
			break;
	}

	ObjectMessage msg(this);
	msg.WriteObject(m_hObject);
	msg.WriteByte(0x17);
	msg.WriteByte(m_nNumJets);
	msg.WriteByte((DBYTE)ceil(fTime));
	for(int i=0; i < m_nNumJets; i++)
	{
		msg.WriteByte(g_pNodeIndices->FindName(s_JetNodes[m_nJets[i]]));
		msg.WriteByte(GetJetSide(m_nJets[i]));
	}
	msg.SendToAll(MID_SFX);

	if(fTime < 2.0f)
		m_Sound.Play3D(s_DeflateSounds[0], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	else
		m_Sound.PlayLoop(s_DeflateSounds[1], m_hObject, 0, SOUNDRADIUS_MEDIUM);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbag::UpdateDeflate   [0x10086790]
// ----------------------------------------------------------------------- //

void CGasbag::UpdateDeflate()
{
	float fTime = g_pServerDE->GetTime();
	float fDelta = fTime - m_fDeflateTime;
	m_fDeflateTime = fTime;

	if(fTime > m_fDeflateEnd)
	{
		m_nState = MSTATE_DEAD;
		m_Sound.Stop();
		m_nDeath = 0;
		Pop();
		DDWORD dwFlags = g_pServerDE->GetObjectFlags(m_hObject);
		g_pServerDE->SetObjectFlags(m_hObject, dwFlags | FLAG_GRAVITY);
		return;
	}

	DVector vVel;
	g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
	ApplyFriction(&vVel, 1024.0f, fDelta);
	g_pPhysicsLT->SetVelocity(m_hObject, &vVel);

	for(int i=0; i < m_nNumJets; i++)
	{
		DVector vUp, vRight, vForward;
		DRotation rRot;
		g_pServerDE->GetObjectRotation(m_hObject, &rRot);
		g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &vForward);
		MoveByJet(m_nJets[i], &rRot, &vUp, &vRight, &vForward, fDelta);
	}
	g_pPhysicsLT->MoveObject(m_hObject, &m_vPos, 0);
}


int CGasbag::GetJetSide(int nNode)		// 0x100868f0
{
	if(nNode == 0)
		return 0;
	if(nNode == 1)
		return 2;
	if(nNode == 2)
		return 1;
	return 6;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbag::MoveByJet   [0x10086920]
//	PURPOSE:	Moves and turns the body, away from the hole.
// ----------------------------------------------------------------------- //

void CGasbag::MoveByJet(int nNode, DRotation *pRot, DVector *pUp, DVector *pRight, DVector *pForward, float fTime)
{
	DVector vDir, vNode, vMove, vOffset, vAngles;
	DRotation rNode, rRot;

	int nSide = GetJetSide(nNode);
	if(nSide == 0)
	{
		DVector vForward(*pForward);
		VEC_MULSCALAR(vDir, vForward, -1.0f);
	}
	else if(nSide == 2)
	{
		VEC_COPY(vDir, *pRight);
	}
	else if(nSide == 1)
	{
		VEC_MULSCALAR(vDir, *pRight, -1.0f);
	}
	else
		return;

	g_pServerDE->GetModelNodeTransform(m_hObject, s_JetNodes[nNode], &vNode, &rNode);
	float fMove = fTime * m_fJetSpeed;
	VEC_MULSCALAR(vMove, vDir, fMove);
	rRot = *pRot;
	VEC_SUB(vOffset, vNode, m_vPos);
	GetJetAngles(&vMove, &vOffset, &vAngles);
	g_pServerDE->RotateAroundAxis(&rRot, &g_vAxisX, vAngles.y);
	g_pServerDE->RotateAroundAxis(&rRot, &g_vAxisY, vAngles.x);
	g_pServerDE->RotateAroundAxis(&rRot, &g_vAxisZ, vAngles.z);
	g_pServerDE->SetObjectRotation(m_hObject, &rRot);
	VEC_ADD(m_vPos, m_vPos, vMove);
}


void CGasbag::GetJetAngles(DVector *pMove, DVector *pOffset, DVector *pAngles)		// 0x10086b00
{
	float fDist = VEC_MAG(*pOffset);
	pAngles->x = (float)asin(pMove->x / GetHypotenuse(pMove->x, fDist));
	pAngles->y = (float)asin(pMove->y / GetHypotenuse(pMove->y, fDist));
	pAngles->z = (float)asin(pMove->z / GetHypotenuse(pMove->z, fDist));
}


float CGasbag::GetHypotenuse(float f1, float f2)		// 0x10086ba0
{
	return (float)sqrt(f1*f1 + f2*f2);
}


void CGasbag::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x10086bc0
{
	CBaseMonster::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fAttackRange);
	SaveFloat(hWrite, m_fNextShot);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAttacking);
	SaveFloat(hWrite, m_fNextHeight);
	SaveFloat(hWrite, m_fHeight);
	g_pServerDE->WriteToMessageByte(hWrite, m_nDeath);
	SaveFloat(hWrite, m_fDeflateEnd);
	SaveFloat(hWrite, m_fDeflateTime);
	for(int i=0; i < 3; i++)
		g_pServerDE->WriteToMessageByte(hWrite, m_nJets[i]);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nNumJets);
	m_Sound.Save(hWrite);
}


void CGasbag::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x10086cd0
{
	CBaseMonster::LoadObject(hRead, dwParam);
	m_fAttackRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextShot = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAttacking = g_pServerDE->ReadFromMessageByte(hRead);
	m_fNextHeight = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fHeight = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nDeath = g_pServerDE->ReadFromMessageByte(hRead);
	m_fDeflateEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDeflateTime = g_pServerDE->ReadFromMessageFloat(hRead);
	for(int i=0; i < 3; i++)
		m_nJets[i] = g_pServerDE->ReadFromMessageByte(hRead);
	m_nNumJets = g_pServerDE->ReadFromMessageDWord(hRead);
	m_Sound.Load(hRead);
}


void CGasbag::TouchNotify(ObjectRef hObject, float fForce)		// 0x100691d0
{
	if(m_fTime >= m_fNextAttack && m_bAttacking != 1)
		CBaseMonster::TouchNotify(hObject, fForce);
}


void CGasbag::Unknown54()		// 0x1007a320
{
	m_fNextAttack = m_fTime + 0.967f;
	SetAnim(MA_ATTACK2, true);
	m_bAttacking = true;
}


bool CGasbag::CanShootEnemy()		// 0x10081d90
{
	if(m_fTime >= m_fNextShot && m_hEnemy && m_fTime >= m_fNextAttack)
		return CanShoot(m_hEnemy);
	return false;
}


void CGasbag::UpdateMovement_Dead()		// 0x10092000
{
	FLY_STOP(g_pServerDE, 1024.0f)
}


void CGasbag::FlyToHeight(DVector *pVel)		// 0x100927e0
{
	FLY_TO_HEIGHT(pVel)
}


void CGasbag::UpdateMovement_Pain()		// 0x100ae150
{
	FLY_STOP(g_pPhysicsLT, 256.0f)
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGasbag::IsEnemyHidden   [0x10091330]
// ----------------------------------------------------------------------- //

bool CGasbag::IsEnemyHidden()		// 0x10091330
{
	if(m_Goal.m_nType == MOVEGOAL_ENEMY && m_hEnemy)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
		if(CanSeePoint(vPos, m_hEnemy) == -1.0f)
			return true;
	}
	return false;
}
