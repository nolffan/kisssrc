// Grinder.cpp -- CGrinder, who shoots a beam all the time at its enemy.
//
// object.lto 0x10087f00 to 0x1008aba0.

#include "BossCommon.h"
#include "Grinder.h"
#include "IndexFile.h"
#include "MonsterData.h"
#include "MotionMath.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "../Shared/MsgIds.h"

#define MODEL_GRINDER	"models/creatures/grinder.abc"
#define SKIN_GRINDER	"skins/creatures/grinder.dtx"
#define SPR_SHOT		"sprites/beams/GrinderShot.spr"
#define SPR_DEATH		"sprites/effects/grinderdeath.spr"

#define SFX_GRINDERSHOT		0x2a
#define SFX_GRINDERDEATH	0x2b

BEGIN_CLASS(CGrinder)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 33.0f, 48.0f, 33.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(CGrinder, CBaseMonster, NULL, NULL, 0)

static float	s_fMeleeDamage = 12.0f;					// 0x10136800
static float	s_fRangedDamage = 5.0f;					// 0x10136804
static float	s_fMinFireTime = 1.0f;					// 0x10136808
static float	s_fMaxFireTime = 3.0f;					// 0x1013680c
static float	s_fAimLagTime = 0.25f;					// 0x10136810
static int		s_nEndAttackChance = 50;				// 0x10136814

static char	*s_SightSounds[] =						// 0x10136818
{
	"sounds/monsters/grinder/grindersight1.wav",
	"sounds/monsters/grinder/grindersight2.wav",
	"sounds/monsters/grinder/grindersight3.wav"
};

static char	*s_DeflectSounds[] =						// 0x10136824
{
	"sounds/monsters/grinder/grinderdeflect3.wav",
	"sounds/monsters/grinder/grinderdeflect4.wav"
};

static char	*s_DeathSounds[] =						// 0x1013682c
{
	"sounds/monsters/grinder/grinderdeath2.wav",
	"sounds/monsters/grinder/grinderdeath3.wav",
	"sounds/monsters/grinder/grinderdeath4.wav"
};

static char	*s_AmbientSounds[] =						// 0x10136838
{
	"sounds/monsters/grinder/grinderambient1.wav",
	"sounds/monsters/grinder/grinderambient2.wav",
	"sounds/monsters/grinder/grinderambient3.wav"
};

static char	*s_PainSounds[] =						// 0x10136844
{
	"sounds/monsters/grinder/grinderpain1.wav",
	"sounds/monsters/grinder/grinderpain2.wav",
	"sounds/monsters/grinder/grinderpain3.wav",
	"sounds/monsters/grinder/grinderpain4.wav"
};

static char	*s_AttackSounds[] =						// 0x10136854
{
	"sounds/monsters/strutter/strutattack2.wav"
};

static char	*s_StepSounds[] =						// 0x10136858
{
	"sounds/monsters/common/step1.wav",
	"sounds/monsters/common/step2.wav",
	"sounds/monsters/common/step3.wav",
	"sounds/monsters/common/step4.wav"
};

static char	*s_Models[] =						// 0x10136868
{
	"Models/Creatures/GrinderGhost.abc"
};

static char	*s_Skins[] =						// 0x1013686c
{
	"Skins/Creatures/GrinderGhost.dtx"
};

static char	*s_Sprites[] =						// 0x10136870
{
	"sprites/particles/smoke.spr"
};

static DamageBar	s_DamageBar(1, 650.0f, "Grinder", 4.0f);	// 0x10157e18

static MonsterData	s_Data;								// 0x10157c40


void LoadGrinderData()
{
	s_Data.m_MaxHealth.Load("Grinder", "MaxHealth", 650.0f);
	s_Data.m_DamageToGib.Load("Grinder", "DamageToGib", 40.0f);
	s_Data.m_SightRange.Load("Grinder", "SightRange", 2048.0f);
	s_Data.m_InfraVision.Load("Grinder", "InfraVision", 1.0f);
	s_Data.m_FieldOfView.Load("Grinder", "FieldOfView", 0.0f);
	s_Data.m_YawRate.Load("Grinder", "YawRate", MATH_CIRCLE);
	s_Data.m_InnerZone.Load("Grinder", "InnerZone", 128.0f);
	s_Data.m_MiddleZone.Load("Grinder", "MiddleZone", 1024.0f);
	s_Data.m_OuterZone.Load("Grinder", "OuterZone", 2048.0f);
	s_Data.m_RunSpeed.Load("Grinder", "RunSpeed", 320.0f);
	s_Data.m_WalkSpeed.Load("Grinder", "WalkSpeed", 180.0f);
	s_Data.m_AirResistance.Load("Grinder", "AirResistance", 1.0f);
	s_Data.m_WaterResistance.Load("Grinder", "WaterResistance", 1.0f);
	s_Data.m_EarthResistance.Load("Grinder", "EarthResistance", 0.5f);
	s_Data.m_FireResistance.Load("Grinder", "FireResistance", 1.0f);
	s_Data.m_PainChance.Load("Grinder", "PainChance", 90.0f);
	s_Data.m_MinPainTime.Load("Grinder", "MinPainTime", 2.0f);
	s_Data.m_DropItemType.Load("Grinder", "DropItemType", 17.0f);
	s_Data.m_DropItemChance.Load("Grinder", "DropItemChance", 1.0f);
	s_Data.m_DropItemCount.Load("Grinder", "DropItemCount", 10.0f);
	s_Data.m_MeleeDamage.Load("Grinder", "MeleeDamage", 12.0f);
	s_Data.m_RangedDamage.Load("Grinder", "RangedDamage", 15.0f);
	s_Data.m_MinFireTime.Load("Grinder", "MinFireTime", 1.0f);
	s_Data.m_MaxFireTime.Load("Grinder", "MaxFireTime", 3.0f);
	s_Data.m_PointValue.Load("Grinder", "PointValue", 750.0f);
	s_Data.m_AimLagTime.Load("Grinder", "AimLagTime", 0.25f);
	s_Data.m_EndAttackChance.Load("Grinder", "EndAttackChance", 50.0f);

	s_fMeleeDamage = s_Data.m_MeleeDamage;
	s_fRangedDamage = s_Data.m_RangedDamage;
	s_fMinFireTime = s_Data.m_MinFireTime;
	s_fMaxFireTime = s_Data.m_MaxFireTime;
	s_fAimLagTime = s_Data.m_AimLagTime;
	s_nEndAttackChance = (int)s_Data.m_EndAttackChance;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGrinder::CGrinder   [0x10088560]
// ----------------------------------------------------------------------- //

CGrinder::CGrinder(DBYTE nType) : CBaseMonster(nType)
{
	m_nState = MSTATE_AGGRESSIVE;
	SET_MONSTERDATA(s_Data)
	m_vTurnRate.x = 3.14159265f;
	m_vTurnRate.z = 3.14159265f;
	m_fNextAttack = 0.0f;
	m_fAttackRange = 128.0f;
	m_fNextShot = 0.0f;
	m_fNextBeam = 0.0f;
	m_vTurnRate.y = 6.2831853f;
	m_dwFlags = AIF_ACCELERATE;
	m_bAttacking = false;
	VEC_SET(m_vEye, 0.0f, 40.0f, 0.0f);
	m_dwType = 0x10;
	m_dwEnemyTypes &= ~0x10;
	m_bShooting = false;
}


CGrinder::~CGrinder()
{
	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGrinder::InitAnims   [0x10088850]
// ----------------------------------------------------------------------- //

void CGrinder::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_GRINDER);
	if(pAnims)
	{
		m_pAnims = pAnims;
		return;
	}

	m_pAnims = new MonsterAnims;
	m_pAnims->Set(MA_RUN, "Walk-Play");
	m_pAnims->Set(MA_WALK, "Walk-Play");
	m_pAnims->Set(MA_AMBIENT, "AmbA");
	m_pAnims->Set(MA_AMBIENT2, "AmbA");
	m_pAnims->Set(MA_AMBIENT3, "AmbA");
	m_pAnims->Set(MA_ATTACK, "AttackA");
	m_pAnims->Set(MA_ATTACK2, "AttackA");
	m_pAnims->Set(MA_ATTACK3, "AttackA");
	m_pAnims->Set(MA_DEATH, "DeathA");
	m_pAnims->Set(MA_DEATH2, "DeathA");
	m_pAnims->Set(MA_DEATH3, "DeathA");
	m_pAnims->Set(MA_PAIN, "PainA");
	m_pAnims->Set(MA_PAIN2, "PainA");
	m_pAnims->Set(MA_JUMP, "Jump");
	m_pAnims->Set(MA_FALL, "Fall");
	m_pAnims->Set(MA_LAND, "Land");
	m_pAnims->Init(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGrinder::PreCreate   [0x10088bb0]
// ----------------------------------------------------------------------- //

void CGrinder::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseMonster::PreCreate(pCreate, nType);
	m_pGibInfo = g_ModelMgr.AddKnown(25);
	m_pGibInfo = g_ModelMgr.AddKnown(8);
	m_pGibInfo = g_ModelMgr.AddKnown(9);

	if(nType != 3)
	{
		pCreate->SetFilename(MODEL_GRINDER);
		pCreate->SetSkinName(SKIN_GRINDER);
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


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGrinder::Update   [0x10088d80]
// ----------------------------------------------------------------------- //

void CGrinder::Update()
{
	if(m_bShooting == true && m_hEnemy)
	{
		// It aims at the point where the enemy was some time before.
		DVector vPos, vVel;
		g_pServerDE->GetVelocity(m_hEnemy, &vVel);
		VEC_MULSCALAR(vVel, vVel, s_fAimLagTime);
		g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
		VEC_SUB(vPos, vPos, vVel);
		TurnToPoint(vPos);
	}

	CBaseMonster::Update();

	if(m_bShooting == true && m_fTime >= m_fNextBeam)
		Shoot();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGrinder::ModelStringKey   [0x10088e70]
// ----------------------------------------------------------------------- //

void CGrinder::ModelStringKey(void *pData)
{
	ArgList *pArgs = (ArgList*)pData;
	if(!pArgs || !pArgs->argv || !pArgs->argc)
		return;

	for(int i=0; i < pArgs->argc; i++)
	{
		char *pKey = pArgs->argv[i];
		if(!pKey)
			continue;

		if(stricmp(pKey, "sound") == 0)
		{
			PlaySound(pArgs->argv[i+1]);
			i++;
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
	}
}


void CGrinder::InitialUpdate(int nType)		// 0x10088fb0
{
	CBaseMonster::InitialUpdate(nType);
	s_DamageBar.m_fMax = s_Data.m_MaxHealth;
	g_pServerDE->SetModelNodeHideStatus(m_hObject, "node_normals", true);
	if(nType != 3)
	{
		g_pPhysicsLT->SetClipToFlags(m_hObject, 0x4013);
		g_pPhysicsLT->SetClipFlags(m_hObject, 2);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGrinder::Unknown20   [0x10089020]
//	PURPOSE:	Damage.
// ----------------------------------------------------------------------- //

void CGrinder::Unknown20(DamageInfo *pDamage)
{
	DVector vVel;

	if(m_nState == MSTATE_DEAD || m_nState == MSTATE_FADE)
		return;

	bool bDead = (m_nState == MSTATE_DEAD);
	if(!bDead)
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

	CBaseMonster::Unknown20(pDamage);

	if(m_nState == MSTATE_DEAD && !bDead)
	{
		Unknown47();
		m_Sound.Stop();
		if(m_bShooting == true)
		{
			StopShot();
			SetAnim(MA_DEATH, false);
		}
		ShowDamageBar(&m_hObject, 0.0f, &s_DamageBar);
		HideDamageBar(&m_hObject);

		g_pPhysicsLT->GetObjectDims(m_hObject, &m_vMin, &m_vMax);
		m_vMax.y = 1.0f;
		g_pPhysicsLT->SetObjectDims(m_hObject, &m_vMin, &m_vMax, 0);
		CalcDims();

		ObjectMessage msg(0);
		msg.WriteByte(SFX_GRINDERDEATH);
		msg.WriteByte(g_pSpriteIndices->FindName(SPR_DEATH));
		DVector vPos;
		VEC_SET(vPos, m_vPos.x, m_vPos.y + m_vMin.y, m_vPos.z);
		msg.WriteCompPos(vPos);
		msg.SendSFX(vPos);
	}
	else
		StartPain(pDamage);

	if(!bDead && m_nState != MSTATE_DEAD)
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

	if(Unknown28() == true && m_nState != MSTATE_DEAD)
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


void CGrinder::TouchNotify(ObjectRef hObject, float fForce)		// 0x100893a0
{
	if(IsBusy() != true)
		CBaseMonster::TouchNotify(hObject, fForce);
}


void CGrinder::Unknown45()		// 0x100893d0
{
	SoundInfo sound;
	if(!m_Unknown2bc)
	{
		m_Unknown2bc = true;
		char *pName = s_SightSounds[RandomInt(0, 2)];
		sound.Play3D(pName, &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


void CGrinder::Unknown47()		// 0x10089430
{
	PlayRandomSound3D(s_DeathSounds, 0, 2, &m_vPos, SOUNDRADIUS_LARGE);
}


void CGrinder::PlayPainSound()		// 0x10089480
{
	PlayRandomSound3D(s_PainSounds, 0, 3, &m_vPos, SOUNDRADIUS_LARGE);
}


void CGrinder::PlayAmbientSound()		// 0x100894d0
{
	PlayRandomSound3D(s_AmbientSounds, 0, 2, &m_vPos, SOUNDRADIUS_MEDIUM);
}


bool CGrinder::CanHitEnemy()		// 0x10089520
{
	if(m_hEnemy && IsBusy() != true && m_fTime >= m_fNextAttack)
		return CanHit(m_hEnemy);
	return false;
}


void CGrinder::StartShot()		// 0x10089570
{
	m_fNextAttack = m_fTime + 0.5f;
	SetAnim(MA_ATTACK, true);
	Shoot();
	m_Sound.PlayLoop(s_AttackSounds[0], m_hObject, 0, SOUNDRADIUS_LARGE);
	m_bShooting = true;
	m_bFaceGoal = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGrinder::Shoot   [0x100895c0]
// ----------------------------------------------------------------------- //

void CGrinder::Shoot()
{
	DVector vStart, vEnemy, vMin, vMax, vDir;
	DRotation rRot;

	g_pServerDE->GetModelNodeTransform(m_hObject, "#gun", &vStart, &rRot);
	if(!m_hEnemy)
		return;

	g_pServerDE->GetObjectPos(m_hEnemy, &vEnemy);
	g_pServerDE->GetObjectDims(m_hEnemy, &vMin, &vMax);
	VEC_MULSCALAR(vMax, vMax, 0.5f);
	VEC_ADD(vEnemy, vEnemy, vMax);
	AimAtHeight(&m_vForward, &vStart, &vEnemy, &vDir);

	TraceInfo trace;
	trace.TraceDir(vStart, vDir, 2048.0f, INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY,
		TraceFilterObject, m_hObject, 0x4443);
	if(trace.m_hObject)
	{
		DamageInfo damage;
		damage.Reset();
		damage.m_fDamage = Random(s_fRangedDamage * 0.5f, s_fRangedDamage);
		damage.m_hAttacker = m_hObject;
		VEC_COPY(damage.m_vPos, trace.m_vPoint);
		VEC_COPY(damage.m_vDir, vDir);
		damage.m_nType = 4;
		damage.m_hInflictor = 0;
		damage.m_Unknown28 = 1;
		DamageObject(trace.m_hObject, &damage);
	}

	ObjectMessage msg(0);
	msg.WriteObject(m_hObject);
	msg.WriteByte(SFX_GRINDERSHOT);
	msg.WriteByte(g_pSpriteIndices->FindName(SPR_SHOT));
	msg.WriteVector(vStart);
	msg.WriteVector(trace.m_vPoint);
	msg.SendToAll(MID_SFX);
	m_fNextBeam = m_fTime + 0.25f;
}


void CGrinder::SetNextShot()		// 0x10089b90
{
	m_fNextShot = Random(s_fMinFireTime, s_fMaxFireTime) + m_fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGrinder::CanShoot   [0x10089bc0]
// ----------------------------------------------------------------------- //

bool CGrinder::CanShoot(HOBJECT hObject)
{
	if(!hObject)
		return false;

	DVector vPos, vDir;
	g_pServerDE->GetObjectPos(hObject, &vPos);
	VEC_SUB(vDir, vPos, m_vPos);
	float fDist = VEC_MAG(vDir);
	if(fDist > m_fMaxRange)
		return false;

	fDist = 1.0f / fDist;
	VEC_MULSCALAR(vDir, vDir, fDist);
	if(VEC_DOT(vDir, m_vForward) <= 0.7071f)
		return false;
	if(CanSeeObject(hObject, true) == -1.0f)
		return false;
	return true;
}


bool CGrinder::CanShootEnemy()		// 0x10089cb0
{
	if(m_hEnemy && IsBusy() != true && m_fTime >= m_fNextShot && m_fTime >= m_fNextAttack)
		return CanShoot(m_hEnemy);
	return false;
}


void CGrinder::StopShot()		// 0x10089d00
{
	m_fNextAttack = 0.0f;
	m_bFaceGoal = true;
	m_fTurnTime = m_fTime;
	m_Sound.Stop();
	SetNextShot();
	SetAnim(MA_WALK, true);
	m_bShooting = false;
}


bool CGrinder::IsBusy()		// 0x10089d50
{
	if(m_bShooting == true || m_bAttacking == true || m_fTime < m_fNextAttack)
		return true;
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGrinder::UpdateAI_Aggressive   [0x10089d80]
// ----------------------------------------------------------------------- //

void CGrinder::UpdateAI_Aggressive()
{
	AIPrintf(this, "UpdateAI_Aggressive: ");
	bool bCheck = false;
	if(m_fTime >= m_fNextCheck)
	{
		bCheck = true;
		m_fNextCheck = m_fTime + 0.5f;
	}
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
		StopShot();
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

			if(CanShootEnemy() == true)
				StartShot();
			else if(m_fTime > m_fNextAttack)
			{
				if(m_bShooting == true)
				{
					if(RandomInt(0, 99) > s_nEndAttackChance && CanSeeObject(m_hEnemy, true) != -1.0f)
						m_fNextAttack = m_fTime + 0.5f;
					else
						StopShot();
				}
				else
				{
					m_bAttacking = false;
					SetAnim(MA_WALK, true);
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
		m_bFaceGoal = true;
		if(m_hEnemy && bCheck == true)
		{
			DVector vPos;

			g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
			if(CanSeePoint(vPos, m_hEnemy) != -1.0f)
			{
				m_fNextShot = Random(0.0f, s_fMinFireTime) + m_fTime;
				m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
			}
		}
		if(m_Stuck.m_bStuck == true)
			m_Goal.Clear();
		SetAnim(MA_WALK, true);
	}

	if(m_fTime > m_fNextAttack)
		m_bFaceGoal = true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CGrinder::UpdateMovement_Aggressive   [0x1008a5a0]
// ----------------------------------------------------------------------- //

void CGrinder::UpdateMovement_Aggressive()
{
	AIPrintf(this, "UpdateMovement_Aggressive: ");
	if(m_Goal.m_bSet == true && !m_bAttacking && !m_bShooting)
	{
		AIPrintf(this, "  HasGoal == DTRUE");
		if(m_bOnGround == true)
		{
			GROUND_MOVEMENT(m_fWalkSpeed, m_fTime < m_fNextAttack)
		}
	}
	else
	{
		SLOW_DOWN()
	}
}


void CGrinder::SetDifficulty(int nDifficulty)		// 0x1008a940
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


void CGrinder::UpdateAI_Dead()		// 0x1008a9f0
{
	if(!m_bDeadDone && IsAnimDone(m_hObject) == true)
	{
		SetFlags(m_hObject, GetFlags(m_hObject) & ~0xd2080);
		g_pPhysicsLT->SetClipFlags(m_hObject, 0);
		m_bDeadDone = true;
		DDWORD dwFlags = g_pServerDE->GetObjectUserFlags2(m_hObject);
		g_pServerDE->SetObjectUserFlags2(m_hObject, dwFlags & ~0x40000000);
	}
}


void CGrinder::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x1008aaa0
{
	CBaseMonster::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fAttackRange);
	SaveFloat(hWrite, m_fNextShot);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAttacking);
	g_pServerDE->WriteToMessageByte(hWrite, m_bShooting);
	SaveFloat(hWrite, m_fNextBeam);
	SaveFloat(hWrite, m_fNextCheck);
	m_Sound.Save(hWrite);
}


void CGrinder::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x1008ab50
{
	CBaseMonster::LoadObject(hRead, dwParam);
	m_fAttackRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextShot = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAttacking = g_pServerDE->ReadFromMessageByte(hRead);
	m_bShooting = g_pServerDE->ReadFromMessageByte(hRead);
	m_fNextBeam = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextCheck = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Sound.Load(hRead);
}


void CGrinder::Unknown54()		// 0x100693b0
{
	if(m_fTime >= m_fNextAttack)
	{
		m_fNextAttack = m_fTime + 0.967f;
		SetAnim(MA_ATTACK2, true);
		m_bAttacking = true;
	}
}
