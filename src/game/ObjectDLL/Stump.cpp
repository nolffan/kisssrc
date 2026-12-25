// Stump.cpp -- CStump, who throws fireballs (CStumpFireball) and jumps on its enemy.
//
// object.lto 0x100a6930 to 0x100a9b90.

#include "BossCommon.h"
#include "CharMgr.h"
#include "MonsterData.h"
#include "Stump.h"
#include "StumpFireball.h"

#define MODEL_STUMP		"models/creatures/stump.abc"
#define SKIN_STUMP		"skins/creatures/stump.dtx"

static float	s_fMeleeDamage = 12.0f;					// 0x1013a560
static float	s_fRangedDamage = 5.0f;					// 0x1013a564
static float	s_fMinFireTime = 1.0f;					// 0x1013a568
static float	s_fMaxFireTime = 3.0f;					// 0x1013a56c
static float	s_fMinMunchTime = 0.5f;					// 0x1013a570
static float	s_fMaxMunchTime = 2.5f;					// 0x1013a574
static float	s_fMinJumpTime = 0.8f;					// 0x1013a578
static float	s_fMaxJumpTime = 0.8f;					// 0x1013a57c
float			g_fStumpFireballSpeed = 600.0f;			// 0x1013a580

static char	*s_SightSounds[] =						// 0x1013a584
{
	"sounds/monsters/stump/stumsight1.wav",
	"sounds/monsters/stump/stumsight2.wav"
};

static char	*s_DeathSounds[] =						// 0x1013a58c
{
	"sounds/monsters/stump/stumdeath1.wav",
	"sounds/monsters/stump/stumdeath2.wav",
	"sounds/monsters/stump/stumdeath5.wav"
};

static char	*s_AmbientSounds[] =						// 0x1013a598
{
	"sounds/monsters/stump/stumambient1.wav",
	"sounds/monsters/stump/stumambient2.wav",
	"sounds/monsters/stump/stumambient3.wav",
	"sounds/monsters/stump/stumambient4.wav",
	"sounds/monsters/stump/stumambient5.wav"
};

static char	*s_PainSounds[] =						// 0x1013a5ac
{
	"sounds/monsters/stump/stumpain1.wav",
	"sounds/monsters/stump/stumpain2.wav",
	"sounds/monsters/stump/stumpain3.wav"
};

static char	*s_AttackSounds[] =						// 0x1013a5b8
{
	"sounds/monsters/stump/stumattack1.wav",
	"sounds/monsters/stump/stumattack2.wav",
	"sounds/monsters/stump/stumattack3.wav"
};

static char	*s_OtherSounds[] =						// 0x1013a5c4
{
	"sounds/monsters/unipsycho/unifirehit.wav",
	"sounds/monsters/stump/stumstep1.wav",
	"sounds/monsters/stump/stumstep2.wav",
	"sounds/monsters/stump/stumjump.wav"
};

static char	*s_Sprites[] =						// 0x1013a5d4
{
	"sprites/particles/redfire.spr"
};


BEGIN_CLASS(CStump)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 42.0f, 30.0f, 42.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(CStump, CBaseMonster, NULL, NULL, 0)

float			g_fStumpFireballDamage = s_fMeleeDamage;	// 0x1015922c

static DamageBar	s_DamageBar(0, 50.0f, "Stump", 2.0f);		// 0x10159200

IMPLEMENT_FROMHANDLE(CStump)		// 0x100a69f0


static MonsterData	s_Data;							// 0x10159078


void LoadStumpData()
{
	s_Data.m_MaxHealth.Load("Stump", "MaxHealth", 50.0f);
	s_Data.m_DamageToGib.Load("Stump", "DamageToGib", 40.0f);
	s_Data.m_SightRange.Load("Stump", "SightRange", 2048.0f);
	s_Data.m_InfraVision.Load("Stump", "InfraVision", 1.0f);
	s_Data.m_FieldOfView.Load("Stump", "FieldOfView", 0.0f);
	s_Data.m_YawRate.Load("Stump", "YawRate", MATH_CIRCLE);
	s_Data.m_InnerZone.Load("Stump", "InnerZone", 80.0f);
	s_Data.m_MiddleZone.Load("Stump", "MiddleZone", 256.0f);
	s_Data.m_OuterZone.Load("Stump", "OuterZone", 1024.0f);
	s_Data.m_RunSpeed.Load("Stump", "RunSpeed", 400.0f);
	s_Data.m_WalkSpeed.Load("Stump", "WalkSpeed", 160.0f);
	s_Data.m_AirResistance.Load("Stump", "AirResistance", 1.0f);
	s_Data.m_WaterResistance.Load("Stump", "WaterResistance", 1.0f);
	s_Data.m_EarthResistance.Load("Stump", "EarthResistance", 1.0f);
	s_Data.m_FireResistance.Load("Stump", "FireResistance", 0.5f);
	s_Data.m_PainChance.Load("Stump", "PainChance", 90.0f);
	s_Data.m_MinPainTime.Load("Stump", "MinPainTime", 2.0f);
	s_Data.m_DropItemType.Load("Stump", "DropItemType", 17.0f);
	s_Data.m_DropItemChance.Load("Stump", "DropItemChance", 1.0f);
	s_Data.m_DropItemCount.Load("Stump", "DropItemCount", 10.0f);
	s_Data.m_MeleeDamage.Load("Stump", "MeleeDamage", 12.0f);
	s_Data.m_RangedDamage.Load("Stump", "RangedDamage", 5.0f);
	s_Data.m_MinFireTime.Load("Stump", "MinFireTime", 1.0f);
	s_Data.m_MaxFireTime.Load("Stump", "MaxFireTime", 3.0f);
	s_Data.m_PointValue.Load("Stump", "PointValue", 750.0f);
	s_Data.m_GibHealth.Load("Stump", "GibHealth", 750.0f);
	s_Data.m_MinJumpTime.Load("Stump", "MinJumpTime", 0.8f);
	s_Data.m_MaxJumpTime.Load("Stump", "MaxJumpTime", 0.8f);
	s_Data.m_MinMunchTime.Load("Stump", "MinMunchTime", 0.5f);
	s_Data.m_MaxMunchTime.Load("Stump", "MaxMunchTime", 2.5f);
	s_Data.m_FireballSpeed.Load("Stump", "FireballSpeed", 600.0f);

	s_fMeleeDamage = s_Data.m_MeleeDamage;
	s_fRangedDamage = s_Data.m_RangedDamage;
	s_fMinFireTime = s_Data.m_MinFireTime;
	s_fMaxFireTime = s_Data.m_MaxFireTime;
	s_fMinJumpTime = s_Data.m_MinJumpTime;
	s_fMaxJumpTime = s_Data.m_MaxJumpTime;
	s_fMinMunchTime = s_Data.m_MinMunchTime;
	s_fMaxMunchTime = s_Data.m_MaxMunchTime;
	g_fStumpFireballSpeed = s_Data.m_FireballSpeed;
	g_fStumpFireballDamage = s_Data.m_RangedDamage;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStump::CStump   [0x100a70f0]
// ----------------------------------------------------------------------- //

CStump::CStump(DBYTE nType) : CBaseMonster(nType)
{
	m_nState = MSTATE_AGGRESSIVE;
	SET_MONSTERDATA(s_Data)
	m_fNextAttack = 0.0f;
	m_fAttackRange = 80.0f;
	m_fNextSpecial = 0.0f;
	m_fNextShot = 0.0f;
	m_fNextHit = 0.0f;
	m_fNextJump = 0.0f;
	m_dwFlags = AIF_ACCELERATE;
	m_fAmbientMin = 10.0f;
	m_fAmbientMax = 30.0f;
	m_fAmbientTime = Random(10.0f, 30.0f);
	m_bJumping = false;
	m_nJumps = 0;
	m_nMaxJumps = 1;
	VEC_SET(m_vEye, 0.0f, 16.0f, 0.0f);
	m_dwType = 2;
	m_dwEnemyTypes = ~m_dwType;
}


CStump::~CStump()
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
//	ROUTINE:	CStump::InitAnims   [0x100a73f0]
// ----------------------------------------------------------------------- //

void CStump::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_STUMP);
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
	m_pAnims->Set(MA_DEATH, "DeathB");
	m_pAnims->Set(MA_DEATH2, "DeathB");
	m_pAnims->Set(MA_DEATH3, "DeathB");
	m_pAnims->Set(MA_PAIN, "HitA");
	m_pAnims->Set(MA_PAIN2, "HitA");
	m_pAnims->Set(MA_JUMP, "Run");
	m_pAnims->Set(MA_FALL, "Run");
	m_pAnims->Set(MA_LAND, "Run");
	m_pAnims->Init(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStump::PreCreate   [0x100a7750]
// ----------------------------------------------------------------------- //

void CStump::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseMonster::PreCreate(pCreate, nType);
	m_pGibInfo = g_ModelMgr.AddKnown(7);

	if(nType != 3)
	{
		pCreate->SetFilename(MODEL_STUMP);
		pCreate->SetSkinName(SKIN_STUMP);
	}

	CACHE_SOUNDS(s_SightSounds)
	CACHE_SOUNDS(s_DeathSounds)
	CACHE_SOUNDS(s_AmbientSounds)
	CACHE_SOUNDS(s_PainSounds)
	CACHE_SOUNDS(s_AttackSounds)
	CACHE_SOUNDS(s_OtherSounds)
	CACHE_SPRITES(s_Sprites)
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStump::ModelStringKey   [0x100a78c0]
// ----------------------------------------------------------------------- //

void CStump::ModelStringKey(void *pData)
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
		else if(stricmp(pKey, "shoot_left") == 0)
			Shoot();
		else if(stricmp(pKey, "sound") == 0)
		{
			char *pName = pArgs->argv[i+1];
			if(pName)
			{
				SoundInfo sound;
				sound.Play3D(pName, &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
			}
			i++;
		}
		else if(m_bOnGround == true && stricmp(pKey, "jump") == 0)
		{
			DVector vVel;
			VEC_MULSCALAR(vVel, m_vForward, m_fRunSpeed);
			vVel.y += 275.0f;
			m_Stuck.SetVel(m_hObject, &vVel);
			m_bFaceGoal = false;
			m_bInAir = true;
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
//	ROUTINE:	CStump::InitialUpdate   [0x100a7ab0]
// ----------------------------------------------------------------------- //

void CStump::InitialUpdate(int nType)
{
	CBaseMonster::InitialUpdate(nType);
	g_pCharMgr->Add(m_hObject, CHAR_TYPE1);
	g_pServerDE->SetModelNodeHideStatus(m_hObject, "NODE_normal", true);
	g_pServerDE->SetModelNodeHideStatus(m_hObject, "NODE_Mouth", true);
	s_DamageBar.m_fMax = s_Data.m_MaxHealth;

	if(nType != 3)
	{
		// Each one has a different size and color.
		float fScale = Random(1.1f, 1.5f);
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
		g_pPhysicsLT->SetClipToFlags(m_hObject, 0x400b);
		g_pPhysicsLT->SetClipFlags(m_hObject, 2);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStump::Unknown20   [0x100a7d30]
//	PURPOSE:	Damage.
// ----------------------------------------------------------------------- //

void CStump::Unknown20(DamageInfo *pDamage)
{
	DVector vVel;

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


void CStump::Unknown45()		// 0x100a8030
{
	SoundInfo sound;
	if(!m_Unknown2bc)
	{
		m_Unknown2bc = true;
		char *pName = s_SightSounds[RandomInt(0, 1)];
		sound.PlayVolume(pName, &m_vPos, 0, SOUNDRADIUS_LARGE, 50, 0);
	}
}


void CStump::Unknown47()		// 0x100a8090
{
	PlayRandomSound(s_DeathSounds, 0, 2, &m_vPos, SOUNDRADIUS_LARGE, 50);
}


void CStump::PlayPainSound()		// 0x100a80e0
{
	PlayRandomSound(s_PainSounds, 0, 2, &m_vPos, SOUNDRADIUS_LARGE, 50);
}


void CStump::PlayAmbientSound()		// 0x100a8130
{
	PlayRandomSound(s_AmbientSounds, 0, 4, &m_vPos, SOUNDRADIUS_MEDIUM, 50);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStump::MeleeAttack   [0x100a8180]
// ----------------------------------------------------------------------- //

void CStump::MeleeAttack()
{
	SoundInfo sound;
	sound.Play3D(s_AttackSounds[RandomInt(1, 2)], &m_vPos, 0, SOUNDRADIUS_LARGE, 0);

	TraceInfo trace;
	trace.TraceDir(m_vPos, m_vForward, m_fAttackRange, INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY,
		TraceFilterObject, m_hObject, 0x4443);

	if(trace.m_hObject)
	{
		DamageInfo damage(s_fMeleeDamage, m_vForward, trace.m_vPoint, 0, m_hObject, 1, 0);
		if(DamageObject(trace.m_hObject, &damage))
			m_bJumpDone = true;
		else
			m_bJumpDone = false;
		PlayHitSound();
	}
}


void CStump::Unknown54()		// 0x100a8500
{
	if(m_fTime >= m_fNextAttack)
	{
		SetAnim(MA_ATTACK2, true);
		m_fNextAttack = m_fTime + 0.7f;
		SetNextHit();
	}
}


bool CStump::CanHitEnemy()		// 0x100a8540
{
	if(m_bJumping == true || !m_hEnemy || m_fTime < m_fNextHit || m_fTime < m_fNextAttack)
		return false;
	return CanHit(m_hEnemy);
}


void CStump::SetNextHit()		// 0x100a8580
{
	m_fNextHit = Random(s_fMinMunchTime, s_fMaxMunchTime) + m_fTime;
}


void CStump::Jump()		// 0x100a85b0
{
	if(m_fTime >= m_fNextAttack)
	{
		SetAnim(MA_ATTACK3, false);
		m_fNextAttack = m_fTime + 0.8f;
		if(!m_bJumping)
		{
			m_nJumps = 0;
			m_nMaxJumps = RandomInt(1, 5);
			m_bJumping = true;
			m_bInAir = false;
			m_bJumpDone = false;
		}
		SetNextJump();
	}
}


bool CStump::CanJump()		// 0x100a8630
{
	if(m_fTime >= m_fNextJump && m_fTime >= m_fNextAttack && m_Goal.m_fDist < m_Unknown1e8)
	{
		if(VEC_DOT(m_Goal.GetDir(), m_vForward) > 0.7071)
			return true;
	}
	return false;
}


void CStump::SetNextJump()		// 0x100a86f0
{
	m_fNextJump = Random(s_fMinJumpTime, s_fMaxJumpTime) + m_fTime;
}


void CStump::StopJumps()		// 0x100a8720
{
	m_bJumping = false;
	m_nJumps = 0;
	m_nMaxJumps = 1;
	m_bJumpDone = false;
	m_bFaceGoal = true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStump::Shoot   [0x100a8750]
//	PURPOSE:	Throws a fireball at the enemy, or forward if the enemy is not in front.
// ----------------------------------------------------------------------- //

void CStump::Shoot()
{
	SetNextShot();
	if(!m_hEnemy)
		return;

	ObjectCreate create;
	CStumpFireball *pBall = CStumpFireball::Create(&create);
	if(!pBall)
		return;

	pBall->SetDamage(s_fRangedDamage);
	pBall->m_hOwner.Set(m_hObject);

	DVector vPos, vTarget, vDir;
	DRotation rRot;
	g_pServerDE->GetModelNodeTransform(m_hObject, "NODE_Mouth", &vPos, &rRot);
	g_pServerDE->SetObjectPos(pBall->m_hObject, &vPos);
	g_pServerDE->GetObjectPos(m_hEnemy, &vTarget);
	vTarget.y += 12.0f;
	VEC_SUB(vDir, vTarget, vPos);
	VEC_NORM(vDir);
	if(VEC_DOT(vDir, m_vForward) >= 0.7071f)
		pBall->Launch(&vDir);
	else
		pBall->Launch(&m_vForward);
}


void CStump::Unknown53()		// 0x100a88d0
{
	if(m_fTime >= m_fNextAttack)
	{
		SetAnim(MA_ATTACK, true);
		m_bShooting = true;
		m_fNextAttack = m_fTime + 1.47f;
	}
}


void CStump::SetNextShot()		// 0x100a8910
{
	m_fNextShot = Random(s_fMinFireTime, s_fMaxFireTime) + m_fTime;
}


bool CStump::CanShootEnemy()		// 0x100a8940
{
	if(m_bJumping == true || !m_hEnemy || m_fTime < m_fNextShot || m_fTime < m_fNextAttack)
		return false;
	return CanShoot(m_hEnemy);
}


void CStump::StopAttack()		// 0x100a8980
{
	m_fNextAttack = m_fTime - 0.1f;
	StopJumps();
	SetAnim(MA_WALK, true);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStump::DoSpecialMove   [0x100a89b0]
//	PURPOSE:	Goes to the side for a short time.
// ----------------------------------------------------------------------- //

void CStump::DoSpecialMove()
{
	if(m_bOnGround && RandomInt(0, 99) < 50)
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
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStump::UpdateAI_Aggressive   [0x100a8bd0]
// ----------------------------------------------------------------------- //

void CStump::UpdateAI_Aggressive()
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
		float fTime = m_fTime;
		m_fNextShot = fTime;
		m_fNextHit = fTime;
		m_fNextAttack = fTime;
		m_fNextJump = fTime;
		m_bJumping = false;
		m_bShooting = false;
		m_bInAir = false;
		m_bJumpDone = false;
		SetAnim(MA_AMBIENT, true);
	}
	if(!m_hEnemy)
	{
		AIPrintf(this, "  CheckForPlayerTarget");
		CheckForPlayerTarget(true);
		if(m_hEnemy)
		{
			m_fNextSpecial = Random(1.0f, 4.0f) + m_fTime;
			SetNextShot();
			SetNextHit();
			SetNextJump();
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
			if(CanJump() == true)
			{
				AIPrintf(this, "    JumpAttack");
				Jump();
				return;
			}
			if(CanShootEnemy() == true)
			{
				AIPrintf(this, "    RangedAttack");
				Unknown53();
				return;
			}

			if(m_bJumping == true)
			{
				if((g_pServerDE->GetModelPlaybackState(m_hObject) & MS_PLAYDONE) || m_Goal.m_fDist > m_Unknown1e8)
				{
					m_bFaceGoal = true;
					m_bInAir = false;
					SetAnim(MA_WALK, true);
					if(!m_bJumpDone)
					{
						m_nJumps++;
						if(m_nJumps > m_nMaxJumps)
							m_bJumpDone = true;
					}
					m_fNextAttack = m_fTime;
					if(m_bJumpDone == true)
						StopJumps();
				}
			}
			else if(m_fTime > m_fNextAttack)
			{
				AIPrintf(this, "    Attack Finished");
				SetAnim(MA_WALK, true);
				if(m_fTime > m_fNextSpecial)
				{
					AIPrintf(this, "    DoSpecialMove");
					m_fNextSpecial = Random(1.0f, 4.0f) + m_fTime;
					DoSpecialMove();
				}
				m_bShooting = false;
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
//	ROUTINE:	CStump::UpdateMovement_Aggressive   [0x100a9450]
// ----------------------------------------------------------------------- //

void CStump::UpdateMovement_Aggressive()
{
	AIPrintf(this, "UpdateMovement_Aggressive: ");
	if(m_Goal.m_bSet == true)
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


// ----------------------------------------------------------------------- //
//	ROUTINE:	CStump::TouchNotify   [0x100a97d0]
// ----------------------------------------------------------------------- //

void CStump::TouchNotify(ObjectRef hObject, float fForce)
{
	if(m_bJumping == true && !m_bOnGround && hObject.m_hObject != g_pServerDE->GetWorldObject())
		return;
	if(m_bShooting != true)
		CBaseMonster::TouchNotify(hObject, fForce);
}


void CStump::SetDifficulty(int nDifficulty)		// 0x100a9840
{
	CBaseMonster::SetDifficulty(nDifficulty);
	if(nDifficulty == 0)
	{
		s_fMinFireTime = s_Data.m_MinFireTime * 1.25f;
		s_fMaxFireTime = s_Data.m_MaxFireTime * 1.25f;
		s_fMeleeDamage = s_Data.m_MeleeDamage * 0.5f;
		s_fRangedDamage = s_Data.m_RangedDamage * 0.5f;
		g_fStumpFireballDamage = s_Data.m_RangedDamage * 0.5f;
	}
	else if(nDifficulty == 4)
	{
		s_fMinFireTime = s_Data.m_MinFireTime * 0.5f;
		s_fMaxFireTime = s_Data.m_MaxFireTime * 0.5f;
		s_fMeleeDamage = s_Data.m_MeleeDamage * 1.25f;
		s_fRangedDamage = s_Data.m_RangedDamage * 1.25f;
		g_fStumpFireballDamage = s_Data.m_RangedDamage * 1.25f;
	}
	else
		g_fStumpFireballDamage = s_fRangedDamage;
}


void CStump::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x100a9910
{
	CBaseMonster::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fNextShot);
	SaveFloat(hWrite, m_fNextHit);
	SaveFloat(hWrite, m_fNextJump);
	SaveFloat(hWrite, m_fAttackRange);
	SaveFloat(hWrite, m_fNextSpecial);
	SaveFloat(hWrite, m_Unknown2f0);
	g_pServerDE->WriteToMessageByte(hWrite, m_bJumping);
	g_pServerDE->WriteToMessageByte(hWrite, m_bInAir);
	g_pServerDE->WriteToMessageByte(hWrite, m_bJumpDone);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nJumps);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nMaxJumps);
	g_pServerDE->WriteToMessageByte(hWrite, m_bShooting);
}


void CStump::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x100a9a20
{
	CBaseMonster::LoadObject(hRead, dwParam);
	m_fNextShot = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextHit = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextJump = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAttackRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextSpecial = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown2f0 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bJumping = g_pServerDE->ReadFromMessageByte(hRead);
	m_bInAir = g_pServerDE->ReadFromMessageByte(hRead);
	m_bJumpDone = g_pServerDE->ReadFromMessageByte(hRead);
	m_nJumps = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nMaxJumps = g_pServerDE->ReadFromMessageDWord(hRead);
	m_bShooting = g_pServerDE->ReadFromMessageByte(hRead);
}


void CStump::Gib(DamageInfo *pDamage)		// 0x10079cf0
{
	GIB_MONSTER(pDamage)
}


void CStump::UpdateAI_Dead()		// 0x1007b540
{
	if(!m_bDeadDone)
		IsAnimDone(m_hObject);
	CBaseMonster::UpdateAI_Dead();
}
