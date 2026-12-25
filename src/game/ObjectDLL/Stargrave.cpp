// Stargrave.cpp -- CStargrave, the boss Stargrave.
//
// object.lto 0x10002120 to 0x10005fd0. The names are ours, but for the names
// of the class and of the properties, and UpdateMovement_Aggressive.

#include "Stargrave.h"
#include "BaseStargrave.h"
#include "BossCommon.h"
#include "BossNode.h"
#include "CacheList.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "RechargeStation.h"
#include "Rotation.h"
#include "Sound.h"
#include "StargraveGib.h"
#include "StarMine.h"
#include "Trace.h"

#define MODEL_NAME			"models/creatures/stargrave.abc"
#define SKIN_NAME			"skins/creatures/stargrave.dtx"

#define STARGRAVE_HEALTH	2000.0f
#define WALK_SPEED			240.0f
#define RUN_SPEED			420.0f
#define MELEE_DIST			192.0f
#define BEAM_LENGTH			4096.0f
#define USRFLG2_48000000	0x48000000			// 131072.0f: possibly a mistake in retail

// The list of the models, with their gibs. (Not complete.)
class ModelMgr
{
	public:
		GibInfo*	AddKnown(int nModel);			// 0x100ddf30
};
extern ModelMgr	g_ModelMgr;							// 0x10164298


// The beams from the sky lights in the final charge.
struct SkyBeam
{
	float		m_fTime;							// 0 or less: the end
	D_WORD		m_wFlags;
};

static SkyBeam	s_SkyBeams[] =						// 0x10129ea8
{
	{0.4f, 0x100},
	{0.75f, 0x200},
	{0.9f, 0x200},
	{0.98f, 0x200},
	{1.05f, 0x400},
	{1.05f, 0x200},
	{1.26f, 0x400},
	{1.5f, 0x210},
	{1.7f, 0x200},
	{-1.0f, 0x200},
};

// The parts of the body that go away in the death.
struct DeathNode
{
	char		*m_pNode;
	float		m_fTime;
	bool		m_bFixedDir;						// use the direction and the speed
	float		m_x, m_y, m_z;						// the direction
	float		m_fSpeed;
	char		*m_pModel;
};

static DeathNode	s_DeathNodes[] =				// 0x10129ef8
{
	{"r_forearm", 0.3f, false, 0.0f, 0.0f, 0.0f, 0.0f, "r_forearm"},
	{"r_uparm", 0.75f, false, 0.0f, 0.0f, 0.0f, 0.0f, "r_uparm"},
	{"ponytail1", 1.1f, false, 0.0f, 0.0f, 0.0f, 0.0f, "ponytail"},
	{"ponytail2", 1.25f, false, 0.0f, 0.0f, 0.0f, 0.0f, "ponytail"},
	{"ponytail3", 1.5f, false, 0.0f, 0.0f, 0.0f, 0.0f, "ponytail"},
	{"ponytail4", 1.65f, false, 0.0f, 0.0f, 0.0f, 0.0f, "ponytail"},
	{"ponytail5", 1.75f, false, 0.0f, 0.0f, 0.0f, 0.0f, "ponytail"},
	{"ponytail6", 2.0f, false, 0.0f, 0.0f, 0.0f, 0.0f, "ponytail"},
	{"ponytail7", 2.1f, false, 0.0f, 0.0f, 0.0f, 0.0f, "ponytail"},
	{"ponytail8", 2.5f, false, 0.0f, 0.0f, 0.0f, 0.0f, "ponytail"},
	{"ponytail9", 2.8f, false, 0.0f, 0.0f, 0.0f, 0.0f, "ponytail"},
	{"ponytail10", 3.15f, false, 0.0f, 0.0f, 0.0f, 0.0f, "ponytail"},
	{"ponytail11", 3.25f, false, 0.0f, 0.0f, 0.0f, 0.0f, "ponytail"},
	{"head", 4.0f, true, 0.0f, 1.0f, 0.0f, 500.0f, "head"},
	{"l_forearm", 5.25f, false, 0.0f, 0.0f, 0.0f, 0.0f, "l_forearm"},
	{"l_uparm", 5.75f, false, 0.0f, 0.0f, 0.0f, 0.0f, "l_uparm"},
	{"torso", 6.5f, false, 0.0f, 0.0f, 0.0f, 0.0f, "torso"},
	{"waist", 7.1f, false, 0.0f, 0.0f, 0.0f, 0.0f, "waist"},
	{"l_thigh", 7.25f, false, 0.0f, 0.0f, 0.0f, 0.0f, "l_thigh"},
	{"r_thigh", 7.8f, false, 0.0f, 0.0f, 0.0f, 0.0f, "r_thigh"},
	{0, 0.0f, false, 0.0f, 0.0f, 0.0f, 0.0f, 0},
};

enum StargraveSound
{
	SND_ELECLOOP,
	SND_ORBITLOOP,
	SND_ELECFIRE2,
	SND_ZAP1,
	SND_ZAP2,
	SND_ELECPOP,
	SND_ELECPOPBIG,
	SND_POWERUP
};

static char	*s_Sounds[] =							// 0x1012a198
{
	"sounds/monsters/stargrave/elecloop.wav",
	"sounds/monsters/stargrave/orbitloop.wav",
	"sounds/monsters/stargrave/elecfire2.wav",
	"sounds/monsters/stargrave/zap1.wav",
	"sounds/monsters/stargrave/zap2.wav",
	"sounds/monsters/stargrave/elecpop.wav",
	"sounds/monsters/stargrave/elecpopbig.wav",
	"sounds/monsters/stargrave/powerup.wav",
	0
};

static char	*s_Sprites[] =							// 0x1012a1bc
{
	SPR_LIGHTNING,
	0
};


BEGIN_CLASS(CStargrave)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 20.0f, 118.0f, 20.0f, PF_HIDDEN | PF_DIMS)
	ADD_STRINGPROP_FLAG(FirstChargeScriptObject, "", 0)
	ADD_STRINGPROP_FLAG(FinalChargeScriptObject, "", 0)
	ADD_STRINGPROP_FLAG(DeathScriptObject, "", 0)
END_CLASS_DEFAULT_FLAGS(CStargrave, CBaseStargrave, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(CStargrave)


static DamageBar	s_DamageBar(2, STARGRAVE_HEALTH, "Stargrave", 999.0f);		// 0x1014f530


CStargrave::CStargrave(DBYTE nType) : BossAI(nType)
{
	m_nState = STARGRAVE_FIGHT;
	m_nStage = STAGE_START;
	m_hTarget.Clear();
	m_fSightRange = 2048.0f;
	m_fEndAttack = 0.0f;
	m_fNextAttack = 0.0f;
	m_fMaxHealth = STARGRAVE_HEALTH;
	memset(m_hStations, 0, sizeof(m_hStations));
	m_nStations = 0;
	m_bMelee = false;
	memset(m_hSkyLights, 0, sizeof(m_hSkyLights));
	m_nSkyLights = 0;
	m_bStationOn = false;
	m_fChargeTime = 0.0f;
	m_fChargeStart = 0.0f;
	m_fChargeStop = 0.0f;
	m_Unknown184 = 0.0f;
	m_fNextBeams = 0.0f;
	m_bBeams = false;
	m_fBeamLag = 0.5f;
	m_fBeamInterval = 0.2f;
	m_fBeamDamage = 10.0f;
	m_fSpeed = WALK_SPEED;
	m_nMines = 0;
	m_pGibInfo = 0;
}


CStargrave::~CStargrave()
{
}


void CStargrave::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 1)
	{
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		pCreate->SetFilename(MODEL_NAME);
		pCreate->SetSkinName(SKIN_NAME);
		*pCreate->m_pFlags = 0xf2089;

		PropReader props;
		char *pName;

		props.GetString(&pName, "FirstChargeScriptObject");
		COPY_SCRIPTNAME(m_FirstChargeScriptObject, pName)
		props.GetString(&pName, "FinalChargeScriptObject");
		COPY_SCRIPTNAME(m_FinalChargeScriptObject, pName)
		props.GetString(&pName, "DeathScriptObject");
		COPY_SCRIPTNAME(m_DeathScriptObject, pName)
	}

	char **ppName;
	for(ppName = s_Sounds; ppName && *ppName; ppName++)
		g_CacheList.Add(FT_SOUND, *ppName);
	for(ppName = s_Sprites; ppName && *ppName; ppName++)
		g_CacheList.Add(FT_SPRITE, *ppName);
	m_pGibInfo = g_ModelMgr.AddKnown(0x1d);
}


void CStargrave::InitialUpdate(int nType)
{
	CBaseAI::InitialUpdate(nType);

	if(nType != 3)
	{
		g_pServerDE->SetObjectUserFlags2(m_hObject, USRFLG2_48000000);
		if(g_nDifficulty == 0)
			m_fMaxHealth *= 0.5f;
		else if(g_nDifficulty == 4)
			m_fMaxHealth *= 1.5f;
		s_DamageBar.m_fMax = m_fMaxHealth;
		m_fHealth = m_fMaxHealth;

		DVector vMin, vMax;
		g_pPhysicsLT->SetClipToFlags(m_hObject, 0x4023);
		g_pPhysicsLT->SetClipFlags(m_hObject, 2);
		SetDimsToAnim(m_hObject, &vMin, &vMax);
		m_bShowBar = true;
		g_pServerDE->SetObjectUserFlags2(m_hObject, USRFLG2_48000000);
	}
}


void CStargrave::Update()
{
	if(m_nState == STARGRAVE_CHARGE)
		m_bFaceGoal = false;
	CBaseAI::Update();

	if(m_bMelee == true && m_hTarget)
	{
		DVector vTarget;
		g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
		if(VEC_DISTSQR(vTarget, m_vPos) > MELEE_DIST*MELEE_DIST)
		{
			m_bMelee = false;
			StartMove();
		}
	}
	else if(m_bBeams == true)
		UpdateBeams();
}


void CStargrave::InitAnims()
{
	if(!g_pMonsterAnims)
		return;

	MonsterAnims *pAnims = g_pMonsterAnims->Find(MODEL_NAME);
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
	m_pAnims->Set(MA_ATTACK3, "AttackC");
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


void CStargrave::ModelStringKey(void *pData)
{
	ArgList *pArgs = (ArgList*)pData;

	if(!pArgs || !pArgs->argv || !pArgs->argc)
		return;

	for(int i=0; i < pArgs->argc; i++)
	{
		char *pArg = pArgs->argv[i];
		if(!pArg)
			continue;

		if(stricmp(pArg, "shoot") == 0)
			DropMine();
		else if(stricmp(pArg, "melee") == 0)
			Melee();
		else if(stricmp(pArg, "sound") == 0)
		{
			char *pName = pArgs->argv[i+1];
			if(pName)
			{
				SoundInfo sound;
				sound.Play3D(pName, &m_vPos, 0, SOUNDRADIUS_MEDIUM, 0);
			}
			i++;
		}
	}
}


void CStargrave::Unknown20(DamageInfo *pDamage)
{
	if(m_nStage == STAGE_GO_CHARGE1 || m_nStage == STAGE_GO_CHARGE2 || m_nState == STARGRAVE_CHARGE)
		return;

	bool bDead = m_nStage == STAGE_DEAD;
	m_fHealth -= pDamage->m_fDamage;
	if(m_nStage == STAGE_START)
	{
		if(m_fHealth < m_fMaxHealth * 0.25f)
		{
			m_nStage = STAGE_GO_CHARGE1;
			GoToFirstCharge();
		}
	}
	else if(m_nStage == STAGE_2)
	{
		if(m_fHealth < m_fMaxHealth * 0.5f)
			GoToStation();
	}
	else if(m_nStage == STAGE_4)
	{
		if(m_fHealth <= 0.0f)
		{
			m_fHealth = 0.0f;
			StartDeath();
		}
	}

	if(!bDead)
	{
		if(m_nStage == STAGE_DEAD)
			HideDamageBar(&m_hObject);
		else
			ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
	}
}


bool CStargrave::Unknown22()
{
	return m_nState != STARGRAVE_CHARGE;
}


bool CStargrave::CanShoot()
{
	if(!m_hTarget || m_fTime < m_fEndAttack || m_fTime < m_fNextAttack)
		return false;
	return InRange(m_hTarget);
}


void CStargrave::SelectAttack()
{
	if(m_fTime - m_Unknown184 >= 2.0f || RandomInt(0, 100) >= 75)
	{
		DVector vTarget;
		g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
		float fHeight = m_vPos.y - vTarget.y;
		if(fHeight <= 96.0f && fHeight >= 32.0f)
		{
			if(m_nMines < 3)
				StartMine();
			else
				StartBeams();
			return;
		}
	}
	StartBeams();
}


void CStargrave::StartMine()
{
	m_fEndAttack = m_fTime + 1.6f;
	m_fNextAttack = Random(1.0f, 3.0f) + m_fEndAttack;
	SetAnim(MA_ATTACK, true);
}


void CStargrave::DropMine()
{
	DVector vRight, vLeft, vPos;
	DRotation rRot;

	g_pServerDE->GetModelNodeTransform(m_hObject, "#rhand", &vRight, &rRot);
	g_pServerDE->GetModelNodeTransform(m_hObject, "#lhand", &vLeft, &rRot);
	DVector vDiff;
	VEC_SUB(vDiff, vRight, vLeft);
	VEC_MULSCALAR(vDiff, vDiff, 0.5f);
	VEC_ADD(vPos, vDiff, vLeft);
	if(CStarMine::Spawn(m_hObject, m_hTarget, &vPos))
		m_nMines++;
}


void CStargrave::StartBeams()
{
	m_fEndAttack = m_fTime + 4.5f;
	m_fNextAttack = Random(1.0f, 3.0f) + m_fEndAttack;
	m_fNextBeams = m_fBeamInterval + m_fTime;
	SetAnim(MA_ATTACK3, true);
	m_bBeams = true;
}


// One beam from each hand, to the position where the target was.
void CStargrave::ShootBeams()
{
	DVector vVel, vTarget, vHand, vDir, vEnd;
	DRotation rRot;
	HOBJECT hObject;

	g_pServerDE->GetVelocity(m_hTarget, &vVel);
	float fLag = -m_fBeamLag;
	vVel.x = fLag * vVel.x;
	vVel.y = fLag * vVel.y;
	vVel.z = fLag * vVel.z;
	g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
	VEC_ADD(vTarget, vTarget, vVel);

	TraceInfo trace;
	g_pServerDE->GetModelNodeTransform(m_hObject, "#rhand", &vHand, &rRot);
	VEC_SUB(vDir, vTarget, vHand);
	VEC_NORM(vDir);
	trace.TraceDir(vHand, vDir, BEAM_LENGTH, 5, RayFilter, (void*)m_hObject, 0x4243);
	vEnd = trace.m_vPoint;
	if(trace.m_hObject)
	{
		hObject = trace.m_hObject;
		CBaseClass *pObject = CBaseClass::FromHandle(hObject);
		if(pObject && pObject->Unknown22() == true)
		{
			DamageInfo damage(Random(m_fBeamDamage * 0.5f, m_fBeamDamage), &vDir, &vEnd, m_hObject, m_hObject, 8, 8);
			pObject->Unknown20(&damage);
		}
	}
	StartBeam(m_hObject, "#rhand", &vEnd, SPR_LIGHTNING, 0x113);
	StartSparks(0, SPR_LIGHTNING, &vEnd, &vDir);
	SoundInfo sound;
	sound.Play3D(s_Sounds[SND_ZAP1], &vEnd, 2, SOUNDRADIUS_MEDIUM, 0);

	g_pServerDE->GetModelNodeTransform(m_hObject, "#lhand", &vHand, &rRot);
	VEC_SUB(vDir, vTarget, vHand);
	VEC_NORM(vDir);
	trace.TraceDir(vHand, vDir, BEAM_LENGTH, 5, RayFilter, (void*)m_hObject, 0x4243);
	vEnd = trace.m_vPoint;
	if(trace.m_hObject)
	{
		hObject = trace.m_hObject;
		CBaseClass *pObject = CBaseClass::FromHandle(hObject);
		if(pObject && pObject->Unknown22() == true)
		{
			DamageInfo damage(Random(m_fBeamDamage * 0.5f, m_fBeamDamage), &vDir, &vEnd, m_hObject, m_hObject, 8, 8);
			pObject->Unknown20(&damage);
		}
	}
	StartBeam(m_hObject, "#lhand", &vEnd, SPR_LIGHTNING, 0x113);
	StartSparks(0, SPR_LIGHTNING, &vEnd, &vDir);
	sound.Play3D(s_Sounds[SND_ZAP2], &vEnd, 2, SOUNDRADIUS_MEDIUM, 0);
	sound.Play3D(s_Sounds[SND_ELECFIRE2], &vTarget, 2, SOUNDRADIUS_LARGE, 0);
}


void CStargrave::UpdateBeams()
{
	if(m_fTime < m_fEndAttack && m_hTarget)
	{
		if(m_fTime >= m_fNextBeams)
		{
			ShootBeams();
			m_fNextBeams = m_fBeamInterval + m_fTime;
		}
	}
	else
		StopBeams();
}


void CStargrave::StopBeams()
{
	m_bBeams = false;
	StartMove();
}


bool CStargrave::IsNear(HOBJECT hObject)
{
	if(hObject)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(hObject, &vPos);
		float fHeight = m_vPos.y - vPos.y;
		if(fHeight <= 96.0f && fHeight >= -16.0f)
		{
			if(VEC_DISTSQR(vPos, m_vPos) < MELEE_DIST*MELEE_DIST)
				return true;
		}
	}
	return false;
}


bool CStargrave::CanMelee()
{
	if(m_fTime < m_fEndAttack || !m_hTarget)
		return false;
	return IsNear(m_hTarget);
}


void CStargrave::StartMelee()
{
	m_fEndAttack = m_fTime + 1.3f;
	m_fNextAttack = Random(0.5f, 2.0f) + m_fEndAttack;
	SetAnim(MA_ATTACK2, true);
	m_bMelee = true;
}


// A kick. It pushes the target to the side.
void CStargrave::Melee()
{
	m_bMelee = false;
	if(!m_hTarget)
		return;

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hTarget, &vPos);
	if(VEC_DISTSQR(vPos, m_vPos) > MELEE_DIST*MELEE_DIST)
		return;

	DVector vMin, vMax;
	g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax);
	float fHeight = vPos.y - m_vPos.y;
	if(fHeight > 16.0f || fHeight < vMin.y)
		return;

	DRotation rRot;
	DVector vHit, vDir;
	g_pServerDE->GetModelNodeTransform(m_hObject, "#rstilt", &vPos, &rRot);
	g_pServerDE->GetObjectPos(m_hTarget, &vHit);
	vDir.x = -m_vForward.z;
	vDir.y = 0.0f;
	vDir.z = m_vForward.x;
	VEC_NORM(vDir);

	DamageInfo damage(25.0f, &vDir, &vHit, m_hObject, m_hObject, 1, 1);
	CBaseClass *pObject = CBaseClass::FromHandle(m_hTarget.m_hObject);
	if(pObject && pObject->Unknown22() == true)
		pObject->Unknown20(&damage);

	float fSpeed = Random(650.0f, 1000.0f);
	vDir.x *= fSpeed;
	vDir.y = 650.0f;
	vDir.z *= fSpeed;
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(m_hTarget.m_hObject);
	if(pPlayer)
		pPlayer->AddVelocity(&vDir);
	else
		g_pServerDE->SetVelocity(m_hTarget, &vDir);
}


void CStargrave::StartMove()
{
	if((m_nState == STARGRAVE_FIGHT && m_Goal.m_nType == MOVEGOAL_POS) || m_nStage == STAGE_4)
	{
		SetAnim(MA_RUN, true);
		m_fSpeed = RUN_SPEED;
	}
	else
	{
		SetAnim(MA_WALK, true);
		m_fSpeed = WALK_SPEED;
	}
}


void CStargrave::Think()
{
	if(m_bShowBar == true)
	{
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
		m_bShowBar = false;
		m_fNextAttack = g_pServerDE->GetTime() + 3.0f;
	}

	switch(m_nState)
	{
		case STARGRAVE_FIGHT:
			UpdateFight();
			m_fNextThink = m_fTime + 0.1f;
			break;

		case STARGRAVE_CHARGE:
			UpdateCharge();
			m_fNextThink = m_fTime + 0.001f;
			break;

		case STARGRAVE_DYING:
			UpdateDeath();
			m_fNextThink = m_fTime + 0.001f;
			break;

		case STARGRAVE_DEAD:
			UpdateDead();
			m_fNextThink = m_fTime + 0.001f;
			break;

		case STARGRAVE_PAUSED:
			UpdatePause();
			m_fNextThink = m_fTime + 0.001f;
			break;
	}
}


void CStargrave::UpdateFight()
{
	if(!m_hTarget)
	{
		m_hTarget.Set(FindTarget());
		if(m_hTarget)
			DebugPrintf("Stargrave acquired target.");
	}

	if(m_Goal.m_nType == MOVEGOAL_POS)
	{
		// It goes to a point to get health.
		StartMove();
		float x = m_vDest.x - m_vPos.x;
		float z = m_vDest.z - m_vPos.z;
		if(x*x + z*z < 4096.0f)
		{
			if(m_nStage == STAGE_GO_CHARGE2)
				StartFinalCharge();
			else
				StartCharge();
			return;
		}

		if((m_Goal.GetPos().x - m_vPos.x) * (m_Goal.GetPos().x - m_vPos.x) +
			(m_Goal.GetPos().z - m_vPos.z) * (m_Goal.GetPos().z - m_vPos.z) <= 4096.0f)
		{
			if(FindNextNode() == true)
				m_Goal.Set(MOVEGOAL_POS, m_vNextNode, 0, 64.0f);
			else
				m_Goal.Reset();
		}
	}
	else if(m_hTarget)
	{
		if(m_Goal.m_nType != MOVEGOAL_ENEMY)
		{
			DVector vTarget;
			g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
			m_Goal.Set(MOVEGOAL_ENEMY, vTarget, m_hTarget, 32.0f);
		}
		m_Goal.UpdateDir(m_vPos);

		if(CanMelee() == true)
			StartMelee();
		else if(CanShoot() == true)
			SelectAttack();
		else if(m_fTime >= m_fEndAttack)
			StartMove();
	}
	else if(m_Goal.m_nType != MOVEGOAL_NONE)
	{
		m_Goal.Clear();
		SetAnim(MA_AMBIENT, true);
	}
}


void CStargrave::AddStation(HOBJECT hObject)
{
	m_hStations[m_nStations] = hObject;
	m_nStations++;
}


// The nearest station that is not destroyed, or 0.
HOBJECT CStargrave::FindStation(DVector *pPos)
{
	float fNearest = 9999999.0f;
	HOBJECT hNearest = 0;

	for(int i=0; i < m_nStations; i++)
	{
		HOBJECT hStation = m_hStations[i];
		CRechargeStation *pStation = CRechargeStation::FromHandle(hStation);
		if(pStation && !pStation->Unknown24())
		{
			DVector vStation;
			g_pServerDE->GetObjectPos(m_hStations[i], &vStation);
			float fDist = VEC_DIST(*pPos, vStation);
			if(fDist < fNearest)
			{
				fNearest = fDist;
				hNearest = m_hStations[i];
			}
		}
	}
	return hNearest;
}


void CStargrave::UpdateCharge()
{
	if(m_nStage == STAGE_GO_CHARGE2)
	{
		UpdateFinalCharge();
		return;
	}

	TurnToObject(m_hStation);
	float fTime = m_fTime - m_fChargeTime;
	m_fChargeTime = m_fTime;

	if(m_fTime >= m_fChargeEnd)
	{
		if(m_nStage == STAGE_GO_CHARGE1)
			EndFirstCharge();
		else
			EndSecondCharge();
		return;
	}

	if(m_fTime >= m_fChargeStart && m_fTime < m_fChargeStop)
	{
		if(!m_bStationOn)
			StartStation();
		if(m_fHealth < m_fMaxHealth)
		{
			m_fHealth += fTime * m_fChargeRate;
			if(m_fHealth >= m_fMaxHealth)
				m_fHealth = m_fMaxHealth;
			ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
		}
	}
	else if(m_fTime >= m_fChargeStop && m_bStationOn == true)
	{
		StopStations();
		m_fHealth = m_fMaxHealth;
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
	}
}


void CStargrave::StartCharge()
{
	if(m_nState == STARGRAVE_CHARGE)
		return;

	m_fChargeTime = m_fTime;
	m_nState = STARGRAVE_CHARGE;
	SetAnim("PowerUpA", true);
	if(m_nStage == STAGE_GO_CHARGE1)
		RunScriptObject(m_FirstChargeScriptObject);
	m_fChargeStart = m_fTime + 0.8f;
	m_fChargeStop = m_fTime + 3.8f;
	m_fChargeEnd = m_fTime + 4.4f;
	m_fChargeRate = (m_fMaxHealth - m_fHealth) / (m_fChargeStop - m_fChargeStart);
}


void CStargrave::StartStation()
{
	if(m_bStationOn == true)
		return;

	HOBJECT hStation = m_hStation;
	CRechargeStation::FromHandle(hStation)->Start();
	m_bStationOn = true;
}


void CStargrave::StopStations()
{
	if(!m_bStationOn)
		return;

	for(int i=0; i < m_nStations; i++)
	{
		if(m_hStations[i])
		{
			HOBJECT hStation = m_hStations[i];
			CRechargeStation *pStation = CRechargeStation::FromHandle(hStation);
			if(pStation)
				pStation->Stop();
		}
	}
	m_bStationOn = false;
}


void CStargrave::EndCharge()
{
	m_nState = STARGRAVE_FIGHT;
	m_bFaceGoal = true;
}


// The first player that the boss sees.
HOBJECT BossAI::FindTarget()
{
	for(HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER); hObject; hObject = g_pCharMgr->GetNext(CHAR_PLAYER))
	{
		if(CanSeeObject(hObject, true) != -1.0f)
			return hObject;
	}
	return 0;
}


// The camera goes around the body, and the parts of the body go away.
void CStargrave::UpdateDeath()
{
	if(m_fTime >= m_fDeathEnd)
	{
		EndDeath();
		return;
	}

	float fTime = g_pServerDE->GetTime() - m_fCameraTime;
	m_fCameraTime = g_pServerDE->GetTime();
	m_fDeathTime += fTime;
	float fAngle = m_fDeathTime * 0.785398185f;
	floor(fAngle * 0.159154937f);				// retail does not use it
	DVector vDir, vOffset, vCamera, vLook;
	VEC_COPY(vDir, m_vForward);
	float fHeight = m_fDeathTime * -29.5f;
	RotateVectorY(&vDir, &vOffset, fAngle);
	VEC_MULSCALAR(vDir, vOffset, 128.0f);
	VEC_ADD(vCamera, vDir, m_vDeathPos);
	VEC_ADD(vCamera, vCamera, m_vCameraOffset);
	vCamera.y += fHeight;

	vLook.x = m_vPos.x;
	vLook.y = m_vPos.y + 72.0f;
	vLook.z = m_vPos.z;
	VEC_SUB(vDir, vLook, vCamera);
	VEC_NORM(vDir);
	DRotation rCamera;
	g_pServerDE->AlignRotation(&rCamera, &vDir, &g_vUp);
	SetCinematicCamera(&vCamera, &rCamera);

	if(m_fTime >= m_fDeathAnim)
		SetAnim(MA_AMBIENT, true);
	if(m_fTime < m_fDeathStart)
		return;

	while(s_DeathNodes[m_nDeathNode].m_pNode && m_fDeathTime > s_DeathNodes[m_nDeathNode].m_fTime)
	{
		DeathNode *pNode = &s_DeathNodes[m_nDeathNode];
		DVector vNode, vVel;
		DRotation rNode;

		g_pServerDE->GetModelNodeTransform(m_hObject, pNode->m_pNode, &vNode, &rNode);
		if(pNode->m_bFixedDir == true)
		{
			vVel.Init(pNode->m_x, pNode->m_y, pNode->m_z);
			VEC_MULSCALAR(vVel, vVel, pNode->m_fSpeed);
		}
		else
		{
			VEC_SUB(vVel, vNode, m_vPos);
			VEC_NORM(vVel);
			float fSpeed = Random(100.0f, 500.0f);
			VEC_MULSCALAR(vVel, vVel, fSpeed);
			float fLength = (float)sqrt(vVel.z*vVel.z + vVel.x*vVel.x);
			if(fLength < 150.0f)
			{
				DVector vSide;
				float fScale = 1.0f / fLength;
				vSide.x = fScale * vVel.x;
				vSide.y = 0.0f;
				vSide.z = fScale * vVel.z;
				fSpeed = Random(150.0f, 500.0f);
				VEC_MULSCALAR(vVel, vSide, fSpeed);
			}
			if(vVel.y <= 0.0f)
				vVel.y = Random(250.0f, 500.0f);
		}
		AddBurst(&vNode, SPR_LIGHTNING, 0.25f, 0);

		SoundInfo sound;
		if(RandomInt(0, 100) < 50)
			sound.Play3D(s_Sounds[SND_ELECPOP], &vNode, 1, SOUNDRADIUS_MEDIUM, 0);
		else
			sound.Play3D(s_Sounds[SND_ELECPOPBIG], &vNode, 1, SOUNDRADIUS_MEDIUM, 0);

		char sModel[128];
		_snprintf(sModel, 126, "models/gibs/stargrave_%s.abc", pNode->m_pModel);
		CStargraveGib::Spawn(sModel, SKIN_NAME, m_hObject, &vNode, &rNode, &vVel, pNode->m_pNode);
		g_pServerDE->SetModelNodeHideStatus(m_hObject, pNode->m_pNode, DTRUE);
		m_nDeathNode++;
	}
}


void CStargrave::StartDeath()
{
	m_nStage = STAGE_DEAD;
	m_nState = STARGRAVE_DYING;
	float fTime = g_pServerDE->GetTime();
	m_fEndAttack = fTime - 1.0f;

	DVector vPos;
	CBossNode *pNode = g_BossNodeMgrs.m_pMgrs[0]->FindNearest(&m_vPos, 99999.0f);
	g_pServerDE->GetObjectPos(pNode->m_hObject, &vPos);
	vPos.y = m_vPos.y;
	g_pServerDE->SetObjectPos(m_hObject, &vPos);
	StartDeathCamera(&vPos);
	m_fDeathStart = fTime + 1.0f;
	m_fDeathEnd = fTime + 8.0f;
	SetAnim("Awaken", true);
	m_nDeathNode = 0;
	m_fDeathAnim = fTime + 1.2f;
}


void CStargrave::EndDeath()
{
	m_nStage = STAGE_DEAD;
	m_nState = STARGRAVE_DEAD;
	RunScriptObject(m_DeathScriptObject);
}


void CStargrave::StartDeathCamera(DVector *pPos)
{
	StartCinematic();
	SetCinematicFlag0(true);
	SetCinematicFlag1(false);
	VEC_COPY(m_vDeathPos, *pPos);
	m_vCameraOffset.x = 0.0f;
	m_vCameraOffset.y = 118.0f;
	m_vCameraOffset.z = 0.0f;
	m_fDeathTime = 0.0f;
	m_fCameraTime = g_pServerDE->GetTime();
	SetAnim(MA_AMBIENT, true);
}


void CStargrave::Pause()
{
	if(m_nState != STARGRAVE_PAUSED)
	{
		m_nOldState = m_nState;
		m_nState = STARGRAVE_PAUSED;
	}
}


void CStargrave::Unpause()
{
	if(m_nState == STARGRAVE_PAUSED)
	{
		m_fPauseEnd = 0.0f;
		m_nState = m_nOldState;
	}
}


void CStargrave::UpdatePause()
{
	if(m_fTime >= m_fPauseEnd)
		Unpause();
}


void CStargrave::UpdateDead()
{
}


void CStargrave::Move()
{
	CBaseAI::Move();

	switch(m_nStage)
	{
		case STAGE_START:
			UpdateMovement_Aggressive();
			m_fNextMove = m_fTime + 0.01f;
			break;

		case STAGE_GO_CHARGE1:
			UpdateMovement_GoCharge1();
			m_fNextMove = m_fTime + 0.01f;
			break;

		case STAGE_2:
			UpdateMovement_Stage2();
			m_fNextMove = m_fTime + 0.01f;
			break;

		case STAGE_GO_CHARGE2:
			UpdateMovement_GoCharge2();
			m_fNextMove = m_fTime + 0.01f;
			break;

		case STAGE_4:
			UpdateMovement_Stage4();

		default:
			m_fNextMove = m_fTime + 0.01f;
			break;
	}
}


void CStargrave::UpdateMovement_Aggressive()
{
	AIPrintf(this, "UpdateMovement_Aggressive: ");

	if(m_Goal.m_bSet == true && m_nState != STARGRAVE_CHARGE)
	{
		AIPrintf(this, "  HasGoal == DTRUE");
		if(m_bOnGround != true)
			return;

		m_Goal.UpdateDir(m_vPos);
		DVector vCur, vVel, vWant;
		g_pPhysicsLT->GetVelocity(m_hObject, &vCur);
		if(m_fTime < m_fEndAttack)
		{
			vVel = vCur;
			vWant.Init();
			Accelerate(vWant, 0.0f, &vVel, m_fSpeed, m_fMoveInterval);
		}
		else if(m_Goal.m_nType == MOVEGOAL_POS)
		{
			float fDist = (float)sqrt(
				(m_Goal.GetPos().x - m_vPos.x) * (m_Goal.GetPos().x - m_vPos.x) +
				(m_Goal.GetPos().y - m_vPos.y) * (m_Goal.GetPos().y - m_vPos.y) +
				(m_Goal.GetPos().z - m_vPos.z) * (m_Goal.GetPos().z - m_vPos.z));
			float fAccel = m_fSpeed;
			float fSpeed = m_fSpeed;
			if(fDist < 128.0f)
			{
				fAccel = m_fSpeed;
				fSpeed = fDist * (1.0f/128.0f) * fAccel;
			}
			VEC_MULSCALAR(vWant, m_vForward, fSpeed);
			vVel = vCur;
			Accelerate(vWant, fSpeed, &vVel, fAccel, m_fMoveInterval);
		}
		else if(m_Goal.m_nType != MOVEGOAL_TEMP)
		{
			float fSpeed = m_fSpeed;
			vVel = vCur;
			VEC_MULSCALAR(vWant, m_vForward, fSpeed);
			Accelerate(vWant, fSpeed, &vVel, 5.0f, m_fMoveInterval);
		}
		else
		{
			float fSpeed = m_fSpeed;
			vVel = vCur;
			vWant.x = m_Goal.GetDir().x * fSpeed;
			vWant.y = m_Goal.GetDir().y * fSpeed;
			vWant.z = m_Goal.GetDir().z * fSpeed;
			Accelerate(vWant, fSpeed, &vVel, 5.0f, m_fMoveInterval);
		}
		vVel.y = vCur.y;
		m_Stuck.SetVel(m_hObject, &vVel);
	}
	else
	{
		AIPrintf(this, "  HasGoal == DFALSE");
		DVector vCur, vVel, vWant;
		g_pPhysicsLT->GetVelocity(m_hObject, &vCur);
		vVel = vCur;
		vWant.Init();
		Accelerate(vWant, 0.0f, &vVel, 5.0f, m_fMoveInterval);
		vVel.y = vCur.y;
		m_Stuck.SetVel(m_hObject, &vVel);
	}
}


// The linker makes one function of these.
void CStargrave::UpdateMovement_GoCharge1()		{UpdateMovement_Aggressive();}
void CStargrave::UpdateMovement_Stage2()		{UpdateMovement_Aggressive();}
void CStargrave::UpdateMovement_GoCharge2()		{UpdateMovement_Aggressive();}
void CStargrave::UpdateMovement_Stage4()		{UpdateMovement_Aggressive();}


void CStargrave::GoToFirstCharge()
{
	DVector vPos;

	CBossNode *pNode = g_BossNodeMgrs.m_pMgrs[0]->FindByName("ChargePoint1");
	g_pServerDE->GetObjectPos(pNode->m_hObject, &vPos);
	m_hStation = FindStation(&vPos);
	if(SetDest(&vPos))
	{
		SetAnim(MA_WALK, true);
		m_fEndAttack = m_fTime;
		m_nStage = STAGE_GO_CHARGE1;
		m_Goal.Set(MOVEGOAL_POS, m_vNextNode, 0, 64.0f);
	}
}


void CStargrave::EndFirstCharge()
{
	m_nStage = STAGE_2;
	m_Goal.Reset();
	EndCharge();
}


// Goes to the nearest station. If there is none, goes to the last point.
void CStargrave::GoToStation()
{
	HOBJECT hStation = FindStation(&m_vPos);
	m_hStation = hStation;
	if(!hStation)
	{
		GoToFinalCharge();
		return;
	}

	DVector vPos;
	g_pServerDE->GetObjectPos(hStation, &vPos);
	CBossNode *pNode = g_BossNodeMgrs.m_pMgrs[0]->FindNearest(&vPos, 99999.0f);
	g_pServerDE->GetObjectPos(pNode->m_hObject, &vPos);
	if(SetDest(&vPos))
	{
		SetAnim(MA_WALK, true);
		m_fEndAttack = m_fTime;
		m_Goal.Set(MOVEGOAL_POS, m_vNextNode, 0, 64.0f);
	}
}


void CStargrave::EndSecondCharge()
{
	m_Goal.Reset();
	EndCharge();
}


void CStargrave::GoToFinalCharge()
{
	DVector vPos;

	CBossNode *pNode = g_BossNodeMgrs.m_pMgrs[0]->FindByName("ChargePoint2");
	g_pServerDE->GetObjectPos(pNode->m_hObject, &vPos);
	if(SetDest(&vPos))
	{
		SetAnim(MA_WALK, true);
		m_fEndAttack = m_fTime;
		m_nStage = STAGE_GO_CHARGE2;
		m_Goal.Set(MOVEGOAL_POS, m_vNextNode, 0, 64.0f);
	}
}


void CStargrave::EndFinalCharge()
{
	m_nStage = STAGE_4;
	EndCharge();
	m_Goal.Reset();
}


void CStargrave::StartFinalCharge()
{
	if(m_nState == STARGRAVE_CHARGE)
		return;

	m_fChargeTime = m_fTime;
	m_nState = STARGRAVE_CHARGE;
	SetAnim("PowerUpB", true);
	m_nSkyBeam = 0;
	m_fSkyTime = m_fTime;
	m_fChargeEnd = m_fTime + 5.0f;
	RunScriptObject(m_FinalChargeScriptObject);

	ObjectList *pList = g_pServerDE->FindNamedObjects("SkyLightning");
	if(pList && pList->m_pFirstLink && pList->m_nInList > 0)
	{
		for(ObjectLink *pLink = pList->m_pFirstLink; pLink && m_nSkyLights < MAX_SKYLIGHTS; pLink = pLink->m_pNext)
		{
			m_hSkyLights[m_nSkyLights] = pLink->m_hObject;
			m_nSkyLights++;
		}
		g_pServerDE->RelinquishList(pList);
		return;
	}
	g_pServerDE->RelinquishList(pList);
}


void CStargrave::UpdateFinalCharge()
{
	float fTime = m_fTime - m_fSkyTime;

	while(s_SkyBeams[m_nSkyBeam].m_fTime > 0.0f && s_SkyBeams[m_nSkyBeam].m_fTime <= fTime)
	{
		DVector vLight;
		g_pServerDE->GetObjectPos(m_hSkyLights[RandomInt(0, m_nSkyLights - 1)], &vLight);
		StartPointBeam(&vLight, &m_vPos, SPR_LIGHTNING, s_SkyBeams[m_nSkyBeam].m_wFlags);
		m_nSkyBeam++;
	}

	if(m_fTime >= m_fChargeEnd)
	{
		EndFinalCharge();
		m_fHealth = m_fMaxHealth;
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
	}
}


// Finds the link of the nearest node that is nearest to m_vDest.
bool CStargrave::FindNextNode()
{
	CBossNode *pCur = g_BossNodeMgrs.m_pMgrs[0]->FindNearest(&m_vPos, 99999.0f);
	float fNearest = 9999999.0f;
	CBossNode *pNearest = 0;

	for(int i=0; i < pCur->m_nLinks; i++)
	{
		CBossNode *pNode = pCur->m_Links[i];
		DVector vNode;
		g_pServerDE->GetObjectPos(pNode->m_hObject, &vNode);
		float fDist = VEC_DISTSQR(m_vDest, vNode);
		if(fDist < fNearest)
		{
			fNearest = fDist;
			pNearest = pNode;
		}
	}

	if(!pNearest)
	{
		m_vNextNode.x = m_vNextNode.y = m_vNextNode.z = 0.0f;
		return false;
	}
	g_pServerDE->GetObjectPos(pNearest->m_hObject, &m_vNextNode);
	return true;
}


bool CStargrave::SetDest(DVector *pPos)
{
	VEC_COPY(m_vDest, *pPos);
	return FindNextNode();
}


bool CStargrave::InRange(HOBJECT hObject)
{
	DVector vPos, vDiff;

	g_pServerDE->GetObjectPos(hObject, &vPos);
	VEC_SUB(vDiff, vPos, m_vPos);
	if(VEC_MAG(vDiff) > 1536.0f)
		return false;
	if(CanSeeObject(hObject, true) == -1.0f)
		return false;
	return true;
}
