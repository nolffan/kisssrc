// BossCharacterBlackwell.cpp -- CBossCharacterBlackwell, the body of the boss Blackwell and its clones.
//
// object.lto 0x10014330 to 0x10017700. The names are ours, but for the name
// of the class.

#include <stdio.h>
#include <stdlib.h>
#include "BaseMonster.h"
#include "BossBlackwell.h"
#include "CharMgr.h"
#include "ObjectCalls.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "Random.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "Sound.h"
#include "SphereList.h"
#include "Trace.h"

#define NUM_BLACKWELLATTACKS	3
#define BLACKWELL_NEAR			200.0f

DBOOL	RayFilter(HOBJECT hObject, void *pUserData);			// 0x10102730


static int		s_Order[NUM_BLACKWELLATTACKS] = {2, 0, 1};		// 0x1012b528


BEGIN_CLASS(CBossCharacterBlackwell)
END_CLASS_DEFAULT_FLAGS(CBossCharacterBlackwell, CBossCharacter, NULL, NULL, CF_HIDDEN)

IMPLEMENT_GAMECLASS(CBossCharacterBlackwell)


static Timer					s_CloneTimers[MAX_BLACKWELLCLONES];		// 0x1014fe78
static CBossCharacterBlackwell	*s_Clones[MAX_BLACKWELLCLONES];			// 0x1014fea0
static int						s_nClones;								// 0x1014fea8
static DamageBar				s_DamageBar(2, 10000.0f, "Blackwell", 999.0f);	// 0x1014fe48


static inline void Swap(int &a, int &b)
{
	int n1 = a;
	int n2 = b;
	n1 ^= n2;
	n2 ^= n1;
	n1 ^= n2;
	a = n1;
	b = n2;
}


// The length. A short vector gives 0.
static inline float Length(float x, float y, float z)
{
	float fLen = x*x + y*y + z*z;
	if(fLen <= 0.00001)
		return 0.0f;
	return (float)sqrt(fLen);
}


static inline float LengthXZ(float x, float z)
{
	float fLen = x*x + z*z;
	if(fLen < 0.0001f)
		return 0.0f;
	return (float)sqrt(fLen);
}


CBossCharacterBlackwell* CBossCharacterBlackwell::Spawn(DVector *pPos, DRotation *pRot, bool bClone, CBossControllerBlackwell *pController)
{
	if(!bClone)
		s_nClones = 0;

	ObjectCreate create((DBYTE)OT_MODEL);
	create.SetFilename("models\\creatures\\blackwell.abc");
	*create.m_pFlags = 0x282089;
	create.m_pScale->x = create.m_pScale->y = create.m_pScale->z = 1.0f;
	create.SetSkinName("skins\\creatures\\blackwell.dtx");
	*create.m_pPos = *pPos;
	*create.m_pRotation = *pRot;

	CBossCharacterBlackwell *pBoss = Create(&create);
	if(pBoss)
	{
		pBoss->m_hController.Set(pController);
		pBoss->m_vStart = *pPos;
		pBoss->m_bClone = bClone;
	}
	return pBoss;
}


CBossCharacterBlackwell::CBossCharacterBlackwell()
{
	m_pWalker = BossWalker::Create(this);
	m_pWalker->SetParams(100.0f, 6.28318548f, 0.628318548f, 1500.0f);
	m_pWalker->SetGravity(false);

	m_fMaxHealth = 10000.0f;
	switch(g_nDifficulty)
	{
		case 4:
			m_fMaxHealth = 20000.0f;
			break;
		case 0:
			m_fMaxHealth = 5000.0f;
			break;
	}
	m_fHealth = m_fMaxHealth;
	s_DamageBar.m_fMax = m_fMaxHealth;
	m_nStage = 1;
	m_nNodes = 0;
	m_bCanDamage = true;
	m_nShots = RandomInt(2);
	m_bUseGroundNodes = false;
	m_nMonsters = 0;
}


CBossCharacterBlackwell::~CBossCharacterBlackwell()
{
	if(m_bClone)
	{
		for(int i=0; i < MAX_BLACKWELLCLONES; i++)
		{
			if(s_Clones[i] == this)
			{
				s_Clones[i] = 0;
				break;
			}
		}
	}

	if(m_pWalker)
	{
		delete m_pWalker;
		m_pWalker = 0;
	}
}


void CBossCharacterBlackwell::InitialUpdate(int nType)
{
	CBossCharacter::InitialUpdate(nType);
	SetNext(m_hObject, 0.001f);

	m_hAnims[BLACKWELLANIM_AMBA] = GetAnim(m_hObject, "amba");
	m_hAnims[BLACKWELLANIM_WALK] = GetAnim(m_hObject, "walk");
	m_hAnims[BLACKWELLANIM_DEATH] = GetAnim(m_hObject, "death");
	m_hAnims[BLACKWELLANIM_ATTACKA] = GetAnim(m_hObject, "attacka");
	m_hAnims[BLACKWELLANIM_ATTACKB] = GetAnim(m_hObject, "attackb");
	m_hAnims[BLACKWELLANIM_ATTACKC] = GetAnim(m_hObject, "attackc");
	m_hAnims[BLACKWELLANIM_PAIN] = GetAnim(m_hObject, "pain");
	m_hAnims[BLACKWELLANIM_VANISH] = GetAnim(m_hObject, "vanish");
	m_hAnims[BLACKWELLANIM_SUMMON] = GetAnim(m_hObject, "summon");
	m_hAnims[BLACKWELLANIM_APPEAR] = GetAnim(m_hObject, "appear");
	m_hAnims[BLACKWELLANIM_CLONE] = GetAnim(m_hObject, "clone");

	if(nType != 3)
	{
		SetState(BLACKWELL_WAIT);
		SetClipFlags(0x40);
		SetClipToFlags(0);

		DVector vMin, vMax;
		VEC_SET(vMax, 30.0f, 60.0f, 30.0f);
		VEC_SET(vMin, -30.0f, -60.0f, -30.0f);
		SetDims(&vMin, &vMax, false);
	}

	m_nCloneID = s_nClones;
	ObjectMessage msg(this);
	msg.WriteByte(0x5a);
	msg.WriteByte(0);
	msg.WriteByte((DBYTE)m_nCloneID);
	m_bReady = false;
}


void CBossCharacterBlackwell::Update()
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	float fTime = g_pServerDE->GetFrameTime();
	m_vOldPos = m_vPos;
	g_pServerDE->GetObjectPos(m_hObject, &m_vPos);
	GetPlayerPos(&m_vPlayer);

	if(!m_bReady)
	{
		CBossNode *pNode = g_BossNodeMgrs.m_pMgrs[0]->GetFirst();
		if(!pNode)
			return;
		while(pNode)
		{
			if(m_nNodes >= MAX_BLACKWELLNODES)
				break;
			if(!((blackwellNode_t*)pNode)->m_bDoubleSpawn)
			{
				m_Nodes[m_nNodes] = pNode;
				m_nNodes++;
			}
			pNode = g_BossNodeMgrs.m_pMgrs[0]->GetNext();
		}

		if(m_bClone)
		{
			for(int i=0; i < MAX_BLACKWELLCLONES; i++)
			{
				if(!s_Clones[i])
				{
					s_Clones[i] = this;
					break;
				}
			}
			SetState(BLACKWELL_FADEIN);
			m_fMaxHealth = 10.0f;

			ObjectMessage msg(this);
			msg.WriteByte(0x5a);
			msg.WriteByte(5);
			msg.WriteByte((DBYTE)m_nCloneID);
			msg.SendSFX(m_vPos);
		}
		else
		{
			s_nClones = 0;
			memset(s_Clones, 0, sizeof(s_Clones));
		}

		g_pServerDE->GetObjectPos(g_BossNodeMgrs.m_pMgrs[0]->FindByName("groundNode_b1")->m_hObject, &m_vGroundNodes[0]);
		g_pServerDE->GetObjectPos(g_BossNodeMgrs.m_pMgrs[0]->FindByName("groundNode_b2")->m_hObject, &m_vGroundNodes[1]);
		m_bReady = true;
	}

	m_TeleportTimer.Update(fTime);
	m_SwingTimer.Update(fTime);
	m_HatTimer.Update(fTime);
	m_FireTimer.Update(fTime);
	m_UnknownTimer.Update(fTime);
	m_PainTimer.Update(fTime);
	m_FadeTimer.Update(fTime);
	if(!m_bClone)
	{
		for(int i=0; i < MAX_BLACKWELLCLONES; i++)
		{
			if(s_CloneTimers[i].IsActive())
				s_CloneTimers[i].Update(fTime);
		}
	}

	m_fSpeed = Length(m_vOldPos.x - m_vPos.x, m_vOldPos.y - m_vPos.y, m_vOldPos.z - m_vPos.z) / fTime;
	m_fPlayerDist = LengthXZ(m_vPlayer.x - m_vPos.x, m_vPlayer.z - m_vPos.z);
	m_bCanSeePlayer = CanSeePlayer();

	switch(m_nState)
	{
		case BLACKWELL_TELEPORT:
			UpdateTeleport(fTime);
			break;
		case BLACKWELL_FADEIN:
			UpdateFadeIn(fTime);
			break;
		case BLACKWELL_FADEOUT:
			UpdateFadeOut(fTime);
			break;
		case BLACKWELL_WALK:
			UpdateWalk(fTime);
			break;
		case BLACKWELL_SWING:
			UpdateSwing(fTime);
			break;
		case BLACKWELL_HATS:
			UpdateHats(fTime);
			break;
		case BLACKWELL_MAKECLONES:
			UpdateMakeClones(fTime);
			break;
		case BLACKWELL_FIRE:
			UpdateFire(fTime);
			break;
		case BLACKWELL_PAIN:
			UpdatePain(fTime);
			break;
		case BLACKWELL_SUMMON:
			UpdateSummon(fTime);
			break;
		case BLACKWELL_DEAD:
			UpdateDead(fTime);
			break;
	}

	if(m_bClone)
	{
		Rotation rRot;
		DVector vDir, vFrom;
		vFrom = m_vPos;
		vDir = m_vPlayer - vFrom;
		vDir.y = 0.0f;
		g_pServerDE->AlignRotation(&rRot, &vDir, &g_vUp);
		g_pServerDE->SetObjectRotation(m_hObject, &rRot);
	}

	if(m_nState != BLACKWELL_WAIT)
		SelectAttack();
	if(m_nState != BLACKWELL_WALK)
		TurnToPoint(m_vPlayer, 6.28318548f);
}


// Tries the attacks in a random order.
void CBossCharacterBlackwell::SelectAttack()
{
	int i;

	if(m_bClone)
		return;

	for(i=0; i < NUM_BLACKWELLATTACKS; i++)
	{
		int n1 = RandomInt(2);
		int n2 = n1 + 1;
		if(n2 > 2)
			n2 -= 2;
		Swap(s_Order[n1], s_Order[n2]);
	}

	for(i=0; i < NUM_BLACKWELLATTACKS; i++)
	{
		if(s_Order[0] == i)
		{
			if(TryTeleport())
				return;
		}
		else if(s_Order[1] == i)
		{
			if(TryFire())
				return;
		}
		else if(s_Order[2] == i)
		{
			if(TryHatsOrClones())
				return;
		}
	}

	if(TrySwing())
		return;
	WalkToPlayer();
}


bool CBossCharacterBlackwell::WalkToPlayer()
{
	if(m_nState != BLACKWELL_IDLE)
		return false;

	CBossNode *pNode = g_BossNodeMgrs.m_pMgrs[0]->FindNextNode(&m_vPos, &m_vPlayer);
	if(!pNode)
		return false;

	g_pServerDE->GetObjectPos(pNode->m_hObject, &m_vGoal);
	SetGoal(&m_vGoal);
	return true;
}


void CBossCharacterBlackwell::UpdateWalk(float fTime)
{
	m_pWalker->Update(fTime);
	if(m_pWalker->IsArrived())
		SetState(BLACKWELL_IDLE);
}


bool CBossCharacterBlackwell::TryTeleport()
{
	if(m_nState != BLACKWELL_IDLE && m_nState != BLACKWELL_WALK)
		return false;
	if(m_TeleportTimer.IsActive())
		return false;
	if(m_fPlayerDist < 400.0f)
		return false;

	SetState(BLACKWELL_TELEPORT);
	m_nTeleportStep = 0;
	return true;
}


void CBossCharacterBlackwell::UpdateTeleport(float fTime)
{
	if(!m_Anim.Update(this))
		return;

	switch(m_nTeleportStep)
	{
		case 1:
		{
			m_bCanDamage = true;
			m_TeleportTimer.Start(Random(5.0f, 10.0f));
			if(m_fPlayerDist < BLACKWELL_NEAR)
				SetState(BLACKWELL_SWING);
			else
				SetState(BLACKWELL_IDLE);
			break;
		}

		case 0:
		{
			m_Anim.PlayOnce(m_hAnims[BLACKWELLANIM_APPEAR], this);
			m_Anim.SetLooping(m_hAnims[BLACKWELLANIM_AMBA], this);

			SoundInfo sound;
			sound.Play3D("sounds/monsters/blackwell/appear.wav", &m_vPos, 1, SOUNDRADIUS_LARGE, 0);

			HOBJECT hPlayer = 0;
			GetPlayerObject(&hPlayer);
			CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
			if(pPlayer)
			{
				Rotation rPlayer;
				DVector vForward, vDir, vPos;
				g_pServerDE->GetObjectRotation(pPlayer->m_hObject, &rPlayer);
				rPlayer.GetForward(&vForward);
				RotateVectorY(&vForward, &vDir, DEG_TO_RAD(Random(0.0f, 359.0f)));
				vPos = m_vPlayer + vForward * 200.0f * 0.5f;		// retail does not use vDir
				CBossNode *pNode = g_BossNodeMgrs.m_pMgrs[0]->FindNearest(&vPos, 100.0f);
				if(pNode)
				{
					g_pServerDE->GetObjectPos(pNode->m_hObject, &vPos);
					g_pServerDE->SetObjectPos(m_hObject, &vPos);
				}
			}

			Direction vTo;
			Rotation rRot;
			VEC_SUB(vTo, m_vPlayer, m_vPos);
			vTo.NormalizeXZ();
			rRot.Align(&vTo, &g_vUp);
			g_pServerDE->SetObjectRotation(m_hObject, &rRot);
			m_nTeleportStep = 1;
			m_bCanDamage = false;
			break;
		}
	}
}


void CBossCharacterBlackwell::UpdatePain(float fTime)
{
	if(m_Anim.Update(this))
	{
		m_PainTimer.Start(Random(1.5f, 3.0f));
		SetState(BLACKWELL_IDLE);
	}
}


// The camera turns around the body. The body goes to the center of the ring.
void CBossCharacterBlackwell::UpdateSummon(float fTime)
{
	float fOldFraction = m_SummonTimer.GetFraction();
	float fFraction = m_SummonTimer.GetFraction(fTime);

	if(m_nSummonStep != 2)
	{
		m_fCameraAngle += fTime * 64.0f;
		if(m_fCameraAngle >= 360.0f)
			m_fCameraAngle -= 360.0f;

		Rotation rRot;
		DVector vForward, vSide, vCamera;
		Direction vDir;
		g_pServerDE->GetObjectRotation(m_hObject, &rRot);
		rRot.GetForward(&vForward);
		RotateVectorY(&vForward, &vSide, DEG_TO_RAD(m_fCameraAngle));
		vCamera = m_vPos + vSide * 250.0f;
		vCamera.y += 64.0f;
		VEC_SUB(vDir, m_vPos, vCamera);
		vDir.Normalize();
		g_pServerDE->AlignRotation(&rRot, &vDir, &g_vUp);
		SetCinematicCamera(&vCamera, &rRot);
	}

	switch(m_nSummonStep)
	{
		case 1:
		{
			if(m_SummonTimer.IsActive())
				break;

			char *pSpawn = 0, *pHelper = 0;
			switch(m_nStage)
			{
				case 2:
					pHelper = "spawnhelper1";
					pSpawn = "spawn1";
					break;
				case 3:
					pHelper = "spawnhelper2";
					pSpawn = "spawn2";
					break;
				case 4:
					pHelper = "spawnhelper3";
					pSpawn = "spawn3";
					break;
				case 5:
					pHelper = "spawnhelper4";
					pSpawn = "spawn4";
					break;
			}
			if(!pHelper || !pSpawn)
				break;

			ObjectFinder finder;
			finder.m_hObject = 0;
			finder.Find(pSpawn);
			CBossControllerBlackwell *pController = CBossControllerBlackwell::FromHandle(m_hController.m_hObject);
			if(pController)
			{
				pController->GetCenterPos(&m_vPos);
				g_pServerDE->SetObjectPos(m_hObject, &m_vPos);
			}
			g_pServerDE->GetObjectPos(finder.m_hObject, &m_vGoal);

			Direction vDir;
			Rotation rRot;
			VEC_SUB(vDir, m_vGoal, m_vPos);
			vDir.Normalize();
			vDir.y = 0.0f;
			g_pServerDE->AlignRotation(&rRot, &vDir, &g_vUp);
			g_pServerDE->SetObjectRotation(m_hObject, &rRot);
			RunScriptObject(pHelper);
			m_nSummonStep = 2;
			break;
		}

		case 0:
		{
			if(fOldFraction < 0.5f && fFraction >= 0.5f)
			{
				m_Anim.PlayOnce(m_hAnims[BLACKWELLANIM_VANISH], this);
				m_Anim.SetLooping((HMODELANIM)-1, this);
				m_nSummonStep = 1;
			}
			break;
		}
	}
}


// Goes to a random node near a random node.
void CBossCharacterBlackwell::OnStageDone()
{
	if(m_nNodes)
	{
		CBossNode *pNode = m_Nodes[RandomInt(m_nNodes - 1)]->GetRandomLink();
		if(pNode)
		{
			g_pServerDE->GetObjectPos(pNode->m_hObject, &m_vPos);
			g_pServerDE->SetObjectPos(m_hObject, &m_vPos);
		}
	}
	SetState(BLACKWELL_IDLE);
}


void CBossCharacterBlackwell::PlayAnim(int nAnim)
{
	m_Anim.PlayOnce(m_hAnims[nAnim], this);
}


bool CBossCharacterBlackwell::TrySwing()
{
	if(m_nState == BLACKWELL_IDLE || m_nState == BLACKWELL_WALK)
	{
		if(!m_SwingTimer.IsActive() && m_fPlayerDist <= BLACKWELL_NEAR)
		{
			SetState(BLACKWELL_SWING);
			SoundInfo sound;
			sound.Play3D("sounds/monsters/blackwell/swing.wav", &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
		}
	}
	return false;
}


void CBossCharacterBlackwell::UpdateSwing(float fTime)
{
	m_pWalker->SetGoal(&m_vPos);
	m_pWalker->LookAt(&m_vPlayer);
	m_pWalker->Update(fTime);
	if(m_Anim.Update(this))
		SetState(BLACKWELL_IDLE);
}


void CBossCharacterBlackwell::HitPlayer()
{
	if(m_fPlayerDist <= BLACKWELL_NEAR)
	{
		Rotation rRot;
		DVector vForward, vUp, vRight, vVel;
		g_pServerDE->GetObjectRotation(m_hObject, &rRot);
		rRot.GetVectors(&vForward, &vUp, &vRight);
		vVel.x = vRight.x * -1000.0f;
		vVel.y = 600.0f;
		vVel.z = vRight.z * -1000.0f;

		HOBJECT hPlayer = 0;
		GetPlayerObject(&hPlayer);
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer)
		{
			pPlayer->AddVelocity(&vVel);
			DamagePlayer(25.0f);
		}
	}
}


bool CBossCharacterBlackwell::TryHatsOrClones()
{
	if(m_HatTimer.IsActive())
		return false;

	int nAttack = rand() % 2;
	int nStart = nAttack;
	bool bDone = false;
	do
	{
		switch(nAttack)
		{
			case 1:
				bDone = TryHats();
				break;
			case 0:
				bDone = TryClones();
				break;
		}
		nAttack++;
		if(nAttack >= 2)
			nAttack = 0;
	} while(nAttack != nStart && !bDone);

	if(bDone)
		m_HatTimer.Start(Random(5.0f, 10.0f));
	return bDone;
}


bool CBossCharacterBlackwell::TryHats()
{
	if(m_nState != BLACKWELL_IDLE && m_nState != BLACKWELL_WALK)
		return false;

	SetState(BLACKWELL_HATS);
	if(!m_bClone)
	{
		for(int i=0; i < MAX_BLACKWELLCLONES; i++)
		{
			if(s_Clones[i])
				s_CloneTimers[i].Start(Random(0.5f, 1.5f));
		}
	}
	return true;
}


void CBossCharacterBlackwell::UpdateHats(float fTime)
{
	if(m_Anim.Update(this))
		SetState(BLACKWELL_IDLE);

	if(!m_bClone)
	{
		for(int i=0; i < MAX_BLACKWELLCLONES; i++)
		{
			if(s_Clones[i] && !s_CloneTimers[i].IsActive() && s_Clones[i]->m_nState == BLACKWELL_IDLE)
				s_Clones[i]->TryHats();
		}
	}
}


bool CBossCharacterBlackwell::TryClones()
{
	if(m_nState != BLACKWELL_IDLE && m_nState != BLACKWELL_WALK)
		return false;
	if(s_nClones)
		return false;
	if(m_nStage != 3)
		return false;

	SetState(BLACKWELL_MAKECLONES);
	return true;
}


void CBossCharacterBlackwell::UpdateMakeClones(float fTime)
{
	if(m_Anim.Update(this))
		SetState(BLACKWELL_IDLE);
}


void CBossCharacterBlackwell::SpawnClones()
{
	int nUsed[MAX_BLACKWELLCLONES];
	nUsed[0] = -1;
	nUsed[1] = -1;

	for(int i=0; i < MAX_BLACKWELLCLONES; i++)
	{
		int nNode = RandomInt(m_nNodes - 1);
		for(;;)
		{
			for(int j=0; j < MAX_BLACKWELLCLONES; j++)
			{
				if(nNode == nUsed[j])
					break;
			}
			if(j >= MAX_BLACKWELLCLONES)
				break;
			nNode++;
			if(nNode >= MAX_BLACKWELLNODES)
				nNode = 0;
		}
		nUsed[i] = nNode;

		DVector vPos, vDir;
		if(m_bUseGroundNodes)
			vPos = m_vGroundNodes[i];
		else
			g_pServerDE->GetObjectPos(m_Nodes[nNode]->m_hObject, &vPos);

		Rotation rRot;
		vDir = m_vPlayer - vPos;
		vDir.y = 0.0f;
		g_pServerDE->AlignRotation(&rRot, &vDir, &g_vUp);
		CBossControllerBlackwell *pController = CBossControllerBlackwell::FromHandle(m_hController.m_hObject);
		if(!pController)
			return;
		s_nClones++;
		Spawn(&vPos, &rRot, true, pController);
	}
	m_bUseGroundNodes = false;
}


bool CBossCharacterBlackwell::TryFire()
{
	if(m_nState != BLACKWELL_IDLE && m_nState != BLACKWELL_WALK)
		return false;
	if(m_FireTimer.IsActive())
		return false;

	SetState(BLACKWELL_FIRE);
	if(!m_bClone)
	{
		for(int i=0; i < MAX_BLACKWELLCLONES; i++)
		{
			if(s_Clones[i])
				s_CloneTimers[i].Start(Random(0.5f, 1.0f));
		}
	}
	return true;
}


void CBossCharacterBlackwell::UpdateFire(float fTime)
{
	if(m_Anim.Update(this))
	{
		SetState(BLACKWELL_IDLE);
		m_FireTimer.Start(Random(5.0f, 10.0f));
	}

	if(!m_bClone)
	{
		for(int i=0; i < MAX_BLACKWELLCLONES; i++)
		{
			if(s_Clones[i] && !s_CloneTimers[i].IsActive() && s_Clones[i]->m_nState == BLACKWELL_IDLE)
				s_Clones[i]->TryFire();
		}
	}
}


void CBossCharacterBlackwell::UpdateFadeIn(float fTime)
{
	float fAlpha;

	if(m_FadeTimer.IsActive())
		fAlpha = m_FadeTimer.GetFraction();
	else
	{
		fAlpha = 1.0f;
		SetState(BLACKWELL_IDLE);
	}
	g_pServerDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, fAlpha);
}


void CBossCharacterBlackwell::UpdateFadeOut(float fTime)
{
	float fAlpha = 0.0f;

	if(m_FadeTimer.IsActive())
		fAlpha = m_FadeTimer.GetFractionLeft();
	else if(m_bClone)
	{
		s_nClones--;
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}
	g_pServerDE->SetObjectColor(m_hObject, 1.0f, 1.0f, 1.0f, fAlpha);
}


void CBossCharacterBlackwell::UpdateDead(float fTime)
{
	if(m_nMonsters)
		KillMonster();
	if(m_FadeTimer.IsActive())
		UpdateFadeOut(fTime);
	if(m_EndTimer.IsActive() && m_EndTimer.IsDone(fTime))
	{
		RunScriptObject("bossend");
		EndCinematic();
		SetState(BLACKWELL_WAIT);
	}

	if(m_nState != BLACKWELL_WAIT)
	{
		m_fCameraAngle += fTime * m_fCameraRate;
		if(m_fCameraAngle >= 360.0f)
			m_fCameraAngle -= 360.0f;
		m_fCameraRate *= 0.99f;

		Rotation rRot;
		DVector vForward, vSide, vCamera;
		Direction vDir;
		g_pServerDE->GetObjectRotation(m_hObject, &rRot);
		rRot.GetForward(&vForward);
		RotateVectorY(&vForward, &vSide, DEG_TO_RAD(m_fCameraAngle));
		vCamera = m_vPos + vSide * m_fCameraDist;
		vCamera.y += 64.0f;
		VEC_SUB(vDir, m_vPos, vCamera);
		vDir.Normalize();
		g_pServerDE->AlignRotation(&rRot, &vDir, &g_vUp);
		SetCinematicCamera(&vCamera, &rRot);
	}
}


bool CBossCharacterBlackwell::CanSeePlayer()
{
	TraceInfo trace;

	TraceLine(m_vPos, m_vPlayer, 3, RayFilter, (void*)m_hObject, 0x4043, &trace);
	HOBJECT hObject = trace.m_hObject;
	if(!hObject)
		return false;
	return CPlayerObj::FromHandle(hObject) != 0;
}


void CBossCharacterBlackwell::ModelStringKey(void *pData)
{
	ArgList *pArgs = (ArgList*)pData;

	for(int i=0; i < pArgs->argc; i++)
	{
		if(stricmp(pArgs->argv[i], "hit_player") == 0)
			HitPlayer();
		else if(stricmp(pArgs->argv[i], "fireball") == 0)
		{
			char sName[128];
			m_nShots++;
			SoundInfo sound;
			sprintf(sName, "sounds/monsters/blackwell/fireball%d.wav", RandomInt(1) + 1);
			sound.Play3D(sName, &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
			switch(m_nState)
			{
				case BLACKWELL_FIRE:
					BreatheFire();
					break;
				case BLACKWELL_HATS:
					if(s_nClones == 0 || m_nShots == 2)
						ThrowHat();
					break;
			}
			if(m_nShots >= 3)
				m_nShots = 0;
		}
		else if(stricmp(pArgs->argv[i], "magic_vanish") == 0)
		{
			ObjectMessage msg(this);
			msg.WriteByte(0x5a);
			msg.WriteByte(6);
			msg.WriteByte((DBYTE)m_nCloneID);
			msg.SendSFX(m_vPos);
			if(m_nTeleportStep == 0)
			{
				SoundInfo sound;
				sound.Play3D("sounds/monsters/blackwell/vanish.wav", &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
			}
			else
			{
				SoundInfo sound;
				sound.Play3D("sounds/monsters/blackwell/appear.wav", &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
			}
		}
		else if(stricmp(pArgs->argv[i], "magic_death") == 0)
		{
			ObjectMessage msg(this);
			msg.WriteByte(0x5a);
			msg.WriteByte(8);
			msg.WriteByte((DBYTE)m_nCloneID);
			msg.SendSFX(m_vPos);
			m_FadeTimer.Start(1.0f);
			m_EndTimer.Start(3.0f);
		}
		else if(stricmp(pArgs->argv[i], "magic_summon") == 0)
		{
		}
		else if(stricmp(pArgs->argv[i], "magic_clone_sparkle") == 0)
		{
			ObjectMessage msg(this);
			msg.WriteByte(0x5a);
			msg.WriteByte(9);
			msg.WriteByte((DBYTE)m_nCloneID);
			msg.SendSFX(m_vPos);
		}
		else if(stricmp(pArgs->argv[i], "magic_clone_fx1") == 0)
		{
		}
		else if(stricmp(pArgs->argv[i], "magic_clone_fx2") == 0)
		{
		}
		else if(stricmp(pArgs->argv[i], "spawn_clones") == 0)
			SpawnClones();
	}
}


void CBossCharacterBlackwell::Unknown20(DamageInfo *pDamage)
{
	if(m_nState == BLACKWELL_DEAD)
		return;
	if(!m_bCanDamage)
		return;

	if(m_bClone)
	{
		if(m_nState != BLACKWELL_FADEOUT)
		{
			SetState(BLACKWELL_FADEOUT);
			m_FadeTimer.Start(1.0f);
		}
		return;
	}

	float fOldHealth = m_fHealth;
	ShowDamageBar(&m_hObject, fOldHealth, &s_DamageBar);
	float fDamage = pDamage->m_fDamage;
	if(pDamage->m_Unknown28 == 0x10)
		fDamage *= 0.5f;
	m_fHealth -= fDamage;
	if(m_fHealth < 0.0f)
		m_fHealth = 0.0f;
	ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);

	if(m_fHealth <= 0.0f)
	{
		SetState(BLACKWELL_DEAD);
		HOBJECT hPlayer = 0;
		GetPlayerObject(&hPlayer);
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(!pPlayer)
			return;
		SetPlayerFlag13e(pPlayer);
		StartCinematic();
		SetCinematicFlag0(true);
		SetCinematicFlag1(false);
		m_SummonTimer.Start(5.0f);
		m_fCameraAngle = Random(0.0f, 359.0f);
		m_fCameraDist = 250.0f;
		m_fCameraRate = 64.0f;
		m_fHealth = 0.0f;

		SoundInfo sound;
		sound.Play3D("sounds/monsters/blackwell/blackwelldeath.wav", &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
		for(int i=0; i < MAX_BLACKWELLCLONES; i++)
		{
			if(s_Clones[i])
			{
				DVector vHit;
				vHit.x = vHit.y = vHit.z = 0.0f;
				DamageInfo damage(100.0f, g_vZero, vHit, m_hObject, m_hObject, 0x1000, 1);
				s_Clones[i]->Unknown20(&damage);
			}
		}
		FindMonsters();
		return;
	}

	int nStage = m_nStage;
	float fLimit = m_fMaxHealth - nStage * (1.0f/3.0f) * m_fMaxHealth;
	if(fOldHealth > fLimit && m_fHealth <= fLimit)
	{
		m_bUseGroundNodes = true;
		m_nStage = nStage + 1;
	}
	if(m_nStage != nStage)
	{
		HOBJECT hPlayer = 0;
		GetPlayerObject(&hPlayer);
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(!pPlayer)
			return;
		SetPlayerFlag13e(pPlayer);
		StartCinematic();
		SetCinematicFlag0(true);
		SetCinematicFlag1(false);
		SetAIPaused(true);
		m_SummonTimer.Start(5.0f);
		m_fCameraAngle = Random(0.0f, 359.0f);
		SetState(BLACKWELL_IDLE);
		SetState(BLACKWELL_SUMMON);
		m_nSummonStep = 0;
	}

	if(!m_PainTimer.IsActive() && (m_nState == BLACKWELL_WALK || m_nState == BLACKWELL_IDLE))
	{
		char sName[128];
		SetState(BLACKWELL_PAIN);
		m_Anim.PlayOnce(m_hAnims[BLACKWELLANIM_PAIN], this);
		m_Anim.SetLooping(m_hAnims[BLACKWELLANIM_AMBA], this);
		SoundInfo sound;
		sprintf(sName, "sounds/monsters/blackwell/blackwellpain%d.wav", RandomInt(2) + 1);
		sound.Play3D(sName, &m_vPos, 1, SOUNDRADIUS_LARGE, 0);
	}
}


void CBossCharacterBlackwell::SetGoal(DVector *pPos)
{
	SetState(BLACKWELL_WALK);
	m_pWalker->SetGoal(pPos);
	m_pWalker->m_fSpeed = 100.0f;
	m_pWalker->m_fTurnRate = 6.28318548f;
}


void CBossCharacterBlackwell::Start()
{
	ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
}


void CBossCharacterBlackwell::SetState(int nState)
{
	m_nOldState = m_nState;
	m_nState = nState;
	switch(nState)
	{
		case BLACKWELL_IDLE:
		case BLACKWELL_SUMMON:
		case BLACKWELL_WAIT:
			m_Anim.SetLooping(m_hAnims[BLACKWELLANIM_AMBA], this);
			break;
		case BLACKWELL_WALK:
			m_Anim.SetLooping(m_hAnims[BLACKWELLANIM_WALK], this);
			break;
		case BLACKWELL_TELEPORT:
			m_Anim.PlayOnce(m_hAnims[BLACKWELLANIM_VANISH], this);
			m_Anim.SetLooping((HMODELANIM)-1, this);
			break;
		case BLACKWELL_SWING:
			m_Anim.PlayOnce(m_hAnims[BLACKWELLANIM_ATTACKA], this);
			m_Anim.SetLooping(m_hAnims[BLACKWELLANIM_AMBA], this);
			break;
		case BLACKWELL_HATS:
			m_Anim.PlayOnce(m_hAnims[BLACKWELLANIM_ATTACKB], this);
			m_Anim.SetLooping(m_hAnims[BLACKWELLANIM_AMBA], this);
			break;
		case BLACKWELL_MAKECLONES:
			m_Anim.PlayOnce(m_hAnims[BLACKWELLANIM_CLONE], this);
			m_Anim.SetLooping(m_hAnims[BLACKWELLANIM_AMBA], this);
			break;
		case BLACKWELL_FIRE:
			m_Anim.PlayOnce(m_hAnims[BLACKWELLANIM_ATTACKC], this);
			m_Anim.SetLooping(m_hAnims[BLACKWELLANIM_AMBA], this);
			break;
		case BLACKWELL_DEAD:
			m_Anim.PlayFinal(m_hAnims[BLACKWELLANIM_DEATH], this);
			SetFlags(m_hObject, GetFlags(m_hObject) & ~FLAG_GRAVITY);
			SetClipToFlags(0);
			SetClipFlags(0);
			HideDamageBar(&m_hObject);
			break;
	}
}


void CBossCharacterBlackwell::ThrowHat()
{
	DVector vHat, vPlayer;
	Rotation rHat;

	m_fUnknown1b8 = 0.0f;
	g_pServerDE->GetModelNodeTransform(m_hObject, "#hat", &vHat, &rHat);
	GetPlayerPos(&vPlayer);
	CBossBlackwellHatMissile::Spawn(&vHat, &vPlayer, Random(1.5f, 3.0f));
}


void CBossCharacterBlackwell::BreatheFire()
{
	DVector vMouth;
	Direction vForward;
	Rotation rRot;

	m_fUnknown1b8 = 0.0f;
	g_pServerDE->GetModelNodeTransform(m_hObject, "#mouth", &vMouth, &rRot);
	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	rRot.GetForward(&vForward);
	vForward.NormalizeXZ();
	CBossBlackwellFireBreath::Spawn(&vMouth, &vForward);
}


void CBossCharacterBlackwell::DamagePlayer(float fDamage)
{
	HOBJECT hPlayer = 0;
	GetPlayerObject(&hPlayer);
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
	if(pPlayer)
	{
		DamageInfo damage(m_hObject, m_hObject);
		damage.m_fDamage = fDamage;
		damage.m_vDir = g_vZero;
		damage.m_nType = 0x1000;
		damage.m_Unknown28 = 1;
		g_pServerDE->GetObjectPos(pPlayer->m_hObject, &damage.m_vPos);
		pPlayer->Unknown20(&damage);
	}
}


// Gets the monsters that must die with the boss.
bool CBossCharacterBlackwell::FindMonsters()
{
	DVector vPos;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	for(int i=0; i < MAX_BLACKWELLMONSTERS; i++)
		m_hMonsters[i].Set((HOBJECT)0);

	SphereList list(&vPos, 2000.0f);
	HOBJECT hObject = 0;
	ObjectLink *pLink;
	while((pLink = list.GetNext()) != 0)
	{
		hObject = pLink->m_hObject;
		CBaseMonster *pMonster = CBaseMonster::FromHandle(hObject);
		if(pMonster && pMonster->m_fHealth != 0.0f)
		{
			DVector vMonster;
			g_pServerDE->GetObjectPos(pMonster->m_hObject, &vMonster);
			if(m_nMonsters < MAX_BLACKWELLMONSTERS)
			{
				m_hMonsters[m_nMonsters].Set(hObject);
				m_nMonsters++;
			}
		}
	}
	return m_nMonsters > 0;
}


void CBossCharacterBlackwell::KillMonster()
{
	if(!m_nMonsters)
		return;

	for(int i=0; i < MAX_BLACKWELLMONSTERS; i++)
	{
		if(m_hMonsters[i].m_hObject)
			break;
	}
	if(i == MAX_BLACKWELLMONSTERS)
	{
		m_nMonsters = 0;
		return;
	}

	HOBJECT hMonster = m_hMonsters[i].m_hObject;
	CBaseMonster *pMonster = CBaseMonster::FromHandle(hMonster);
	if(pMonster)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(hMonster, &vPos);
		DamageInfo damage(100.0f, g_vUp, vPos, 0, 0, 4, 0);
		pMonster->Unknown20(&damage);
		m_hMonsters[i].Set((HOBJECT)0);
		m_nMonsters--;
	}
}


void CBossCharacterBlackwell::TurnToPoint(DVector vPos, float fRate)
{
	Rotation rRot;
	DVector vForward;
	Direction vDir;

	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	rRot.GetForward(&vForward);
	VEC_SUB(vDir, vPos, m_vPos);
	vDir.NormalizeXZ();
	if(VEC_DOT(vForward, vDir) < 0.9f)
	{
		TurnDirection(&vForward, &vDir, fRate, 0.2f, &vPos);
		rRot.Align(&vPos, &g_vUp);
		g_pServerDE->SetObjectRotation(m_hObject, &rRot);
	}
}


void CBossCharacterBlackwell::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBossCharacter::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hController);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nState);
	SaveFloat(hWrite, m_fUnknown1b8);
	m_pWalker->Save(hWrite);
	m_Anim.Save(hWrite, dwParam);
}


void CBossCharacterBlackwell::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBossCharacter::LoadObject(hRead, dwParam);

	HOBJECT hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	m_hController.Set(hObject);
	m_nState = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fUnknown1b8 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_pWalker->Load(hRead);
	m_Anim.Load(hRead, dwParam);
}
