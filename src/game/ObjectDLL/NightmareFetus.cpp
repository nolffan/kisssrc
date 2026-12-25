// NightmareFetus.cpp -- CNightmareFetus, the fetus of the Nightmare Child.
//
// object.lto 0x1000c0a0 to 0x1000fa20. The names are ours, but for the names
// of the class and of the properties.

#include <stdlib.h>
#include "NightmareFetus.h"
#include "BaseNightmareChild.h"
#include "BossCommon.h"
#include "BrainShot.h"
#include "CacheList.h"
#include "NightmareHead.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PlayerObj.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "Sound.h"
#include "Trace.h"

#define MODEL_NAME			"models/creatures/child3_body.abc"
#define SKIN_NAME			"skins/creatures/nightmare.dtx"
#define GIB_SKIN			"skins/creatures/nightmare_gibs.dtx"

#define FETUS_HEALTH		9000.0f
#define FETUS_SPEED			400.0f
#define STRAFE_SPEED		320.0f
#define USRFLG2_48000000	0x48000000			// 131072.0f: possibly a mistake in retail

extern ObjectCreate		g_ObjectCreate;		// 0x101558f0 (name ours)

enum FetusSound
{
	SND_POWERUP,
	SND_SHOOT,
	SND_HIT,
	SND_SHOTLOOP,
	SND_CHARGESTART,
	SND_CHARGEFINISH,
	SND_CHARGEHIT,
	SND_BIGSPLAT
};

static char	*s_Sounds[] =							// 0x1012ac98
{
	"sounds/monsters/nightmare/brainshotpowerup.wav",
	"sounds/monsters/nightmare/attackshoot.wav",
	"sounds/monsters/nightmare/attackhit.wav",
	"sounds/monsters/nightmare/shotloop.wav",
	"sounds/monsters/nightmare/chargestart.wav",
	"sounds/monsters/nightmare/chargefinish.wav",
	"sounds/monsters/nightmare/chargehit.wav",
	"sounds/monsters/nightmare/bigsplat.wav",
	0
};


BEGIN_CLASS(CNightmareFetus)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 52.0f, 104.0f, 52.0f, PF_HIDDEN | PF_DIMS)
	ADD_STRINGPROP_FLAG(EndStage1ScriptObject, "", 0)
	ADD_STRINGPROP_FLAG(EndStage2ScriptObject, "", 0)
END_CLASS_DEFAULT_FLAGS(CNightmareFetus, CBaseNightmareChild, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(CNightmareFetus)


static DamageBar	s_DamageBar(2, FETUS_HEALTH, "The Nightmare Child", 999.0f);		// 0x1014fa90


CNightmareFetus::CNightmareFetus(DBYTE nType) : BossAI(nType)
{
	m_fSightRange = 2048.0f;
	m_nMode = FETUS_FIGHT;
	m_nStage = 0;
	m_nStrafe = STRAFE_NONE;
	m_fNextStrafe = 0.0f;
	m_fEndStrafe = 0.0f;
	m_fNextHeight = 0.0f;
	m_fHeight = 0.0f;
	m_fNextAttack = 0.0f;
	m_fEndAttack = 0.0f;
	m_fMaxHealth = FETUS_HEALTH;
	m_fShotSpeed = 450.0f;
	m_fShotTurnRate = 1.96349549f;
	m_fShotDamage = 30.0f;
	m_nShots = 0;
	StopCharge();
	m_bEndCharge = false;
	m_fChargeDamage = 50.0f;
	m_bShooting = false;
	m_fMinWait = 0.5f;
	m_fMaxWait = 1.5f;
	m_fChargeSpeed = 3.0f;
}


CNightmareFetus::~CNightmareFetus()
{
	m_Eyes.Clear();
}


void CNightmareFetus::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 1)
	{
		pCreate->m_pStruct->m_ObjectType = OT_MODEL;
		pCreate->SetFilename(MODEL_NAME);
		pCreate->SetSkinName(SKIN_NAME);
		*pCreate->m_pFlags = 0xd2081;

		PropReader props;
		char *pName;

		props.GetString(&pName, "EndStage1ScriptObject");
		COPY_SCRIPTNAME(m_EndStage1ScriptObject, pName)
		props.GetString(&pName, "EndStage2ScriptObject");
		COPY_SCRIPTNAME(m_EndStage2ScriptObject, pName)
	}

	for(char **ppName = s_Sounds; ppName && *ppName; ppName++)
		g_CacheList.Add(FT_SOUND, *ppName);
}


void CNightmareFetus::InitialUpdate(int nType)
{
	if(nType == 3)
		return;

	if(g_LevelStats.m_nDifficulty == 0)
	{
		m_fMaxHealth *= 0.5f;
		m_fShotTurnRate *= 0.5f;
		m_fShotSpeed *= 0.75f;
		m_fShotDamage *= 0.5f;
		m_fChargeDamage *= 0.5f;
		m_fMinWait *= 2.0f;
		m_fMaxWait *= 1.5f;
	}
	else if(g_LevelStats.m_nDifficulty == 4)
	{
		m_fMaxHealth *= 1.25f;
		m_fShotTurnRate *= 1.25f;
		m_fShotSpeed *= 1.25f;
		m_fShotDamage *= 1.25f;
		m_fChargeDamage *= 1.25f;
		m_fMinWait *= 0.5f;
		m_fMaxWait *= 0.75f;
	}
	s_DamageBar.m_fMax = m_fMaxHealth;
	m_fHealth = m_fMaxHealth;

	g_ObjectCreate.Clear();
	CNightmareHead *pHead = CNightmareHead::Create(&g_ObjectCreate);
	if(!pHead)
		PrintAll("Ahhh!! My head!! My frickin' head!!");
	else
	{
		DRotation rRot;

		m_hHead = pHead->m_hObject;
		ROT_INIT(rRot);
		g_pServerDE->CreateAttachment(m_hObject, m_hHead, "#_Head", &g_vZero, &rRot, &m_hHeadAttachment);
		if(!m_hHeadAttachment)
			PrintAll("Holy crap, Gilbert!! My head fell off!!");
		SetAnim("AmbB", true);
	}

	g_pServerDE->SetObjectUserFlags2(m_hObject, USRFLG2_48000000);
	g_pPhysicsLT->SetClipToFlags(m_hObject, 0x4023);
	g_pPhysicsLT->SetClipFlags(m_hObject, 2);
	{
		DVector vMin, vMax;
		SetDimsToAnim(m_hObject, &vMin, &vMax);
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CNightmareFetus::Update()
{
	if(m_bCharging == true)
	{
		if(m_bStartCharge == true)
		{
			ResetStuck();
			if(m_fTime >= m_fChargeStart)
			{
				Charge();
				CBaseAI::Update();
				return;
			}
		}
		else
		{
			if(m_hTarget)
			{
				DVector vTarget, vDiff;
				g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
				g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
				VEC_SUB(vDiff, vTarget, m_vPos);
				if(VEC_MAGSQR(vDiff) >= 102400.0f && m_fTime < m_fChargeEnd)
				{
					float fScale = 1.0f / VEC_MAG(vDiff);
					VEC_MULSCALAR(m_vCharge, vDiff, fScale);
					TurnToDir(m_vCharge);
					CBaseAI::Update();
					return;
				}
			}
			EndCharge();
		}
	}
	CBaseAI::Update();
}


void CNightmareFetus::ModelStringKey(void *pData)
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


void CNightmareFetus::Unknown20(DamageInfo *pDamage)
{
	if(!m_hTarget)
	{
		HOBJECT hAttacker = pDamage->m_hAttacker;
		if(CPlayerObj::FromHandle(hAttacker))
			m_hTarget.Set(pDamage->m_hAttacker);
	}

	if((m_nStage || m_fHealth <= 0.0f) && m_nMode != FETUS_DYING)
	{
		m_fHealth -= pDamage->m_fDamage;
		if(m_fHealth <= 0.0f)
			StartDeath();
		if(m_nMode == FETUS_DYING)
			HideDamageBar(&m_hObject);
		else
			ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
	}
}


bool CNightmareFetus::Unknown22()
{
	return m_nStage == 1 ? true : false;
}


bool CNightmareFetus::IsPart(HOBJECT hObject)
{
	if(hObject == m_hHead || hObject == m_hObject)
		return true;
	return false;
}


void CNightmareFetus::Think()
{
	switch(m_nMode)
	{
		case FETUS_FIGHT:
			UpdateFight();
			break;

		case FETUS_DYING:
			UpdateDeath();
			break;

		case FETUS_NONE:
			UpdateNone();
			break;

		case FETUS_EXIT:
			UpdateExit();
			break;
	}
}


void CNightmareFetus::UpdateNone()
{
}


bool CNightmareFetus::IsTargetDead()
{
	if(m_hTarget)
	{
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(m_hTarget.m_hObject);
		if(pPlayer && pPlayer->m_nState != 1)
			return true;
	}
	return false;
}


void CNightmareFetus::UpdateFight()
{
	if(!m_nStage)
		return;

	CheckStuck();
	if(m_Stuck.m_bStuck == true)
	{
		if(m_bCharging == true)
			EndCharge();
		else
			DebugPrintf("  Aw, the poor Nightmare Child, he is stuck.");
	}

	if(IsTargetDead() == true && !m_bCharging)
	{
		m_fEndAttack = m_fTime;
		StopCharge();
		StopShoot();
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
		else if(m_fTime >= m_fEndAttack && (m_bEndCharge == true || m_bShooting == true))
		{
			SetAnim("AmbA", true);
			m_fEndAttack = 0.0f;
			StopCharge();
			StopShoot();
		}
	}
	else if(m_Goal.m_nType != MOVEGOAL_NONE)
	{
		m_Goal.Clear();
		SetAnim("AmbB", true);
	}
}


// The head has the same animations.
void CNightmareFetus::SetAnim(char *pName, bool bLoop)
{
	CBaseAI::SetAnim(pName, bLoop);
	HOBJECT hHead = m_hHead;
	CNightmareHead *pHead = CNightmareHead::FromHandle(hHead);
	if(pHead)
		pHead->SetAnim(pName, bLoop);
}


void CNightmareFetus::OnShotAdded()
{
	m_nShots++;
}


void CNightmareFetus::OnShotRemoved()
{
	m_nShots--;
}


bool CNightmareFetus::IsBusy()
{
	if(m_bEndCharge == true || m_bShooting == true || m_bCharging == true)
		return true;
	return false;
}


bool CNightmareFetus::InRange(HOBJECT hObject)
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


bool CNightmareFetus::CanAttack()
{
	if(m_hTarget && !IsBusy() && m_fTime > m_fNextAttack)
		return InRange(m_hTarget);
	return false;
}


void CNightmareFetus::SelectAttack()
{
	if(RandomInt(0, 100) < 50)
		StartCharge();
	else
		StartShoot();
}


void CNightmareFetus::StartShoot()
{
	m_fEndAttack = m_fTime + 2.2f;
	m_fNextAttack = Random(m_fMinWait, m_fMaxWait) + m_fEndAttack;
	m_bShooting = true;
	SetAnim("AttackA", true);
	SoundInfo sound;
	sound.Play3D(s_Sounds[SND_POWERUP], &m_vPos, 1, SOUNDRADIUS_MEDIUM, 0);
	DVector vSpin;
	vSpin.x = Random(0.0f, 12.566371f) - 6.28318548f;
	vSpin.y = Random(0.0f, 12.566371f) - 6.28318548f;
	vSpin.z = Random(0.0f, 12.566371f) - 6.28318548f;
	AddNodeSprite(this, &vSpin, "#_Brain", "sprites/flares/eyeshot.spr", 0.75f, 0.85f);
}


void CNightmareFetus::Shoot()
{
	DVector vPos, vOffset;
	DRotation rRot;

	g_pServerDE->GetModelNodeTransform(m_hObject, "#_Head", &vPos, &rRot);
	VEC_MULSCALAR(vOffset, g_vUp, 32.0f);
	VEC_ADD(vPos, vPos, vOffset);
	VEC_MULSCALAR(vOffset, m_vForward, 64.0f);
	VEC_ADD(vPos, vPos, vOffset);
	if(CBrainShot::Spawn(m_hObject, 0, m_hTarget, &vPos, m_fShotSpeed, m_fShotDamage, m_fShotTurnRate, "Sprites/flares/eyeshot.spr", false))
		OnShotAdded();
}


void CNightmareFetus::StopShoot()
{
	m_bShooting = false;
	m_bFaceGoal = true;
}


void CNightmareFetus::StartCharge()
{
	SetAnim("ChargeA", false);
	m_bCharging = true;
	m_bStartCharge = true;
	m_nStrafe = STRAFE_NONE;
	m_fChargeStart = m_fTime + 0.467f;
	SoundInfo sound;
	sound.Play3D(s_Sounds[SND_CHARGESTART], &m_vPos, 1, SOUNDRADIUS_MEDIUM, 0);
}


void CNightmareFetus::Charge()
{
	DVector vTarget, vDiff;

	m_bStartCharge = false;
	m_fChargeStart = 0.0f;
	g_pServerDE->GetObjectPos(m_hTarget, &vTarget);
	m_bFaceGoal = false;
	VEC_SUB(vDiff, vTarget, m_vPos);
	m_fChargeEnd = VEC_MAG(vDiff) / (m_fChargeSpeed * FETUS_SPEED) + m_fTime - 0.1f;
	float fScale = 1.0f / VEC_MAG(vDiff);
	VEC_MULSCALAR(m_vCharge, vDiff, fScale);
	SetAnim("ChargeB", true);
}


void CNightmareFetus::EndCharge()
{
	SetAnim("ChargeC", false);
	StopCharge();
	m_fEndAttack = m_fTime + 1.233f;
	m_bSlowDown = true;
	m_bFaceGoal = true;
	m_bEndCharge = true;
}


void CNightmareFetus::StopCharge()
{
	m_bFaceGoal = true;
	m_bCharging = false;
	m_bStartCharge = false;
	m_fChargeEnd = 0.0f;
	m_fChargeStart = 0.0f;
	m_bSlowDown = false;
	m_bEndCharge = false;
}


void CNightmareFetus::Melee()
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
	trace.TraceDir(m_vPos, vDir, 256.0f, 3, FilterObject, (void*)m_hObject, 0x4043);
	if(!trace.m_hObject || trace.m_hObject != m_hTarget)
		return;

	HOBJECT hObject = trace.m_hObject;
	CBaseClass *pObject = CBaseClass::FromHandle(hObject);
	if(!pObject)
		return;

	DamageInfo damage(0, 0);
	damage.m_fDamage = Random(m_fChargeDamage * 0.5f, m_fChargeDamage);
	damage.m_vDir = m_vForward;
	damage.m_vPos = trace.m_vPoint;
	damage.m_hInflictor = 0;
	damage.m_hAttacker = m_hObject;
	damage.m_nType = 1;
	pObject->Unknown20(&damage);

	HOBJECT hPlayer = trace.m_hObject;
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
	if(pPlayer || pObject->Unknown21() == true)
	{
		DVector vPush;
		vPush.x = m_vForward.z;
		vPush.y = 0.0f;
		vPush.z = m_vForward.x;
		VEC_NORM(vPush);
		float fSpeed = Random(500.0f, 1000.0f);
		VEC_MULSCALAR(vPush, vPush, fSpeed);
		vPush.y = Random(250.0f, 1000.0f);
		if(pPlayer)
			pPlayer->AddVelocity(&vPush);
		else
			g_pServerDE->SetVelocity(trace.m_hObject, &vPush);
	}
	SoundInfo sound;
	sound.Play3D(s_Sounds[SND_CHARGEHIT], &m_vPos, 1, SOUNDRADIUS_MEDIUM, 0);
}


void CNightmareFetus::Move()
{
	switch(m_nMode)
	{
		case FETUS_FIGHT:
			UpdateMovement_Fight();
			break;

		case FETUS_DYING:
		case FETUS_NONE:
			UpdateMovement_Stop();
			break;

		case FETUS_EXIT:
			UpdateMovement_Exit();
			break;
	}
}


void CNightmareFetus::UpdateMovement_Fight()
{
	DVector vWant, vCur, vVel;

	if(m_Goal.m_bSet == true && !m_bEndCharge)
	{
		AIPrintf(this, "  HasGoal == DTRUE");
		m_Goal.UpdateDir(m_vPos);
		UpdateStrafe();
		g_pPhysicsLT->GetVelocity(m_hObject, &vCur);

		if(m_bStartCharge == true)
		{
			VEC_COPY(vVel, vCur);
			THIS_MONSTER->ApplyFriction(&vVel, 256.0f, m_fMoveInterval);
		}
		else if(m_bCharging == true && m_hTarget)
		{
			float fSpeed = m_fChargeSpeed * FETUS_SPEED;
			VEC_COPY(vVel, vCur);
			VEC_MULSCALAR(vWant, m_vCharge, fSpeed);
			THIS_MONSTER->AccelerateLimited(vWant, fSpeed, &vVel, 5120.0f, m_fMoveInterval);
		}
		else if(m_Goal.m_nType == MOVEGOAL_ENEMY && m_Goal.m_fDist > 128.0f && m_Goal.m_fDist < 768.0f)
		{
			VEC_COPY(vVel, vCur);
			THIS_MONSTER->ApplyFriction(&vVel, 256.0f, m_fMoveInterval);
		}
		else if(m_Goal.m_nType == MOVEGOAL_ENEMY && m_Goal.m_fDist < 128.0f)
		{
			VEC_COPY(vVel, vCur);
			VEC_MULSCALAR(vWant, m_vForward, -FETUS_SPEED);
			THIS_MONSTER->AccelerateLimited(vWant, FETUS_SPEED, &vVel, 256.0f, m_fMoveInterval);
		}
		else
		{
			VEC_COPY(vVel, vCur);
			vWant.x = m_Goal.GetDir().x * FETUS_SPEED;
			vWant.y = m_Goal.GetDir().y * FETUS_SPEED;
			vWant.z = m_Goal.GetDir().z * FETUS_SPEED;
			THIS_MONSTER->AccelerateLimited(vWant, FETUS_SPEED, &vVel, 1024.0f, m_fMoveInterval);
		}

		if(m_nStrafe && !m_bCharging && !m_bSlowDown)
			Strafe(&vVel);
		if(!m_bCharging && !m_bSlowDown)
		{
			UpdateHeight();
			MoveToHeight(&vVel);
		}
		m_Stuck.SetVel(m_hObject, &vVel);
	}
	else
	{
		AIPrintf(this, "  HasGoal == DFALSE");
		g_pPhysicsLT->GetVelocity(m_hObject, &vCur);
		VEC_COPY(vVel, vCur);
		if(m_bSlowDown == true)
			THIS_MONSTER->ApplyFriction(&vVel, 256.0f, m_fMoveInterval);
		else
		{
			THIS_MONSTER->ApplyFriction(&vVel, 256.0f, m_fMoveInterval);
			vVel.y = vCur.y;
		}
		float fTime = m_fTime;
		m_Stuck.SetVel(m_hObject, &vVel);
		m_Stuck.Reset(&m_vPos, &m_vForward, fTime);
	}
}


void CNightmareFetus::UpdateMovement_Stop()
{
	DVector vCur, vVel;

	g_pServerDE->GetVelocity(m_hObject, &vCur);
	VEC_COPY(vVel, vCur);
	THIS_MONSTER->ApplyFriction(&vVel, 1024.0f, m_fMoveInterval);
	float fTime = m_fTime;
	m_Stuck.SetVel(m_hObject, &vVel);
	m_Stuck.Reset(&m_vPos, &m_vForward, fTime);
}


// It goes to the side if the target looks at it, and at random.
bool CNightmareFetus::ShouldStrafe()
{
	if(m_nStrafe)
		return false;
	if(m_bCharging == true)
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

	DVector vDir(m_vForward.x, 0.0f, m_vForward.z);
	DVector vUp, vRight, vForward;
	DRotation rTarget;
	VEC_NORM(vDir);
	g_pServerDE->GetObjectRotation(m_hTarget, &rTarget);
	g_pServerDE->GetRotationVectors(&rTarget, &vUp, &vRight, &vForward);
	if(VEC_DOT(vForward, vDir) <= -0.9659f)
		return true;
	if(fTime < m_fNextStrafe)
		return false;
	return RandomInt(0, 99) < 30;
}


void CNightmareFetus::StartStrafe()
{
	m_nStrafe = RandomInt(0, 99) >= 50 ? STRAFE_RIGHT : STRAFE_LEFT;
	float fTime = g_pServerDE->GetTime();
	m_fEndStrafe = Random(1.0f, 3.0f) + fTime;
}


void CNightmareFetus::StopStrafe()
{
	SetNextStrafe();
	m_nStrafe = STRAFE_NONE;
}


void CNightmareFetus::SetNextStrafe()
{
	m_fEndStrafe = 0.0f;
	float fWait = Random(1.0f, 3.0f);
	m_fNextStrafe = g_pServerDE->GetTime() + fWait;
}


void CNightmareFetus::Strafe(DVector *pVel)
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


void CNightmareFetus::UpdateStrafe()
{
	if(ShouldStrafe() == true)
		StartStrafe();
	else if(m_nStrafe && g_pServerDE->GetTime() >= m_fEndStrafe)
		StopStrafe();
}


// Selects a new height at random, between the floor and the ceiling.
void CNightmareFetus::UpdateHeight()
{
	if(m_fTime < m_fNextHeight)
		return;

	if(m_Goal.m_nType != MOVEGOAL_LINKSTART && m_Goal.m_nType != MOVEGOAL_LINKEND)
	{
		TraceInfo down;
		DVector vDown, vUp;
		vDown.x = m_vPos.x;
		vDown.y = m_vPos.y - 1024.0f;
		vDown.z = m_vPos.z;
		vUp.x = m_vPos.x;
		vUp.y = m_vPos.y + 1024.0f;
		vUp.z = m_vPos.z;
		down.Trace(m_vPos, vDown, 6, 0, 0, 0x6003);
		TraceInfo up;
		up.Trace(m_vPos, vUp, 6, 0, 0, 0x6003);

		DVector vMin, vMax;
		float fUp = up.m_fFraction * 1024.0f;
		g_pPhysicsLT->GetObjectDims(m_hObject, &vMin, &vMax);
		float fDown = down.m_fFraction * 1024.0f - vMax.y;
		fUp += vMin.y;
		m_fHeight = m_vPos.y - fDown + Random(0.0f, fUp + fDown);

		if(m_hTarget)
		{
			g_pServerDE->GetObjectPos(m_hTarget, &vUp);
			float fDiff = m_fHeight - vUp.y;
			if(fDiff < -384.0f)
				m_fHeight = Random(vUp.y, vUp.y - 384.0f);
			else if(fDiff > 384.0f)
				m_fHeight = Random(vUp.y, vUp.y + 384.0f);
		}

		float fLimit = fUp + m_vPos.y;
		if(fLimit < m_fHeight)
			m_fHeight = fLimit;
		else
		{
			fLimit = m_vPos.y - fDown;
			if(fLimit > m_fHeight)
				m_fHeight = fLimit;
		}
	}
	m_fNextHeight = Random(0.5f, 2.5f) + m_fTime;
}


void CNightmareFetus::MoveToHeight(DVector *pVel)
{
	if(m_Goal.m_nType == MOVEGOAL_LINKSTART || m_Goal.m_nType == MOVEGOAL_LINKEND)
		return;

	if(m_fHeight - 16.0f > m_vPos.y)
		pVel->y = 100.0f;
	else if(m_fHeight + 16.0f < m_vPos.y)
		pVel->y = -100.0f;
}


void CNightmareFetus::OnEyesDead()
{
	m_nStage = 1;
	m_nMode = FETUS_EXIT;
	SetAnim("AmbB", true);
	m_fModeTime = m_fTime + 3.0f;
	m_nExitStage = EXIT_START;
	m_fThinkInterval = 0.001f;
	if(m_EndStage1ScriptObject[0])
		RunScriptObject(m_EndStage1ScriptObject);
}


void CNightmareFetus::UpdateExit()
{
	ResetStuck();

	if(m_nExitStage == EXIT_START)
	{
		m_nMode = FETUS_EXIT;
		SetAnim("Awaken", true);
		m_nExitStage = EXIT_AWAKEN;
		m_fModeTime = m_fTime + 3.0f;
		ResetStuck();
	}
	else if(m_nExitStage == EXIT_AWAKEN)
	{
		if(m_fTime >= m_fModeTime)
		{
			m_nExitStage = EXIT_MOVE;
			m_fModeTime = m_fTime + 10.0f;
			SetAnim("AmbA", true);
			ObjectList *pList = g_pServerDE->FindNamedObjects("WombExit");		// retail does not free the list
			if(pList && pList->m_nInList > 0 && pList->m_pFirstLink)
			{
				DVector vPos;
				g_pServerDE->GetObjectPos(pList->m_pFirstLink->m_hObject, &vPos);
				m_Goal.Set(MOVEGOAL_POS, vPos, 0, 32.0f);
			}
		}
	}
	else if(m_nExitStage == EXIT_MOVE)
	{
		m_Goal.UpdateDir(m_vPos);
		if(m_fTime >= m_fModeTime || m_Goal.m_fDist < m_Goal.m_fRadius)
		{
			m_nMode = FETUS_FIGHT;
			m_fThinkInterval = 0.1f;
		}
	}
}


void CNightmareFetus::UpdateMovement_Exit()
{
	if(m_nExitStage == EXIT_MOVE)
	{
		DVector vCur, vVel, vWant;

		m_Goal.UpdateDir(m_vPos);
		g_pPhysicsLT->GetVelocity(m_hObject, &vCur);
		VEC_COPY(vVel, vCur);
		VEC_MULSCALAR(vWant, m_vForward, 100.0f);
		THIS_MONSTER->AccelerateLimited(vWant, 100.0f, &vVel, 64.0f, m_fMoveInterval);
		m_Stuck.SetVel(m_hObject, &vVel);
	}
	else
		UpdateMovement_Stop();
}


void CNightmareFetus::StartDeath()
{
	SetAnim("Death", false);
	m_nMode = FETUS_DYING;
	float fTime = g_pServerDE->GetTime();
	m_fThinkInterval = 0.001f;
	m_fModeTime = fTime + 3.25f;
}


void CNightmareFetus::UpdateDeath()
{
	if(m_fTime >= m_fModeTime)
	{
		m_fThinkInterval = 0.1f;
		Explode();
	}
}


// The head flies up, and the body becomes parts.
void CNightmareFetus::Explode()
{
	if(m_EndStage2ScriptObject[0])
		RunScriptObject(m_EndStage2ScriptObject);
	if(m_hHeadAttachment)
	{
		g_pServerDE->RemoveAttachment(m_hHeadAttachment);
		m_hHeadAttachment = 0;
	}
	SoundInfo sound;
	sound.Play3D(s_Sounds[SND_BIGSPLAT], &m_vPos, 2, SOUNDRADIUS_LARGE, 0);

	DVector vVel, vMin, vMax, vPos;
	DRotation rRot;
	VEC_MULSCALAR(vVel, g_vUp, 500.0f);
	g_pServerDE->SetVelocity(m_hHead, &vVel);
	g_pPhysicsLT->SetClipFlags(m_hHead, 3);
	g_pPhysicsLT->SetClipToFlags(m_hHead, 0x4001);
	VEC_SET(vMin, -40.0f, -16.0f, -40.0f);
	VEC_SET(vMax, 40.0f, 40.0f, 40.0f);
	g_pPhysicsLT->SetObjectDims(m_hHead, &vMin, &vMax, 0);
	g_pServerDE->GetModelNodeTransform(m_hObject, "#_Head", &vPos, &rRot);
	g_pPhysicsLT->MoveObject(m_hHead, &vPos, 1);
	SetFlags(m_hHead, GetFlags(m_hHead) | 0x2000);

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->Physics()->GetObjectDims(m_hObject, &vMin, &vMax);
	AddGibEffect(&vPos, &vMin, &vMax, 1.0f);
	if(g_GibDetail.m_nGibs > 0)
	{
		DVector vBody, vUp, vRight, vForward, vGib;

		ROT_INIT(rRot);
		g_pServerDE->Physics()->GetVelocity(m_hObject, &vBody);
		int nGibs = RandomInt(6, 20);
		for(int i=0; i < nGibs; i++)
		{
			vVel.x = Random(0.0f, 2.0f) - 1.0f;
			vVel.y = Random(0.0f, 2.0f) - 1.0f;
			vVel.z = Random(0.0f, 2.0f) - 1.0f;
			VEC_NORM(vVel);
			vVel.x *= Random(50.0f, 500.0f);
			vVel.y *= Random(50.0f, 500.0f);
			vVel.z *= Random(50.0f, 500.0f);
			VEC_ADD(vVel, vVel, vBody);
			float fScale = Random(1.0f, 3.0f);
			AddGib(m_hObject, &vPos, &vMin, &vMax, &vVel, fScale, 30.0f, m_nBlood, true);
		}

		g_pServerDE->GetObjectRotation(m_hObject, &rRot);
		g_pServerDE->GetRotationVectors(&rRot, &vUp, &vRight, &vForward);

		VEC_MULSCALAR(vGib, vRight, 64.0f);
		VEC_ADD(vGib, vGib, vPos);
		float fSpeed = Random(200.0f, 400.0f);
		VEC_MULSCALAR(vVel, vRight, fSpeed);
		SpawnGib("models/gibs/nightmare_rarm.abc", GIB_SKIN, m_hObject, &vGib, &vVel, &rRot, 1.0f, 1, 30.0f, BLOOD_RED, true);

		VEC_MULSCALAR(vGib, vRight, -64.0f);
		VEC_ADD(vGib, vGib, vPos);
		fSpeed = -Random(200.0f, 400.0f);
		VEC_MULSCALAR(vVel, vRight, fSpeed);
		SpawnGib("models/gibs/nightmare_lhand.abc", GIB_SKIN, m_hObject, &vGib, &vVel, &rRot, 1.0f, 1, 30.0f, BLOOD_RED, true);

		DVector vDown;
		VEC_MULSCALAR(vGib, vRight, 64.0f);
		VEC_ADD(vGib, vGib, vPos);
		VEC_MULSCALAR(vDown, vUp, -32.0f);
		VEC_ADD(vGib, vGib, vDown);
		fSpeed = Random(200.0f, 400.0f);
		VEC_MULSCALAR(vVel, vRight, fSpeed);
		SpawnGib("models/gibs/nightmare_leg.abc", GIB_SKIN, m_hObject, &vGib, &vVel, &rRot, 1.0f, 1, 30.0f, BLOOD_RED, true);
	}
	g_pServerDE->RemoveObject(m_hObject);
}


// Retail does not call the function of the base class here.
void CNightmareFetus::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageString(hWrite, m_EndStage1ScriptObject);
	g_pServerDE->WriteToMessageString(hWrite, m_EndStage2ScriptObject);
}


void CNightmareFetus::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	strcpy(m_EndStage1ScriptObject, g_pServerDE->ReadFromMessageString(hRead));
	strcpy(m_EndStage2ScriptObject, g_pServerDE->ReadFromMessageString(hRead));
}
