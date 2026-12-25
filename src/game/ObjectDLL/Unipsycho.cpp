// Unipsycho.cpp -- CUnipsycho, a clown on one wheel who shoots balls of fire.
//
// object.lto 0x100aec30 to 0x100b2460.

#include "BossCommon.h"
#include "MonsterData.h"
#include "MotionMath.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "Unipsycho.h"
#include "../Shared/MsgIds.h"

#define MODEL_UNIPSYCHO	"models/creatures/unipsycho.abc"
#define SKIN_UNIPSYCHO	"skins/creatures/unipsycho.dtx"

#define SFX_UNIPSYCHO	0x0f
#define SFX_FIREBALL	0x10
#define SFX_FIREBALLHIT	0x11

extern char	*g_FireballSounds[2];

BEGIN_CLASS(CUnipsycho)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 32.0f, 48.0f, 32.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(CUnipsycho, CBaseMonster, NULL, NULL, 0)

static float	s_fMeleeDamage = 12.0f;					// 0x1013adc8
static float	s_fRangedDamage = 5.0f;					// 0x1013adcc
static float	s_fMinFireTime = 1.0f;					// 0x1013add0
static float	s_fMaxFireTime = 3.0f;					// 0x1013add4
static float	s_fFireballSpeed = 450.0f;				// 0x1013add8
static float	s_fFireballDamage = 15.0f;				// 0x1013addc

static char	*s_SightSounds[] =						// 0x1013ade0
{
	"sounds/monsters/unipsycho/unisight1.wav",
	"sounds/monsters/unipsycho/unisight2.wav"
};

static char	*s_DeathSounds[] =						// 0x1013ade8
{
	"sounds/monsters/unipsycho/unideath1.wav",
	"sounds/monsters/unipsycho/unideath2.wav"
};

static char	*s_AmbientSounds[] =						// 0x1013adf0
{
	"sounds/monsters/unipsycho/uniambient1.wav",
	"sounds/monsters/unipsycho/uniambient2.wav"
};

static char	*s_PainSounds[] =						// 0x1013adf8
{
	"sounds/monsters/unipsycho/unipain1.wav",
	"sounds/monsters/unipsycho/unipain2.wav",
	"sounds/monsters/unipsycho/unipain3.wav"
};

static char	*s_AttackSounds[] =						// 0x1013ae04
{
	"sounds/monsters/unipsycho/unifirehit.wav",
	"sounds/monsters/unipsycho/uniattack1.wav",
	"sounds/monsters/unipsycho/uniattack2.wav"
};

static char	*s_Sounds[] =						// 0x1013ae10
{
	"sounds/monsters/unipsycho/uniWheel.wav",
	g_FireballSounds[0],
	g_FireballSounds[1]
};

static char	*s_Sprites[] =						// 0x1013ae1c
{
	"sprites/particles/redfire.spr",
	"sprites/particles/UnispychoFire.spr"
};

static char	*s_Models[] =						// 0x1013ae24
{
	"models/creatures/UniLegs.abc",
	"models/creatures/UniWheel.abc"
};

static DamageBar	s_DamageBar(1, 200.0f, "Unipsycho", 2.0f);	// 0x10159660

IMPLEMENT_FROMHANDLE(CUnipsycho)		// 0x100aed00

static MonsterData	s_Data;								// 0x101594d8


void LoadUnipsychoData()
{
	s_Data.m_MaxHealth.Load("Unipsycho", "MaxHealth", 200.0f);
	s_Data.m_DamageToGib.Load("Unipsycho", "DamageToGib", 40.0f);
	s_Data.m_SightRange.Load("Unipsycho", "SightRange", 2048.0f);
	s_Data.m_InfraVision.Load("Unipsycho", "InfraVision", 1.0f);
	s_Data.m_FieldOfView.Load("Unipsycho", "FieldOfView", 0.0f);
	s_Data.m_YawRate.Load("Unipsycho", "YawRate", MATH_CIRCLE);
	s_Data.m_InnerZone.Load("Unipsycho", "InnerZone", 128.0f);
	s_Data.m_MiddleZone.Load("Unipsycho", "MiddleZone", 1024.0f);
	s_Data.m_OuterZone.Load("Unipsycho", "OuterZone", 2048.0f);
	s_Data.m_RunSpeed.Load("Unipsycho", "RunSpeed", 320.0f);
	s_Data.m_WalkSpeed.Load("Unipsycho", "WalkSpeed", 70.0f);
	s_Data.m_AirResistance.Load("Unipsycho", "AirResistance", 1.0f);
	s_Data.m_WaterResistance.Load("Unipsycho", "WaterResistance", 1.0f);
	s_Data.m_EarthResistance.Load("Unipsycho", "EarthResistance", 1.0f);
	s_Data.m_FireResistance.Load("Unipsycho", "FireResistance", 0.1f);
	s_Data.m_PainChance.Load("Unipsycho", "PainChance", 90.0f);
	s_Data.m_MinPainTime.Load("Unipsycho", "MinPainTime", 2.0f);
	s_Data.m_DropItemType.Load("Unipsycho", "DropItemType", 17.0f);
	s_Data.m_DropItemChance.Load("Unipsycho", "DropItemChance", 1.0f);
	s_Data.m_DropItemCount.Load("Unipsycho", "DropItemCount", 10.0f);
	s_Data.m_MeleeDamage.Load("Unipsycho", "MeleeDamage", 12.0f);
	s_Data.m_RangedDamage.Load("Unipsycho", "RangedDamage", 5.0f);
	s_Data.m_MinFireTime.Load("Unipsycho", "MinFireTime", 1.0f);
	s_Data.m_MaxFireTime.Load("Unipsycho", "MaxFireTime", 3.0f);
	s_Data.m_PointValue.Load("Unipsycho", "PointValue", 750.0f);
	s_Data.m_GibHealth.Load("Unipsycho", "GibHealth", 250.0f);
	s_Data.m_FireballSpeed.Load("Unipsycho", "FireballSpeed", 450.0f);

	s_fMeleeDamage = s_Data.m_MeleeDamage;
	s_fRangedDamage = s_Data.m_RangedDamage;
	s_fMinFireTime = s_Data.m_MinFireTime;
	s_fMaxFireTime = s_Data.m_MaxFireTime;
	s_fFireballSpeed = s_Data.m_FireballSpeed;
	s_fFireballDamage = s_Data.m_RangedDamage;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CUnipsycho::CUnipsycho   [0x100af370]
// ----------------------------------------------------------------------- //

CUnipsycho::CUnipsycho(DBYTE nType) : CBaseMonster(nType)
{
	m_nState = MSTATE_AGGRESSIVE;
	SET_MONSTERDATA(s_Data)
	m_fNextAttack = 0.0f;
	m_fAttackRange = 128.0f;
	m_fNextShot = 0.0f;
	m_vTurnRate.x = 3.14159265f;
	m_vTurnRate.y = 6.2831853f;
	m_vTurnRate.z = 3.14159265f;
	m_dwFlags = AIF_ACCELERATE;
	m_bAttacking = false;
	VEC_SET(m_vEye, 0.0f, 30.0f, 0.0f);
	m_dwType = 8;
	m_dwEnemyTypes = 0xffffdff5;
}


CUnipsycho::~CUnipsycho()
{
	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CUnipsycho::InitAnims   [0x100af670]
// ----------------------------------------------------------------------- //

void CUnipsycho::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_UNIPSYCHO);
	if(pAnims)
	{
		m_pAnims = pAnims;
		return;
	}

	m_pAnims = new MonsterAnims;
	m_pAnims->Set(MA_RUN, "Run");
	m_pAnims->Set(MA_WALK, "Run");
	m_pAnims->Set(MA_AMBIENT, "AmbA");
	m_pAnims->Set(MA_AMBIENT2, "AmbA");
	m_pAnims->Set(MA_AMBIENT3, "AmbA");
	m_pAnims->Set(MA_ATTACK, "AttackA");
	m_pAnims->Set(MA_ATTACK2, "AttackB");
	m_pAnims->Set(MA_ATTACK3, "AttackC");
	m_pAnims->Set(MA_DEATH, "DeathB");
	m_pAnims->Set(MA_DEATH2, "DeathB");
	m_pAnims->Set(MA_DEATH3, "DeathB");
	m_pAnims->Set(MA_PAIN, "PainA");
	m_pAnims->Set(MA_PAIN2, "PainA");
	m_pAnims->Set(MA_JUMP, "Jump");
	m_pAnims->Set(MA_FALL, "Fall");
	m_pAnims->Set(MA_LAND, "Land");
	m_pAnims->Init(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CUnipsycho::PreCreate   [0x100af9d0]
// ----------------------------------------------------------------------- //

void CUnipsycho::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseMonster::PreCreate(pCreate, nType);
	m_pGibInfo = g_ModelMgr.AddKnown(14);

	if(nType != 3)
	{
		pCreate->SetFilename(MODEL_UNIPSYCHO);
		pCreate->SetSkinName(SKIN_UNIPSYCHO);
	}

	CACHE_SOUNDS(s_SightSounds)
	CACHE_SOUNDS(s_DeathSounds)
	CACHE_SOUNDS(s_AmbientSounds)
	CACHE_SOUNDS(s_PainSounds)
	CACHE_SOUNDS(s_AttackSounds)
	CACHE_SPRITES(s_Sprites)
	CACHE_MODELS(s_Models)
	CACHE_SOUNDS(s_Sounds)
}


void CUnipsycho::SetAnim(char *pName, bool bLoop)		// 0x100afb70
{
	if(pName)
	{
		if(m_hAnim == (HMODELANIM)-1)
			m_hAnim = g_pServerDE->GetModelAnimation(m_hObject);
		g_pServerDE->GetAnimIndex(m_hObject, pName);
		CBaseMonster::SetAnim(pName, bLoop);
	}
}


void CUnipsycho::SetAnim(int nAnim, bool bLoop)		// 0x100afbd0
{
	if(nAnim >= 0 && nAnim <= 20)
	{
		if(m_hAnim == (HMODELANIM)-1)
			m_hAnim = g_pServerDE->GetModelAnimation(m_hObject);
		CBaseMonster::SetAnim(nAnim, bLoop);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CUnipsycho::ModelStringKey   [0x100afc20]
// ----------------------------------------------------------------------- //

void CUnipsycho::ModelStringKey(void *pData)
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
			Shoot(0, true);
		else if(stricmp(pKey, "shoot_left") == 0)
			Shoot(1, true);
		else if(stricmp(pKey, "shoot_right") == 0)
			Shoot(2, true);
		else if(stricmp(pKey, "melee") == 0)
			MeleeAttack(0);
		else if(stricmp(pKey, "melee_left") == 0)
			MeleeAttack(1);
		else if(stricmp(pKey, "melee_right") == 0)
			MeleeAttack(2);
		else if(stricmp(pKey, "sound") == 0)
		{
			PlaySound(pArgs->argv[i+1]);
			i++;
		}
	}
}


void CUnipsycho::InitialUpdate(int nType)		// 0x100afd50
{
	CBaseMonster::InitialUpdate(nType);
	s_DamageBar.m_fMax = s_Data.m_MaxHealth;
	if(nType != 3)
	{
		g_pPhysicsLT->SetObjectMass(m_hObject, 100.0f);
		g_pPhysicsLT->SetFrictionCoefficient(m_hObject, 2.0f);

		ObjectMessage msg(this);
		msg.WriteByte(SFX_UNIPSYCHO);
		msg.SetSFXMessage();
		SetAnim(MA_AMBIENT, true);
	}
}


void CUnipsycho::Gib(DamageInfo *pDamage)		// 0x100afe10
{
	CBaseMonster::Gib(pDamage);
	RemoveLimbs(m_hObject, m_pGibInfo, false, true, pDamage, 5, m_nBlood);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CUnipsycho::Unknown20   [0x100afe50]
//	PURPOSE:	Damage.
// ----------------------------------------------------------------------- //

void CUnipsycho::Unknown20(DamageInfo *pDamage)
{
	DVector vVel;
	bool bDead = (m_nState == MSTATE_DEAD);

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

	CBaseMonster::Unknown20(pDamage);

	if(m_nState == MSTATE_DEAD && !bDead)
	{
		Unknown47();
		ShowDamageBar(&m_hObject, 0.0f, &s_DamageBar);
		HideDamageBar(&m_hObject);
		g_pServerDE->SetObjectUserFlags(m_hObject, 0x80);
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


void CUnipsycho::Unknown45()		// 0x100b0060
{
	SoundInfo sound;
	if(!m_Unknown2bc)
	{
		m_Unknown2bc = true;
		char *pName = s_SightSounds[RandomInt(0, 1)];
		sound.Play3D(pName, &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


void CUnipsycho::Unknown47()		// 0x100b00c0
{
	PlayRandomSound3D(s_DeathSounds, 0, 1, &m_vPos, SOUNDRADIUS_LARGE);
}


void CUnipsycho::PlayPainSound()		// 0x100b0110
{
	PlayRandomSound3D(s_PainSounds, 0, 2, &m_vPos, SOUNDRADIUS_LARGE);
}


void CUnipsycho::PlayAmbientSound()		// 0x100b0160
{
	PlayRandomSound3D(s_AmbientSounds, 0, 1, &m_vPos, SOUNDRADIUS_MEDIUM);
}


void CUnipsycho::Unknown54()		// 0x100b01b0
{
	m_fNextAttack = m_fTime + 0.967f;
	SetAnim(MA_ATTACK3, true);
	m_bAttacking = true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CUnipsycho::MeleeAttack   [0x100b01e0]
//	PURPOSE:	Hits, or shoots if nothing is near.
// ----------------------------------------------------------------------- //

void CUnipsycho::MeleeAttack(int nHand)
{
	TraceInfo trace;
	trace.TraceDir(m_vPos, m_vForward, m_fAttackRange * 0.5f, INTERSECT_OBJECTS | INTERSECT_HPOLY,
		TraceFilterObject, m_hObject, 0x4043);

	if(trace.m_hObject)
	{
		DamageInfo damage(30.0f, m_vForward, trace.m_vPoint, 0, m_hObject, 1, 0);
		DamageObject(trace.m_hObject, &damage);

		SoundInfo sound;
		sound.Play3D(s_AttackSounds[0], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
	else
		Shoot(nHand, true);

	SetNextShot();
}


bool CUnipsycho::CanHitEnemy()		// 0x100b0560
{
	if(m_fTime >= m_fNextShot && m_hEnemy && m_fTime >= m_fNextAttack)
		return CanHit(m_hEnemy);
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CUnipsycho::Shoot   [0x100b05a0]
// ----------------------------------------------------------------------- //

void CUnipsycho::Shoot(int nHand, bool bSound)
{
	SetNextShot();
	if(!m_hEnemy)
		return;

	if(bSound == true)
	{
		SoundInfo sound;
		sound.Play3D(s_AttackSounds[RandomInt(1, 2)], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}

	ObjectCreate create;
	CUnipsychoSeeker *pSeeker = CUnipsychoSeeker::Create(&create);
	if(pSeeker)
	{
		DVector vLeft, vRight, vPos, vEnemy, vDir, vVel;
		DRotation rRot;

		// The point between the hands.
		g_pServerDE->GetModelNodeTransform(m_hObject, "#lhand", &vLeft, &rRot);
		g_pServerDE->GetModelNodeTransform(m_hObject, "#rhand", &vRight, &rRot);
		VEC_SUB(vDir, vRight, vLeft);
		VEC_MULSCALAR(vDir, vDir, 0.5f);
		VEC_ADD(vPos, vLeft, vDir);
		g_pServerDE->SetObjectPos(pSeeker->m_hObject, &vPos);

		g_pServerDE->GetObjectPos(m_hEnemy, &vEnemy);
		vEnemy.y += 12.0f;
		VEC_SUB(vDir, vEnemy, vPos);
		VEC_NORM(vDir);
		if(VEC_DOT(vDir, m_vForward) < 0.7071f)
			VEC_COPY(vDir, m_vForward);
		VEC_MULSCALAR(vVel, vDir, s_fFireballSpeed);
		g_pPhysicsLT->SetVelocity(pSeeker->m_hObject, &vVel);
		pSeeker->m_fSpeed = s_fFireballSpeed;
		pSeeker->m_hTarget.Set(m_hEnemy);

		if(nHand == 1 || nHand == 0)
		{
			CUnipsychoFireball *pBall = CUnipsychoFireball::Create(&create);
			if(pBall)
			{
				pBall->m_hOwner.Set(m_hObject);
				pBall->m_hAttractor = pSeeker->m_hObject;
				g_pServerDE->SetObjectPos(pBall->m_hObject, &vLeft);
				pSeeker->Add(pBall->m_hObject, 20.0f);
			}
		}
		if(nHand == 2 || nHand == 0)
		{
			CUnipsychoFireball *pBall = CUnipsychoFireball::Create(&create);
			if(pBall)
			{
				pBall->m_hOwner.Set(m_hObject);
				pBall->m_hAttractor = pSeeker->m_hObject;
				g_pServerDE->SetObjectPos(pBall->m_hObject, &vRight);
				pSeeker->Add(pBall->m_hObject, 20.0f);
			}
		}
		pSeeker->SetOwner(m_hObject);
	}
}


void CUnipsycho::Unknown53()		// 0x100b0950
{
	if(m_fTime >= m_fNextAttack)
	{
		SetAnim(MA_ATTACK2, true);
		m_fNextAttack = m_fTime + 0.833f;
	}
}


void CUnipsycho::SetNextShot()		// 0x100b0980
{
	m_fNextShot = Random(s_fMinFireTime, s_fMaxFireTime) + m_fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CUnipsycho::UpdateAI_Aggressive   [0x100b09b0]
// ----------------------------------------------------------------------- //

void CUnipsycho::UpdateAI_Aggressive()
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
		if(m_hEnemy)
		{
			DVector vPos;

			g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
			if(VEC_DISTSQR(vPos, m_vPos) < 262144.0f && CanSeePoint(vPos, m_hEnemy) != -1.0f)
			{
				SetNextShot();
				m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
			}
		}
		if(m_Stuck.m_bStuck == true)
			m_Goal.Clear();
		SetAnim(MA_RUN, true);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CUnipsycho::UpdateMovement_Aggressive   [0x100b1190]
// ----------------------------------------------------------------------- //

void CUnipsycho::UpdateMovement_Aggressive()
{
	AIPrintf(this, "UpdateMovement_Aggressive: ");
	if(m_Goal.m_bSet == true && !m_bAttacking)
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


void CUnipsycho::SetDifficulty(int nDifficulty)		// 0x100b1520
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
	s_fFireballDamage = s_fRangedDamage;
}


void CUnipsycho::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x100b15f0
{
	CBaseMonster::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fAttackRange);
	SaveFloat(hWrite, m_fNextShot);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAttacking);
	m_Sound.Save(hWrite);
	m_Sound2.Save(hWrite);
}


void CUnipsycho::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x100b1670
{
	CBaseMonster::LoadObject(hRead, dwParam);
	m_fAttackRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextShot = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAttacking = g_pServerDE->ReadFromMessageByte(hRead);
	m_Sound.Load(hRead);
	m_Sound2.Load(hRead);
}


void CUnipsycho::TouchNotify(ObjectRef hObject, float fForce)		// 0x100691d0
{
	if(m_fTime >= m_fNextAttack && m_bAttacking != 1)
		CBaseMonster::TouchNotify(hObject, fForce);
}


void CUnipsycho::UpdateAI_Dead()		// 0x1007b540
{
	if(!m_bDeadDone)
		IsAnimDone(m_hObject);
	CBaseMonster::UpdateAI_Dead();
}


bool CUnipsycho::CanShootEnemy()		// 0x10081d90
{
	if(m_fTime >= m_fNextShot && m_hEnemy && m_fTime >= m_fNextAttack)
		return CanShoot(m_hEnemy);
	return false;
}


BEGIN_CLASS(CUnipsychoFireball)
END_CLASS_DEFAULT_FLAGS(CUnipsychoFireball, COrbiter, NULL, NULL, CF_HIDDEN)

BEGIN_CLASS(CUnipsychoSeeker)
END_CLASS_DEFAULT_FLAGS(CUnipsychoSeeker, CAttractor, NULL, NULL, CF_HIDDEN)

IMPLEMENT_CREATE(CUnipsychoFireball)	// 0x100b18c0
IMPLEMENT_CREATE(CUnipsychoSeeker)		// 0x100b1910

char	*g_FireballSounds[2] =								// 0x1013af58
{
	"sounds/monsters/unipsycho/uniburn.wav",
	"sounds/monsters/unipsycho/unifirehit.wav"
};


CUnipsychoFireball::CUnipsychoFireball(DBYTE nType) : COrbiter(nType)		// 0x100b1960
{
	m_fDamage = s_fFireballDamage;
}


CUnipsychoFireball::~CUnipsychoFireball()		// 0x100b19e0
{
}


void CUnipsychoFireball::PreCreate(ObjectCreate *pCreate, int nType)		// 0x100b1a40
{
	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
		*pCreate->m_pFlags = 0x1014000;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CUnipsychoFireball::InitialUpdate   [0x100b1a70]
// ----------------------------------------------------------------------- //

void CUnipsychoFireball::InitialUpdate(int nType)
{
	COrbiter::InitialUpdate(nType);
	if(nType != 3)
	{
		DVector vMin, vMax;
		VEC_SET(vMin, -8.0f, -8.0f, -8.0f);
		VEC_SET(vMax, 8.0f, 8.0f, 8.0f);
		g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
		g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);
		m_Sound.PlayLoop(g_FireballSounds[0], m_hObject, 0, SOUNDRADIUS_MEDIUM);
		g_pServerDE->SetNextUpdate(m_hObject, 0.0f);

		ObjectMessage msg(this);
		msg.WriteByte(SFX_FIREBALL);
		msg.SetSFXMessage();
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CUnipsychoFireball::TouchNotify   [0x100b1b90]
//	PURPOSE:	Damages the object. The ball stays if it touches an other CUnipsycho.
// ----------------------------------------------------------------------- //

void CUnipsychoFireball::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);

	if(!info.m_hObject)
	{
		DebugPrintf("CUnipsychoFireball::TouchNotify: NULL object");
		return;
	}
	if(info.m_hObject == m_hOwner)
		return;

	DDWORD dwFlags = g_pServerDE->GetObjectFlags(info.m_hObject);
	DVector vPos, vDir;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	VEC_INIT(vDir);
	g_pServerDE->GetVelocity(m_hAttractor, &vDir);
	VEC_NORM(vDir);

	if(dwFlags & FLAG_SOLID)
	{
		if(CUnipsycho::Get(info.m_hObject))
			return;

		DamageInfo damage(RandomSpread(m_fDamage, 0.5f), vDir, vPos, m_hObject, m_hOwner, 0, 0x10);
		CPlayerObj *pPlayer = 0;
		CUnipsycho *pOwner = CUnipsycho::FromHandle(m_hOwner.m_hObject);
		if(pOwner)
		{
			CBaseClass *pObject;
			pOwner->DamageObject2(info.m_hObject, &damage, &pPlayer, &pObject);
		}
		else
		{
			CBaseClass *pObject = CBaseClass::Get(info.m_hObject);
			if(pObject)
			{
				pObject->Unknown20(&damage);
				pPlayer = CPlayerObj::Get(info.m_hObject);
			}
		}

		if(pPlayer)
		{
			VEC_MULSCALAR(vDir, vDir, 0.5f);
			pPlayer->AddVelocity(&vDir);
		}
	}
	else if(info.m_hObject != g_pServerDE->GetWorldObject())
		return;

	m_bDone = true;
	m_Sound.Stop();
}


void CUnipsychoFireball::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x100b1e40
{
	COrbiter::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fDamage);
	m_Sound.Save(hWrite);
}


void CUnipsychoFireball::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x100b1e80
{
	COrbiter::LoadObject(hRead, dwParam);
	m_fDamage = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Sound.Load(hRead);
}


CUnipsychoSeeker::CUnipsychoSeeker(DBYTE nType) : CAttractor(nType)		// 0x100b1ec0
{
}


CUnipsychoSeeker::~CUnipsychoSeeker()		// 0x100b1f00
{
}


void CUnipsychoSeeker::PreCreate(ObjectCreate *pCreate, int nType)		// 0x100b1f70
{
	CAttractor::PreCreate(pCreate, nType);
}


void CUnipsychoSeeker::InitialUpdate(int nType)		// 0x100b1f90
{
	CAttractor::InitialUpdate(nType);
	if(nType != 3)
	{
		m_fEndTime = g_pServerDE->GetTime() + 12.0f;
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CUnipsychoSeeker::Update   [0x100b1fe0]
//	PURPOSE:	Turns to the target.
// ----------------------------------------------------------------------- //

void CUnipsychoSeeker::Update()
{
	if(g_pServerDE->GetTime() >= m_fEndTime)
	{
		while(m_nOrbiters > 0)
		{
			g_pServerDE->RemoveObject(m_pOrbiters[0]->m_hObject);
			if(m_nOrbiters > 0)
			{
				m_pOrbiters[0] = m_pOrbiters[m_nOrbiters-1];
				m_nOrbiters--;
			}
		}
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	if(m_hTarget)
	{
		DVector vPos, vTarget, vDir, vVel, vNew;
		float fTime = g_pServerDE->GetTime() - m_fLastTime;

		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
		VEC_SUB(vDir, vTarget, vPos);
		VEC_NORM(vDir);
		g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
		VEC_NORM(vVel);
		TurnDirection(&vVel, &vDir, 1.57079633f, fTime, &vNew);
		VEC_MULSCALAR(vNew, vNew, m_fSpeed);
		g_pPhysicsLT->SetVelocity(m_hObject, &vNew);
	}
	CAttractor::Update();
}


void CUnipsychoSeeker::RemoveOrbiters()		// 0x100b21b0
{
	for(int i=0; i < m_nOrbiters; i++)
	{
		if(m_pOrbiters[i]->m_bDone == true)
		{
			ExplodeFireball(m_pOrbiters[i]->m_hObject);
			g_pServerDE->RemoveObject(m_pOrbiters[i]->m_hObject);
			if(i >= 0 && i < m_nOrbiters)
			{
				m_pOrbiters[i] = m_pOrbiters[m_nOrbiters-1];
				m_nOrbiters--;
			}
			i--;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CUnipsychoSeeker::ExplodeFireball   [0x100b2220]
// ----------------------------------------------------------------------- //

void CUnipsychoSeeker::ExplodeFireball(HOBJECT hObject)
{
	DVector vDir, vPos, vBack;

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_SFX);
	g_pServerDE->WriteToMessageObject(hWrite, 0);
	g_pServerDE->WriteToMessageByte(hWrite, SFX_FIREBALLHIT);
	g_pPhysicsLT->GetVelocity(m_hObject, &vDir);
	VEC_NORM(vDir);
	VEC_MULSCALAR(vDir, vDir, -1.0f);
	VEC_MULSCALAR(vBack, vDir, 2.0f);
	g_pServerDE->GetObjectPos(hObject, &vPos);
	VEC_ADD(vPos, vPos, vBack);
	g_pServerDE->WriteToMessageCompPosition(hWrite, &vPos);
	g_pServerDE->WriteToMessageCompVector(hWrite, &vDir);
	g_pServerDE->EndMessage(hWrite);

	SoundInfo sound;
	sound.Play3D(g_FireballSounds[1], &vPos, 0, SOUNDRADIUS_LARGE, 0);
}


void CUnipsychoSeeker::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x100b2390
{
	CAttractor::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hTarget);
	SaveFloat(hWrite, m_fSpeed);
	SaveFloat(hWrite, m_fEndTime);
}


void CUnipsychoSeeker::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x100b23e0
{
	CAttractor::LoadObject(hRead, dwParam);
	LoadRef(hRead, &m_hTarget);
	m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fEndTime = g_pServerDE->ReadFromMessageFloat(hRead);
}
