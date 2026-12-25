// Strongman.cpp -- CStrongman, the strong man of the circus.
//
// object.lto 0x1009c980 to 0x1009fe20.

#include "BossCommon.h"
#include "GroundPound.h"
#include "MonsterData.h"
#include "MotionMath.h"
#include "Strongman.h"

#define MODEL_STRONGMAN		"models/creatures/strongman.abc"
#define SKIN_STRONGMAN		"skins/creatures/strongman.dtx"

static float	s_fMeleeDamage = 66.0f;					// 0x10139ae0
static float	s_fRangedDamage = 120.0f;				// 0x10139ae4
static float	s_fMinFireTime = 1.0f;					// 0x10139ae8
static float	s_fMaxFireTime = 3.0f;					// 0x10139aec
float			g_fGroundPoundDamage = 120.0f;			// 0x10139af0

static char	*s_GibModels[] =							// 0x10139af4
{
	"models/gibs/strongman_arm.abc",
	"models/gibs/strongman_head.abc",
	"models/gibs/strongman_legs.abc"
};

static char	*s_GibSkins[] =								// 0x10139b00
{
	"skins/creatures/strong_gibs.dtx",
	"skins/creatures/strong_gibs.dtx",
	"skins/creatures/strong_gibs.dtx"
};

static char	*s_SightSounds[] =							// 0x10139b0c
{
	"sounds/monsters/strongman/strongsight1.wav",
	"sounds/monsters/strongman/strongsight2.wav",
	0
};

static char	*s_DeathSounds[] =							// 0x10139b18
{
	"sounds/monsters/strongman/strongdeath1.wav",
	"sounds/monsters/strongman/strongdeath2.wav",
	0
};

static char	*s_AmbientSounds[] =						// 0x10139b24
{
	"sounds/monsters/strongman/strongambient1.wav",
	"sounds/monsters/strongman/strongambient2.wav",
	0
};

static char	*s_PainSounds[] =							// 0x10139b30
{
	"sounds/monsters/strongman/strongpain1.wav",
	"sounds/monsters/strongman/strongpain2.wav",
	0
};

static char	*s_AttackSounds[] =							// 0x10139b3c
{
	"sounds/monsters/strongman/strongattack1.wav",
	"sounds/monsters/strongman/strongattack2.wav",
	"sounds/monsters/strongman/strongattack3.wav",
	"sounds/damage/metalhit.wav",
	0
};

static char	*s_StepSounds[] =							// 0x10139b50
{
	"sounds/monsters/strongman/strongstep1.wav",
	"sounds/monsters/strongman/strongstep2.wav",
	"sounds/monsters/strongman/strongstep3.wav",
	"sounds/monsters/strongman/strongstep4.wav",
	"sounds/monsters/strongman/strongpound.wav",
	0
};


BEGIN_CLASS(CStrongman)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 38.0f, 74.0f, 38.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(CStrongman, CBaseMonster, NULL, NULL, 0)

static DamageBar	s_DamageBar(1, 400.0f, "Strongman", 4.0f);		// 0x10158bb0

static char	*s_Models[] =								// 0x10139b68
{
	"Models/Creatures/BusterFlash.abc",
	s_GibModels[0],
	s_GibModels[1],
	s_GibModels[2],
	0
};

static char	*s_Skins[] =								// 0x10158c30
{
	s_GibSkins[0],
	s_GibSkins[1],
	s_GibSkins[2],
	0
};

static char	*s_Sprites[] =								// 0x10139b7c
{
	"sprites/beams/trainflame.spr",
	0
};

IMPLEMENT_FROMHANDLE(CStrongman)		// 0x1009caa0

static MonsterData	s_Data;							// 0x10158a28


void LoadStrongmanData()
{
	s_Data.m_MaxHealth.Load("Strongman", "MaxHealth", 400.0f);
	s_Data.m_DamageToGib.Load("Strongman", "DamageToGib", 40.0f);
	s_Data.m_SightRange.Load("Strongman", "SightRange", 2048.0f);
	s_Data.m_InfraVision.Load("Strongman", "InfraVision", 1.0f);
	s_Data.m_FieldOfView.Load("Strongman", "FieldOfView", 0.0f);
	s_Data.m_YawRate.Load("Strongman", "YawRate", MATH_CIRCLE);
	s_Data.m_InnerZone.Load("Strongman", "InnerZone", 128.0f);
	s_Data.m_MiddleZone.Load("Strongman", "MiddleZone", 1024.0f);
	s_Data.m_OuterZone.Load("Strongman", "OuterZone", 2048.0f);
	s_Data.m_RunSpeed.Load("Strongman", "RunSpeed", 320.0f);
	s_Data.m_WalkSpeed.Load("Strongman", "WalkSpeed", 100.0f);
	s_Data.m_AirResistance.Load("Strongman", "AirResistance", 0.9f);
	s_Data.m_WaterResistance.Load("Strongman", "WaterResistance", 1.0f);
	s_Data.m_EarthResistance.Load("Strongman", "EarthResistance", 0.75f);
	s_Data.m_FireResistance.Load("Strongman", "FireResistance", 1.0f);
	s_Data.m_PainChance.Load("Strongman", "PainChance", 10.0f);
	s_Data.m_MinPainTime.Load("Strongman", "MinPainTime", 1.0f);
	s_Data.m_DropItemType.Load("Strongman", "DropItemType", 17.0f);
	s_Data.m_DropItemChance.Load("Strongman", "DropItemChance", 1.0f);
	s_Data.m_DropItemCount.Load("Strongman", "DropItemCount", 10.0f);
	s_Data.m_MeleeDamage.Load("Strongman", "MeleeDamage", 66.0f);
	s_Data.m_RangedDamage.Load("Strongman", "RangedDamage", 120.0f);
	s_Data.m_MinFireTime.Load("Strongman", "MinFireTime", 1.0f);
	s_Data.m_MaxFireTime.Load("Strongman", "MaxFireTime", 3.0f);
	s_Data.m_PointValue.Load("Strongman", "PointValue", 750.0f);
	s_Data.m_GibHealth.Load("Strongman", "GibHealth", 100.0f);

	s_fMeleeDamage = s_Data.m_MeleeDamage;
	s_fRangedDamage = s_Data.m_RangedDamage;
	s_fMinFireTime = s_Data.m_MinFireTime;
	s_fMaxFireTime = s_Data.m_MaxFireTime;
	g_fGroundPoundDamage = s_fRangedDamage;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrongman::CStrongman   [0x1009d0e0]
// ----------------------------------------------------------------------- //

CStrongman::CStrongman(DBYTE nType) : CBaseMonster(nType)
{
	m_nState = MSTATE_AGGRESSIVE;
	SET_MONSTERDATA(s_Data)
	m_vTurnRate.x = MATH_PI;
	m_vTurnRate.z = MATH_PI;
	m_fNextAttack = 0.0f;
	m_fAttackRange = 128.0f;
	m_dwEnemyTypes &= ~0x9a00;
	m_fNextPound = 0.0f;
	m_bPounding = false;
	m_vTurnRate.y = MATH_CIRCLE;
	m_dwFlags = AIF_ACCELERATE;
	m_bHitting = false;
	VEC_SET(m_vEye, 0.0f, 40.0f, 0.0f);
	m_dwType = 0x1000;
}


CStrongman::~CStrongman()
{
	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrongman::InitAnims   [0x1009d380]
// ----------------------------------------------------------------------- //

void CStrongman::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_STRONGMAN);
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
//	ROUTINE:	CStrongman::PreCreate   [0x1009d6e0]
// ----------------------------------------------------------------------- //

void CStrongman::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseMonster::PreCreate(pCreate, nType);

	m_pGibInfo = g_ModelMgr.AddKnown(24);
	m_pGibInfo = g_ModelMgr.AddKnown(8);
	m_pGibInfo = g_ModelMgr.AddKnown(9);

	if(nType != 3)
	{
		pCreate->SetFilename(MODEL_STRONGMAN);
		pCreate->SetSkinName(SKIN_STRONGMAN);
	}

	CacheTable(FT_SOUND, s_SightSounds);
	CacheTable(FT_SOUND, s_AmbientSounds);
	CacheTable(FT_SOUND, s_PainSounds);
	CacheTable(FT_SOUND, s_DeathSounds);
	CacheTable(FT_SOUND, s_AttackSounds);
	CacheTable(FT_SOUND, s_StepSounds);
	CacheTable(FT_MODEL, s_Models);
	CacheTable(FT_TEXTURE, s_Skins);
	CacheTable(FT_SPRITE, s_Sprites);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrongman::ModelStringKey   [0x1009d8f0]
// ----------------------------------------------------------------------- //

void CStrongman::ModelStringKey(void *pData)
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
			Pound();
		else if(stricmp(pKey, "melee") == 0)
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
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrongman::InitialUpdate   [0x1009db70]
// ----------------------------------------------------------------------- //

void CStrongman::InitialUpdate(int nType)
{
	CBaseMonster::InitialUpdate(nType);
	s_DamageBar.m_fMax = s_Data.m_MaxHealth;

	if(nType != 3)
	{
		float fScale = 1.0f;

		g_pServerDE->GetModelAnimUserDims(m_hObject, &m_vMin, &m_vMax, g_pServerDE->GetModelAnimation(m_hObject));
		VEC_MULSCALAR(m_vMin, m_vMin, fScale);
		VEC_MULSCALAR(m_vMax, m_vMax, fScale);
		g_pPhysicsLT->SetObjectDims(m_hObject, &m_vMin, &m_vMax, 0);
		CalcDims();

		DVector vScale;
		VEC_SET(vScale, fScale, fScale, fScale);
		g_pServerDE->ScaleObject(m_hObject, &vScale);
		g_pPhysicsLT->SetObjectMass(m_hObject, 1000.0f);
		g_pPhysicsLT->SetClipToFlags(m_hObject, 0x4013);
		g_pPhysicsLT->SetClipFlags(m_hObject, 2);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrongman::Unknown20   [0x1009dcf0]
//	PURPOSE:	Damage.
// ----------------------------------------------------------------------- //

void CStrongman::Unknown20(DamageInfo *pDamage)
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
		EndPound();
		EndHit();

		// The dead body is not high.
		g_pPhysicsLT->GetObjectDims(m_hObject, &m_vMin, &m_vMax);
		m_vMax.y = 1.0f;
		g_pPhysicsLT->SetObjectDims(m_hObject, &m_vMin, &m_vMax, 0);
		CalcDims();
		Unknown47();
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
		float fPush = pDamage->m_fDamage * 2.5f;
		VEC_MULSCALAR(vPush, vPush, fPush);
		g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
		VEC_ADD(vVel, vVel, vPush);
		g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
	}
}


void CStrongman::TouchNotify(ObjectRef hObject, float fForce)		// 0x1009dfb0
{
	if(IsBusy() != true)
		CBaseMonster::TouchNotify(hObject, fForce);
}


void CStrongman::Unknown45()		// 0x1009dfe0
{
	SoundInfo sound;
	if(!m_Unknown2bc)
	{
		m_Unknown2bc = true;
		char *pName = s_SightSounds[RandomInt(0, 1)];
		sound.Play3D(pName, &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


void CStrongman::Unknown47()		// 0x1009e040
{
	PlayRandomSound3D(s_DeathSounds, 0, 1, &m_vPos, SOUNDRADIUS_LARGE);
}


void CStrongman::PlayPainSound()		// 0x1009e090
{
	PlayRandomSound3D(s_PainSounds, 0, 1, &m_vPos, SOUNDRADIUS_LARGE);
}


void CStrongman::PlayAmbientSound()		// 0x1009e0e0
{
	PlayRandomSound3D(s_AmbientSounds, 0, 1, &m_vPos, SOUNDRADIUS_MEDIUM);
}


void CStrongman::Unknown54()		// 0x1009e130
{
	if(m_fTime >= m_fNextAttack)
	{
		m_fNextAttack = m_fTime + 1.4f;
		SetAnim(MA_ATTACK2, true);
		m_bHitting = true;
		SoundInfo sound;
		sound.Play3D(s_AttackSounds[2], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrongman::MeleeAttack   [0x1009e1a0]
// ----------------------------------------------------------------------- //

void CStrongman::MeleeAttack()
{
	TraceInfo trace;
	DVector vPos, vDir;

	if(!m_hEnemy)
		return;

	g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
	AimAtHeight(&m_vForward, &m_vPos, &vPos, &vDir);
	TraceDir(m_vPos, vDir, m_fAttackRange, INTERSECT_OBJECTS | INTERSECT_HPOLY,
		TraceFilterObject, m_hObject, 0x4043, &trace);

	if(trace.m_hObject)
	{
		DamageInfo damage;
		damage.Clear();
		damage.m_fDamage = Random(s_fMeleeDamage * 0.5f, s_fMeleeDamage);
		VEC_COPY(damage.m_vDir, m_vForward);
		VEC_COPY(damage.m_vPos, trace.m_vPoint);
		damage.m_hAttacker = m_hObject;
		damage.m_nType = 1;
		damage.m_hInflictor = 0;
		DamageObject(trace.m_hObject, &damage);

		SoundInfo sound;
		sound.Play3D(s_AttackSounds[3], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


bool CStrongman::CanHitEnemy()		// 0x1009e5a0
{
	if(IsBusy() != true && m_hEnemy && m_fTime >= m_fNextAttack)
		return CanHit(m_hEnemy);
	return false;
}


void CStrongman::EndHit()		// 0x1009e5e0
{
	m_bHitting = false;
}


void CStrongman::StartPound()		// 0x1009e600
{
	m_bPounding = true;
	m_fNextAttack = m_fTime + 2.467f;
	SetAnim(MA_ATTACK, true);
	SoundInfo sound;
	sound.Play3D(s_AttackSounds[0], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrongman::Pound   [0x1009e660]
//	PURPOSE:	Starts the wave in the ground in front of the monster.
// ----------------------------------------------------------------------- //

void CStrongman::Pound()
{
	SoundInfo sound;
	sound.Play3D(s_AttackSounds[1], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);

	ObjectCreate create;
	CGroundPound *pWave = CGroundPound::Create(&create);
	if(!pWave)
		return;

	DVector vPos, vNormal, vDir, vSide, vOffset;
	TraceInfo trace;
	VEC_ADDSCALED(vPos, m_vPos, m_vForward, 32.0f);
	TraceDir(vPos, g_vDown, 1024.0f, INTERSECT_HPOLY, 0, 0, 0x4001, &trace);
	VEC_COPY(vPos, trace.m_vPoint);
	VEC_COPY(vNormal, trace.m_Plane.m_Normal);

	if(vNormal.y > 0.98f)
	{
		pWave->Start(m_hObject, &vPos, &vNormal, &m_vForward);
		VEC_MULSCALAR(vOffset, m_vForward, 32.0f);
	}
	else
	{
		// The ground is not level: the wave goes along it.
		DRotation rRot;
		g_pServerDE->AlignRotation(&rRot, &vNormal, 0);
		VEC_SET(vSide, m_vForward.z, 0.0f, -m_vForward.x);
		RotateVector(&vNormal, &vSide, &vDir, -MATH_HALFPI);
		pWave->Start(m_hObject, &vPos, &vNormal, &vDir);
		VEC_MULSCALAR(vOffset, vDir, 32.0f);
	}
	VEC_ADD(vPos, vPos, vOffset);
	AddBurst(&vPos, "sprites/beams/trainflame.spr", 2.0f, 0);
}


void CStrongman::SetNextPound(bool bFirst)		// 0x1009eae0
{
	if(bFirst == true)
		m_fNextPound = Random(0.25f, s_fMinFireTime) + m_fTime;
	else
		m_fNextPound = Random(s_fMinFireTime, s_fMaxFireTime) + m_fTime;
}


void CStrongman::EndPound()		// 0x1009eb20
{
	m_bPounding = false;
}


bool CStrongman::CanShootEnemy()		// 0x1009eb30
{
	if(IsBusy() != true && m_hEnemy && m_fTime >= m_fNextPound && m_fTime >= m_fNextAttack)
		return CanShoot(m_hEnemy);
	return false;
}


bool CStrongman::IsBusy()		// 0x1009eb80
{
	if(m_bPounding == 1 || m_bHitting == 1 || m_fTime < m_fNextAttack)
		return true;
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrongman::UpdateAI_Aggressive   [0x1009ebb0]
// ----------------------------------------------------------------------- //

void CStrongman::UpdateAI_Aggressive()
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
		EndPound();
		EndHit();
		SetAnim(MA_AMBIENT3, true);
	}
	if(!m_hEnemy)
	{
		AIPrintf(this, "  CheckForPlayerTarget");
		CheckForPlayerTarget(true);
		if(m_hEnemy)
		{
			SetNextPound(true);
			EndHit();
			EndPound();
			Unknown45();
		}
	}

	if(m_Goal.m_nType != MOVEGOAL_LINKSTART && m_Goal.m_nType != MOVEGOAL_LINKEND)
	{
		if(m_Goal.m_nType == MOVEGOAL_TEMP)
			AIPrintf(this, "  handling MOVEGOAL_TEMP");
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
				StartPound();
				return;
			}
			if(m_fTime <= m_fNextAttack)
				return;

			if(m_bPounding == 1)
				SetNextPound(false);
			EndPound();
			EndHit();
		}
		else
		{
			UpdateAmbientSound();
			if(m_Goal.m_nType != MOVEGOAL_NONE)
			{
				m_Goal.Clear();
				SetAnim(MA_AMBIENT3, true);
			}
			return;
		}
	}
	else
	{
		AIPrintf(this, "  handling MOVEGOAL_LINKSTART or MOVEGOAL_LINKEND");
		if(m_hEnemy)
		{
			DVector vPos;

			g_pServerDE->GetObjectPos(m_hEnemy, &vPos);
			if((vPos - m_vPos).MagSqr() < 262144.0f && CanSeePoint(vPos, m_hEnemy) != -1.0f)
			{
				SetNextPound(true);
				m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
			}
		}
		if(m_Stuck.m_bStuck == true)
			m_Goal.Clear();
	}
	SetAnim(MA_RUN, true);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrongman::UpdateMovement_Aggressive   [0x1009f3a0]
// ----------------------------------------------------------------------- //

void CStrongman::UpdateMovement_Aggressive()
{
	AIPrintf(this, "UpdateMovement_Aggressive: ");
	if(m_Goal.m_bSet == true && !m_bHitting)
	{
		AIPrintf(this, "  HasGoal == DTRUE");
		if(m_bOnGround == true)
		{
			GROUND_MOVEMENT(m_fRunSpeed)
		}
	}
	else
	{
		SLOW_DOWN()
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStrongman::Gib   [0x1009f730]
// ----------------------------------------------------------------------- //

static inline void ThrowGib(HOBJECT hObject, int nGib, DVector &vPos, DVector &vVel, DRotation &rRot)
{
	DVector vGibVel, vMin, vMax;
	vGibVel.x = Random(0.0f, 2.0f) - 1.0f;
	vGibVel.y = Random(0.0f, 2.0f) - 1.0f;
	if(vGibVel.y < 0.0f)
		vGibVel.y = -vGibVel.y;
	vGibVel.z = Random(0.0f, 2.0f) - 1.0f;
	vGibVel.x *= Random(100.0f, 600.0f);
	vGibVel.y *= Random(100.0f, 600.0f);
	vGibVel.z *= Random(100.0f, 600.0f);
	VEC_ADD(vGibVel, vVel, vGibVel);

	HOBJECT hGib = AddGibModel(s_GibModels[nGib], s_GibSkins[nGib], hObject, &vPos, &vGibVel, &rRot,
		1.0f, 1, 5.0f, 1, true);
	if(hGib)
	{
		g_pServerDE->GetModelAnimUserDims(hGib, &vMin, &vMax, g_pServerDE->GetModelAnimation(hGib));
		g_pPhysicsLT->SetObjectDims(hGib, &vMin, &vMax, 0);
	}
}


void CStrongman::Gib(DamageInfo *pDamage)
{
	CBaseMonster::Gib(pDamage);
	if(!g_nGibs)
		return;

	DVector vVel, vPos, vMin, vMax;
	DRotation rRot;
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax);
	ROT_INIT(rRot);
	ThrowGib(m_hObject, 0, vPos, vVel, rRot);
	ThrowGib(m_hObject, 1, vPos, vVel, rRot);
	ThrowGib(m_hObject, 2, vPos, vVel, rRot);
}


void CStrongman::SetDifficulty(int nDifficulty)		// 0x1009fba0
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
	g_fGroundPoundDamage = s_fRangedDamage;
}


void CStrongman::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x1009fc70
{
	CBaseMonster::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fAttackRange);
	g_pServerDE->WriteToMessageByte(hWrite, m_bHitting);
	SaveFloat(hWrite, m_fNextPound);
	g_pServerDE->WriteToMessageByte(hWrite, m_bPounding);
}


void CStrongman::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x1009fce0
{
	CBaseMonster::LoadObject(hRead, dwParam);
	m_fAttackRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bHitting = g_pServerDE->ReadFromMessageByte(hRead);
	m_fNextPound = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bPounding = g_pServerDE->ReadFromMessageByte(hRead);
}


void CStrongman::UpdateAI_Dead()		// 0x1007b540
{
	if(!m_bDeadDone)
		IsAnimDone(m_hObject);
	CBaseMonster::UpdateAI_Dead();
}
