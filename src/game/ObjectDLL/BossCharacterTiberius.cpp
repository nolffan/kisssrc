// BossCharacterTiberius.cpp -- the body of the boss Tiberius.
//
// object.lto 0x100246d0 to 0x10028a60. The names are ours, but for the names
// of the classes.
//
// Tiberius walks on the floor and on a net, and jumps from one to the other.

#include "BossTiberius.h"
#include "BossEffectBattlePoint.h"
#include "CharMgr.h"
#include "Crate.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "Random.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "Sound.h"
#include "Trace.h"

// Gives false for the object that is pUserData.
DBOOL	RayFilter(HOBJECT hObject, void *pUserData);			// 0x10102730

#define SND_DIR				"sounds/monsters/tiberius/"
#define WALK_SPEED			450.0f
#define NET_RADIUS			384.0f
#define NET_EDGE			375.0f
#define NUM_ACTIONS			5


BEGIN_CLASS(CBossCharacterTiberius)
END_CLASS_DEFAULT_FLAGS(CBossCharacterTiberius, CBossCharacter, NULL, NULL, CF_HIDDEN)

IMPLEMENT_GAMECLASS(CBossCharacterTiberius)


static DamageBar	s_DamageBar(2, 4000.0f, "Tiberius", 999.0f);		// 0x101508d8

// The order of the actions. SelectAction changes it at random.
static int	s_nOrder[NUM_ACTIONS] = {2, 4, 0, 3, 1};			// 0x1012c820


CBossCharacterTiberius::CBossCharacterTiberius()
{
	m_pWalker = BossWalker::Create(this);
	if(!m_pWalker)
		return;

	m_pWalker->SetParams(WALK_SPEED, 6.28318548f, 0.628318548f, 1500.0f);
	m_pWalker->SetGravity(false);

	m_fMaxHealth = 4000.0f;
	m_fTurnScale = 1.0f;
	m_fDamageScale = 1.0f;
	switch(g_nDifficulty)
	{
		case 0:
		case 1:
			m_fMaxHealth = 2000.0f;
			m_fTurnScale = 0.5f;
			m_fDamageScale = 0.5f;
			break;

		case 4:
			m_fDamageScale = 1.5f;
			break;
	}
	m_fHealth = m_fMaxHealth;
	s_DamageBar.m_fMax = m_fMaxHealth;
	m_bOnNet = false;
	m_NextJump.Start(Random(5.0f, 10.0f));
	m_BreathTimer.Start(Random(1.0f, 3.0f));
	m_fPhase = 1.0f;
	m_pMgr = 0;
	m_pOtherMgr = 0;
	m_bFarNode = false;
	m_nWhips = 0;
	m_pTarget = 0;
}


CBossCharacterTiberius::~CBossCharacterTiberius()
{
	if(m_pWalker)
	{
		delete m_pWalker;
		m_pWalker = 0;
	}
}


CBossCharacterTiberius* CBossCharacterTiberius::Spawn(DVector *pPos, DRotation *pRot, CBossControllerTiberius *pController)
{
	ObjectCreate create((DBYTE)OT_MODEL);

	create.SetFilename("models\\creatures\\tiberius.abc");
	*create.m_pFlags = 0x82081;
	create.m_pScale->x = create.m_pScale->y = create.m_pScale->z = 1.0f;
	create.SetSkinName("skins\\creatures\\tiberius.dtx");
	*create.m_pPos = *pPos;
	*create.m_pRotation = *pRot;
	return Create(&create);
}


void CBossCharacterTiberius::InitialUpdate(int nType)
{
	CBossCharacter::InitialUpdate(nType);
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);

	m_hStand = g_pServerDE->GetAnimIndex(m_hObject, "amba");
	m_hWalk = g_pServerDE->GetAnimIndex(m_hObject, "walk");
	m_hDeath = g_pServerDE->GetAnimIndex(m_hObject, "death");
	m_hAttackA = g_pServerDE->GetAnimIndex(m_hObject, "attacka");
	m_hAttackB = g_pServerDE->GetAnimIndex(m_hObject, "attackb");
	m_hAttackC = g_pServerDE->GetAnimIndex(m_hObject, "attackc");
	m_hJumpA = g_pServerDE->GetAnimIndex(m_hObject, "jumpa");
	m_hJumpB = g_pServerDE->GetAnimIndex(m_hObject, "jumpb");
	m_hChargeStart = g_pServerDE->GetAnimIndex(m_hObject, "chargestart");
	m_hChargeLoop = g_pServerDE->GetAnimIndex(m_hObject, "chargeloop");
	m_hChargeEnd = g_pServerDE->GetAnimIndex(m_hObject, "chargeend");
	m_hPain = g_pServerDE->GetAnimIndex(m_hObject, "pain");

	SetState(TIBERIUS_WAIT);
	SetClipFlags(0x42);
	SetClipToFlags(0x21);
	DVector vMax(40.0f, 80.0f, 40.0f);
	DVector vMin(-40.0f, -110.0f, -40.0f);
	g_pServerDE->Physics()->SetObjectDims(m_hObject, &vMin, &vMax, 0);
	m_fFeet = 5.0f - vMin.y;

	ObjectMessage msg(this);
	msg.WriteByte(0x59);
	msg.WriteByte(0);
	m_nFrames = 0;
	m_fPlayerFeet = 0.0f;
	m_bReady = false;
}


void CBossCharacterTiberius::Update()
{
	if(!m_bReady)
	{
		DVector vNode;
		CBossNode *pNode = g_BossNodeMgrs.m_pMgrs[0]->GetFirst();
		if(!pNode)
		{
			g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
			return;
		}
		g_pServerDE->GetObjectPos(pNode->m_hObject, &vNode);
		m_fFloorY = vNode.y + m_fFeet;

		pNode = g_BossNodeMgrs.m_pMgrs[1]->GetFirst();
		if(!pNode)
		{
			g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
			return;
		}
		g_pServerDE->GetObjectPos(pNode->m_hObject, &vNode);
		m_fNetY = vNode.y + m_fFeet;

		FindJumpNodes(0);
		FindJumpNodes(1);

		HOBJECT hPlayer = 0;
		GetPlayerObject(&hPlayer);
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer)
		{
			DVector vMin, vMax;
			g_pServerDE->Physics()->GetObjectDims(pPlayer->m_hObject, &vMin, &vMax);
			m_fPlayerFeet = -vMin.y;
		}

		pNode = g_BossNodeMgrs.m_pMgrs[1]->FindByName("tnode0_netcenter");
		if(!pNode)
		{
			g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
			return;
		}
		g_pServerDE->GetObjectPos(pNode->m_hObject, &m_vNetCenter);
		m_bReady = true;
	}

	m_nFrames++;
	float fTime = g_pServerDE->GetFrameTime();

	// Retail does not update m_BreathTimer.
	m_NextWhip.Update(fTime);
	m_NextJump.Update(fTime);
	m_NextPush.Update(fTime);
	m_NextSwing.Update(fTime);
	m_NextCharge.Update(fTime);
	m_WhipTurn.Update(fTime);
	m_NextPain.Update(fTime);

	m_vOldPos = m_vPos;
	g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
	GetPlayerPos(&m_vPlayer);
	if(!m_pMgr || !m_pOtherMgr)
		SelectLevel();

	m_fSpeed = LineLength(m_vOldPos.x - m_vPos.x, m_vOldPos.y - m_vPos.y, m_vOldPos.z - m_vPos.z) / fTime;
	m_fPlayerDist = LineLengthXZ2(m_vPlayer.x - m_vPos.x, m_vPlayer.z - m_vPos.z);
	m_bSeePlayer = CanSeePlayer();
	m_fPhasePart = m_fPhase * (1.0f/3.0f);

	switch(m_nState)
	{
		case TIBERIUS_WALK:
			UpdateWalk(fTime);
			break;

		case TIBERIUS_SWING:
			UpdateSwing(fTime);
			break;

		case TIBERIUS_WHIP:
			UpdateWhip(fTime);
			break;

		case TIBERIUS_GRAB:
			UpdateGrab(fTime);
			break;

		case TIBERIUS_JUMP:
			UpdateJump(fTime);
			break;

		case TIBERIUS_CHARGE:
			UpdateCharge(fTime);
			break;

		case TIBERIUS_PAIN:
			UpdatePain(fTime);
			break;
	}

	if(m_nState)
		SelectAction();

	if(!m_BreathTimer.IsActive())
	{
		SoundInfo sound;
		char sName[128];
		sprintf(sName, SND_DIR "breath%d.wav", RandomInt(3) + 1);
		sound.Play3D(sName, &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
		m_BreathTimer.Start(Random(4.0f, 10.0f));
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


// Tiberius breaks the crates.
void CBossCharacterTiberius::TouchNotify(ObjectRef hObject, float fForce)
{
	CCrate *pCrate = CCrate::FromHandle(hObject.m_hObject);
	if(pCrate)
	{
		DamageInfo damage(100.0f, &DVector(0.0f, 1.0f, 0.0f), &m_vPos, m_hObject, m_hObject, 0, 0);
		pCrate->Unknown20(&damage);
	}
}


void CBossCharacterTiberius::SelectAction()
{
	int i;

	if(m_bSeePlayer)
	{
		for(i=0; i < 5; i++)
		{
			int n1 = RandomInt(NUM_ACTIONS-1);
			int n2 = n1 + 2;
			if(n2 > NUM_ACTIONS-1)
				n2 -= NUM_ACTIONS-1;			// retail: not NUM_ACTIONS
			s_nOrder[n1] ^= s_nOrder[n2];
			s_nOrder[n2] ^= s_nOrder[n1];
			s_nOrder[n1] ^= s_nOrder[n2];
		}

		for(i=0; i < NUM_ACTIONS; i++)
		{
			if(s_nOrder[0] == i)
			{
				if(TryPush())
					return;
			}
			else if(s_nOrder[1] == i)
			{
				if(TrySwing())
					return;
			}
			else if(s_nOrder[2] == i)
			{
				if(TryWhip())
					return;
			}
			else if(s_nOrder[3] == i)
			{
				if(TryGrab())
					return;
			}
			else if(s_nOrder[4] == i)
			{
				if(TryCharge())
					return;
			}
		}
	}

	if(!TryJump())
		StartWalk();
}


bool CBossCharacterTiberius::StartWalk()
{
	if(m_nState != TIBERIUS_STAND)
		return false;

	CBossNode *pNode = 0;
	if(IsPlayerOnLevel())
	{
		pNode = m_pMgr->FindNextNode(&m_vPos, &m_vPlayer);
		m_pTarget = 0;
	}
	else if(m_bOnNet)
	{
		if(m_bFarNode)
		{
			pNode = m_pMgr->FindFarthest(&m_vPos, 99999.0f);
			if(pNode && !RandomInt(pNode->m_nLinks))
				pNode = pNode->m_Links[RandomInt(pNode->m_nLinks)];
		}
		else
			pNode = m_pMgr->FindNextNode(&m_vPos, &m_vPlayer);
	}
	else
	{
		// Goes to a node from which it can jump to the net.
		if(m_nJumpNodes[m_nLevel])
		{
			if(!m_pTarget)
				m_pTarget = m_pJumpNodes[m_nLevel][RandomInt(m_nJumpNodes[m_nLevel] - 1)];
			if(m_pTarget)
			{
				DVector vTarget;
				g_pServerDE->GetObjectPos(m_pTarget->m_hObject, &vTarget);
				pNode = m_pMgr->FindNextNode(&m_vPos, &vTarget);
				m_NextJump.SetActive(false);
			}
		}
	}

	m_bFarNode ^= 1;
	if(!pNode)
		return false;

	g_pServerDE->GetObjectPos(pNode->m_hObject, &m_vGoal);
	WalkTo(&m_vGoal);
	return true;
}


void CBossCharacterTiberius::UpdateWalk(float fTime)
{
	m_pWalker->Update(fTime);
	if(m_pWalker->IsArrived())
		SetState(TIBERIUS_STAND);
}


void CBossCharacterTiberius::WalkTo(DVector *pPos)
{
	SetState(TIBERIUS_WALK);
	DVector vGoal = *pPos;
	if(m_bOnNet)
		vGoal.y = m_fNetY;
	else
		vGoal.y = m_fFloorY;
	m_pWalker->SetGoal(&vGoal);
	m_pWalker->m_fSpeed = WALK_SPEED;
	m_pWalker->m_fTurnRate = 6.28318548f;
}


bool CBossCharacterTiberius::TrySwing()
{
	if(m_nState == TIBERIUS_STAND || m_nState == TIBERIUS_WALK)
	{
		if(!m_NextSwing.IsActive() && IsPlayerOnLevel() && m_fPlayerDist <= 256.0f && GetPlayerHeightAbs() <= 92.0f)
		{
			SetState(TIBERIUS_SWING);
			m_NextSwing.Start(2.0f);
			SoundInfo sound;
			sound.Play3D(SND_DIR "preattack1.wav", &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
			return true;
		}
	}
	return false;
}


// The swing pushes the player to the right of Tiberius.
void CBossCharacterTiberius::HitPlayer()
{
	if(m_fPlayerDist <= 256.0f && GetPlayerHeightAbs() <= 92.0f)
	{
		Rotation rRot;
		DVector vForward, vUp, vRight, vVel;
		g_pServerDE->GetObjectRotation(m_hObject, &rRot);
		rRot.GetVectors(&vForward, &vUp, &vRight);
		vVel.x = vRight.x * 1000.0f;
		vVel.y = 600.0f;
		vVel.z = vRight.z * 1000.0f;

		HOBJECT hPlayer = 0;
		GetPlayerObject(&hPlayer);
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer)
			pPlayer->AddVelocity(&vVel);
		SoundInfo sound;
		sound.Play3D(SND_DIR "swing.wav", &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
		CBossControllerTiberius::DamagePlayer(m_fDamageScale * 40.0f, &m_hObject);
	}
}


void CBossCharacterTiberius::UpdateSwing(float fTime)
{
	m_pWalker->SetGoal(&m_vPos);
	m_pWalker->LookAt(&m_vPlayer);
	m_pWalker->Update(fTime);
	if(m_Anim.Update(this))
		SetState(TIBERIUS_STAND);
}


// Only for the net.
bool CBossCharacterTiberius::TryWhip()
{
	if(m_nState != TIBERIUS_STAND && m_nState != TIBERIUS_WALK)
		return false;
	if(m_NextWhip.IsActive())
		return false;
	if(!m_bOnNet)
		return false;
	if(!IsFacingPlayer(0.866f))
		return false;

	SetState(TIBERIUS_WHIP);
	if(!m_nWhips)
		m_nWhips = 3;
	SoundInfo sound;
	sound.Play3D(SND_DIR "preattack2.wav", &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
	return true;
}


void CBossCharacterTiberius::UpdateWhip(float fTime)
{
	if(!m_WhipTurn.IsActive())
	{
		m_vGoal = m_vPlayer;
		TurnToGoal(6.28318548f);
		m_WhipTurn.Start((3.0f - m_fPhase) * 0.2f);
	}

	if(m_Anim.Update(this))
	{
		m_NextWhip.Start(Random(2.0f, 4.0f));
		SetState(TIBERIUS_STAND);
		if(m_nWhips)
		{
			m_nWhips--;
			SetState(TIBERIUS_WHIP);
			m_vGoal = m_vPlayer;
		}
	}
}


void CBossCharacterTiberius::WhipAttack()
{
	if(!m_bSeePlayer)
	{
		m_Anim.StopOnce(this);
		SetState(TIBERIUS_STAND);
		return;
	}

	Rotation rWhip;
	DVector vWhip;
	g_pServerDE->GetModelNodeTransform(m_hObject, "#whip1", &vWhip, &rWhip);

	HMESSAGEWRITE hMessage = g_pServerDE->StartInstantSpecialEffectMessage(&vWhip);
	g_pServerDE->WriteToMessageByte(hMessage, 0x40);
	g_pServerDE->WriteToMessageByte(hMessage, 2);
	g_pServerDE->WriteToMessageByte(hMessage, 0xff);
	g_pServerDE->WriteToMessageVector(hMessage, &vWhip);
	g_pServerDE->WriteToMessageVector(hMessage, &m_vGoal);
	g_pServerDE->WriteToMessageVector(hMessage, &DVector(0.0f, 1.0f, 0.0f));
	g_pServerDE->WriteToMessageDWord(hMessage, (DDWORD)-1);
	g_pServerDE->WriteToMessageByte(hMessage, 0);
	g_pServerDE->EndMessage(hMessage);

	SoundInfo sound;
	sound.Play3D(SND_DIR "whipcrack.wav", &m_vGoal, 1, SOUNDRADIUS_LARGE, 0);

	float fDist = LineLength(m_vGoal.x - m_vPlayer.x, m_vGoal.y - m_vPlayer.y, m_vGoal.z - m_vPlayer.z);
	if(fDist < 128.0f)
		CBossControllerTiberius::DamagePlayer((1.0f - fDist * (1.0f/128.0f)) * 50.0f * m_fDamageScale, &m_hObject);
}


bool CBossCharacterTiberius::TryGrab()
{
	if(m_nState == TIBERIUS_STAND || m_nState == TIBERIUS_WALK)
	{
		if(!m_NextWhip.IsActive() && m_fPlayerDist >= 256.0f && IsPlayerOnLevel() && GetPlayerHeight() >= 0.0f && IsFacingPlayer(0.866f))
		{
			StartGrab();
			SoundInfo sound;
			sound.Play3D(SND_DIR "preattack3.wav", &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
			return true;
		}
	}
	return false;
}


void CBossCharacterTiberius::UpdateGrab(float fTime)
{
	m_pWalker->SetGoal(&m_vPos);
	m_pWalker->LookAt(&m_vPlayer);
	m_pWalker->Update(fTime);
	switch(m_nGrabStage)
	{
		case GRAB_PULL:
			m_pWalker->SetGoal(&m_vPos);
			m_pWalker->LookAt(&m_vPlayer);
			m_pWalker->Update(fTime);
			UpdatePull(fTime);
			break;

		case GRAB_OUT:
			UpdateRopeOut(fTime);
			break;
	}

	if(m_Anim.Update(this))
	{
		m_NextWhip.Start(Random(2.0f, 4.0f));
		SetState(TIBERIUS_STAND);
	}
}


void CBossCharacterTiberius::StartGrab()
{
	SetState(TIBERIUS_GRAB);
	m_Anim.PlayOnce(m_hAttackC, this);
	m_Anim.SetLooping(m_hStand, this);
	m_nGrabStage = GRAB_START;
}


void CBossCharacterTiberius::StopGrab()
{
	m_Anim.StopOnce(this);
	m_NextWhip.Start(Random(2.0f, 4.0f));
	SetState(TIBERIUS_STAND);
}


void CBossCharacterTiberius::ThrowRope()
{
	if(!m_bSeePlayer)
	{
		StopGrab();
		return;
	}

	m_nGrabStage = GRAB_OUT;
	CBossEffectBattlePoint *pRope = CBossEffectBattlePoint::Spawn(0x59, 1);
	if(!pRope)
	{
		StopGrab();
		return;
	}
	m_hRope.Set(pRope->m_hObject);
	m_vGrab = m_vPlayer;
	m_RopeTime.Start(0.233f);
	UpdateRopeOut(0.0f);
}


void CBossCharacterTiberius::UpdateRopeOut(float fTime)
{
	Rotation rWhip;
	DVector vWhip, vRope;

	float fPart = m_RopeTime.GetFraction(fTime);
	g_pServerDE->GetModelNodeTransform(m_hObject, "#Whip12", &vWhip, &rWhip);
	vRope.x = (m_vGrab.x - vWhip.x) * fPart + vWhip.x;
	vRope.y = (m_vGrab.y - vWhip.y) * fPart + vWhip.y;
	vRope.z = (m_vGrab.z - vWhip.z) * fPart + vWhip.z;
	g_pServerDE->SetObjectPos(m_hRope, &vRope);
	if(fPart == 1.0f)
		GrabPlayer();
}


void CBossCharacterTiberius::UpdatePain(float fTime)
{
	if(m_Anim.Update(this))
	{
		m_NextPain.Start(Random(1.5f, 3.0f));
		SetState(TIBERIUS_STAND);
	}
}


bool CBossCharacterTiberius::TryJump()
{
	if(m_nState != TIBERIUS_STAND && m_nState != TIBERIUS_WALK)
		return false;
	if(m_NextJump.IsActive())
		return false;
	if(!FindJumpNode(m_nLevel, m_vPos, 64.0f))
		return false;
	CBossNode *pNode = FindJumpNode(m_nOtherLevel, m_vPos, 512.0f);
	if(!pNode)
		return false;
	if(m_bOnNet && IsPlayerOnLevel())
		return false;

	g_pServerDE->GetObjectPos(pNode->m_hObject, &m_vLand);
	m_vLand.y = m_fFeet + m_vLand.y;
	SetState(TIBERIUS_JUMP);
	return true;
}


void CBossCharacterTiberius::UpdateJump(float fTime)
{
	Rotation rRot;
	DVector vForward, vNew;
	Direction vDir;

	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	rRot.GetForward(&vForward);
	(DVector&)vDir = m_vLand - m_vPos;
	vDir.y = 0.0f;
	vDir.NormalizeXZ();
	if(vDir.DotRef(vForward) < 0.9f)
	{
		TurnDirection(&vForward, &vDir, 6.28318548f, 0.2f, &vNew);
		rRot.Align(&vNew, &g_vUp);
		g_pServerDE->SetObjectRotation(m_hObject, &rRot);
	}

	if(!m_JumpTime.IsActive())
		return;

	if(m_JumpTime.GetFraction(fTime) >= 0.7f)
		m_Anim.PlayOnce(m_hJumpB, this);
	if(m_JumpTime.IsActive())
	{
		m_Jump.GetPos(m_JumpTime.GetElapsed(), &vNew);
		g_pServerDE->Physics()->MoveObject(m_hObject, &vNew, 0);
	}
	else
	{
		SelectLevel();
		float fWait;
		if(m_bOnNet)
		{
			fWait = Random(3.0f, 6.0f);
			m_vPos.y = m_fNetY;
		}
		else
		{
			fWait = Random(4.0f, 8.0f);
			m_vPos.y = m_fFloorY;
		}
		g_pServerDE->SetObjectPos(m_hObject, &m_vPos);
		m_NextJump.Start(fWait);
		m_Anim.StopOnce(this);
		SetState(TIBERIUS_STAND);
	}
}


// Pushes a player who is very near.
bool CBossCharacterTiberius::TryPush()
{
	if(m_nState == TIBERIUS_STAND || m_nState == TIBERIUS_WALK)
	{
		if(!m_NextPush.IsActive() && m_fPlayerDist <= 70.0f && GetPlayerHeightAbs() <= 92.0f && IsPlayerOnLevel())
		{
			Direction vDir;
			DVector vVel;

			// Retail uses the direction from the player to Tiberius.
			m_NextPush.Start(0.2f);
			(DVector&)vDir = m_vPos - m_vPlayer;
			vDir.Normalize();
			vVel.x = vDir.x * 600.0f;
			vVel.y = 200.0f;
			vVel.z = vDir.z * 600.0f;

			HOBJECT hPlayer = 0;
			GetPlayerObject(&hPlayer);
			CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
			if(pPlayer)
				pPlayer->AddVelocity(&vVel);
			SoundInfo sound;
			sound.Play3D(SND_DIR "preattack4.wav", &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
			return true;
		}
	}
	return false;
}


bool CBossCharacterTiberius::TryCharge()
{
	if(m_nState != TIBERIUS_STAND && m_nState != TIBERIUS_WALK)
		return false;
	if(m_NextCharge.IsActive())
		return false;
	if(!CanCharge())
		return false;

	SetState(TIBERIUS_CHARGE);
	m_nChargeStage = CHARGE_START;
	SoundInfo sound;
	sound.Play3D(SND_DIR "charge.wav", &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
	return true;
}


bool CBossCharacterTiberius::CanCharge()
{
	if(!IsPlayerOnLevel())
		return false;
	if(!m_pMgr->FindNearest(&m_vPlayer, 384.0f))
		return false;
	if(m_bOnNet)
	{
		if(LineLength(m_vNetCenter.x - m_vPlayer.x, m_vNetCenter.y - m_vPlayer.y, m_vNetCenter.z - m_vPlayer.z) > NET_RADIUS)
			return false;
	}

	m_pWalker->SetGoal(&m_vPlayer);
	m_pWalker->m_fSpeed = 1350.0f;
	m_pWalker->m_fTurnRate = m_fTurnScale * 18.849556f;
	return true;
}


// 0x10026ac0
static void SubVec(DVector *pOut, DVector *pA, DVector *pB)
{
	pOut->x = pA->x - pB->x;
	pOut->y = pA->y - pB->y;
	pOut->z = pA->z - pB->z;
}


void CBossCharacterTiberius::UpdateCharge(float fTime)
{
	if(m_Anim.Update(this))
	{
		switch(m_nChargeStage)
		{
			case CHARGE_END:
				m_NextCharge.Start(Random(2.0f, 6.0f));
				SetState(TIBERIUS_STAND);
				break;

			case CHARGE_START:
				m_Anim.SetLooping(m_hChargeLoop, this);
				m_nChargeStage = CHARGE_RUN;
				break;
		}
		return;
	}

	Direction vCenter;
	SubVec(&vCenter, &m_vPlayer, &m_vNetCenter);
	float fDist = vCenter.DotRef(vCenter);
	if(fDist <= 0.00001)
		fDist = 0.0f;
	else
		fDist = (float)sqrt(fDist);

	switch(m_nChargeStage)
	{
		case CHARGE_END:
		{
			// Keeps the body on the net.
			if(m_bOnNet && fDist > NET_RADIUS && m_pWalker->m_fSpeed != 0.0f)
			{
				Direction vDir;
				(DVector&)vDir = m_vPos - m_vNetCenter;
				vDir.Normalize();
				m_vPos = vDir * NET_EDGE + m_vNetCenter;
				m_vPos.y = m_fNetY;
				g_pServerDE->SetObjectPos(m_hObject, &m_vPos);
				m_pWalker->m_fSpeed = 0.0f;
				m_pWalker->m_fTurnRate = 6.28318548f;
			}
			m_pWalker->Update(fTime);
			break;
		}

		case CHARGE_RUN:
		{
			bool bStop = false;
			if(!CanCharge())
			{
				bStop = true;
				m_pWalker->m_fSpeed = 45.0f;
				m_pWalker->m_fTurnRate = 6.28318548f;
			}
			if(GetChargeDist() > m_fPlayerDist)
			{
				bStop = true;
				m_pWalker->m_fSpeed = 112.5f;
				m_pWalker->m_fTurnRate = 6.28318548f;
			}
			if(m_bOnNet && fDist > NET_RADIUS)
			{
				Direction vDir;
				(DVector&)vDir = m_vPos - m_vNetCenter;
				vDir.Normalize();
				m_vPos = vDir * NET_EDGE + m_vNetCenter;
				m_vPos.y = m_fNetY;
				g_pServerDE->SetObjectPos(m_hObject, &m_vPos);
				bStop = true;
				m_pWalker->m_fSpeed = 0.0f;
				m_pWalker->m_fTurnRate = 1.57079637f;
			}
			m_pWalker->Update(fTime);
			bStop |= m_pWalker->IsArrived();
			if(bStop)
			{
				m_Anim.PlayOnce(m_hChargeEnd, this);
				m_Anim.SetLooping(m_hStand, this);
				m_nChargeStage = CHARGE_END;
			}
			break;
		}
	}
}


void CBossCharacterTiberius::ChargeHit()
{
	if(GetChargeDist() > m_fPlayerDist)
	{
		Rotation rRot;
		DVector vForward, vVel;
		g_pServerDE->GetObjectRotation(m_hObject, &rRot);
		rRot.GetForward(&vForward);
		vVel = vForward * 400.0f;
		vVel.y = 1000.0f;

		HOBJECT hPlayer = 0;
		GetPlayerObject(&hPlayer);
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer)
			pPlayer->AddVelocity(&vVel);
		CBossControllerTiberius::DamagePlayer(((1.0f - m_fPlayerDist / GetChargeDist()) * 20.0f + 60.0f) * m_fDamageScale, &m_hObject);
		SoundInfo sound;
		sound.Play3D(SND_DIR "impact.wav", &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
	}
}


void CBossCharacterTiberius::Start()
{
	m_nState = TIBERIUS_STAND;
	GoToFirstNode();
	ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
}


bool CBossCharacterTiberius::IsPlayerOnLevel()
{
	float fHeight = GetPlayerHeight();
	if(m_bOnNet && fHeight >= 0.0f)
		return true;

	return fabs(fHeight) < 150.0f;
}


// There is no sound on the net.
void CBossCharacterTiberius::PlayStep()
{
	if(!m_bOnNet)
	{
		SoundInfo sound;
		char sName[128];
		sprintf(sName, SND_DIR "step%d.wav", RandomInt(5) + 1);
		sound.Play3D(sName, &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
	}
}


float CBossCharacterTiberius::GetPlayerHeight()
{
	return (m_vPlayer.y - m_fPlayerFeet) - (m_vPos.y - m_fFeet);
}


float CBossCharacterTiberius::GetPlayerHeightAbs()
{
	return (float)fabs((m_vPlayer.y - m_fPlayerFeet) - (m_vPos.y - m_fFeet));
}


// Retail uses half of the difference of the two heights, not the center.
void CBossCharacterTiberius::SelectLevel()
{
	int nLevel = (m_fNetY - m_fFloorY) * 0.5f > m_vPos.y ? 0 : 1;

	m_nLevel = nLevel;
	m_nOtherLevel = nLevel ^ 1;
	m_pMgr = g_BossNodeMgrs.m_pMgrs[m_nLevel];
	m_pOtherMgr = g_BossNodeMgrs.m_pMgrs[m_nOtherLevel];
	m_bOnNet = m_nLevel != 0;
}


void CBossCharacterTiberius::FindJumpNodes(int nLevel)
{
	m_nJumpNodes[nLevel] = 0;
	for(CBossNode *pNode = g_BossNodeMgrs.m_pMgrs[nLevel]->GetFirst(); pNode; pNode = g_BossNodeMgrs.m_pMgrs[nLevel]->GetNext())
	{
		if(((tiberiusNode_t*)pNode)->m_bJump)
		{
			if(m_nJumpNodes[nLevel] >= MAX_TIBERIUSJUMPNODES)
				return;
			m_pJumpNodes[nLevel][m_nJumpNodes[nLevel]] = pNode;
			m_nJumpNodes[nLevel]++;
		}
	}
}


CBossNode* CBossCharacterTiberius::FindJumpNode(int nLevel, DVector vPos, float fMaxDist)
{
	CBossNode *pBest = 0;
	float fBest = fMaxDist * fMaxDist + 1.0f;

	for(int i=0; i < m_nJumpNodes[nLevel]; i++)
	{
		CBossNode *pNode = m_pJumpNodes[nLevel][i];
		if(!pNode)
			break;

		DVector vNode;
		g_pServerDE->GetObjectPos(pNode->m_hObject, &vNode);
		float x = vPos.x - vNode.x;
		float z = vPos.z - vNode.z;
		float fDist = x*x + z*z;
		if(fDist < fBest)
		{
			fBest = fDist;
			pBest = pNode;
		}
	}
	return pBest;
}


void CBossCharacterTiberius::ModelStringKey(void *pData)
{
	ArgList *pArgs = (ArgList*)pData;
	int i;

	switch(m_nState)
	{
		case TIBERIUS_WHIP:
			for(i=0; i < pArgs->argc; i++)
			{
				if(stricmp(pArgs->argv[i], "whip_attack") == 0)
					WhipAttack();
				if(stricmp(pArgs->argv[i], "whip_back") == 0)
				{
					SoundInfo sound;
					sound.Play3D(SND_DIR "whipswish.wav", &m_vGoal, 1, SOUNDRADIUS_LARGE, 0);
				}
			}
			break;

		case TIBERIUS_CHARGE:
			for(i=0; i < pArgs->argc; i++)
			{
				if(stricmp(pArgs->argv[i], "charge_attack") == 0)
					ChargeHit();
				if(stricmp(pArgs->argv[i], "step") == 0)
					PlayStep();
			}
			break;

		case TIBERIUS_WALK:
			for(i=0; i < pArgs->argc; i++)
			{
				if(stricmp(pArgs->argv[i], "step") == 0)
					PlayStep();
			}
			break;

		case TIBERIUS_GRAB:
			for(i=0; i < pArgs->argc; i++)
			{
				if(stricmp(pArgs->argv[i], "whip_out") == 0)
					ThrowRope();
				else if(stricmp(pArgs->argv[i], "whip_startpull") == 0)
					StartPull();
				else if(stricmp(pArgs->argv[i], "whip_break") == 0)
					BreakRope();
			}
			break;

		case TIBERIUS_SWING:
			for(i=0; i < pArgs->argc; i++)
			{
				if(stricmp(pArgs->argv[i], "hit_player") == 0)
					HitPlayer();
			}
			break;

		case TIBERIUS_JUMP:
			for(i=0; i < pArgs->argc; i++)
			{
				if(stricmp(pArgs->argv[i], "jump") == 0)
				{
					// The two parts are the same in retail.
					if(m_bOnNet)
					{
						m_JumpTime.Start(1.5f);
						m_Jump.Set(&m_vPos, &m_vLand, m_JumpTime.GetDuration());
					}
					else
					{
						m_JumpTime.Start(1.5f);
						m_Jump.Set(&m_vPos, &m_vLand, m_JumpTime.GetDuration());
					}
				}
			}
			break;
	}
}


void CBossCharacterTiberius::Unknown20(DamageInfo *pDamage)
{
	if(m_nState == TIBERIUS_DEAD || m_nState == TIBERIUS_OVER)
		return;
	if(m_fHealth <= 0.0f)
		return;

	float fOld = m_fHealth;
	m_fHealth -= pDamage->m_fDamage;
	if(m_fHealth < 0.0f)
		m_fHealth = 0.0f;
	ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

	float fLimit = m_fMaxHealth * 0.75f;
	if(fOld > fLimit && fLimit >= m_fHealth)
	{
		RunScriptObject("spawnhelpers");
		m_fPhase = 2.0f;
	}
	fLimit = m_fMaxHealth * 0.4f;
	if(fOld > fLimit && fLimit >= m_fHealth)
		m_fPhase = 3.0f;

	if(m_fHealth <= 0.0f)
	{
		m_fHealth = 0.0f;
		SetState(TIBERIUS_DEAD);
		SoundInfo sound;
		sound.Play3D(SND_DIR "death.wav", &m_vGoal, 1, SOUNDRADIUS_LARGE, 0);
	}
	else if(!m_NextPain.IsActive())
	{
		if(m_nState == TIBERIUS_WALK || m_nState == TIBERIUS_STAND)
		{
			SetState(TIBERIUS_PAIN);
			m_Anim.PlayOnce(m_hPain, this);
			m_Anim.SetLooping(m_hStand, this);
			SoundInfo sound;
			char sName[128];
			sprintf(sName, SND_DIR "pain%d.wav", RandomInt(3) + 1);
			sound.Play3D(sName, &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
		}
	}
}


void CBossCharacterTiberius::SetState(int nState)
{
	LeaveState();
	m_nOldState = m_nState;
	m_nState = nState;

	switch(nState)
	{
		case TIBERIUS_STAND:
			m_Anim.SetLooping(m_hStand, this);
			break;

		case TIBERIUS_WALK:
			m_Anim.SetLooping(m_hWalk, this);
			break;

		case TIBERIUS_SWING:
			m_Anim.PlayOnce(m_hAttackB, this);
			m_Anim.SetLooping(m_hStand, this);
			break;

		case TIBERIUS_WHIP:
			m_Anim.PlayOnce(m_hAttackA, this);
			m_Anim.SetLooping(m_hStand, this);
			break;

		case TIBERIUS_JUMP:
			m_Anim.PlayOnce(m_hJumpA, this);
			m_Anim.SetLooping(m_hStand, this);
			break;

		case TIBERIUS_CHARGE:
			m_Anim.PlayOnce(m_hChargeStart, this);
			m_Anim.SetLooping(m_hStand, this);
			break;

		case TIBERIUS_DEAD:
			m_Anim.PlayFinal(m_hDeath, this);
			SetFlags(m_hObject, GetFlags(m_hObject) & ~0x2000);
			SetClipToFlags(0);
			SetClipFlags(0);
			HideDamageBar(&m_hObject);
			break;
	}
}


void CBossCharacterTiberius::LeaveState()
{
	if(m_nState == TIBERIUS_GRAB)
	{
		CBaseClass *pObject = CBaseClass::FromHandle(m_hGrabEffect.m_hObject);
		if(pObject)
			g_pServerDE->RemoveObject(pObject->m_hObject);
		m_hGrabEffect.Clear();

		pObject = CBaseClass::FromHandle(m_hRope.m_hObject);
		if(pObject)
			g_pServerDE->RemoveObject(pObject->m_hObject);
		m_hRope.Clear();
	}
}


bool CBossCharacterTiberius::CanSeePlayer()
{
	TraceInfo trace;

	TraceLine(m_vPos, m_vPlayer, 3, RayFilter, (void*)m_hObject, 0x4043, &trace);
	HOBJECT hObject = trace.m_hObject;
	if(!hObject)
		return false;
	return CPlayerObj::FromHandle(hObject) != 0;
}


// The rope gets the player only if the player is still near its end.
void CBossCharacterTiberius::GrabPlayer()
{
	float x = m_vPlayer.x - m_vGrab.x;
	float z = m_vPlayer.z - m_vGrab.z;
	if(x*x + z*z > 10000.0f)
	{
		StopGrab();
		return;
	}

	CBossEffectBattlePoint *pEffect = CBossEffectBattlePoint::Spawn(0x59, 2);
	if(!pEffect)
	{
		StopGrab();
		return;
	}
	m_hGrabEffect.Set(pEffect->m_hObject);
	g_pServerDE->SetObjectPos(pEffect->m_hObject, &m_vPlayer);
	g_pServerDE->SetObjectPos(m_hRope, &m_vPlayer);
	m_nGrabStage = GRAB_HOLD;
	CBossControllerTiberius::DamagePlayer(m_fDamageScale * 10.0f, &m_hObject);
}


void CBossCharacterTiberius::StartPull()
{
	if(m_nGrabStage == GRAB_HOLD)
	{
		m_nGrabStage = GRAB_PULL;
		m_PullTime.Start(0.5f);
	}
}


void CBossCharacterTiberius::UpdatePull(float fTime)
{
	Rotation rWhip;
	DVector vWhip, vEffect;

	float fPart = m_PullTime.GetFraction(fTime);
	g_pServerDE->SetObjectPos(m_hRope, &m_vPlayer);
	g_pServerDE->GetModelNodeTransform(m_hObject, "#Whip12", &vWhip, &rWhip);
	vEffect.x = (vWhip.x - m_vPlayer.x) * fPart + m_vPlayer.x;
	vEffect.y = (vWhip.y - m_vPlayer.y) * fPart + m_vPlayer.y;
	vEffect.z = (vWhip.z - m_vPlayer.z) * fPart + m_vPlayer.z;
	g_pServerDE->SetObjectPos(m_hGrabEffect, &vEffect);
	if(fPart == 1.0f)
		RemoveGrabEffect();
}


void CBossCharacterTiberius::RemoveGrabEffect()
{
	CBaseClass *pObject = CBaseClass::FromHandle(m_hGrabEffect.m_hObject);
	if(pObject)
		g_pServerDE->RemoveObject(pObject->m_hObject);
	m_hGrabEffect.Clear();
}


void CBossCharacterTiberius::BreakRope()
{
	CBaseClass *pObject = CBaseClass::FromHandle(m_hRope.m_hObject);
	if(pObject)
		g_pServerDE->RemoveObject(pObject->m_hObject);
	m_hRope.Clear();

	Direction vDiff;
	vDiff.x = m_vPlayer.x - m_vPos.x;
	vDiff.y = 0.0f;
	vDiff.z = m_vPlayer.z - m_vPos.z;
	if(vDiff.DotRef(vDiff) > 90000.0f)
	{
		StopGrab();
		return;
	}

	Rotation rRot;
	DVector vForward, vUp, vRight, vVel;
	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	rRot.GetVectors(&vForward, &vUp, &vRight);
	vVel.x = vRight.x * 1000.0f;
	vVel.y = 600.0f;
	vVel.z = vRight.z * 1000.0f;

	HOBJECT hPlayer = 0;
	GetPlayerObject(&hPlayer);
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
	if(pPlayer)
	{
		pPlayer->AddVelocity(&vVel);
		CBossControllerTiberius::DamagePlayer(m_fDamageScale * 30.0f, &m_hObject);
	}
}


bool CBossCharacterTiberius::IsFacingPlayer(float fMinDot)
{
	Rotation rRot;
	DVector vForward;
	Direction vDir;

	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	rRot.GetForward(&vForward);
	(DVector&)vDir = m_vPlayer - m_vPos;
	vDir.Normalize();
	if(vForward.x*vDir.x + vForward.z*vDir.z < fMinDot)
		return false;
	return true;
}


void CBossCharacterTiberius::TurnToGoal(float fRate)
{
	Rotation rRot;
	DVector vForward, vNew;
	Direction vDir;

	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	rRot.GetForward(&vForward);
	(DVector&)vDir = m_vGoal - m_vPos;
	vDir.NormalizeXZ();
	if(vDir.DotRef(vForward) < 0.9f)
	{
		TurnDirection(&vForward, &vDir, fRate, 0.2f, &vNew);
		rRot.Align(&vNew, &g_vUp);
		g_pServerDE->SetObjectRotation(m_hObject, &rRot);
	}
}


void CBossCharacterTiberius::GoToFirstNode()
{
	DVector vPos;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	CBossNode *pNode = m_pMgr->FindNearest(&vPos, 512.0f);
	if(pNode)
	{
		g_pServerDE->GetObjectPos(pNode->m_hObject, &vPos);
		WalkTo(&vPos);
	}
}


void CBossCharacterTiberius::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBossCharacter::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hRope);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hGrabEffect);
	m_pWalker->Save(hWrite);
	m_Anim.Save(hWrite, dwParam);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vGoal);
	SaveFloat(hWrite, m_fUnknowne8);
	SaveFloat(hWrite, m_fPhase);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nState);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nOldState);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vOldPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vLand);
	m_JumpTime.Save(hWrite);
	m_NextJump.Save(hWrite);
	m_NextPush.Save(hWrite);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nWhips);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nGrabStage);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vGrab);
	m_NextWhip.Save(hWrite);
	m_PullTime.Save(hWrite);
	m_RopeTime.Save(hWrite);
	m_WhipTurn.Save(hWrite);
	m_NextSwing.Save(hWrite);
	m_NextCharge.Save(hWrite);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nChargeStage);
	JumpArc *pJump = &m_Jump;
	g_pServerDE->WriteToMessageVector(hWrite, &pJump->m_vStart);
	g_pServerDE->WriteToMessageVector(hWrite, &pJump->m_vDir);
	SaveFloat(hWrite, pJump->m_fUpSpeed);
	SaveFloat(hWrite, pJump->m_fSpeed);
}


void CBossCharacterTiberius::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBossCharacter::LoadObject(hRead, dwParam);

	m_hRope.Set(LoadHandle(hRead));
	m_hGrabEffect.Set(LoadHandle(hRead));
	m_pWalker->Load(hRead);
	m_Anim.Load(hRead, dwParam);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vGoal);
	m_fUnknowne8 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fPhase = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nState = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nOldState = g_pServerDE->ReadFromMessageDWord(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vOldPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vLand);
	m_JumpTime.Load(hRead);
	m_NextJump.Load(hRead);
	m_NextPush.Load(hRead);
	m_nWhips = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nGrabStage = g_pServerDE->ReadFromMessageDWord(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vGrab);
	m_NextWhip.Load(hRead);
	m_PullTime.Load(hRead);
	m_RopeTime.Load(hRead);
	m_WhipTurn.Load(hRead);
	m_NextSwing.Load(hRead);
	m_NextCharge.Load(hRead);
	m_nChargeStage = g_pServerDE->ReadFromMessageDWord(hRead);
	JumpArc *pJump = &m_Jump;
	g_pServerDE->ReadFromMessageVector(hRead, &pJump->m_vStart);
	g_pServerDE->ReadFromMessageVector(hRead, &pJump->m_vDir);
	pJump->m_fUpSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	pJump->m_fSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
}
