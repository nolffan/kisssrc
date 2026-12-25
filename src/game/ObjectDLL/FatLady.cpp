// FatLady.cpp -- CFatLady, who throws gubs (CFatGub).
//
// object.lto 0x10080090 to 0x100832b0.

#include "BossCommon.h"
#include "FatGub.h"
#include "FatLady.h"
#include "MonsterData.h"
#include "ObjectMessage.h"
#include "../Shared/MsgIds.h"

#define MODEL_FATLADY		"models/creatures/FatLady.abc"
#define SKIN_FATLADY		"skins/creatures/FatLady.dtx"

static float	s_fMeleeDamage = 12.0f;					// 0x10135d80
static float	s_fRangedDamage = 5.0f;					// 0x10135d84
static float	s_fMinFireTime = 2.0f;					// 0x10135d88
static float	s_fMaxFireTime = 5.0f;					// 0x10135d8c
float			g_fGubCloudDamage = 15.0f;				// 0x10135d90
float			g_fGubWait = 0.25f;						// 0x10135d94

// Takes a gub out of the hand. (This is a part of CFatGub::Detach.)
#define DETACH_GUB(pGub) \
	if(pGub->m_hAttachment) \
	{ \
		g_pServerDE->RemoveAttachment(pGub->m_hAttachment); \
		pGub->m_hAttachment = 0; \
		if(pGub->m_NodeName[0] && pGub->m_hOwner) \
		{ \
			DVector vPos; \
			DRotation rRot; \
			g_pServerDE->GetModelNodeTransform(pGub->m_hOwner, pGub->m_NodeName, &vPos, &rRot); \
			g_pServerDE->SetObjectPos(pGub->m_hObject, &vPos); \
			pGub->m_NodeName[0] = 0; \
		} \
	}

static char	*s_GibModels[] =						// 0x10135d98
{
	"models/gibs/FatLady_Head.abc",
	"models/gibs/FatLady_Hand.abc",
	"models/gibs/FatLady_Arm.abc"
};

static char	*s_GibSkins[] =						// 0x10135da4
{
	"skins/creatures/Fat_Gibs.dtx",
	"skins/creatures/Fat_Gibs.dtx",
	"skins/creatures/Fat_Gibs.dtx"
};

static char	*s_SightSounds[] =						// 0x10135db0
{
	"sounds/monsters/FatLady/fatsight1.wav",
	"sounds/monsters/FatLady/fatsight2.wav",
	"sounds/monsters/FatLady/fatsight3.wav"
};

static char	*s_DeathSounds[] =						// 0x10135dbc
{
	"sounds/monsters/FatLady/fatdeath2.wav",
	"sounds/monsters/FatLady/fatdeath3.wav",
	"sounds/monsters/FatLady/fatdeath4.wav"
};

static char	*s_AmbientSounds[] =						// 0x10135dc8
{
	"sounds/monsters/FatLady/fatambient1.wav",
	"sounds/monsters/FatLady/fatambient2.wav",
	"sounds/monsters/FatLady/fatambient3.wav"
};

static char	*s_PainSounds[] =						// 0x10135dd4
{
	"sounds/monsters/FatLady/fatpain1.wav",
	"sounds/monsters/FatLady/fatpain2.wav",
	"sounds/monsters/FatLady/fatpain3.wav",
	"sounds/monsters/FatLady/fatpain4.wav"
};

static char	*s_pAttackSound = "sounds/monsters/fatlady/fatattack1.wav";	// 0x10135de4


BEGIN_CLASS(CFatLady)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 48.0f, 46.0f, 48.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(CFatLady, CBaseMonster, NULL, NULL, 0)

extern char	g_GubModel[];						// 0x10135d2c

static char	*s_Models[] =						// 0x10135de8
{
	g_GubModel,
	s_GibModels[0],
	s_GibModels[1],
	s_GibModels[2]
};

static char	*s_Skins[] =						// 0x10135df8
{
	"skins/creatures/FatGub.dtx",
	s_GibSkins[0],
	s_GibSkins[1],
	s_GibSkins[2]
};

static char	*s_Sprites[] =						// 0x10135e08
{
	"sprites/effects/GubCloud.spr",
	"sprites/effects/GubDroplet1.spr",
	"sprites/effects/GubDroplet2.spr",
	"sprites/effects/GubSplat1.spr",
	"sprites/effects/GubSplat2.spr"
};

static char	*s_GubSounds[] =						// 0x10135e1c
{
	"sounds/monsters/gasbag/gasbagacidhit1.wav",
	"sounds/monsters/gasbag/gasbagacidhit2.wav",
	"sounds/monsters/gasbag/gasbagacidhit3.wav"
};

static DamageBar	s_DamageBar(1, 300.0f, "FatLady", 4.0f);		// 0x10157948

IMPLEMENT_FROMHANDLE(CFatLady)			// 0x100801b0

static MonsterData	s_Data;							// 0x101577c0


void LoadFatLadyData()
{
	s_Data.m_MaxHealth.Load("FatLady", "MaxHealth", 300.0f);
	s_Data.m_DamageToGib.Load("FatLady", "DamageToGib", 40.0f);
	s_Data.m_SightRange.Load("FatLady", "SightRange", 2048.0f);
	s_Data.m_InfraVision.Load("FatLady", "InfraVision", 1.0f);
	s_Data.m_FieldOfView.Load("FatLady", "FieldOfView", 0.0f);
	s_Data.m_YawRate.Load("FatLady", "YawRate", MATH_CIRCLE);
	s_Data.m_InnerZone.Load("FatLady", "InnerZone", 128.0f);
	s_Data.m_MiddleZone.Load("FatLady", "MiddleZone", 1024.0f);
	s_Data.m_OuterZone.Load("FatLady", "OuterZone", 2048.0f);
	s_Data.m_RunSpeed.Load("FatLady", "RunSpeed", 120.0f);
	s_Data.m_WalkSpeed.Load("FatLady", "WalkSpeed", 120.0f);
	s_Data.m_AirResistance.Load("FatLady", "AirResistance", 1.0f);
	s_Data.m_WaterResistance.Load("FatLady", "WaterResistance", 0.5f);
	s_Data.m_EarthResistance.Load("FatLady", "EarthResistance", 1.0f);
	s_Data.m_FireResistance.Load("FatLady", "FireResistance", 1.0f);
	s_Data.m_PainChance.Load("FatLady", "PainChance", 90.0f);
	s_Data.m_MinPainTime.Load("FatLady", "MinPainTime", 2.0f);
	s_Data.m_DropItemType.Load("FatLady", "DropItemType", 17.0f);
	s_Data.m_DropItemChance.Load("FatLady", "DropItemChance", 1.0f);
	s_Data.m_DropItemCount.Load("FatLady", "DropItemCount", 10.0f);
	s_Data.m_MeleeDamage.Load("FatLady", "MeleeDamage", 12.0f);
	s_Data.m_RangedDamage.Load("FatLady", "RangedDamage", 5.0f);
	s_Data.m_MinFireTime.Load("FatLady", "MinFireTime", 1.0f);
	s_Data.m_MaxFireTime.Load("FatLady", "MaxFireTime", 3.0f);
	s_Data.m_PointValue.Load("FatLady", "PointValue", 1000.0f);
	s_Data.m_GubWait.Load("FatLady", "GubWait", 0.25f);
	s_Data.m_GibHealth.Load("FatLady", "GibHealth", 100.0f);

	s_fMeleeDamage = s_Data.m_MeleeDamage;
	s_fRangedDamage = s_Data.m_RangedDamage;
	s_fMinFireTime = s_Data.m_MinFireTime;
	s_fMaxFireTime = s_Data.m_MaxFireTime;
	g_fGubWait = s_Data.m_GubWait;
	g_fGubCloudDamage = s_Data.m_RangedDamage;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatLady::CFatLady   [0x10080820]
// ----------------------------------------------------------------------- //

CFatLady::CFatLady(DBYTE nType) : CBaseMonster(nType)
{
	m_nState = MSTATE_AGGRESSIVE;
	SET_MONSTERDATA(s_Data)
	m_vTurnRate.x = MATH_PI;
	m_vTurnRate.z = MATH_PI;
	m_fNextAttack = 0.0f;
	m_fAttackRange = 128.0f;
	m_fNextShot = 0.0f;
	m_vTurnRate.y = MATH_CIRCLE;
	m_dwFlags = AIF_ACCELERATE;
	m_dwType = 0x20;
	m_bAttacking = false;
}


CFatLady::~CFatLady()
{
	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}
	RemoveGub();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatLady::InitAnims   [0x10080ad0]
// ----------------------------------------------------------------------- //

void CFatLady::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_FATLADY);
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
	m_pAnims->Set(MA_DEATH, "DeathA");
	m_pAnims->Set(MA_DEATH2, "DeathA");
	m_pAnims->Set(MA_DEATH3, "DeathA");
	m_pAnims->Set(MA_PAIN, "Pain");
	m_pAnims->Set(MA_PAIN2, "Pain");
	m_pAnims->Set(MA_JUMP, "Jump");
	m_pAnims->Set(MA_FALL, "Fall");
	m_pAnims->Set(MA_LAND, "Land");
	m_pAnims->Init(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatLady::PreCreate   [0x10080e30]
// ----------------------------------------------------------------------- //

void CFatLady::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseMonster::PreCreate(pCreate, nType);

	m_pGibInfo = g_ModelMgr.AddKnown(15);

	if(nType != 3)
	{
		pCreate->SetFilename(MODEL_FATLADY);
		pCreate->SetSkinName(SKIN_FATLADY);
	}

	CACHE_SOUNDS(s_SightSounds)
	CACHE_SOUNDS(s_DeathSounds)
	CACHE_SOUNDS(s_AmbientSounds)
	CACHE_SOUNDS(s_PainSounds)
	g_CacheList.Add(FT_SOUND, s_pAttackSound);
	CACHE_MODELS(s_Models)
	CACHE_SPRITES(s_Sprites)
	CACHE_SKINS(s_Skins)
	CACHE_SOUNDS(s_GubSounds)
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatLady::ModelStringKey   [0x10081000]
// ----------------------------------------------------------------------- //

void CFatLady::ModelStringKey(void *pData)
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
			ThrowGub();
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
				sound.Play3D("sounds/monsters/FatLady/ballstep1.wav", &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
			else
				sound.Play3D("sounds/monsters/FatLady/ballstep3.wav", &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
		}
		else if(stricmp(pKey, "step_right") == 0)
		{
			SoundInfo sound;
			if(RandomInt(0, 99) < 50)
				sound.Play3D("sounds/monsters/FatLady/ballstep2.wav", &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
			else
				sound.Play3D("sounds/monsters/FatLady/ballstep4.wav", &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
		}
		else if(stricmp(pKey, "create_gub") == 0)
			CreateGub();
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatLady::InitialUpdate   [0x100812a0]
// ----------------------------------------------------------------------- //

void CFatLady::InitialUpdate(int nType)
{
	CBaseMonster::InitialUpdate(nType);
	s_DamageBar.m_fMax = s_Data.m_MaxHealth;

	if(nType != 3)
	{
		g_pPhysicsLT->SetObjectMass(m_hObject, 100.0f);
		SetAnim(MA_AMBIENT, true);
		g_pServerDE->SetModelNodeHideStatus(m_hObject, "NODE_Normals", true);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatLady::Unknown20   [0x10081300]
//	PURPOSE:	Damage.
// ----------------------------------------------------------------------- //

void CFatLady::Unknown20(DamageInfo *pDamage)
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
		float fPush = pDamage->m_fDamage * 5.0f;
		VEC_MULSCALAR(vPush, vPush, fPush);
		g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
		VEC_ADD(vVel, vVel, vPush);
		g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
	}
}


void CFatLady::SetAnim(int nAnim, bool bLoop)		// 0x10081500
{
	// If a throw stops, the gub goes away.
	HMODELANIM hAnim = g_pServerDE->GetModelAnimation(m_hObject);
	if(hAnim == g_pServerDE->GetAnimIndex(m_hObject, "AttackA"))
		RemoveGub();
	CBaseMonster::SetAnim(nAnim, bLoop);
}


void CFatLady::Unknown45()		// 0x10081550
{
	SoundInfo sound;
	if(!m_Unknown2bc)
	{
		m_Unknown2bc = true;
		char *pName = s_SightSounds[RandomInt(0, 2)];
		sound.Play3D(pName, &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


void CFatLady::Unknown47()		// 0x100815b0
{
	PlayRandomSound3D(s_DeathSounds, 0, 2, &m_vPos, SOUNDRADIUS_LARGE);
}


void CFatLady::PlayPainSound()		// 0x10081600
{
	PlayRandomSound3D(s_PainSounds, 0, 3, &m_vPos, SOUNDRADIUS_LARGE);
}


void CFatLady::PlayAmbientSound()		// 0x10081650
{
	PlayRandomSound3D(s_AmbientSounds, 0, 2, &m_vPos, SOUNDRADIUS_MEDIUM);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatLady::MeleeAttack   [0x100816a0]
// ----------------------------------------------------------------------- //

void CFatLady::MeleeAttack()
{
	TraceInfo trace;
	trace.TraceDir(m_vPos, m_vForward, m_fAttackRange, INTERSECT_OBJECTS | IGNORE_NONSOLID | INTERSECT_HPOLY,
		FilterObject, m_hObject, 0x4043);

	if(trace.m_hObject)
	{
		DamageInfo damage(s_fMeleeDamage, m_vForward, trace.m_vPoint, 0, m_hObject, 1, 0);
		DamageObject(trace.m_hObject, &damage);
		PlayHitSound();
	}
	SetNextShot();
}


bool CFatLady::CanHitEnemy()		// 0x100819e0
{
	if(m_fTime >= m_fNextAttack && m_hEnemy)
		return CanHit(m_hEnemy);
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatLady::CreateGub   [0x10081a10]
//	PURPOSE:	Puts a gub into the left hand.
// ----------------------------------------------------------------------- //

void CFatLady::CreateGub()
{
	if(m_hGub)
		RemoveGub();

	ObjectCreate create;
	CFatGub *pGub = CFatGub::Create(&create);
	if(pGub)
	{
		m_hGub.Set(pGub->m_hObject);
		pGub->m_hOwner.Set(m_hObject);
		SetFlags(pGub->m_hObject, GetFlags(pGub->m_hObject) & ~FLAG_TOUCH_NOTIFY);
		if(pGub->Attach(pGub->m_hOwner, "#lhand"))
		{
			g_pServerDE->RemoveObject(m_hGub);
			m_hGub.Clear();
		}
	}
}


void CFatLady::RemoveGub()		// 0x10081ba0
{
	if(m_hGub)
	{
		g_pServerDE->RemoveObject(m_hGub);
		m_hGub.Clear();
	}
}


void CFatLady::Unknown53()		// 0x10081be0
{
	m_fNextAttack = m_fTime + 1.633f;
	SetAnim(MA_ATTACK, true);
	SetNextShot();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatLady::ThrowGub   [0x10081c10]
// ----------------------------------------------------------------------- //

void CFatLady::ThrowGub()
{
	SetNextShot();
	if(m_hGub && m_hEnemy)
	{
		CFatGub *pGub = CFatGub::FromHandle(m_hGub.m_hObject);
		if(pGub)
		{
			DETACH_GUB(pGub)
			pGub->m_fDamage = s_fRangedDamage;
			SetFlags(pGub->m_hObject, GetFlags(pGub->m_hObject) | FLAG_TOUCH_NOTIFY);
			pGub->m_hOwner.Set(m_hObject);
			pGub->m_hTarget.Set(m_hEnemy);
			pGub->Jump();
			m_hGub.Clear();
		}
	}
}


void CFatLady::SetNextShot()		// 0x10081d60
{
	m_fNextShot = Random(s_fMinFireTime, s_fMaxFireTime) + m_fTime;
}


bool CFatLady::CanShootEnemy()		// 0x10081d90
{
	if(m_fTime >= m_fNextShot && m_hEnemy && m_fTime >= m_fNextAttack)
		return CanShoot(m_hEnemy);
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatLady::UpdateAI_Aggressive   [0x10081dd0]
// ----------------------------------------------------------------------- //

void CFatLady::UpdateAI_Aggressive()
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
				Unknown53();
				return;
			}
			if(m_fTime < m_fNextAttack)
				return;

			m_bAttacking = false;
		}
		else
		{
			UpdateAmbientSound();
			if(m_Goal.m_nType != MOVEGOAL_NONE)
			{
				m_Goal.Clear();
				SetAnim(MA_AMBIENT, true);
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
				SetNextShot();
				m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
			}
		}
		if(m_Stuck.m_bStuck == true)
			m_Goal.Clear();
	}
	SetAnim(MA_RUN, true);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatLady::UpdateMovement_Aggressive   [0x100825a0]
// ----------------------------------------------------------------------- //

void CFatLady::UpdateMovement_Aggressive()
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


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatLady::UpdateAI_Dead   [0x10082930]
// ----------------------------------------------------------------------- //

void CFatLady::UpdateAI_Dead()
{
	if(!m_bDeadDone && IsAnimDone(m_hObject) == true)
	{
		SetFlags(m_hObject, GetFlags(m_hObject) & ~0xd0080);
		m_bDeadDone = true;

		ObjectMessage msg(this);
		msg.WriteObject(m_hObject);
		msg.WriteByte(11);
		msg.SendToAll(MID_SFX);
		SetUserFlags2(m_hObject, GetUserFlags2(m_hObject) & ~0x40000000);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CFatLady::Gib   [0x10082a30]
//	PURPOSE:	Throws parts of the body, and 6 to 12 gubs.
// ----------------------------------------------------------------------- //

void CFatLady::Gib(DamageInfo *pDamage)
{
	CBaseMonster::Gib(pDamage);

	DVector vVel, vPos, vMin, vMax, vStart, vDir;
	g_pServerDE->GetVelocity(m_hObject, &vVel);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax);
	float fSize = vMax.x - vMin.x;
	VEC_ADD(vStart, vPos, vMin);

	int nGubs = RandomInt(6, 12);
	for(int i=0; i < nGubs; i++)
	{
		ObjectCreate create;
		CFatGub *pGub = CFatGub::Create(&create);
		if(!pGub)
			continue;

		pGub->m_hOwner.Clear();
		DVector vGubPos;
		float fMax = fSize - 0.1f;
		VEC_COPY(vGubPos, vStart);
		vGubPos.x += Random(0.1f, fMax);
		vGubPos.y += Random(0.1f, fMax);
		vGubPos.z += Random(0.1f, fMax);
		vDir.x = Random(0.0f, 2.0f) - 1.0f;
		vDir.y = Random(0.0f, 2.0f) - 1.0f;
		if(vDir.y < 0.0f)
			vDir.y = -vDir.y;
		vDir.z = Random(0.0f, 2.0f) - 1.0f;
		VEC_NORM(vDir);
		vDir.x *= Random(50.0f, 500.0f);
		vDir.y *= Random(50.0f, 500.0f);
		vDir.z *= Random(50.0f, 500.0f);
		VEC_ADD(vDir, vVel, vDir);
		g_pServerDE->SetObjectPos(pGub->m_hObject, &vGubPos);
		g_pServerDE->Physics()->SetVelocity(pGub->m_hObject, &vDir);
		pGub->m_fEndTime = Random(1.0f, 3.0f) + g_pServerDE->GetTime();
	}

	if(g_GibDetail.m_nGibs)
	{
		DVector vGibVel;
		Rotation rRot;
		GET_GIBVEL(vGibVel, vVel)
		SpawnGib(s_GibModels[0], s_GibSkins[0], m_hObject, &vPos, &vGibVel, &rRot, 1.0f, 1, 3.0f, 1, true);
		GET_GIBVEL(vGibVel, vVel)
		SpawnGib(s_GibModels[1], s_GibSkins[1], m_hObject, &vPos, &vGibVel, &rRot, 1.0f, 1, 3.0f, 1, true);
		GET_GIBVEL(vGibVel, vVel)
		SpawnGib(s_GibModels[2], s_GibSkins[2], m_hObject, &vPos, &vGibVel, &rRot, 1.0f, 1, 3.0f, 1, true);
	}
}


void CFatLady::SetDifficulty(int nDifficulty)		// 0x10082ff0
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


void CFatLady::StartPain(DamageInfo *pDamage)		// 0x100830a0
{
	if(g_pServerDE->GetTime() >= m_fNextAttack)
		CBaseMonster::StartPain(pDamage);
}


void CFatLady::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x100830d0
{
	CBaseMonster::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fAttackRange);
	SaveFloat(hWrite, m_fNextShot);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAttacking);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hGub);
}


void CFatLady::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x10083140
{
	CBaseMonster::LoadObject(hRead, dwParam);
	m_fAttackRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextShot = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAttacking = g_pServerDE->ReadFromMessageByte(hRead);
	LoadRef(hRead, &m_hGub);
}


void CFatLady::TouchNotify(ObjectRef hObject, float fForce)		// 0x100691d0
{
	if(m_fTime >= m_fNextAttack && m_bAttacking != 1)
		CBaseMonster::TouchNotify(hObject, fForce);
}


void CFatLady::Unknown54()		// 0x100b01b0
{
	m_fNextAttack = m_fTime + 0.967f;
	SetAnim(MA_ATTACK3, true);
	m_bAttacking = true;
}
