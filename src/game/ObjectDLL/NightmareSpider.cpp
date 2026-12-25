// NightmareSpider.cpp -- CNightmareSpider, the spider of the Nightmare Child.
//
// object.lto 0x1000ff50 to 0x10013010. The names are ours, but for the names
// of the class and of the properties.

#include "NightmareSpider.h"
#include "BaseNightmareChild.h"
#include "BossCommon.h"
#include "BrainShot.h"
#include "CacheList.h"
#include "IndexFile.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PlayerObj.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "Rotation.h"
#include "Sound.h"
#include "Trace.h"

#define MODEL_NAME			"models/creatures/child4.abc"
#define SKIN_NAME			"skins/creatures/nightmare_spider.dtx"

#define SPIDER_HEALTH		11500.0f
#define SPIDER_SPEED		240.0f
#define SPIDER_SCALE		1.2f
#define STRAFE_SPEED		320.0f
#define LEAP_DIST			1024.0f
#define USRFLG2_48000000	0x48000000			// 131072.0f: possibly a mistake in retail

enum SpiderSound
{
	SND_STEP1,
	SND_STEP2,
	SND_STEP3,
	SND_STEP4,
	SND_SCREAM1,
	SND_POWERUP,
	SND_SHOOT,
	SND_HIT,
	SND_SHOTLOOP,
	SND_LEAPSTART,
	SND_LEAPFINISH,
	SND_LEAPHIT
};

static char	*s_Sounds[] =							// 0x1012b048
{
	"sounds/monsters/nightmare/step1.wav",
	"sounds/monsters/nightmare/step2.wav",
	"sounds/monsters/nightmare/step3.wav",
	"sounds/monsters/nightmare/step4.wav",
	"sounds/monsters/nightmare/scream1.wav",
	"sounds/monsters/nightmare/attackpowerup.wav",
	"sounds/monsters/nightmare/attackshoot.wav",
	"sounds/monsters/nightmare/attackhit.wav",
	"sounds/monsters/nightmare/shotloop.wav",
	"sounds/monsters/nightmare/leapstart.wav",
	"sounds/monsters/nightmare/leapfinish.wav",
	"sounds/monsters/nightmare/leaphit.wav",
	0
};


BEGIN_CLASS(CNightmareSpider)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 72.0f, 90.0f, 72.0f, PF_HIDDEN | PF_DIMS)
	ADD_STRINGPROP_FLAG(SproutScriptObject, "", 0)
	ADD_STRINGPROP_FLAG(DeathScriptObject, "", 0)
END_CLASS_DEFAULT_FLAGS(CNightmareSpider, CBaseNightmareChild, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(CNightmareSpider)


static DamageBar	s_DamageBar(2, SPIDER_HEALTH, "The Nightmare Child", 999.0f);		// 0x1014fb88


// The same as the inline function StartNodeBeam, but with the names.
static inline void StartNamedNodeBeam(HOBJECT hObject1, char *pNode1, HOBJECT hObject2, char *pNode2, char *pSprite, D_WORD wFlags)
{
	int nSprite = g_pSpriteIndices->FindName(pSprite);
	int nNode2 = g_pNodeIndices->FindName(pNode2);
	int nNode1 = g_pNodeIndices->FindName(pNode1);
	StartNodeBeam(hObject1, nNode1, hObject2, nNode2, nSprite, wFlags);
}


CNightmareSpider::CNightmareSpider() : BossAI((DBYTE)OT_WORLDMODEL)
{
	m_nMode = SPIDER_WAIT;
	m_nSproutStage = SPROUT_WAIT;
	m_fMaxHealth = SPIDER_HEALTH;
	m_fHealth = SPIDER_HEALTH;
	m_fNextAttack = 0.0f;
	m_fEndAttack = 0.0f;
	m_fMinWait = 1.0f;
	m_fMaxWait = 3.0f;
	m_bShooting = false;
	m_fLeapDamage = 50.0f;
	m_fShotSpeed = 650.0f;
	m_fShotTurnRate = 1.57079637f;
	m_fShotDamage = 30.0f;
	m_fSightRange = 2048.0f;
	m_nStrafe = STRAFE_NONE;
	m_fNextStrafe = 0.0f;
	m_fEndStrafe = 0.0f;
	m_nNextMode = SPIDER_FIGHT;
	m_fModeTime = 0.0f;
	m_bLeaping = false;
	m_bStartLeap = false;
	m_bEndLeap = false;
	m_fLeapStart = 0.0f;
	m_fLeapEnd = 0.0f;
	m_fLeapFinish = 0.0f;
	m_bTailBeams = false;
	m_fTailTime = 0.0f;
}


CNightmareSpider::~CNightmareSpider()
{
}


void CNightmareSpider::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 1)
	{
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		pCreate->SetFilename(MODEL_NAME);
		pCreate->SetSkinName(SKIN_NAME);
		*pCreate->m_pFlags = 0xf0088;

		PropReader props;
		char *pName;

		props.GetString(&pName, "SproutScriptObject");
		COPY_SCRIPTNAME(m_SproutScriptObject, pName)
		props.GetString(&pName, "DeathScriptObject");
		COPY_SCRIPTNAME(m_DeathScriptObject, pName)
	}

	for(char **ppName = s_Sounds; ppName && *ppName; ppName++)
		g_CacheList.Add(FT_SOUND, *ppName);
}


void CNightmareSpider::InitialUpdate(int nType)
{
	if(nType == 3)
		return;

	if(g_nDifficulty == 0)
	{
		m_fMaxHealth *= 0.5f;
		m_Unknown188 *= 0.5f;
		m_Unknown18c *= 0.5f;
		m_fMinWait *= 2.0f;
		m_fMaxWait *= 1.5f;
		m_fShotTurnRate *= 0.5f;
		m_fShotSpeed *= 0.75f;
		m_fShotDamage *= 0.5f;
		m_fLeapDamage *= 0.25f;
	}
	else if(g_nDifficulty == 4)
	{
		m_fMaxHealth *= 1.25f;
		m_Unknown188 *= 0.5f;
		m_Unknown18c *= 0.5f;
		m_fMinWait *= 0.5f;
		m_fMaxWait *= 0.75f;
		m_fShotTurnRate *= 1.25f;
		m_fShotSpeed *= 1.25f;
		m_fShotDamage *= 1.25f;
		m_fLeapDamage *= 1.5625f;
	}
	s_DamageBar.m_fMax = m_fMaxHealth;
	m_fHealth = m_fMaxHealth;

	g_pServerDE->SetObjectUserFlags2(m_hObject, USRFLG2_48000000);
	g_pPhysicsLT->SetClipToFlags(m_hObject, 0x4023);
	g_pPhysicsLT->SetClipFlags(m_hObject, 2);

	DVector vMin, vMax, vScale, vPos;
	VEC_SET(vMin, -72.0f, -90.0f, -72.0f);
	VEC_SET(vMax, 72.0f, 1.0f, 72.0f);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	m_vPos.y -= vMin.y * SPIDER_SCALE - vMin.y;
	VEC_MULSCALAR(vMin, vMin, SPIDER_SCALE);
	VEC_MULSCALAR(vMax, vMax, SPIDER_SCALE);
	g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);
	VEC_SET(vScale, SPIDER_SCALE, SPIDER_SCALE, SPIDER_SCALE);
	g_pServerDE->ScaleObject(m_hObject, &vScale);
	SetAnim("Head", true);
	float fTime = g_pServerDE->GetTime();
	m_fThinkInterval = 0.001f;
	m_Unknown2d4 = true;
	m_fSproutTime = fTime + 5.0f;
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CNightmareSpider::Update()
{
	if(m_bLeaping == true)
	{
		if(m_bStartLeap == true)
		{
			ResetStuck();
			if(m_fTime >= m_fLeapStart)
				Leap();
		}
		else
		{
			DVector vTarget, vDiff;
			g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
			g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
			VEC_SUB(vDiff, vTarget, m_vPos);
			if(VEC_MAGSQR(vDiff) >= 16384.0f && m_fTime < m_fLeapEnd)
			{
				DVector vDir = vDiff;
				VEC_NORM(vDir);
				TurnToDir(vDir);
			}
			else
				EndLeap();
		}
	}

	if(m_bTailBeams == true && g_pServerDE->GetTime() >= m_fTailTime)
	{
		DVector vSpin;

		StartNamedNodeBeam(m_hObject, "#_Tail1", m_hObject, "#_Tail2", SPR_LIGHTNING, 0x447);
		StartNamedNodeBeam(m_hObject, "#_Tail2", m_hObject, "#_Tail3", SPR_LIGHTNING, 0x447);
		StartNamedNodeBeam(m_hObject, "#_Tail3", m_hObject, "#_Tail1", SPR_LIGHTNING, 0x447);
		vSpin.x = Random(0.0f, 12.566371f) - 6.28318548f;
		vSpin.y = Random(0.0f, 12.566371f) - 6.28318548f;
		vSpin.z = Random(0.0f, 12.566371f) - 6.28318548f;
		AddNodeSprite(this, &vSpin, "#_Tail4", "Sprites/flares/eyeshot.spr", 0.75f, 0.75f);
		m_bTailBeams = false;
	}
	CBaseAI::Update();
}


void CNightmareSpider::ModelStringKey(void *pData)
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
			Shoot();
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


bool CNightmareSpider::Unknown22()
{
	return m_nMode == SPIDER_FIGHT;
}


void CNightmareSpider::Unknown20(DamageInfo *pDamage)
{
	if(m_nMode == SPIDER_SPROUT && (m_nSproutStage == SPROUT_WAIT || m_nSproutStage == SPROUT_AWAKEN))
		return;
	if(m_nMode == SPIDER_DEAD || m_nMode == SPIDER_WAIT || m_nMode == SPIDER_DYING)
		return;

	m_fHealth -= pDamage->m_fDamage;
	if(m_fHealth <= 0.0f)
		StartDeath();
	if(m_nMode == SPIDER_DEAD || m_nMode == SPIDER_DYING)
		HideDamageBar(&m_hObject);
	else
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
}


void CNightmareSpider::Think()
{
	switch(m_nMode)
	{
		case SPIDER_SPROUT:
			UpdateSprout();
			break;

		case SPIDER_FIGHT:
			UpdateFight();
			break;

		case SPIDER_DYING:
		case SPIDER_DEAD:
			UpdateDeath();
			break;

		case SPIDER_PAUSE:
			UpdatePause();
			break;
	}
}


void BossAI::CheckStuck()
{
	if(!m_Goal.m_bSet)
		m_Stuck.Reset(&m_vPos, &m_vForward, m_fTime);
	else
		m_Stuck.Update(&m_vPos, &m_vForward, m_fTime);
}


bool CNightmareSpider::IsTargetDead()
{
	if(m_hTarget)
	{
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(m_hTarget.m_hObject);
		if(pPlayer && pPlayer->m_nState != 1)
			return true;
	}
	return false;
}


void CNightmareSpider::UpdateFight()
{
	CheckStuck();
	if(m_Stuck.m_bStuck == true)
		DebugPrintf("  Aw, the poor Nightmare Child, he is stuck.");

	if(IsTargetDead() == true)
	{
		m_fEndAttack = m_fTime;
		StopShoot();
		StopLeap();
		SetAnim("AmbA", true);
	}

	if(!m_hTarget)
	{
		m_hTarget.Set(FindTarget());
		if(m_hTarget)
			DebugPrintf("Nightmare Child acquired target.");
		else
			m_Goal.Reset();
	}

	if(m_hTarget)
	{
		if(m_Goal.m_nType != MOVEGOAL_ENEMY)
		{
			DVector vTarget;
			g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
			m_Goal.Set(MOVEGOAL_ENEMY, vTarget, m_hTarget, 32.0f);
		}
		m_Goal.UpdateDir(m_vPos);

		if(CanAttack() == true)
			SelectAttack();
		else if(m_fTime >= m_fEndAttack && (m_bLeaping == true || m_bShooting == true || m_bEndLeap == true))
		{
			if(m_nStrafe == STRAFE_NONE)
				SetAnim("Walk", true);
			else if(m_nStrafe == STRAFE_LEFT)
				SetAnim("LStrafe", true);
			else if(m_nStrafe == STRAFE_RIGHT)
				SetAnim("RStrafe", true);
			m_fEndAttack = 0.0f;
			StopShoot();
			StopLeap();
		}
	}
	else if(m_Goal.m_nType != MOVEGOAL_NONE)
	{
		m_Goal.Clear();
		SetAnim("AmbA", true);
	}
}


void CNightmareSpider::UpdateDeath()
{
	if(m_nMode == SPIDER_DYING)
	{
		UpdateCamera(-0.50265485f, -12.8f, 216.0f);
		if(m_fTime >= m_fSproutTime)
		{
			EndCamera();
			m_nMode = SPIDER_DEAD;
			m_fThinkInterval = 0.1f;
			if(m_DeathScriptObject[0])
				RunScriptObject(m_DeathScriptObject);
		}
	}
}


// While it comes out, it kills the monsters one by one.
void CNightmareSpider::UpdateSprout()
{
	if(m_fTime >= m_fNextKill)
	{
		HOBJECT hMonster = g_pCharMgr->GetFirst(CHAR_TYPE2);
		if(hMonster)
		{
			HOBJECT hObject = hMonster;
			CBaseMonster *pMonster = CBaseMonster::FromHandle(hObject);
			if(pMonster)
			{
				DamageInfo damage(m_hObject, m_hObject);
				damage.m_vDir = g_vUp;
				damage.m_nType = 4;
				damage.m_Unknown28 = 0x1e;
				g_pServerDE->GetObjectPos(pMonster->m_hObject, &damage.m_vPos);
				damage.m_fDamage = 5000.0f;
				pMonster->Unknown20(&damage);
			}
		}
		m_fNextKill = 0.75f;				// retail does not add m_fTime
	}

	if(m_nSproutStage == SPROUT_WAIT)
	{
		if(m_fTime >= m_fSproutTime)
		{
			m_nSproutStage = SPROUT_AWAKEN;
			m_fSproutTime = m_fTime + 8.3f;
			SetAnim("Awaken", false);
		}
	}
	else if(m_nSproutStage == SPROUT_AWAKEN)
	{
		if(m_fTime >= m_fSproutTime)
		{
			m_nSproutStage = SPROUT_END;
			m_fSproutTime = m_fSproutWait + m_fTime;
			SetAnim("AmbA", true);
			ResetStuck();
		}
	}
	else if(m_nSproutStage == SPROUT_END)
	{
		if(m_fTime >= m_fSproutTime)
		{
			m_nMode = SPIDER_FIGHT;
			m_fThinkInterval = 0.1f;
			ResetStuck();
		}
	}
}


void CNightmareSpider::UpdatePause()
{
	if(m_fTime >= m_fModeTime)
	{
		m_nMode = m_nNextMode;
		SetAnim("AmbA", true);
	}
}


bool CNightmareSpider::IsBusy()
{
	if(m_bLeaping == true || m_bShooting == true || m_bEndLeap == true)
		return true;
	return false;
}


bool CNightmareSpider::InRange(HOBJECT hObject)
{
	DVector vPos, vDiff;

	g_pServerDE->GetObjectPos(hObject, &vPos);
	VEC_SUB(vDiff, vPos, m_vPos);
	if(VEC_MAG(vDiff) > 2048.0f)
		return false;
	if(CanSeeObject(hObject, true) == -1.0f)
		return false;
	return true;
}


bool CNightmareSpider::CanAttack()
{
	if(m_hTarget && !IsBusy() && m_fTime > m_fNextAttack)
		return InRange(m_hTarget);
	return false;
}


void CNightmareSpider::SelectAttack()
{
	if(RandomInt(0, 100) < 50)
		StartLeap();
	else
		StartShoot();
}


void CNightmareSpider::StartShoot()
{
	m_fEndAttack = m_fTime + 1.5f;
	m_fNextAttack = Random(m_fMinWait, m_fMaxWait) + m_fEndAttack;
	m_bShooting = true;
	m_bTailBeams = true;
	m_fTailTime = m_fTime + 0.5f;
	SetAnim("AttackA", true);
	SoundInfo sound;
	sound.Play3D(s_Sounds[SND_POWERUP], &m_vPos, 2, SOUNDRADIUS_MEDIUM, 0);
}


void CNightmareSpider::Shoot()
{
	DVector vPos;
	DRotation rRot;

	g_pServerDE->GetModelNodeTransform(m_hObject, "#_Tail4", &vPos, &rRot);
	CBrainShot::Spawn(m_hObject, (HOBJECT)1, m_hTarget, &vPos, m_fShotSpeed, m_fShotDamage, m_fShotTurnRate, "Sprites/flares/eyeshot.spr", true);
}


void CNightmareSpider::StopShoot()
{
	m_bShooting = false;
	m_bFaceGoal = true;
}


void CNightmareSpider::StartLeap()
{
	SetAnim("AttackC1", false);
	m_bLeaping = true;
	m_bStartLeap = true;
	m_nStrafe = STRAFE_NONE;
	m_fLeapStart = g_pServerDE->GetTime() + 1.033f;
	m_fEndAttack = m_fLeapStart + 0.5f;
	SoundInfo sound;
	sound.Play3D(s_Sounds[SND_LEAPSTART], &m_vPos, 2, SOUNDRADIUS_MEDIUM, 0);
}


// Jumps to the position where the target will be, but not more than LEAP_DIST.
void CNightmareSpider::Leap()
{
	SetAnim("AttackC2", true);
	m_bStartLeap = false;
	if(!m_hTarget)
	{
		StopLeap();
		return;
	}

	DVector vTarget, vPos, vVel, vDiff;
	g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	VEC_SUB(vDiff, vTarget, vPos);
	float fDist = VEC_MAG(vDiff);
	if(fDist > LEAP_DIST)
		fDist = LEAP_DIST;
	g_pServerDE->GetVelocity(m_hTarget, &vVel);
	float fSpeed = fDist;
	float fTime = fDist / fSpeed;				// always 1
	VEC_MULSCALAR(vVel, vVel, fTime);
	VEC_ADD(vTarget, vTarget, vVel);

	VEC_SUB(vDiff, vTarget, vPos);
	fDist = VEC_MAG(vDiff);
	fSpeed = fDist > LEAP_DIST ? LEAP_DIST : fDist;
	fTime = fDist / fSpeed;
	float fScale = 1.0f / fDist;
	vVel.x = vDiff.x * fScale * fSpeed;
	vVel.z = vDiff.z * fScale * fSpeed;
	vVel.y = (vDiff.y - fTime * fTime * -600.0f) / fTime;
	g_pServerDE->SetVelocity(m_hObject, &vVel);
	m_fLeapEnd = g_pServerDE->GetTime() + fTime * 0.5f;
	m_fEndAttack = m_fLeapEnd + 0.25f;
}


void CNightmareSpider::EndLeap()
{
	SetAnim("AttackC3", false);
	m_bEndLeap = true;
	m_bLeaping = false;
	m_fEndAttack = m_fLeapFinish = g_pServerDE->GetTime() + 1.167f;
	SoundInfo sound;
	sound.Play3D(s_Sounds[SND_LEAPFINISH], &m_vPos, 2, SOUNDRADIUS_MEDIUM, 0);
}


void CNightmareSpider::StopLeap()
{
	m_bFaceGoal = true;
	m_bLeaping = false;
	m_bStartLeap = false;
	m_bEndLeap = false;
}


void CNightmareSpider::Melee()
{
	if(!m_hTarget)
		return;

	DVector vPos, vTarget, vDir;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
	VEC_SUB(vDir, vTarget, vPos);
	float fScale = 1.0f / VEC_MAG(vDir);
	DVector vUnit;
	VEC_MULSCALAR(vUnit, vDir, fScale);
	if(VEC_DOT(vUnit, m_vForward) < 0.7071f)
		return;
	VEC_NORM(vDir);

	TraceInfo trace;
	trace.TraceDir(vPos, vDir, 192.0f, 5, RayFilter, (void*)m_hObject, 0x4043);
	if(!trace.m_hObject)
		return;

	HOBJECT hObject = trace.m_hObject;
	CBaseClass *pObject = CBaseClass::FromHandle(hObject);
	if(pObject && pObject->Unknown22() == true)
	{
		DamageInfo damage(0, 0);
		damage.m_fDamage = Random(m_fLeapDamage * 0.5f, m_fLeapDamage);
		damage.m_vDir = m_vForward;
		damage.m_vPos = trace.m_vPoint;
		damage.m_hInflictor = 0;
		damage.m_hAttacker = m_hObject;
		damage.m_nType = 1;
		pObject->Unknown20(&damage);
		SoundInfo sound;
		sound.Play3D(s_Sounds[SND_LEAPHIT], &m_vPos, 2, SOUNDRADIUS_MEDIUM, 0);
	}
}


void CNightmareSpider::Move()
{
	switch(m_nMode)
	{
		case SPIDER_FIGHT:
			UpdateMovement_Fight();
			break;

		case SPIDER_DYING:
		case SPIDER_DEAD:
		case SPIDER_SPROUT:
		case SPIDER_PAUSE:
			UpdateMovement_Stop();
			break;
	}
}


void CNightmareSpider::UpdateMovement_Fight()
{
	DVector vCur, vWant;
	DVector vVel(0.0f, 0.0f, 0.0f);

	if(m_bLeaping == true || m_bEndLeap == true)
		return;

	if(m_Goal.m_bSet == true && !m_bShooting && !m_bEndLeap)
	{
		AIPrintf(this, "  HasGoal == DTRUE");
		m_Goal.UpdateDir(m_vPos);
		UpdateStrafe();
		g_pPhysicsLT->GetVelocity(m_hObject, &vCur);

		if(m_Goal.m_nType == MOVEGOAL_ENEMY && m_Goal.m_fDist > 128.0f && m_Goal.m_fDist < 256.0f)
		{
			VEC_COPY(vVel, vCur);
			THIS_MONSTER->ApplyFriction(&vVel, 256.0f, m_fMoveInterval);
		}
		else if(m_Goal.m_nType == MOVEGOAL_ENEMY && m_Goal.m_fDist < 128.0f)
		{
			VEC_COPY(vVel, vCur);
			VEC_MULSCALAR(vWant, m_vForward, -SPIDER_SPEED);
			Accelerate(vWant, SPIDER_SPEED, &vVel, 256.0f, m_fMoveInterval);
		}
		else
		{
			VEC_COPY(vVel, vCur);
			vWant.x = m_Goal.GetDir().x * SPIDER_SPEED;
			vWant.y = m_Goal.GetDir().y * SPIDER_SPEED;
			vWant.z = m_Goal.GetDir().z * SPIDER_SPEED;
			Accelerate(vWant, SPIDER_SPEED, &vVel, 1024.0f, m_fMoveInterval);
		}

		if(m_nStrafe)
			Strafe(&vVel);
		m_Stuck.SetVel(m_hObject, &vVel);
	}
	else
	{
		AIPrintf(this, "  HasGoal == DFALSE");
		g_pPhysicsLT->GetVelocity(m_hObject, &vCur);
		VEC_COPY(vVel, vCur);
		if(m_bEndLeap == true)
			THIS_MONSTER->ApplyFriction(&vVel, 768.0f, m_fMoveInterval);
		else
			THIS_MONSTER->ApplyFriction(&vVel, 256.0f, m_fMoveInterval);
		vVel.y = vCur.y;
		float fTime = m_fTime;
		m_Stuck.SetVel(m_hObject, &vVel);
		m_Stuck.Reset(&m_vPos, &m_vForward, fTime);
	}
}


void CNightmareSpider::UpdateMovement_Stop()
{
	DVector vCur, vVel;

	g_pServerDE->GetVelocity(m_hObject, &vCur);
	VEC_COPY(vVel, vCur);
	THIS_MONSTER->ApplyFriction(&vVel, 1024.0f, m_fMoveInterval);
	vVel.y = vCur.y;
	float fTime = m_fTime;
	m_Stuck.SetVel(m_hObject, &vVel);
	m_Stuck.Reset(&m_vPos, &m_vForward, fTime);
}


// It goes to the side if the target looks at it, and at random.
bool CNightmareSpider::ShouldStrafe()
{
	if(m_nStrafe)
		return false;
	if(m_Goal.m_nType == MOVEGOAL_LINKSTART)
		return false;
	if(m_Goal.m_nType == MOVEGOAL_LINKEND)
		return false;
	if(m_Goal.m_nType == MOVEGOAL_TEMP)
		return false;

	float fTime = g_pServerDE->GetTime();
	if(m_fEndStrafe > fTime)
		return false;

	DVector vDir, vUp, vRight, vForward;
	DRotation rTarget;
	vDir.x = m_vForward.x;
	vDir.y = 0.0f;
	vDir.z = m_vForward.z;
	VEC_NORM(vDir);
	g_pServerDE->GetObjectRotation(m_hTarget, &rTarget);
	g_pServerDE->GetRotationVectors(&rTarget, &vUp, &vRight, &vForward);
	if(VEC_DOT(vForward, vDir) <= -0.9659f)
		return true;
	if(fTime < m_fNextStrafe)
		return false;
	return RandomInt(0, 99) < 30;
}


void CNightmareSpider::StartStrafe()
{
	m_nStrafe = RandomInt(0, 99) >= 50 ? STRAFE_RIGHT : STRAFE_LEFT;
	float fTime = g_pServerDE->GetTime();
	m_fEndStrafe = Random(0.5f, 1.5f) + fTime;
}


void CNightmareSpider::StopStrafe()
{
	SetNextStrafe();
	m_nStrafe = STRAFE_NONE;
}


void CNightmareSpider::SetNextStrafe()
{
	m_fEndStrafe = 0.0f;
	float fWait = Random(0.5f, 1.5f);
	m_fNextStrafe = g_pServerDE->GetTime() + fWait;
}


void CNightmareSpider::Strafe(DVector *pVel)
{
	DVector vWant;

	vWant.x = m_vForward.z;
	vWant.z = -m_vForward.x;
	if(m_nStrafe == STRAFE_LEFT)
	{
		vWant.x *= STRAFE_SPEED;
		vWant.y = 0.0f;
		vWant.z *= STRAFE_SPEED;
	}
	else
	{
		vWant.x *= -STRAFE_SPEED;
		vWant.y = 0.0f;
		vWant.z *= -STRAFE_SPEED;
	}
	THIS_MONSTER->AccelerateLimited(vWant, STRAFE_SPEED, pVel, 3840.0f, m_fMoveInterval);
}


void CNightmareSpider::UpdateStrafe()
{
	if(ShouldStrafe() == true)
		StartStrafe();
	else if(m_nStrafe && g_pServerDE->GetTime() >= m_fEndStrafe)
		StopStrafe();
}


void CNightmareSpider::StartCamera(DVector *pCenter, DVector *pOffset, float fAngle)
{
	StartCinematic();
	SetCinematicFlag0(true);
	SetCinematicFlag1(false);
	VEC_COPY(m_vCameraCenter, *pCenter);
	VEC_COPY(m_vCameraOffset, *pOffset);
	m_fCameraAngle = fAngle;
	m_fCameraTime = 0.0f;
	m_fCameraLast = g_pServerDE->GetTime();
}


void CNightmareSpider::EndCamera()
{
	EndCinematic();
	SetCinematicFlag0(false);
	SetCinematicFlag1(true);
}


// The camera goes around m_vCameraCenter. The world can make its distance less.
void CNightmareSpider::UpdateCamera(float fRate, float fUpRate, float fDist)
{
	float fTime = g_pServerDE->GetTime() - m_fCameraLast;
	m_fCameraLast = g_pServerDE->GetTime();
	m_fCameraTime += fTime;
	float fAngle = m_fCameraTime * fRate + m_fCameraAngle;
	floor(fAngle * 0.159154937f);				// retail does not use it

	DVector vDir, vOffset, vCamera, vBack;
	VEC_COPY(vDir, m_vForward);
	float fHeight = fUpRate * m_fCameraTime;
	RotateVectorY(&vDir, &vOffset, fAngle);
	VEC_MULSCALAR(vDir, vOffset, fDist);
	VEC_ADD(vCamera, vDir, m_vCameraCenter);
	VEC_ADD(vCamera, vCamera, m_vCameraOffset);
	vCamera.y += fHeight;
	VEC_SUB(vDir, m_vCameraCenter, vCamera);
	float fLength = VEC_MAG(vDir);
	float fScale = 1.0f / fLength;

	TraceInfo trace;
	VEC_MULSCALAR(vDir, vDir, fScale);
	VEC_NEGATE(vBack, vDir);
	trace.TraceDir(m_vCameraCenter, vBack, fLength, 5, RayFilter, (void*)m_hObject, 0x6003);
	if(trace.m_fFraction != 1.0f)
	{
		fLength = trace.m_fFraction * fLength - 16.0f;
		VEC_MULSCALAR(vBack, vBack, fLength);
		VEC_ADD(vCamera, vBack, m_vCameraCenter);
		VEC_SUB(vDir, m_vCameraCenter, vCamera);
		VEC_NORM(vDir);
	}

	DRotation rCamera;
	g_pServerDE->AlignRotation(&rCamera, &vDir, &g_vUp);
	SetCinematicCamera(&vCamera, &rCamera);
}


void CNightmareSpider::StartDeath()
{
	StopShoot();
	StopLeap();
	SetAnim("Death", false);
	m_nMode = SPIDER_DYING;
	m_bFaceGoal = false;
	m_fThinkInterval = 0.001f;
	m_fSproutTime = g_pServerDE->GetTime() + 10.0f;

	DVector vCenter, vOffset;
	vCenter.x = m_vPos.x;
	vCenter.y = m_vPos.y - 74.0f;
	vCenter.z = m_vPos.z;
	VEC_SET(vOffset, 0.0f, 128.0f, 0.0f);
	StartCamera(&vCenter, &vOffset, -3.14159274f);
	m_Unknown2d4 = false;
}


// Comes out after fWait seconds, and removes the head of the fetus.
void CNightmareSpider::Sprout(float fWait, float fSproutWait)
{
	SetFlags(m_hObject, GetFlags(m_hObject) | 0x2001);
	m_nMode = SPIDER_SPROUT;
	m_nSproutStage = SPROUT_WAIT;
	m_fSproutTime = g_pServerDE->GetTime() + fWait;
	m_fSproutWait = fSproutWait;
	m_fThinkInterval = 0.001f;

	ObjectList *pList = g_pServerDE->FindNamedObjects("FetusHead");
	if(pList)
	{
		if(pList->m_nInList > 0)
		{
			for(ObjectLink *pLink = pList->m_pFirstLink; pLink; pLink = pLink->m_pNext)
				g_pServerDE->RemoveObject(pLink->m_hObject);
		}
		g_pServerDE->RelinquishList(pList);
	}
}


void CNightmareSpider::SetAnim(char *pName, bool bLoop)
{
	CBaseAI::SetAnim(pName, bLoop);
}
