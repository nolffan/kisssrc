// ArachniClown.cpp -- CArachniClown, who attacks with lightning from the hands.
//
// object.lto 0x10063f20 to 0x10066d80.

#include "ArachniClown.h"
#include "BossCommon.h"
#include "CharMgr.h"
#include "MonsterData.h"
#include "PlayerObj.h"

#define MODEL_ARACHNICLOWN	"models/creatures/arachniclown.abc"
#define SKIN_ARACHNICLOWN	"skins/creatures/arachniclown.dtx"
#define SPR_WHITEFLARE		"sprites/flares/whiteflare.spr"

#define BEAM_LENGTH			2048.0f

BEGIN_CLASS(CArachniClown)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 48.0f, 52.0f, 48.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(CArachniClown, CBaseMonster, NULL, NULL, 0)

static char	*s_SightSounds[] =						// 0x101341f0
{
	"sounds/monsters/aclown/aclownsight1.wav"
};

static char	*s_DeathSounds[] =						// 0x101341f4
{
	"sounds/monsters/aclown/aclowndeath.wav"
};

static char	*s_AmbientSounds[] =						// 0x101341f8
{
	"sounds/monsters/aclown/aclownambient1.wav",
	"sounds/monsters/aclown/aclownambient2.wav"
};

static char	*s_PainSounds[] =						// 0x10134200
{
	"sounds/monsters/aclown/aclownpain1.wav",
	"sounds/monsters/aclown/aclownpain2.wav",
	"sounds/monsters/aclown/aclownpain3.wav"
};

static char	*s_AttackSounds[] =						// 0x1013420c
{
	"sounds/monsters/aclown/attack1.wav",
	"sounds/monsters/aclown/attack2.wav"
};

static char	*s_StepSounds[] =						// 0x10134214
{
	"sounds/monsters/aclown/aclownstep1.wav",
	"sounds/monsters/aclown/aclownstep2.wav",
	"sounds/monsters/aclown/aclownstep3.wav",
	"sounds/monsters/aclown/aclownstep4.wav",
	"sounds/monsters/aclown/aclownstep5.wav"
};

static char	*s_Models[] =						// 0x10134228
{
	"nothing"
};

static char	*s_Skins[] =						// 0x1013422c
{
	"nothing"
};

static float	s_fMeleeDamage;							// 0x10156c00
static float	s_fRangedDamage;						// 0x10156c04
static float	s_fMinFireTime;							// 0x10156c08
static float	s_fMaxFireTime;							// 0x10156c0c

static DamageBar	s_DamageBar(1, 250.0f, "ArachniClown", 4.0f);	// 0x10156b80

static MonsterData	s_Data;								// 0x101569f8


void LoadArachniClownData()
{
	s_Data.m_MaxHealth.Load("ArachniClown", "MaxHealth", 250.0f);
	s_Data.m_DamageToGib.Load("ArachniClown", "DamageToGib", 40.0f);
	s_Data.m_SightRange.Load("ArachniClown", "SightRange", 2048.0f);
	s_Data.m_InfraVision.Load("ArachniClown", "InfraVision", 1.0f);
	s_Data.m_FieldOfView.Load("ArachniClown", "FieldOfView", 0.0f);
	s_Data.m_YawRate.Load("ArachniClown", "YawRate", MATH_CIRCLE);
	s_Data.m_InnerZone.Load("ArachniClown", "InnerZone", 128.0f);
	s_Data.m_MiddleZone.Load("ArachniClown", "MiddleZone", 1024.0f);
	s_Data.m_OuterZone.Load("ArachniClown", "OuterZone", 2048.0f);
	s_Data.m_RunSpeed.Load("ArachniClown", "RunSpeed", 120.0f);
	s_Data.m_WalkSpeed.Load("ArachniClown", "WalkSpeed", 120.0f);
	s_Data.m_AirResistance.Load("ArachniClown", "AirResistance", 0.5f);
	s_Data.m_WaterResistance.Load("ArachniClown", "WaterResistance", 1.0f);
	s_Data.m_EarthResistance.Load("ArachniClown", "EarthResistance", 1.25f);
	s_Data.m_FireResistance.Load("ArachniClown", "FireResistance", 1.0f);
	s_Data.m_PainChance.Load("ArachniClown", "PainChance", 90.0f);
	s_Data.m_MinPainTime.Load("ArachniClown", "MinPainTime", 2.0f);
	s_Data.m_DropItemType.Load("ArachniClown", "DropItemType", 17.0f);
	s_Data.m_DropItemChance.Load("ArachniClown", "DropItemChance", 1.0f);
	s_Data.m_DropItemCount.Load("ArachniClown", "DropItemCount", 10.0f);
	s_Data.m_MeleeDamage.Load("ArachniClown", "MeleeDamage", 12.0f);
	s_Data.m_RangedDamage.Load("ArachniClown", "RangedDamage", 5.0f);
	s_Data.m_MinFireTime.Load("ArachniClown", "MinFireTime", 1.0f);
	s_Data.m_MaxFireTime.Load("ArachniClown", "MaxFireTime", 3.0f);
	s_Data.m_PointValue.Load("ArachniClown", "PointValue", 750.0f);
	s_Data.m_GibHealth.Load("ArachniClown", "GibHealth", 300.0f);

	s_fMeleeDamage = s_Data.m_MeleeDamage;
	s_fRangedDamage = s_Data.m_RangedDamage;
	s_fMinFireTime = s_Data.m_MinFireTime;
	s_fMaxFireTime = s_Data.m_MaxFireTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::CArachniClown   [0x10064580]
// ----------------------------------------------------------------------- //

CArachniClown::CArachniClown(DBYTE nType) : CBaseMonster(nType)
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
	m_dwType = 0x40;
}


CArachniClown::~CArachniClown()
{
	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::InitAnims   [0x10064810]
// ----------------------------------------------------------------------- //

void CArachniClown::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_ARACHNICLOWN);
	if(pAnims)
	{
		m_pAnims = pAnims;
		return;
	}

	m_pAnims = new MonsterAnims;
	m_pAnims->Set(MA_RUN, "Walk");
	m_pAnims->Set(MA_WALK, "Walk");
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
	m_pAnims->Set(MA_JUMP, "Walk");
	m_pAnims->Set(MA_FALL, "Walk");
	m_pAnims->Set(MA_LAND, "Walk");
	m_pAnims->Init(m_hObject);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::PreCreate   [0x10064b70]
// ----------------------------------------------------------------------- //

void CArachniClown::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseMonster::PreCreate(pCreate, nType);
	m_pGibInfo = g_ModelMgr.AddKnown(6);

	if(nType != 3)
	{
		pCreate->SetFilename(MODEL_ARACHNICLOWN);
		pCreate->SetSkinName(SKIN_ARACHNICLOWN);
	}

	CACHE_SOUNDS(s_SightSounds)
	CACHE_SOUNDS(s_DeathSounds)
	CACHE_SOUNDS(s_AmbientSounds)
	CACHE_SOUNDS(s_PainSounds)
	CACHE_SOUNDS(s_AttackSounds)
	CACHE_SOUNDS(s_StepSounds)
	CACHE_MODELS(s_Models)
	CACHE_SKINS(s_Skins)
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::ModelStringKey   [0x10064cf0]
// ----------------------------------------------------------------------- //

void CArachniClown::ModelStringKey(void *pData)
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
			ShootLeft(true, true, s_fRangedDamage);
		else if(stricmp(pKey, "shoot_right") == 0)
			ShootRight(true, true, s_fRangedDamage);
		else if(stricmp(pKey, "slap_right") == 0)
			StartRightBeam();
		else if(stricmp(pKey, "shoot") == 0)
			StartBothBeams();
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
		else if(stricmp(pKey, "end_attack") == 0)
		{
			EndMelee();
			EndShot();
		}
	}
}


void CArachniClown::InitialUpdate(int nType)		// 0x10064f20
{
	CBaseMonster::InitialUpdate(nType);
	s_DamageBar.m_fMax = s_Data.m_MaxHealth;
	if(nType != 3)
		g_pPhysicsLT->SetObjectMass(m_hObject, 100.0f);
}


void CArachniClown::Unknown45()		// 0x10064f60
{
	SoundInfo sound;
	if(!m_Unknown2bc)
	{
		m_Unknown2bc = true;
		char *pName = s_SightSounds[RandomInt(0, 0)];
		sound.Play3D(pName, &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
}


void CArachniClown::Unknown47()		// 0x10064fc0
{
	PlayRandomSound3D(s_DeathSounds, 0, 0, &m_vPos, SOUNDRADIUS_LARGE);
}


void CArachniClown::PlayPainSound()		// 0x10065010
{
	PlayRandomSound3D(s_PainSounds, 0, 2, &m_vPos, SOUNDRADIUS_LARGE);
}


void CArachniClown::PlayAmbientSound()		// 0x10065060
{
	PlayRandomSound3D(s_AmbientSounds, 0, 1, &m_vPos, SOUNDRADIUS_MEDIUM);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::Gib   [0x100650b0]
// ----------------------------------------------------------------------- //

void CArachniClown::Gib(DamageInfo *pDamage)
{
	DVector vPos, vMin, vMax;
	AddKillScore(pDamage->m_hAttacker, m_nScore);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax);
	AddGibEffect(&vPos, &vMin, &vMax, 1.0f);
	g_DeadList.Remove(m_hObject);
	g_pServerDE->RemoveObject(m_hObject);
	PlaySplatterSound();
	if(g_GibDetail.m_nGibs > 0)
		BreakBody(m_hObject, m_pGibInfo, pDamage, g_GibDetail.m_nGibs*2, m_nBlood);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::Unknown20   [0x10065220]
//	PURPOSE:	Damage.
// ----------------------------------------------------------------------- //

void CArachniClown::Unknown20(DamageInfo *pDamage)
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
		float fPush = pDamage->m_fDamage * 5.0f;
		VEC_MULSCALAR(vPush, vPush, fPush);
		g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
		VEC_ADD(vVel, vVel, vPush);
		g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
	}
}


bool CArachniClown::CanHitEnemy()		// 0x100654f0
{
	if(m_hEnemy && m_fTime >= m_fNextShot && m_fTime >= m_fNextAttack)
		return CanHit(m_hEnemy);
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::Unknown54   [0x10065540]
//	PURPOSE:	Hits with the right hand.
// ----------------------------------------------------------------------- //

void CArachniClown::Unknown54()
{
	char bLeft, bRight;

	m_fNextAttack = m_fTime + 1.3f;
	SetAnim(MA_ATTACK2, true);
	AddNodeFlare(m_hObject, "R_Hand", SPR_WHITEFLARE, 0.6f);

	// A beam between the ends of the hair, if the hair is there.
	g_pServerDE->GetModelNodeHideStatus(m_hObject, "L_Hair", &bLeft);
	g_pServerDE->GetModelNodeHideStatus(m_hObject, "R_Hair", &bRight);
	if(!bLeft && !bRight)
		StartNodeBeam(m_hObject, "#rhair", m_hObject, "#lhair", SPR_LIGHTNING, 0x424);

	SoundInfo sound;
	sound.Play3D("sounds/monsters/aclown/attack2.wav", &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
}


void CArachniClown::EndMelee()		// 0x10065610
{
	m_bFaceGoal = true;
	m_fTurnTime = m_fTime;
	m_bBeam = false;
	m_bMelee = false;
}


void CArachniClown::StartRightBeam()		// 0x10065630
{
	SetNextShot();
	ShootRight(false, true, s_fMeleeDamage);
	m_bFaceGoal = false;
	m_bBeam = true;
	m_bMelee = true;
	m_fBeamEnd = m_fTime + 0.35f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::Unknown53   [0x10065680]
//	PURPOSE:	Shoots with the two hands.
// ----------------------------------------------------------------------- //

void CArachniClown::Unknown53()
{
	char bLeft, bRight, bHand;

	g_pServerDE->GetModelNodeHideStatus(m_hObject, "L_Hand", &bHand);
	if(bHand == true)
	{
		CArachniClown::Unknown54();
		return;
	}

	m_fNextAttack = m_fTime + 1.533f;
	SetAnim(MA_ATTACK3, true);
	AddNodeFlare(m_hObject, "R_Hand", SPR_WHITEFLARE, 0.9f);
	AddNodeFlare(m_hObject, "L_Hand", SPR_WHITEFLARE, 0.9f);

	m_nEnemyPose = 2;
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(m_hEnemy.m_hObject);
	if(pPlayer)
		m_nEnemyPose = (pPlayer->m_bCrouch != true);

	// A beam between the ends of the hair, if the hair is there.
	g_pServerDE->GetModelNodeHideStatus(m_hObject, "L_Hair", &bLeft);
	g_pServerDE->GetModelNodeHideStatus(m_hObject, "R_Hair", &bRight);
	if(!bLeft && !bRight)
		StartNodeBeam(m_hObject, "#rhair", m_hObject, "#lhair", SPR_LIGHTNING, 0x424);
	StartNodeBeam(m_hObject, "R_Hand", m_hObject, "L_Hand", SPR_LIGHTNING, 0x428);

	SoundInfo sound;
	sound.Play3D("sounds/monsters/aclown/attack1.wav", &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
}


void CArachniClown::EndShot()		// 0x100657f0
{
	m_bFaceGoal = true;
	m_fTurnTime = m_fTime;
	m_bBeam = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::HitWithBeam   [0x10065810]
//	PURPOSE:	Damages what the beam of one hand hits.
// ----------------------------------------------------------------------- //

void CArachniClown::HitWithBeam(TraceInfo *pTrace, int nHand, float fDamage)
{
	DVector vPos, vDir;
	if(nHand == 0)
	{
		VEC_COPY(vDir, m_vRightDir);
		VEC_COPY(vPos, m_vRightPos);
	}
	else
	{
		VEC_COPY(vDir, m_vLeftDir);
		VEC_COPY(vPos, m_vLeftPos);
	}

	pTrace->TraceDir(vPos, vDir, BEAM_LENGTH, INTERSECT_OBJECTS | INTERSECT_HPOLY,
		FilterObject, m_hObject, 0x4243);

	if(pTrace->m_hObject)
	{
		DamageInfo damage(RandomSpread(fDamage, 0.5f, 1.5f), vDir, g_vZero, 0, m_hObject, 8, 8);
		DamageObject(pTrace->m_hObject, &damage);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::ShootBeam   [0x10065b70]
// ----------------------------------------------------------------------- //

void CArachniClown::ShootBeam(int nHand, float fDamage)
{
	TraceInfo trace;
	HitWithBeam(&trace, nHand, fDamage);

	DVector vEnd;
	VEC_COPY(vEnd, trace.m_vPoint);
	StartBeam(m_hObject, nHand == 0 ? "R_Hand" : "L_Hand", &vEnd, SPR_LIGHTNING, 0x493);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::ShootRight   [0x10065c10]
// ----------------------------------------------------------------------- //

void CArachniClown::ShootRight(bool bSound, bool bAim, float fDamage)
{
	DVector vEnemy;
	DRotation rRot;

	if(!m_hEnemy)
		return;

	if(bSound == true)
	{
		SoundInfo sound;
		sound.Play3D("sounds/monsters/aclown/attack1.wav", &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
	SetNextShot();
	g_pServerDE->GetObjectPos(m_hEnemy, &vEnemy);
	g_pServerDE->GetModelNodeTransform(m_hObject, "R_Hand", &m_vRightPos, &rRot);

	if(bAim == true && fabs(m_vPos.y - vEnemy.y) < 32.0)
	{
		// The enemy is at the same height: it shoots forward, one hand on
		// each side.
		DVector vTarget, vLine, vSide;
		VEC_SUB(vLine, vEnemy, m_vRightPos);
		float fDist = VEC_MAG(vLine);
		VEC_MULSCALAR(vTarget, m_vForward, fDist);
		VEC_ADD(vTarget, vTarget, m_vRightPos);
		VEC_SET(vSide, m_vForward.z, 0.0f, -m_vForward.x);
		VEC_MULSCALAR(vSide, vSide, -24.0f);
		VEC_ADD(vTarget, vTarget, vSide);

		CPlayerObj *pPlayer = CPlayerObj::FromHandle(m_hEnemy.m_hObject);
		if(pPlayer)
		{
			if(m_nEnemyPose == 1)
				;
			else if(m_nEnemyPose == 0)
				vTarget.y -= 24.0f;
		}
		VEC_SUB(m_vRightDir, vTarget, m_vRightPos);
		VEC_NORM(m_vRightDir);
	}
	else
	{
		VEC_SUB(m_vRightDir, vEnemy, m_vRightPos);
		VEC_NORM(m_vRightDir);
	}

	ShootBeam(0, fDamage);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::ShootLeft   [0x10065e80]
// ----------------------------------------------------------------------- //

void CArachniClown::ShootLeft(bool bSound, bool bAim, float fDamage)
{
	DVector vEnemy;
	DRotation rRot;

	if(!m_hEnemy)
		return;

	if(bSound == true)
	{
		SoundInfo sound;
		sound.Play3D("sounds/monsters/aclown/attack1.wav", &m_vPos, 0, SOUNDRADIUS_LARGE, 0);
	}
	SetNextShot();
	g_pServerDE->GetObjectPos(m_hEnemy, &vEnemy);
	g_pServerDE->GetModelNodeTransform(m_hObject, "L_Hand", &m_vLeftPos, &rRot);

	if(bAim == true && fabs(m_vPos.y - vEnemy.y) < 32.0)
	{
		// The enemy is at the same height: it shoots forward, one hand on
		// each side.
		DVector vTarget, vLine, vSide;
		VEC_SUB(vLine, vEnemy, m_vLeftPos);
		float fDist = VEC_MAG(vLine);
		VEC_MULSCALAR(vTarget, m_vForward, fDist);
		VEC_ADD(vTarget, vTarget, m_vLeftPos);
		VEC_SET(vSide, m_vForward.z, 0.0f, -m_vForward.x);
		VEC_MULSCALAR(vSide, vSide, 24.0f);
		VEC_ADD(vTarget, vTarget, vSide);

		CPlayerObj *pPlayer = CPlayerObj::FromHandle(m_hEnemy.m_hObject);
		if(pPlayer)
		{
			if(m_nEnemyPose == 1)
				;
			else if(m_nEnemyPose == 0)
				vTarget.y -= 24.0f;
		}
		VEC_SUB(m_vLeftDir, vTarget, m_vLeftPos);
		VEC_NORM(m_vLeftDir);
	}
	else
	{
		VEC_SUB(m_vLeftDir, vEnemy, m_vLeftPos);
		VEC_NORM(m_vLeftDir);
	}

	ShootBeam(1, fDamage);
}


void CArachniClown::StartBothBeams()		// 0x100660f0
{
	SetNextShot();
	ShootLeft(false, true, s_fRangedDamage);
	ShootRight(false, true, s_fRangedDamage);
	m_bFaceGoal = false;
	m_bBeam = true;
	m_fBeamEnd = m_fTime + 0.75f;
}


void CArachniClown::SetNextShot()		// 0x10066140
{
	m_fNextShot = Random(s_fMinFireTime, s_fMaxFireTime) + m_fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::UpdateAI_Aggressive   [0x10066170]
// ----------------------------------------------------------------------- //

void CArachniClown::UpdateAI_Aggressive()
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
		m_fNextShot = m_fTime;
		m_bAttacking = false;
		m_bBeam = false;
		m_bMelee = false;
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
				CArachniClown::Unknown54();
			else if(CanShootEnemy() == true)
				CArachniClown::Unknown53();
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
				SetNextShot();
				m_Goal.Set(MOVEGOAL_ENEMY, vPos, m_hEnemy, m_fReachedGoalDist);
			}
		}
		if(m_Stuck.m_bStuck == true)
			m_Goal.Clear();
			SetAnim(MA_RUN, true);
	}

	// The beam hits all the time.
	if(m_fTime >= m_fNextAttack || m_fTime >= m_fBeamEnd)
	{
		m_bFaceGoal = true;
		m_bBeam = false;
		m_bMelee = false;
	}
	if(m_bBeam == true && m_hEnemy)
	{
		TraceInfo trace;
		if(m_bMelee == true)
		{
			DVector vEnemy, vDir;
			DRotation rRot;
			g_pServerDE->GetModelNodeTransform(m_hObject, "R_Hand", &m_vRightPos, &rRot);
			g_pServerDE->GetObjectPos(m_hEnemy, &vEnemy);
			VEC_SUB(vDir, vEnemy, m_vRightPos);
			float fDist = VEC_MAG(vDir);
			if(fDist <= m_fAttackRange)
			{
				fDist = 1.0f / fDist;
				VEC_MULSCALAR(m_vRightDir, vDir, fDist);
			}
			else
			{
				VEC_COPY(m_vRightDir, m_vForward);
			}
			HitWithBeam(&trace, 0, s_fMeleeDamage);
		}
		else
		{
			HitWithBeam(&trace, 0, s_fRangedDamage);
			HitWithBeam(&trace, 1, s_fRangedDamage);
		}
	}
}


void CArachniClown::SetDifficulty(int nDifficulty)		// 0x10066aa0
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


void CArachniClown::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)		// 0x10066b50
{
	CBaseMonster::SaveObject(hWrite, dwParam);
	SaveFloat(hWrite, m_fAttackRange);
	SaveFloat(hWrite, m_fNextShot);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAttacking);
	g_pServerDE->WriteToMessageByte(hWrite, m_nEnemyPose);
	g_pServerDE->WriteToMessageByte(hWrite, m_bBeam);
	g_pServerDE->WriteToMessageByte(hWrite, m_bMelee);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vRightPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vRightDir);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vLeftPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vLeftDir);
	SaveFloat(hWrite, m_fBeamEnd);
}


void CArachniClown::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x10066c50
{
	CBaseMonster::LoadObject(hRead, dwParam);
	m_fAttackRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fNextShot = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAttacking = g_pServerDE->ReadFromMessageByte(hRead);
	m_nEnemyPose = g_pServerDE->ReadFromMessageByte(hRead);
	m_bBeam = g_pServerDE->ReadFromMessageByte(hRead);
	m_bMelee = g_pServerDE->ReadFromMessageByte(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vRightPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vRightDir);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vLeftPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vLeftDir);
	m_fBeamEnd = g_pServerDE->ReadFromMessageFloat(hRead);
}


bool CArachniClown::CanShootEnemy()		// 0x10081d90
{
	if(m_fTime >= m_fNextShot && m_hEnemy && m_fTime >= m_fNextAttack)
		return CanShoot(m_hEnemy);
	return false;
}


void CArachniClown::TouchNotify(ObjectRef hObject, float fForce)		// 0x100691d0
{
	if(m_fTime >= m_fNextAttack && m_bAttacking != 1)
		CBaseMonster::TouchNotify(hObject, fForce);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CArachniClown::UpdateMovement_Aggressive   [0x100b1190]
// ----------------------------------------------------------------------- //

void CArachniClown::UpdateMovement_Aggressive()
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


void CArachniClown::UpdateAI_Dead()		// 0x1007b540
{
	if(!m_bDeadDone)
		IsAnimDone(m_hObject);
	CBaseMonster::UpdateAI_Dead();
}
