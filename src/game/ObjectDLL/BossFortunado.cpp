// BossFortunado.cpp -- the controller and the body of the boss Fortunado.
//
// object.lto 0x1001a370 to 0x1001cd30. The names are ours, but for the names
// of the classes and of the properties.

#include "BossFortunado.h"
#include "BaseMonster.h"
#include "CharMgr.h"
#include "ObjectCalls.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PlayerObj.h"
#include "PropReader.h"
#include "Random.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "Sound.h"

#define THROW_SPEED			300.0f
#define THROW_SPEED_FAST	600.0f
#define SPIN_SPEED			18.849556f		// radians in one second


BEGIN_CLASS(CBossControllerFortunado)
	ADD_VECTORPROP_VAL_FLAG(fortunado_start, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_ROTATIONPROP_FLAG(fortunado_facing, 0)
	ADD_VECTORPROP_VAL_FLAG(room_center, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(radius_point, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_STRINGPROP_FLAG(after_small_script_obj, "", 0)
	ADD_STRINGPROP_FLAG(after_med_script_obj, "", 0)
	ADD_STRINGPROP_FLAG(after_dead_script_obj, "", 0)
END_CLASS_DEFAULT_FLAGS(CBossControllerFortunado, CBossController, NULL, NULL, 0)

IMPLEMENT_GAMECLASS(CBossControllerFortunado)


CBossControllerFortunado::CBossControllerFortunado()
{
	ROT_INIT(m_rFacing);
	m_bActive = false;
	m_nStage = FORTUNADO_NONE;
}


CBossControllerFortunado::~CBossControllerFortunado()
{
}


void CBossControllerFortunado::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBossController::PreCreate(pCreate, nType);

	if(nType == 1)
	{
		PropReader props;
		DVector vRadius;

		props.GetVector(&m_vStart, "fortunado_start");
		props.GetRotation(&m_rFacing, "fortunado_facing");
		props.GetVector(&m_vRoomCenter, "room_center");
		props.GetVector(&vRadius, "radius_point");
		m_fRoomRadius = LineLengthXZ(vRadius.x - m_vRoomCenter.x, vRadius.z - m_vRoomCenter.z);
		props.GetString16(m_SmallScript, "after_small_script_obj");
		props.GetString16(m_MediumScript, "after_med_script_obj");
		props.GetString16(m_DeadScript, "after_dead_script_obj");
	}
}


void CBossControllerFortunado::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);

	m_pCharacter = CBossCharacterFortunado::Spawn(&m_vStart, &m_rFacing, this);
	if(m_pCharacter)
	{
		SetFlags(m_pCharacter->m_hObject, GetFlags(m_pCharacter->m_hObject) & ~FLAG_VISIBLE);
		m_nStage = FORTUNADO_WAIT;
		m_bActive = true;
	}
}


// The scripts of the level send the commands.
void CBossControllerFortunado::OnCommand(char *pCommand)
{
	if(m_bActive && m_pCharacter)
	{
		if(stricmp(pCommand, "appear") == 0)
		{
			CBossCharacterFortunado *pCharacter = m_pCharacter;
			SetFlags(pCharacter->m_hObject, GetFlags(pCharacter->m_hObject) | FLAG_VISIBLE);
			return;
		}
		if(stricmp(pCommand, "start") == 0)
		{
			m_pCharacter->Start();
			m_nStage = FORTUNADO_SMALL;
		}
		if(stricmp(pCommand, "medium") == 0)
			m_pCharacter->StartJumps();
		if(stricmp(pCommand, "large") == 0)
			m_pCharacter->StartJumps();
	}
}


void CBossControllerFortunado::OnStageDone()
{
	if(m_bActive && m_pCharacter)
	{
		if(m_nStage == FORTUNADO_SMALL)
		{
			m_nStage = FORTUNADO_MEDIUM;
			m_pCharacter->EndSmall();
			RunScriptObject(m_SmallScript);
		}
		else if(m_nStage == FORTUNADO_MEDIUM)
		{
			m_nStage = FORTUNADO_LARGE;
			m_pCharacter->EndMedium();
			RunScriptObject(m_MediumScript);
		}
		else if(m_nStage == FORTUNADO_LARGE)
		{
			m_nStage = FORTUNADO_DEAD;
			m_pCharacter->Explode();
			RunScriptObject(m_DeadScript);
			m_pCharacter = 0;
			m_bActive = false;
		}
	}
}


void CBossControllerFortunado::MakeGas(DVector *pPos)
{
	CBossFortunadoGasCloud::Spawn(pPos);
}


void CBossControllerFortunado::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBossController::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToMessageByte(hWrite, m_bActive);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vStart);
	g_pServerDE->WriteToMessageRotation(hWrite, &m_rFacing);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vRoomCenter);
	SaveFloat(hWrite, m_fRoomRadius);
	g_pServerDE->WriteToMessageString(hWrite, m_SmallScript);
	g_pServerDE->WriteToMessageString(hWrite, m_MediumScript);
	g_pServerDE->WriteToMessageString(hWrite, m_DeadScript);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nStage);
}


void CBossControllerFortunado::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBossController::LoadObject(hRead, dwParam);

	m_bActive = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	g_pServerDE->ReadFromMessageVector(hRead, &m_vStart);
	g_pServerDE->ReadFromMessageRotation(hRead, &m_rFacing);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vRoomCenter);
	m_fRoomRadius = g_pServerDE->ReadFromMessageFloat(hRead);
	m_SmallScript.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_MediumScript.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_DeadScript.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_nStage = g_pServerDE->ReadFromMessageDWord(hRead);
}


static HMODELANIM	s_hWalk = (HMODELANIM)-1;			// 0x1012bb20
static HMODELANIM	s_hPain = (HMODELANIM)-1;			// 0x1012bb24
static HMODELANIM	s_hStand = (HMODELANIM)-1;			// 0x1012bb28
static HMODELANIM	s_hAttack = (HMODELANIM)-1;			// 0x1012bb2c
static HMODELANIM	s_hFly = (HMODELANIM)-1;			// 0x1012bb30
static HMODELANIM	s_hBounce = (HMODELANIM)-1;			// 0x1012bb34
static HMODELANIM	s_hInflate = (HMODELANIM)-1;		// 0x1012bb38


BEGIN_CLASS(CBossCharacterFortunado)
END_CLASS_DEFAULT_FLAGS(CBossCharacterFortunado, CBossCharacter, NULL, NULL, CF_HIDDEN)


static DamageBar	s_DamageBar(2, 800.0f, "Fortunado", 999.0f);		// 0x10150140


CBossCharacterFortunado* CBossCharacterFortunado::Create(ObjectCreateStruct *pStruct)
{
	static HCLASS hClass = g_pServerDE->GetClass("CBossCharacterFortunado");
	return (CBossCharacterFortunado*)g_pServerDE->CreateObject(hClass, pStruct);
}


CBossCharacterFortunado::CBossCharacterFortunado()
{
	m_hController = 0;
	m_fChaseTime = 0.0f;
	m_nState = FORTUNADO_IDLE;
	m_pWalker = BossWalker::Create(this);
	m_pWalker->SetParams(80.0f, 3.14159274f, 1.57079637f, 500.0f);
	m_nJumps = 0;
	m_fScale = 1.0f;
}


CBossCharacterFortunado::~CBossCharacterFortunado()
{
	if(m_pWalker)
	{
		delete m_pWalker;
		m_pWalker = 0;
	}
}


CBossCharacterFortunado* CBossCharacterFortunado::Spawn(DVector *pPos, DRotation *pRot, CBossControllerFortunado *pController)
{
	ObjectCreate create((DBYTE)OT_MODEL);

	create.SetFilename("models\\creatures\\fortunado.abc");
	*create.m_pFlags = 0x82081;
	SetVec(create.m_pScale, 1.0f, 1.0f, 1.0f);
	create.SetSkinName("skins\\creatures\\fortunado.dtx");
	*create.m_pPos = *pPos;
	*create.m_pRotation = *pRot;

	CBossCharacterFortunado *pBoss = Create(&create);
	if(pBoss)
	{
		pBoss->m_hController = pController->m_hObject;
		pBoss->m_vStart = *pPos;
	}
	return pBoss;
}


void CBossCharacterFortunado::InitialUpdate(int nType)
{
	CBossCharacter::InitialUpdate(nType);

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);

	static int s_nFirst = 1;			// 0x1012bb3c
	if(s_nFirst-- == 1)
	{
		s_hWalk = GetAnim(m_hObject, "Walk");
		s_hAttack = GetAnim(m_hObject, "AttackA");
		s_hStand = GetAnim(m_hObject, "stand");
		s_hFly = GetAnim(m_hObject, "Fly");
		s_hBounce = GetAnim(m_hObject, "Bounce");
		s_hPain = GetAnim(m_hObject, "Pain");
		s_hInflate = GetAnim(m_hObject, "Inflate");
	}

	if(nType != 3)
	{
		DVector vMin, vMax;
		g_pServerDE->GetModelAnimUserDims(m_hObject, &vMin, &vMax, s_hStand);
		SetDims(&vMin, &vMax, true);
		PlayStand();
	}
	g_pServerDE->SetObjectUserFlags2(m_hObject, 0x48000000);
	SetClipFlags(0x40);
	SetClipToFlags(1);
}


void CBossCharacterFortunado::ModelStringKey(void *pData)
{
	ArgList *pArgs = (ArgList*)pData;

	for(int i=0; i < pArgs->argc; i++)
	{
		if(stricmp(pArgs->argv[i], "appearright") == 0)
			MakeRightMissile();
		else if(stricmp(pArgs->argv[i], "releaseright") == 0)
			ThrowRightMissile();
		else if(stricmp(pArgs->argv[i], "appearleft") == 0)
			MakeLeftMissile();
		else if(stricmp(pArgs->argv[i], "releaseleft") == 0)
			ThrowLeftMissile();
	}
}


void CBossCharacterFortunado::Update()
{
	CBossControllerFortunado *pController = CBossControllerFortunado::FromHandle(m_hController);
	if(!pController)
		return;

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	if(m_nState == FORTUNADO_IDLE)
		return;

	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > 0.2f)
		fTime = 0.2f;

	DVector vPlayer, vPos, vDiff;
	Direction vDir;
	GetPlayerPos(&vPlayer);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	VEC_SUB(vDiff, vPlayer, vPos);
	VEC_COPY(vDir, vDiff);
	float fDist = vDir.Normalize();

	if(m_nState == FORTUNADO_CHASE)
	{
		m_fChaseTime += fTime;
		if(m_fChaseTime >= 5.0f)
			SetState(FORTUNADO_THROW);
		else if(fDist < 100.0f)
		{
			m_pWalker->SetGoal(&vPos);
			m_pWalker->LookAt(&vPlayer);
			PlayStand();
		}
		else
		{
			m_pWalker->SetGoal(&vPlayer);
			PlayWalk();
		}
		m_pWalker->Update(fTime);
	}
	else if(m_nState != FORTUNADO_RETURN1 && m_nState != FORTUNADO_RETURN2)
	{
		if(m_nState == FORTUNADO_THROW)
		{
			m_pWalker->SetGoal(&vPos);
			m_pWalker->LookAt(&vPlayer);
			PlayStand();
			if(m_Anim.Update(this) == true)
				SetState(FORTUNADO_CHASE);
		}
		else if(m_nState == FORTUNADO_GROW1)
		{
			m_fGrowTime += fTime;
			if(m_fGrowTime >= 4.0f)
			{
				m_fHealth = 2000.0f;
				SetScale(2.0f);
			}
			else
			{
				float fGrow = m_fGrowTime - 1.0f;
				if(fGrow < 0.0f)
					fGrow = 0.0f;
				m_fHealth = fGrow * (2000.0f/3.0f);
				SetScale((2.0f - m_fGrowScale) * (fGrow * (1.0f/3.0f)) + m_fGrowScale);
			}
			ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
		}
		else if(m_nState == FORTUNADO_GROW2)
		{
			m_fGrowTime += fTime;
			if(m_fGrowTime >= 4.0f)
			{
				m_fHealth = 3000.0f;
				SetScale(4.0f);
			}
			else
			{
				float fGrow = m_fGrowTime - 1.0f;
				if(fGrow < 0.0f)
					fGrow = 0.0f;
				m_fHealth = fGrow * (3000.0f/3.0f);
				SetScale((4.0f - m_fGrowScale) * (fGrow * (1.0f/3.0f)) + m_fGrowScale);
			}
			ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
		}
		else if(m_nState == FORTUNADO_JUMP)
		{
			m_Anim.Update(this);
			if(m_fJumpTime < 0.2f && fTime + m_fJumpTime >= 0.2f)
				m_Anim.PlayOnce(s_hAttack, this);
			if(m_fJumpTime < 1.5f && fTime + m_fJumpTime >= 1.5f && pController->m_nStage == FORTUNADO_LARGE)
				SetState(FORTUNADO_SPIN);
			if(m_fJumpTime < 2.5f && fTime + m_fJumpTime >= 2.5f)
			{
				m_Anim.PlayOnce(s_hBounce, this);
				SoundInfo sound;
				sound.Play3D("sounds\\monsters\\fortunado\\fortbounce.wav", &vPos, 2, SOUNDRADIUS_LARGE, 0);
			}

			m_fJumpTime += fTime;
			if(m_fJumpTime < 3.0f)
			{
				float fJumpDist = m_fJumpTime * m_fJumpDist * (1.0f/3.0f);
				DVector vNew = m_vJumpFrom;
				vNew.x += fJumpDist * m_vJumpDir.x;
				vNew.z += fJumpDist * m_vJumpDir.z;
				vNew.y = (400.0f - m_fJumpTime * (400.0f/3.0f)) * m_fJumpTime + m_fJumpY;
				g_pServerDE->SetObjectPos(m_hObject, &vNew);
				m_pWalker->SetGoal(&vNew);
				m_pWalker->LookAt(&vPlayer);
			}
			else
			{
				g_pServerDE->SetObjectPos(m_hObject, &m_vJumpTo);
				m_pWalker->SetGoal(&m_vJumpTo);
				m_pWalker->LookAt(&vPlayer);
				StartJump();
				MakeGas();
			}
			m_pWalker->Update(fTime);
		}
		else if(m_nState == FORTUNADO_SPIN)
		{
			Rotation rRot;
			g_pServerDE->GetObjectRotation(m_hObject, &rRot);
			rRot.RotateAroundAxis(&g_vUp, fTime * SPIN_SPEED);
			g_pServerDE->SetObjectRotation(m_hObject, &rRot);

			m_fSpinTime += fTime;
			if(m_fSpinTime > 4.0f)
				SetState(FORTUNADO_JUMP);

			m_fSpinShotTime += fTime;
			while(m_fSpinShotTime >= 0.2f)
			{
				CBossFortunadoMissile *pMissile = CBossFortunadoMissile::Spawn(m_fScale);
				if(pMissile)
				{
					g_pServerDE->SetObjectPos(pMissile->m_hObject, &vPos);
					if(Random() <= 0.4f)
					{
						Direction vThrow;
						VEC_COPY(vThrow, vDiff);
						DVector vOffset(RandomOffset(0.1f, 0.0f), RandomOffset(0.1f, 0.0f), RandomOffset(0.1f, 0.0f));
						vThrow.x += vOffset.x;
						vThrow.y += vOffset.y;
						vThrow.z += vOffset.z;
						vThrow.Normalize();
						pMissile->Throw(&vThrow, 800.0f);
					}
					else
					{
						Direction vThrow;
						vThrow.Init(RandomOffset(2.0f, 1.0f), RandomOffset(-1.0f, 0.0f), RandomOffset(2.0f, 1.0f));
						vThrow.Normalize();
						pMissile->Throw(&vThrow, 800.0f);
					}
				}
				m_fSpinShotTime -= 0.2f;
			}
		}
	}
	else
	{
		m_pWalker->SetGoal(&vPos);
		m_pWalker->LookAt(&vPlayer);
		m_pWalker->Update(fTime);

		float fPart;
		m_fReturnTime += fTime;
		if(m_fReturnTime >= 1.4f)
			fPart = 1.0f;
		else
			fPart = fTime / ((1.4f - m_fReturnTime) + fTime);

		DVector vNew;
		vNew.x = (m_vStart.x - vPos.x) * fPart + vPos.x;
		vNew.y = (m_vStart.y - vPos.y) * fPart + vPos.y;
		vNew.z = (m_vStart.z - vPos.z) * fPart + vPos.z;
		g_pServerDE->Physics()->MoveObject(m_hObject, &vNew, 0);
		if(m_fReturnTime >= 2.6f)
		{
			if(m_nState == FORTUNADO_RETURN1)
				Grow1();
			else
				Grow2();
		}
	}
	MoveMissiles();
}


void CBossCharacterFortunado::Unknown20(DamageInfo *pDamage)
{
	CBossControllerFortunado *pController = CBossControllerFortunado::FromHandle(m_hController);
	if(!pController)
		return;

	if(m_nState == FORTUNADO_CHASE || m_nState == FORTUNADO_THROW || m_nState == FORTUNADO_JUMP || m_nState == FORTUNADO_SPIN)
	{
		float fDamage = pDamage->m_fDamage;
		if(pDamage->m_Unknown28 & 2)
			fDamage *= 0.05f;
		m_fHealth -= fDamage;
		if(m_fHealth < 0.0f)
			m_fHealth = 0.0f;
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
		if(m_fHealth <= 0.0f)
		{
			if(m_nState == FORTUNADO_CHASE || m_nState == FORTUNADO_THROW || m_nState == FORTUNADO_JUMP || m_nState == FORTUNADO_SPIN)
				pController->OnStageDone();
		}
	}
}


void CBossCharacterFortunado::Start()
{
	if(m_nState == FORTUNADO_IDLE)
	{
		SetState(FORTUNADO_CHASE);
		m_fHealth = 800.0f;
		s_DamageBar.m_fMax = 800.0f;
		ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
	}
}


void CBossCharacterFortunado::EndSmall()
{
	RemoveMissiles();
	SetState(FORTUNADO_RETURN1);
}


void CBossCharacterFortunado::Grow1()
{
	SetState(FORTUNADO_GROW1);
	s_DamageBar.m_fMax = 2000.0f;
}


void CBossCharacterFortunado::Grow2()
{
	SetState(FORTUNADO_GROW2);
	s_DamageBar.m_fMax = 3000.0f;
}


void CBossCharacterFortunado::StartJumps()
{
	SetState(FORTUNADO_JUMP);
	StartJump();
}


void CBossCharacterFortunado::EndMedium()
{
	RemoveMissiles();
	SetState(FORTUNADO_RETURN2);
}


// If the parts of bodies are off, retail does not remove the object.
void CBossCharacterFortunado::Explode()
{
	if(g_GibDetail.m_nGibs)
	{
		DVector vPos, vMin, vMax;
		g_pServerDE->GetObjectDims(m_hObject, &vMin, &vMax);
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		AddGibEffect(&vPos, &vMin, &vMax, 1.0f);
		if(g_GibDetail.m_nGibs > 0)
		{
			for(int i=0; i < 20; i++)
			{
				DVector vDir, vGib;
				RandomDirection(&vDir);
				vGib.x = vDir.x * 20.0f + vPos.x;
				vGib.y = vDir.y * 20.0f + vPos.y;
				vGib.z = vDir.z * 20.0f + vPos.z;
				vDir.y += 0.5f;
				vDir *= RandomOffset(50.0f, -200.0f);
				float fScale = RandomOffset(2.5f, -1.0f);
				AddGib(m_hObject, &vGib, &vMin, &vMax, &vDir, fScale, 3.0f, 1, true);
				SoundInfo sound;
				sound.Play3D("sounds/damage/splatter3.wav", &vGib, 2, SOUNDRADIUS_LARGE, 0);
			}
		}
		g_pServerDE->RemoveObject(m_hObject);
	}
}


void CBossCharacterFortunado::StartJump()
{
	CBossControllerFortunado *pController = CBossControllerFortunado::FromHandle(m_hController);
	if(!pController)
		return;

	g_pServerDE->GetObjectPos(m_hObject, &m_vJumpFrom);
	m_fJumpY = m_vJumpFrom.y;
	m_fJumpTime = 0.0f;
	GetPlayerPos(&m_vJumpTo);
	m_vJumpTo.y = m_fJumpY;

	if(pController->m_nStage != FORTUNADO_LARGE)
	{
		// The jump stays in a circle around the center of the world.
		Direction vCenter;
		vCenter.x = m_vJumpTo.x - g_vZero.x;
		vCenter.y = 0.0f;
		vCenter.z = m_vJumpTo.z - g_vZero.z;
		float fLen = vCenter.Dot(vCenter);
		if(fLen <= 0.00001)
			fLen = 0.0f;
		else
			fLen = (float)sqrt(fLen);
		if(fLen > 386.0f)
		{
			VEC_COPY(vCenter, m_vJumpTo);
			vCenter.Normalize();
			m_vJumpTo.x = vCenter.x * 386.0f;
			m_vJumpTo.y = vCenter.y * 386.0f;
			m_vJumpTo.z = vCenter.z * 386.0f;
			m_vJumpTo.y = m_fJumpY;
		}
	}

	VEC_SUB(m_vJumpDir, m_vJumpTo, m_vJumpFrom);
	m_fJumpDist = m_vJumpDir.Normalize();
	m_pWalker->SetGravity(false);
	m_nJumps++;
}


// The feet stay at the same height.
void CBossCharacterFortunado::SetScale(float fScale)
{
	DVector vMin, vMax, vNewMin, vNewMax, vScale, vPos;

	g_pServerDE->Physics()->GetObjectDims(m_hObject, &vMin, &vMax);
	float fOldFeet = -vMin.y;
	g_pServerDE->GetModelAnimUserDims(m_hObject, &vNewMin, &vNewMax, s_hStand);
	vNewMin *= fScale;
	vNewMax *= fScale;
	float fNewFeet = -vNewMin.y;
	g_pServerDE->Physics()->SetObjectDims(m_hObject, &vNewMin, &vNewMax, 0);

	m_fScale = fScale;
	VEC_SET(vScale, fScale, fScale, fScale);
	g_pServerDE->ScaleObject(m_hObject, &vScale);

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	float fMove = fNewFeet - fOldFeet;
	vPos.y += fMove;
	g_pServerDE->SetObjectPos(m_hObject, &vPos);
	if(m_nState == FORTUNADO_GROW2 || m_nState == FORTUNADO_JUMP)
	{
		m_fJumpY += fMove;
		m_vJumpFrom.y += fMove;
		m_vJumpTo.y += fMove;
	}
}


void CBossCharacterFortunado::SetState(int nState)
{
	if(nState == m_nState)
		return;

	m_nState = nState;
	if(nState == FORTUNADO_CHASE)
		m_fChaseTime = 0.0f;
	else if(nState == FORTUNADO_THROW)
		m_Anim.PlayOnce(s_hAttack, this);
	else if(nState == FORTUNADO_RETURN1)
	{
		m_Anim.PlayOnce(s_hPain, this);
		m_fReturnTime = 0.0f;
	}
	else if(nState == FORTUNADO_GROW1)
	{
		m_Anim.PlayFinal(s_hInflate, this);
		m_fGrowTime = 0.0f;
		m_fGrowScale = m_fScale;
	}
	else if(nState == FORTUNADO_JUMP)
		m_Anim.SetLooping(s_hFly, this);
	else if(nState == FORTUNADO_RETURN2)
	{
		m_Anim.PlayOnce(s_hPain, this);
		m_fReturnTime = 0.0f;
	}
	else if(nState == FORTUNADO_GROW2)
	{
		m_Anim.PlayFinal(s_hInflate, this);
		m_fGrowTime = 0.0f;
		m_fGrowScale = m_fScale;
	}
	else if(nState == FORTUNADO_SPIN)
	{
		m_Anim.SetLooping(s_hStand, this);
		m_fSpinTime = 0.0f;
		m_fSpinShotTime = 0.0f;
	}
}


void CBossCharacterFortunado::PlayWalk()
{
	m_Anim.SetLooping(s_hWalk, this);
}


void CBossCharacterFortunado::PlayStand()
{
	m_Anim.SetLooping(s_hStand, this);
}


void CBossCharacterFortunado::MakeGas()
{
	CBossControllerFortunado *pController = CBossControllerFortunado::FromHandle(m_hController);
	if(pController)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		pController->MakeGas(&vPos);
	}
}


void CBossCharacterFortunado::MakeRightMissile()
{
	CBossFortunadoMissile *pMissile = CBossFortunadoMissile::Spawn(m_fScale * 1.1f);
	if(pMissile)
	{
		m_hRightMissile.Set(pMissile->m_hObject);
		MoveMissiles();
	}
}


void CBossCharacterFortunado::MakeLeftMissile()
{
	CBossFortunadoMissile *pMissile = CBossFortunadoMissile::Spawn(m_fScale);
	if(pMissile)
	{
		m_hLeftMissile.Set(pMissile->m_hObject);
		MoveMissiles();
	}
}


void CBossCharacterFortunado::ThrowRightMissile()
{
	if(!m_hRightMissile.m_hObject)
		return;
	CBossFortunadoMissile *pMissile = CBossFortunadoMissile::FromHandle(m_hRightMissile.m_hObject);
	if(!pMissile)
		return;
	m_hRightMissile.Clear();

	DVector vMissile, vPos, vPlayer, vThrow;
	Direction vDir, vForward;
	g_pServerDE->GetObjectPos(pMissile->m_hObject, &vMissile);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);			// retail does not use it
	GetPlayerPos(&vPlayer);
	VEC_SUB(vDir, vPlayer, vMissile);
	vDir.Normalize();

	Rotation rRot;
	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	rRot.GetForward(&vForward);
	vForward.y = vDir.y;
	vForward.Normalize();
	TurnDirection(&vForward, &vDir, 0.392699093f, 1.0f, &vThrow);

	float fSpeed = THROW_SPEED;
	if(m_nState != FORTUNADO_THROW)
		fSpeed = THROW_SPEED_FAST;
	pMissile->Throw(&vThrow, fSpeed);
}


void CBossCharacterFortunado::ThrowLeftMissile()
{
	if(!m_hLeftMissile.m_hObject)
		return;
	CBossFortunadoMissile *pMissile = CBossFortunadoMissile::FromHandle(m_hLeftMissile.m_hObject);
	if(!pMissile)
		return;
	m_hLeftMissile.Clear();

	DVector vMissile, vPlayer, vThrow;
	Direction vDir, vForward;
	g_pServerDE->GetObjectPos(pMissile->m_hObject, &vMissile);
	GetPlayerPos(&vPlayer);
	VEC_SUB(vDir, vPlayer, vMissile);
	vDir.Normalize();

	Rotation rRot;
	g_pServerDE->GetObjectRotation(m_hObject, &rRot);
	rRot.GetForward(&vForward);
	vForward.y = vDir.y;
	vForward.Normalize();
	TurnDirection(&vForward, &vDir, 0.392699093f, 1.0f, &vThrow);

	float fSpeed = THROW_SPEED;
	if(m_nState != FORTUNADO_THROW)
		fSpeed = THROW_SPEED_FAST;
	pMissile->Throw(&vThrow, fSpeed);
}


void CBossCharacterFortunado::RemoveMissiles()
{
	if(m_hLeftMissile.m_hObject)
	{
		CBossFortunadoMissile *pMissile = CBossFortunadoMissile::FromHandle(m_hLeftMissile.m_hObject);
		if(pMissile)
			g_pServerDE->RemoveObject(pMissile->m_hObject);
	}
	if(m_hRightMissile.m_hObject)
	{
		CBossFortunadoMissile *pMissile = CBossFortunadoMissile::FromHandle(m_hRightMissile.m_hObject);
		if(pMissile)
			g_pServerDE->RemoveObject(pMissile->m_hObject);
	}
}


void CBossCharacterFortunado::MoveMissiles()
{
	if(m_hLeftMissile.m_hObject)
	{
		CBossFortunadoMissile *pMissile = CBossFortunadoMissile::FromHandle(m_hLeftMissile.m_hObject);
		if(pMissile)
		{
			DVector vPos;
			Rotation rRot;
			g_pServerDE->GetModelNodeTransform(m_hObject, "#lhand", &vPos, &rRot);
			g_pServerDE->SetObjectPos(pMissile->m_hObject, &vPos);
			g_pServerDE->SetObjectRotation(pMissile->m_hObject, &rRot);
		}
	}
	if(m_hRightMissile.m_hObject)
	{
		CBossFortunadoMissile *pMissile = CBossFortunadoMissile::FromHandle(m_hRightMissile.m_hObject);
		if(pMissile)
		{
			DVector vPos;
			Rotation rRot;
			g_pServerDE->GetModelNodeTransform(m_hObject, "#rhand", &vPos, &rRot);
			g_pServerDE->SetObjectPos(pMissile->m_hObject, &vPos);
			g_pServerDE->SetObjectRotation(pMissile->m_hObject, &rRot);
		}
	}
}


void CBossCharacterFortunado::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBossCharacter::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToMessageDWord(hWrite, m_nState);
	SaveFloat(hWrite, m_fJumpTime);
	SaveFloat(hWrite, m_fJumpY);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vJumpFrom);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vJumpTo);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vJumpDir);
	SaveFloat(hWrite, m_fJumpDist);
	SaveFloat(hWrite, m_fScale);
	SaveFloat(hWrite, m_fGrowTime);
	SaveFloat(hWrite, m_fGrowScale);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nJumps);
	SaveFloat(hWrite, m_fSpinTime);
	SaveFloat(hWrite, m_fSpinShotTime);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vStart);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hController);
	m_pWalker->Save(hWrite);
	m_Anim.Save(hWrite, dwParam);
	SaveFloat(hWrite, m_fChaseTime);
}


void CBossCharacterFortunado::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBossCharacter::LoadObject(hRead, dwParam);

	m_nState = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fJumpTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fJumpY = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vJumpFrom);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vJumpTo);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vJumpDir);
	m_fJumpDist = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fScale = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fGrowTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fGrowScale = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nJumps = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fSpinTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSpinShotTime = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vStart);

	HOBJECT hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	m_hController = hObject;
	m_pWalker->Load(hRead);
	m_Anim.Load(hRead, dwParam);
	SaveFloat(hRead, m_fChaseTime);			// retail writes here; it must read
}
