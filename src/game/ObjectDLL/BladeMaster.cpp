// BladeMaster.cpp -- CBladeMaster, who throws discs (CBladeDisc) and jumps.
//
// object.lto 0x100788f0 to 0x1007c5b0.

#include "BladeDisc.h"
#include "BladeMaster.h"
#include "BossCommon.h"
#include "CharMgr.h"
#include "JumpStart.h"
#include "MonsterData.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "../Shared/MsgIds.h"

#define MODEL_BLADEMASTER	"models/creatures/BladeMaster.abc"
#define SKIN_BLADEMASTER	"skins/creatures/BladeMaster.dtx"

#define JUMP_GRAVITY		-600.0f

BEGIN_CLASS(CBladeMaster)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 33.0f, 46.5f, 33.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(CBladeMaster, CBaseMonster, NULL, NULL, 0)

static float	s_fMeleeDamage = 12.0f;					// 0x101356a0
static float	s_fRangedDamage = 5.0f;					// 0x101356a4
static float	s_fMinFireTime = 1.0f;					// 0x101356a8
static float	s_fMaxFireTime = 3.0f;					// 0x101356ac
float			g_fBladeDiscSpeed = 400.0f;				// 0x101356b0
float			g_fBladeDiscTurnRate = 1.5707964f;		// 0x101356b4
float			g_fBladeDiscDamage = 10.0f;				// 0x101356b8

static char	*s_SightSounds[] =						// 0x101356bc
{
	"sounds/monsters/blademaster/bladesight1.wav",
	"sounds/monsters/blademaster/bladesight2.wav",
	"sounds/monsters/blademaster/bladesight3.wav"
};

static char	*s_DeathSounds[] =						// 0x101356c8
{
	"sounds/monsters/blademaster/bladedeath.wav"
};

static char	*s_AmbientSounds[] =						// 0x101356cc
{
	"sounds/monsters/blademaster/bladeambient1.wav",
	"sounds/monsters/blademaster/bladeambient2.wav",
	"sounds/monsters/blademaster/bladeambient3.wav"
};

static char	*s_PainSounds[] =						// 0x101356d8
{
	"sounds/monsters/blademaster/bladepain1.wav",
	"sounds/monsters/blademaster/bladepain2.wav",
	"sounds/monsters/blademaster/bladepain3.wav",
	"sounds/monsters/blademaster/bladepain4.wav"
};

static char	*s_AttackSounds[] =						// 0x101356e8
{
	"sounds/monsters/blademaster/attack1.wav",
	"sounds/monsters/blademaster/attack2.wav"
};

static char	*s_MoveSounds[] =						// 0x101356f0
{
	"sounds/monsters/blademaster/bladestep1.wav",
	"sounds/monsters/blademaster/bladestep2.wav",
	"sounds/monsters/blademaster/bladestep3.wav",
	"sounds/monsters/blademaster/bladestep4.wav",
	"sounds/monsters/blademaster/blade.wav",
	"sounds/monsters/blademaster/bladehit.wav",
	"sounds/monsters/blademaster/bladeplayerhit.wav"
};

static char	*s_Models[] =						// 0x1013570c
{
	"models/creatures/bladedisc.abc"
};

static char	*s_Skins[] =						// 0x10135710
{
	"skins/creatures/bladedisc.dtx"
};

static char	*s_Sprites[] =						// 0x10135714
{
	"sprites/beams/bladetrail.spr",
	"sprites/flares/redflare.spr",
	"sprites/flares/bladeflare.spr"
};

static DamageBar	s_DamageBar(1, 200.0f, "BladeMaster", 2.0f);	// 0x10157278

IMPLEMENT_FROMHANDLE(CBladeMaster)		// 0x10078960

static MonsterData	s_Data;								// 0x101570f0


void LoadBladeMasterData()
{
	s_Data.m_MaxHealth.Load("BladeMaster", "MaxHealth", 200.0f);
	s_Data.m_DamageToGib.Load("BladeMaster", "DamageToGib", 40.0f);
	s_Data.m_SightRange.Load("BladeMaster", "SightRange", 2048.0f);
	s_Data.m_InfraVision.Load("BladeMaster", "InfraVision", 1.0f);
	s_Data.m_FieldOfView.Load("BladeMaster", "FieldOfView", 0.0f);
	s_Data.m_YawRate.Load("BladeMaster", "YawRate", MATH_CIRCLE);
	s_Data.m_InnerZone.Load("BladeMaster", "InnerZone", 128.0f);
	s_Data.m_MiddleZone.Load("BladeMaster", "MiddleZone", 1024.0f);
	s_Data.m_OuterZone.Load("BladeMaster", "OuterZone", 2048.0f);
	s_Data.m_RunSpeed.Load("BladeMaster", "RunSpeed", 240.0f);
	s_Data.m_WalkSpeed.Load("BladeMaster", "WalkSpeed", 120.0f);
	s_Data.m_AirResistance.Load("BladeMaster", "AirResistance", 0.5f);
	s_Data.m_WaterResistance.Load("BladeMaster", "WaterResistance", 1.0f);
	s_Data.m_EarthResistance.Load("BladeMaster", "EarthResistance", 1.5f);
	s_Data.m_FireResistance.Load("BladeMaster", "FireResistance", 1.0f);
	s_Data.m_PainChance.Load("BladeMaster", "PainChance", 90.0f);
	s_Data.m_MinPainTime.Load("BladeMaster", "MinPainTime", 2.0f);
	s_Data.m_DropItemType.Load("BladeMaster", "DropItemType", 17.0f);
	s_Data.m_DropItemChance.Load("BladeMaster", "DropItemChance", 1.0f);
	s_Data.m_DropItemCount.Load("BladeMaster", "DropItemCount", 10.0f);
	s_Data.m_MeleeDamage.Load("BladeMaster", "MeleeDamage", 12.0f);
	s_Data.m_RangedDamage.Load("BladeMaster", "RangedDamage", 5.0f);
	s_Data.m_MinFireTime.Load("BladeMaster", "MinFireTime", 1.0f);
	s_Data.m_MaxFireTime.Load("BladeMaster", "MaxFireTime", 3.0f);
	s_Data.m_PointValue.Load("BladeMaster", "PointValue", 750.0f);
	s_Data.m_GibHealth.Load("BladeMaster", "GibHealth", 200.0f);
	s_Data.m_DiscSpeed.Load("BladeMaster", "DiscSpeed", 400.0f);
	s_Data.m_DiscTurnRate.Load("BladeMaster", "DiscTurnRate", 1.5707964f);

	s_fMeleeDamage = s_Data.m_MeleeDamage;
	s_fRangedDamage = s_Data.m_RangedDamage;
	s_fMinFireTime = s_Data.m_MinFireTime;
	s_fMaxFireTime = s_Data.m_MaxFireTime;
	g_fBladeDiscSpeed = s_Data.m_DiscSpeed;
	g_fBladeDiscTurnRate = s_Data.m_DiscTurnRate;
	g_fBladeDiscDamage = s_Data.m_RangedDamage;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::CBladeMaster   [0x10079020]
// ----------------------------------------------------------------------- //

CBladeMaster::CBladeMaster(DBYTE nType) : CBaseMonster(nType)
{
	m_nState = MSTATE_AGGRESSIVE;
	SET_MONSTERDATA(s_Data)
	m_vTurnRate.x = 3.14159265f;
	m_vTurnRate.z = 3.14159265f;
	m_fNextAttack = 0.0f;
	m_fAttackRange = 128.0f;
	m_fNextShot = 0.0f;
	m_vTurnRate.y = 6.2831853f;
	m_dwFlags = AIF_ACCELERATE;
	m_bAttacking = false;
	VEC_SET(m_vEye, 0.0f, 40.0f, 0.0f);
	m_fNextJump = 0.0f;
	m_fJumpEnd = 0.0f;
	m_Unknown2f0 = 0.0f;
	m_fSameJumpTime = 0.0f;
	VEC_INIT(m_vJumpTarget);
	m_dwType = 0x400;
	m_dwEnemyTypes &= ~0x400;
	m_bLanded = false;
	m_fLandEnd = 0.0f;
}


CBladeMaster::~CBladeMaster()
{
	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::InitAnims   [0x100792f0]
// ----------------------------------------------------------------------- //

void CBladeMaster::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_BLADEMASTER);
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
	m_pAnims->Set(MA_ATTACK3, "AttackA");
	m_pAnims->Set(MA_DEATH, "DeathA");
	m_pAnims->Set(MA_DEATH2, "DeathA");
	m_pAnims->Set(MA_DEATH3, "DeathA");
	m_pAnims->Set(MA_PAIN, "Pain");
	m_pAnims->Set(MA_PAIN2, "AmbA");
	m_pAnims->Set(MA_JUMP, "Jump");
	m_pAnims->Set(MA_FALL, "Run");
	m_pAnims->Set(MA_LAND, "Land");
	m_pAnims->Init(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::PreCreate   [0x10079650]
// ----------------------------------------------------------------------- //

void CBladeMaster::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseMonster::PreCreate(pCreate, nType);
	m_pGibInfo = g_ModelMgr.AddKnown(20);

	if(nType != 3)
	{
		pCreate->SetFilename(MODEL_BLADEMASTER);
		pCreate->SetSkinName(SKIN_BLADEMASTER);
	}

	CACHE_SOUNDS(s_SightSounds)
	CACHE_SOUNDS(s_DeathSounds)
	CACHE_SOUNDS(s_AmbientSounds)
	CACHE_SOUNDS(s_PainSounds)
	CACHE_SOUNDS(s_AttackSounds)
	CACHE_SOUNDS(s_MoveSounds)
	CACHE_MODELS(s_Models)
	CACHE_SKINS(s_Skins)
	CACHE_SPRITES(s_Sprites)
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::ModelStringKey   [0x100797f0]
// ----------------------------------------------------------------------- //

void CBladeMaster::ModelStringKey(void *pData)
{
	ArgList *pArgs = (ArgList*)pData;
	if(!pArgs || !pArgs->argv || !pArgs->argc)
		return;

	for(int i=0; i < pArgs->argc; i++)
	{
		char *pKey = pArgs->argv[i];
		if(!pKey)
			continue;

		if(stricmp(pKey, "shoot_right") == 0)
			Shoot();
		else if(stricmp(pKey, "melee_right") == 0)
			MeleeAttack();
		else if(stricmp(pKey, "melee_left") == 0)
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
				sound.Play3D(s_MoveSounds[0], &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
			else
				sound.Play3D(s_MoveSounds[2], &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
		}
		else if(stricmp(pKey, "step_right") == 0)
		{
			SoundInfo sound;
			if(RandomInt(0, 99) < 50)
				sound.Play3D(s_MoveSounds[1], &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
			else
				sound.Play3D(s_MoveSounds[3], &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
		}
		else if(stricmp(pKey, "end_attack") == 0)
			EndShot();
	}
}


void CBladeMaster::InitialUpdate(int nType)		// 0x10079ac0
{
	CBaseMonster::InitialUpdate(nType);
	s_DamageBar.m_fMax = s_Data.m_MaxHealth;
	if(nType != 3)
	{
		DVector vMin, vMax;
		g_pPhysicsLT->GetObjectDims(m_hObject, &vMin, &vMax);
		g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
		CalcDims();
		g_pPhysicsLT->SetObjectMass(m_hObject, 100.0f);
	}
}


void CBladeMaster::Unknown45()		// 0x10079ba0
{
	SoundInfo sound;
	if(!m_Unknown2bc)
	{
		m_Unknown2bc = true;
		char *pName = s_SightSounds[RandomInt(0, 2)];
		sound.Play3D(pName, &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


void CBladeMaster::Unknown47()		// 0x10079c00
{
	PlayRandomSound3D(s_DeathSounds, 0, 0, &m_vPos, SOUNDRADIUS_LARGE);
}


void CBladeMaster::PlayPainSound()		// 0x10079c50
{
	PlayRandomSound3D(s_PainSounds, 0, 3, &m_vPos, SOUNDRADIUS_MEDIUM);
}


void CBladeMaster::PlayAmbientSound()		// 0x10079ca0
{
	PlayRandomSound3D(s_AmbientSounds, 0, 2, &m_vPos, SOUNDRADIUS_MEDIUM);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::Gib   [0x10079cf0]
// ----------------------------------------------------------------------- //

void CBladeMaster::Gib(DamageInfo *pDamage)
{
	GIB_MONSTER(pDamage)
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::Unknown20   [0x10079e60]
//	PURPOSE:	Damage.
// ----------------------------------------------------------------------- //

void CBladeMaster::Unknown20(DamageInfo *pDamage)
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

		// The dead body is not high.
		g_pPhysicsLT->GetObjectDims(m_hObject, &m_vMin, &m_vMax);
		m_vMax.y = 1.0f;
		g_pPhysicsLT->SetObjectDims(m_hObject, &m_vMin, &m_vMax, 0);
		CalcDims();
		ShowDamageBar(&m_hObject, 0.0f, &s_DamageBar);
		HideDamageBar(&m_hObject);
	}
	else
	{
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
		StartPain(pDamage);
	}

	if(DamageLimb(*pDamage, m_fHealth * 0.25f, m_fHealth * 0.05f, 50, !m_bDeadDone && m_nState == MSTATE_DEAD) == true)
		AddKillScore(pDamage->m_hAttacker, m_nScore);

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


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::TouchNotify   [0x1007a110]
//	PURPOSE:	Lands on the ground after a jump.
// ----------------------------------------------------------------------- //

void CBladeMaster::TouchNotify(ObjectRef hObject, float fForce)
{
	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);

	if(m_fTime < m_fJumpEnd && info.m_hObject == g_pServerDE->GetWorldObject() &&
		info.m_Plane.m_Normal.y > 0.75f && m_nState != MSTATE_DEAD)
	{
		DVector vVel;
		g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
		vVel.x = 0.0f;
		vVel.z = 0.0f;
		m_Stuck.SetVelReset(m_hObject, &vVel, &m_vPos, &m_vForward, m_fTime);

		if(m_bBackflip == true)
			SetAnim("FlipLand", false);
		else
			SetAnim(MA_LAND, false);

		m_fJumpEnd += 0.25f;
		if(m_bDoubleJump == true)
		{
			DVector vPos;
			g_pServerDE->GetObjectPos(m_hObject, &vPos);
			vPos.y += m_vMin.y;
			if(VEC_DISTSQR(vPos, m_vJumpTarget) < 3600.0f)
			{
				m_bDoubleJump = false;
				m_fNextJump = m_fJumpEnd + 0.1f;
			}
		}
	}

	if(m_fTime >= m_fNextAttack && m_bAttacking != 1)
		CBaseMonster::TouchNotify(hObject, fForce);
}


void CBladeMaster::Unknown54()		// 0x1007a320
{
	m_fNextAttack = m_fTime + 0.967f;
	SetAnim(MA_ATTACK2, true);
	m_bAttacking = true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::MeleeAttack   [0x1007a350]
// ----------------------------------------------------------------------- //

void CBladeMaster::MeleeAttack()
{
	TraceInfo trace;
	trace.TraceDir(m_vPos, m_vForward, m_fAttackRange, INTERSECT_OBJECTS | INTERSECT_HPOLY,
		FilterObject, m_hObject, 0x4043);

	if(trace.m_hObject)
	{
		DamageInfo damage(10.0f, m_vForward, trace.m_vPoint, 0, m_hObject, 1, 0);
		DamageObject(trace.m_hObject, &damage);
		PlayHitSound();
	}
	SetNextShot(false);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::Unknown53   [0x1007a690]
// ----------------------------------------------------------------------- //

void CBladeMaster::Unknown53()
{
	m_fNextAttack = m_fTime + 1.0f;
	SetAnim(MA_ATTACK, true);

	ObjectMessage msg(0);
	msg.WriteObject(m_hObject);
	msg.WriteByte(0x1f);
	msg.SendToAll(MID_SFX);

	SoundInfo sound;
	sound.Play3D("sounds/monsters/BladeMaster/attack1.wav", &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
}


void CBladeMaster::EndShot()		// 0x1007a750
{
	m_bFaceGoal = true;
	m_fTurnTime = m_fTime;
	m_bShooting = false;
}


void CBladeMaster::SetNextShot(bool bShort)		// 0x1007a770
{
	float fWait = Random(s_fMinFireTime, s_fMaxFireTime);
	if(bShort == true)
		fWait *= 0.25f;
	m_fNextShot = fWait + m_fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::Shoot   [0x1007a7b0]
//	PURPOSE:	Throws a disc at the enemy.
// ----------------------------------------------------------------------- //

void CBladeMaster::Shoot()
{
	DVector vStart, vEnemy, vDir;
	DRotation rRot;

	ObjectCreate create;
	CBladeDisc *pDisc = CBladeDisc::Create(&create);
	SetNextShot(false);

	if(pDisc && m_hEnemy)
	{
		pDisc->m_hOwner.Set(m_hObject);
		pDisc->m_hTarget.Set(m_hEnemy);
		pDisc->SetDamage(s_fRangedDamage);
		g_pServerDE->GetModelNodeTransform(m_hObject, "R_Hand", &vStart, &rRot);
		g_pServerDE->SetObjectPos(pDisc->m_hObject, &vStart);
		g_pServerDE->GetObjectPos(m_hEnemy, &vEnemy);
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(m_hEnemy.m_hObject);
		if(pPlayer)
		{
			DVector vEye;
			pPlayer->GetEyeOffset(&vEye);
			vEnemy.y += vEye.y;
		}
		VEC_SUB(vDir, vEnemy, vStart);
		VEC_NORM(vDir);
		pDisc->Launch(&vDir);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::UpdateAI_Aggressive   [0x1007a940]
// ----------------------------------------------------------------------- //

void CBladeMaster::UpdateAI_Aggressive()
{
	if(m_fTime < m_fJumpEnd)
		return;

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
		m_fNextShot = m_fTime;
		m_bAttacking = false;
		m_bShooting = false;
		m_bDoubleJump = false;
		m_bBackflip = false;
		SetAnim(MA_AMBIENT, true);
	}
	if(!m_hEnemy)
	{
		AIPrintf(this, "  CheckForPlayerTarget");
		CheckForPlayerTarget(true);
		if(m_hEnemy)
		{
			SetNextShot(true);
			SetNextJump();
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

			if(m_fTime >= m_fNextJump && m_fTime >= m_fNextAttack)
			{
				if(!StartJump())
					SetAnim(MA_RUN, true);
			}
			else if(CanHitEnemy())
				Unknown54();
			else if(CanShootEnemy() == true)
				Unknown53();
			else if(m_fTime >= m_fNextAttack)
			{
				m_bAttacking = false;
				SetAnim(MA_RUN, true);
			}
		}
		else
		{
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
			if(VEC_DISTSQR(vPos, m_vPos) < 262144.0f && CanSeePoint(vPos, m_hEnemy) != -1.0f)
			{
				SetNextShot(true);
				m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
			}
		}
		if(m_Stuck.m_bStuck == true)
			m_Goal.Clear();
			SetAnim(MA_RUN, true);
	}

	if(m_fTime >= m_fNextAttack)
	{
		m_bFaceGoal = true;
		m_bShooting = false;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::UpdateMovement_Aggressive   [0x1007b190]
// ----------------------------------------------------------------------- //

void CBladeMaster::UpdateMovement_Aggressive()
{
	if(m_fTime < m_fJumpEnd)
		return;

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


void CBladeMaster::UpdateAI_Dead()		// 0x1007b540
{
	if(!m_bDeadDone)
		IsAnimDone(m_hObject);
	CBaseMonster::UpdateAI_Dead();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::FindJumps   [0x1007b570]
//	PURPOSE:	Finds the jump points near a position, at the same height.
// ----------------------------------------------------------------------- //

void CBladeMaster::FindJumps(DVector *pPos, float fRadius, JumpList *pList)
{
	if(!pList)
		return;

	pList->Clear();
	ObjectList *pObjects = g_pServerDE->FindObjectsTouchingSphere(pPos, fRadius);
	if(!pObjects)
		return;

	if(!pObjects->m_pFirstLink)
		g_pServerDE->RelinquishList(pObjects);

	for(ObjectLink *pLink=pObjects->m_pFirstLink; pLink; pLink=pLink->m_pNext)
	{
		CBaseClass *pObject = CBaseClass::Get(pLink->m_hObject);
		if(!pObject)
			continue;
		CJumpStart *pJump = CJumpStart::Get(pLink->m_hObject);
		if(!pJump)
			continue;

		DVector vPos, vTarget;
		g_pServerDE->GetObjectPos(pJump->m_hObject, &vPos);
		VEC_COPY(vTarget, pJump->m_vTarget);
		if(vTarget.x == m_vJumpTarget.x && m_vJumpTarget.y == vTarget.y && m_vJumpTarget.z == vTarget.z &&
			m_fTime < m_fSameJumpTime)
			continue;

		float fHeight = vPos.y - pPos->y;
		if(fHeight < 32.0f && fHeight > -32.0f)
			pList->Add(pObject);
	}

	g_pServerDE->RelinquishList(pObjects);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CBladeMaster::StartJump   [0x1007b7d0]
//	PURPOSE:	Jumps to the target of a jump point.
// ----------------------------------------------------------------------- //

bool CBladeMaster::StartJump()
{
	SetNextJump();
	if(!m_bOnGround)
		return false;

	JumpList list(8);
	DVector vPos;
	VEC_COPY(vPos, m_vPos);
	vPos.y = m_vMin.y + m_vPos.y + 1.0f;
	FindJumps(&vPos, 384.0f, &list);
	if(!list.m_pHead || !list.m_pTail)
	{
		list.Clear();
		return false;
	}

	CJumpStart *pJump;
	for(JumpNode *pNode=list.m_pHead; pNode; pNode=pNode->m_pNext)
	{
		pJump = (CJumpStart*)pNode->m_pObject;
		if(pJump->IsInside(&m_vPos) == true)
			break;
	}
	if(!pNode)
	{
		list.Clear();
		return false;
	}

	DVector vTarget, vLine;
	VEC_COPY(vTarget, pJump->m_vTarget);
	vLine.x = vTarget.x - vPos.x;
	vLine.y = 0.0f;
	vLine.z = vTarget.z - vPos.z;
	float fDist = VEC_MAG(vLine);
	if(fDist < 32.0f)
		return false;

	float fSpeed = fDist * 1.25f;
	float fTime = fDist / fSpeed;
	float fUp = ((vTarget.y - vPos.y) - fTime * fTime * JUMP_GRAVITY) / fTime;

	if(VEC_DOT(vLine, m_vForward) < 0.0)
	{
		SetAnim("Backflip", false);
		m_bBackflip = true;
	}
	else
	{
		SetAnim(MA_JUMP, false);
		m_bBackflip = false;
	}

	fDist = 1.0f / fDist * fSpeed;
	vLine.x *= fDist;
	vLine.y = fUp;
	vLine.z *= fDist;
	m_Stuck.SetVelReset(m_hObject, &vLine, &m_vPos, &m_vForward, m_fTime);
	m_bOnGround = false;
	m_fJumpEnd = fTime + m_fTime;
	m_fLandAnimTime = m_fJumpEnd - 0.2f;
	m_fSameJumpTime = RandomSpread(12.5f, 0.4f, 1.2f) + m_fTime;
	VEC_COPY(m_vJumpTarget, vTarget);
	if(RandomInt(0, 100) < pJump->m_nDoubleJumpChance)
		m_bDoubleJump = true;
	else
		m_bDoubleJump = false;

	m_Unknown2c4 = m_nState;
	m_nState = MSTATE_SPECIAL;
	return true;
}


void CBladeMaster::SetNextJump()		// 0x1007bd60
{
	m_fNextJump = Random(2.0f, 3.0f) + m_fTime;
}


void CBladeMaster::SetDifficulty(int nDifficulty)		// 0x1007bd80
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
//	ROUTINE:	CBladeMaster::UpdateSpecial   [0x1007be30]
//	PURPOSE:	The time in the air, and a short time after it.
// ----------------------------------------------------------------------- //

void CBladeMaster::UpdateSpecial()
{
	DVector vPos, vLine;

	if(m_bLanded == true)
	{
		if(m_fTime < m_fLandEnd)
			return;

		m_bLanded = false;
		m_fLandEnd = 0.0f;
		if(m_bDoubleJump == true)
		{
			VEC_COPY(vPos, m_vPos);
			vPos.y += m_vMin.y;
			if(VEC_DISTSQR(vPos, m_vJumpTarget) < 3600.0f)
			{
				m_bDoubleJump = false;
				m_fNextJump = 0.0f;
			}
		}
		m_nState = m_Unknown2c4;
		return;
	}

	VEC_COPY(vPos, m_vPos);
	vPos.y = m_vJumpTarget.y;
	VEC_SUB(vLine, m_vJumpTarget, vPos);
	float fDist = VEC_MAG(vLine);

	if(m_Goal.m_bSet == true && m_bFaceGoal == true)
	{
		if(fDist > 48.0f)
		{
			if(m_bBackflip)
			{
				fDist = -(1.0f / fDist);
				VEC_MULSCALAR(vLine, vLine, fDist);
				TurnToDir(vLine);
			}
			else
				TurnToPoint(m_vJumpTarget);
		}
		else
		{
			if(m_Goal.m_Object)
				g_pServerDE->GetObjectPos(m_Goal.m_Object, &m_Goal.m_vPos);
			if(m_Goal.m_nType != MOVEGOAL_TEMP)
				TurnToPoint(m_Goal.m_vPos);
		}
	}

	if(m_fTime >= m_fLandAnimTime && m_nState != MSTATE_DEAD && fDist < 80.0f)
	{
		if(m_bBackflip == true)
			SetAnim("FlipLand", false);
		else
			SetAnim(MA_LAND, false);
	}

	if(m_fTime >= m_fJumpEnd)
	{
		DVector vVel;
		g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
		vVel.x = 0.0f;
		vVel.z = 0.0f;
		m_Stuck.SetVelReset(m_hObject, &vVel, &m_vPos, &m_vForward, m_fTime);
		m_bLanded = true;
		m_fLandEnd = m_fTime + 0.25f;
	}
}


void CBladeMaster::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x1007c160
{
	CBaseMonster::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fAttackRange);
	SaveFloat(hWrite, m_fNextShot);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAttacking);
	g_pServerDE->WriteToMessageByte(hWrite, m_bShooting);
	SaveFloat(hWrite, m_fNextJump);
	SaveFloat(hWrite, m_fJumpEnd);
	SaveFloat(hWrite, m_Unknown2f0);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vJumpTarget);
	SaveFloat(hWrite, m_fSameJumpTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDoubleJump);
	SaveFloat(hWrite, m_fLandAnimTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bBackflip);
	g_pServerDE->WriteToMessageByte(hWrite, m_bLanded);
	SaveFloat(hWrite, m_fLandEnd);
}


void CBladeMaster::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x1007c2a0
{
	CBaseMonster::LoadObject(hRead, dwParam);
	m_fAttackRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextShot = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAttacking = g_pServerDE->ReadFromMessageByte(hRead);
	m_bShooting = g_pServerDE->ReadFromMessageByte(hRead);
	m_fNextJump = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fJumpEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown2f0 = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vJumpTarget);
	m_fSameJumpTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bDoubleJump = g_pServerDE->ReadFromMessageByte(hRead);
	m_fLandAnimTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bBackflip = g_pServerDE->ReadFromMessageByte(hRead);
	m_bLanded = g_pServerDE->ReadFromMessageByte(hRead);
	m_fLandEnd = g_pServerDE->ReadFromMessageFloat(hRead);
}


bool CBladeMaster::CanShootEnemy()		// 0x10081d90
{
	if(m_fTime >= m_fNextShot && m_hEnemy && m_fTime >= m_fNextAttack)
		return CanShoot(m_hEnemy);
	return false;
}
