// BossMap24Unipsycho.cpp -- the two unipsychos of map 24, with their pipes and their ring of fire.
//
// object.lto 0x1001ddd0 to 0x100216e0. The names are ours, but for the names
// of the classes and of the properties.

#include "BossMap24Unipsycho.h"
#include "CacheList.h"
#include "CharMgr.h"
#include "ObjectCalls.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "Print.h"
#include "ProjectileUni.h"
#include "PropReader.h"
#include "Random.h"
#include "SaveLoad.h"
#include "ScriptCommands.h"
#include "SphereList.h"
#include "../Shared/MsgIds.h"

// Keeps a value in a range.
#define CLAMP_VALUE(val, min, max) \
	if((val) < (min)) \
		(val) = (min); \
	else if((val) > (max)) \
		(val) = (max);

#define IMPLEMENT_FROMHANDLE(name) \
	name* name::FromHandle(HOBJECT &hObject) \
	{ \
		static HCLASS hClass = g_pServerDE->GetClass(#name); \
		HCLASS hObjClass = g_pServerDE->GetObjectClass(hObject); \
		bool bIsClass = false; \
		if(hClass) \
			bIsClass = (g_pServerDE->IsKindOf(hObjClass, hClass) == DTRUE); \
		if(bIsClass) \
			return (name*)g_pServerDE->HandleToObject(hObject); \
		return 0; \
	}


BEGIN_CLASS(CBossControllerMap24Unipsycho)
	ADD_VECTORPROP_VAL_FLAG(room_center, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(radius_point, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(pipe_12_00, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(pipe_1_30, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(pipe_3_00, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(pipe_4_30, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(pipe_6_00, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(pipe_7_30, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(pipe_9_00, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_VECTORPROP_VAL_FLAG(pipe_10_30, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_STRINGPROP_FLAG(ending_cinematic, "cinematics\\", 0)
	ADD_REALPROP_FLAG(move_rate, 256.0f, 0)
	ADD_REALPROP_FLAG(character_firing_time, 5.0f, 0)
	ADD_REALPROP_FLAG(character_minimum_circle_time, 3.0f, 0)
	ADD_REALPROP_FLAG(character_one_dead_speedup, 1.5f, 0)
	ADD_REALPROP_FLAG(projectile_damage, 4.0f, 0)
	ADD_REALPROP_FLAG(projectile_speed, 400.0f, 0)
	ADD_REALPROP_FLAG(projectile_turn_speed, 0.7853982f, 0)
END_CLASS_DEFAULT_FLAGS(CBossControllerMap24Unipsycho, CBossController, NULL, NULL, 0)

IMPLEMENT_FROMHANDLE(CBossControllerMap24Unipsycho)


static CBossControllerMap24Unipsycho	*s_pController = 0;		// 0x101504c4

// The properties set these.
static float	s_fFiringTime = 5.0f;							// 0x1012bd40
static float	s_fMinimumCircleTime = 3.0f;					// 0x1012bd44
static float	s_fOneDeadSpeedup = 1.5f;						// 0x1012bd48
static float	s_fProjectileDamage = 4.0f;						// 0x1012bd4c
static float	s_fProjectileSpeed = 400.0f;					// 0x1012bd50
static float	s_fProjectileTurnSpeed = 0.785398185f;			// 0x1012bd54


float CBossControllerMap24Unipsycho::GetProjectileTurnSpeed()
{
	return s_fProjectileTurnSpeed;
}


float CBossControllerMap24Unipsycho::GetProjectileSpeed()
{
	return s_fProjectileSpeed;
}


float CBossControllerMap24Unipsycho::GetProjectileDamage()
{
	return s_fProjectileDamage;
}


bool CBossControllerMap24Unipsycho::IsOver()
{
	if(!s_pController)
		return true;

	return s_pController->m_nState == UNI_OVER;
}


CBossControllerMap24Unipsycho::CBossControllerMap24Unipsycho()
	: m_fCircleTime(0.0f), m_fFireTime(0.0f), m_fEndTime(0.0f)
{
	int i;

	m_nState = UNI_IDLE;
	m_fAngle = 0.0f;
	m_vRoomCenter.x = m_vRoomCenter.y = m_vRoomCenter.z = 0.0f;
	m_vRadiusPoint.x = m_vRadiusPoint.y = m_vRadiusPoint.z = 0.0f;
	for(i=0; i < UNI_PIPES; i++)
	{
		m_vPipes[i].x = m_vPipes[i].y = m_vPipes[i].z = 0.0f;
		m_bPipesHit[i] = false;
		m_fPipeAngles[i] = 0.0f;
		m_hPipes[i] = 0;
		m_pPipes[i] = 0;
	}
	m_fMoveRate = 256.0f;
	for(i=0; i < UNI_CHARACTERS; i++)
	{
		m_hCharacters[i] = 0;
		m_pCharacters[i] = 0;
	}
	m_bRing = false;
	m_fRingRadius = 0.0f;
	m_hFlame = 0;
	m_pFlame = 0;
	m_fRadius = 100.0f;
	m_fTurnSpeed = 0.52359879f;
	m_fRingTime = 0.0f;
	m_bRingHit = false;
	s_pController = this;
}


CBossControllerMap24Unipsycho::~CBossControllerMap24Unipsycho()
{
	s_pController = 0;
}


void CBossControllerMap24Unipsycho::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBossController::PreCreate(pCreate, nType);

	if(nType == 1)
	{
		PropReader props;

		props.GetVector(&m_vRoomCenter, "room_center");
		props.GetVector(&m_vRadiusPoint, "radius_point");
		props.GetFloat(&m_fMoveRate, "move_rate");
		props.GetVector(&m_vPipes[0], "pipe_12_00");
		props.GetVector(&m_vPipes[1], "pipe_1_30");
		props.GetVector(&m_vPipes[2], "pipe_3_00");
		props.GetVector(&m_vPipes[3], "pipe_4_30");
		props.GetVector(&m_vPipes[4], "pipe_6_00");
		props.GetVector(&m_vPipes[5], "pipe_7_30");
		props.GetVector(&m_vPipes[6], "pipe_9_00");
		props.GetVector(&m_vPipes[7], "pipe_10_30");
		props.GetString256(m_Cinematic, "ending_cinematic");
		props.GetFloat(&s_fFiringTime, "character_firing_time");
		props.GetFloat(&s_fMinimumCircleTime, "character_minimum_circle_time");
		props.GetFloat(&s_fOneDeadSpeedup, "character_one_dead_speedup");
		props.GetFloat(&s_fProjectileDamage, "projectile_damage");
		props.GetFloat(&s_fProjectileSpeed, "projectile_speed");
		props.GetFloat(&s_fProjectileTurnSpeed, "projectile_turn_speed");
	}
}


void CBossControllerMap24Unipsycho::InitialUpdate(int nType)
{
	int i;

	if(nType == 3)
		return;

	if(m_fMoveRate < 1.0f)
	{
		PrintAll("CBossControllerMap24Unipsycho: invalid move rate.");
		return;
	}
	if(m_fMoveRate > 1000.0f)
	{
		PrintAll("CBossControllerMap24Unipsycho: invalid move rate.");
		return;
	}

	m_vRoomCenter.y += 1.0f;
	m_vRadiusPoint.y = m_vRoomCenter.y;
	DVector vRadius;
	VEC_SUB(vRadius, m_vRadiusPoint, m_vRoomCenter);
	float fRadius = vRadius.Mag();
	m_fRadius = fRadius;
	if(fRadius < 100.0f)
	{
		PrintAll("CBossControllerMap24Unipsycho: invalid radius.");
		return;
	}
	if(fRadius > 10000.0f)
	{
		PrintAll("CBossControllerMap24Unipsycho: invalid radius.");
		return;
	}
	m_fTurnSpeed = m_fMoveRate / fRadius;

	for(i=0; i < UNI_PIPES; i++)
	{
		float x = m_vPipes[i].x - m_vRoomCenter.x;
		float z = m_vPipes[i].z - m_vRoomCenter.z;
		float fAngle = (float)atan2(-x, z);
		WrapAngle(fAngle);
		m_fPipeAngles[i] = fAngle;
	}

	{
		ObjectMessage msg(this);
		msg.WriteByte(0x55);
		msg.WriteByte(0);
		for(i=0; i < UNI_PIPES; i++)
			msg.WriteVector(m_vPipes[i]);
		msg.WriteVector(m_vRoomCenter);
	}

	if(CreateObjects())
	{
		LoadScript(m_Cinematic);
		m_fCircleTime += 9999.0f;
		CLAMP_VALUE(s_fFiringTime, 1.0f, 100.0f)
		CLAMP_VALUE(s_fMinimumCircleTime, 0.0f, 9999.0f)
		CLAMP_VALUE(s_fOneDeadSpeedup, 0.5f, 10.0f)
		CLAMP_VALUE(s_fProjectileDamage, 0.1f, 9999.0f)
		CLAMP_VALUE(s_fProjectileSpeed, 1.0f, 9999.0f)
		CLAMP_VALUE(s_fProjectileTurnSpeed, 0.0f, 100.0f)
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
		m_bUnknown54 = true;
	}
}


bool CBossControllerMap24Unipsycho::CreateObjects()
{
	ObjectCreate create((DBYTE)OT_MODEL);

	create.SetFilename("models\\creatures\\unipsycho.abc");
	create.SetSkinName("skins\\creatures\\unipsycho.dtx");
	*create.m_pNextUpdate = 0.001f;

	GetCirclePos(m_fAngle, create.m_pPos);
	GetCircleRotation(m_fAngle, create.m_pRotation);
	CBossCharacterMap24Unipsycho *pCharacter = CBossCharacterMap24Unipsycho::Create(&create);
	if(pCharacter)
		m_hCharacters[0] = pCharacter->m_hObject;
	m_pCharacters[0] = pCharacter;
	pCharacter->SetController(m_hObject);

	GetCirclePos(m_fAngle + MATH_PI, create.m_pPos);
	GetCircleRotation(m_fAngle + MATH_PI, create.m_pRotation);
	pCharacter = CBossCharacterMap24Unipsycho::Create(&create);
	if(pCharacter)
		m_hCharacters[1] = pCharacter->m_hObject;
	m_pCharacters[1] = pCharacter;
	pCharacter->SetController(m_hObject);

	create.m_pStruct->m_ObjectType = OT_NORMAL;
	create.SetFilename("");
	create.SetSkinName("");
	for(int i=0; i < UNI_PIPES; i++)
	{
		DVector vForward;					// retail does not use it
		*create.m_pPos = m_vPipes[i];
		GetCircleRotation(m_fPipeAngles[i] + MATH_HALFPI, create.m_pRotation);
		((Rotation*)create.m_pRotation)->GetForward(&vForward);
		CBossEffectMap24UnipsychoPipe *pPipe = CBossEffectMap24UnipsychoPipe::Create(&create);
		if(pPipe)
		{
			m_hPipes[i] = pPipe->m_hObject;
			m_pPipes[i] = pPipe;
			pPipe->SetController(m_hObject, i);
		}
	}

	create.m_pStruct->m_ObjectType = OT_NORMAL;
	create.SetFilename("");
	create.SetSkinName("");
	g_pServerDE->GetObjectPos(m_hObject, create.m_pPos);
	CBossEffectMap24UnipsychoFlame *pFlame = CBossEffectMap24UnipsychoFlame::Create(&create);
	if(pFlame)
	{
		m_hFlame = pFlame->m_hObject;
		pFlame->SetController(m_hObject);
	}
	return true;
}


void CBossControllerMap24Unipsycho::SetState(int nState)
{
	if(nState == m_nState)
		return;

	if(nState == UNI_SLOWDOWN)
	{
		m_nState = nState;
		m_Slowdown.Set(m_fTurnSpeed * -2.0f, m_fTurnSpeed, m_fAngle, 0.0f);
	}
	else if(nState == UNI_CIRCLE)
	{
		m_nState = nState;
		m_fCircleTime = 0.0f;
		if(!m_pCharacters[0]->IsDead())
			m_pCharacters[0]->PlayRun();
		if(!m_pCharacters[1]->IsDead())
			m_pCharacters[1]->PlayRun();
	}
	else if(nState == UNI_FIRE)
	{
		m_nState = nState;
		m_fFireTime = 0.0f;
		if(!m_pCharacters[0]->IsDead())
			m_pCharacters[0]->PlayAttack();
		if(!m_pCharacters[1]->IsDead())
			m_pCharacters[1]->PlayAttack();
	}
	else if(nState == UNI_ENDING)
	{
		m_nState = nState;
		m_fEndTime = 0.0f;
	}
	else if(nState == UNI_OVER)
		m_nState = nState;
}


void CBossControllerMap24Unipsycho::Update()
{
	if(!m_bUnknown54)
		return;

	float fTime = g_pServerDE->GetFrameTime();
	Move(fTime);

	if(m_bRing == true)
	{
		m_fRingTime += fTime;
		m_fRingRadius = (m_fRingTime * 300.0f + 512.0f) * m_fRingTime;
		if(!m_bRingHit)
		{
			SphereList list(&m_vRoomCenter, m_fRingRadius);
			HOBJECT hObject = 0;
			while(list.GetNextObject(&hObject))
			{
				CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject);
				if(pPlayer)
				{
					pPlayer->DamageRing();
					m_bRingHit = true;
					PushPlayer(pPlayer, m_fRingTime * 300.0f + 512.0f, 200.0f);
				}
			}
		}
		if(m_fRadius * 1.15f < m_fRingRadius)
		{
			m_bRing = false;
			for(int i=0; i < UNI_PIPES; i++)
				ClearPipe(i);
		}
	}

	if(m_nState == UNI_FIRE)
	{
		m_fFireTime += fTime;
		if(m_fFireTime >= s_fFiringTime)
			SetState(UNI_CIRCLE);
	}
	else if(m_nState == UNI_ENDING)
	{
		m_fEndTime += fTime;
		if(m_fEndTime >= 2.0f)
		{
			PlayScript(m_Cinematic);
			SetState(UNI_OVER);
		}
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CBossControllerMap24Unipsycho::OnCommand(char *pCommand)
{
	if(stricmp(pCommand, "start") == 0)
	{
		if(m_nState == UNI_IDLE)
			SetState(UNI_CIRCLE);
	}
}


void CBossControllerMap24Unipsycho::MoveCharacters(float fOld, float fNew, float fTime)
{
	Rotation rRot;
	DVector vPos, vForward, vTarget;

	if(!m_pCharacters[0]->IsDead())
	{
		GetCirclePos(fNew, &vPos);
		GetCircleRotation(fNew + MATH_CIRCLE, &rRot);
		rRot.GetForward(&vForward);
		vTarget.x = vForward.x + vPos.x;
		vTarget.y = vForward.y + vPos.y;
		vTarget.z = vForward.z + vPos.z;
		g_pServerDE->Physics()->MoveObject(m_pCharacters[0]->m_hObject, &vPos, 0);
		m_pCharacters[0]->TurnToPoint(&vTarget, fTime, MATH_CIRCLE);
		vPos.Init();
		g_pServerDE->Physics()->SetVelocity(m_pCharacters[0]->m_hObject, &vPos);
		HitPipes(fOld, fNew);
	}

	if(!m_pCharacters[1]->IsDead())
	{
		float fAngle = fNew + MATH_PI;
		GetCirclePos(fAngle, &vPos);
		GetCircleRotation(fNew + 9.42477798f, &rRot);
		rRot.GetForward(&vForward);
		vTarget.x = vForward.x + vPos.x;
		vTarget.y = vForward.y + vPos.y;
		vTarget.z = vForward.z + vPos.z;
		g_pServerDE->Physics()->MoveObject(m_pCharacters[1]->m_hObject, &vPos, 0);
		m_pCharacters[1]->TurnToPoint(&vTarget, fTime, MATH_CIRCLE);
		vPos.Init();
		g_pServerDE->Physics()->SetVelocity(m_pCharacters[1]->m_hObject, &vPos);
		fOld += MATH_PI;
		WrapAngle(fOld);
		WrapAngle(fAngle);
		HitPipes(fOld, fAngle);
	}
}


void CBossControllerMap24Unipsycho::Move(float fTime)
{
	if(m_nState == UNI_SLOWDOWN)
	{
		float fAngle;
		m_Slowdown.Advance(fTime);
		if(m_Slowdown.GetSpeed() < 0.0f)
		{
			fAngle = m_Slowdown.GetExtreme();
			SetState(UNI_FIRE);
		}
		else
		{
			fAngle = m_Slowdown.GetPos(m_Slowdown.m_fTime);
			WrapAngle(fAngle);
		}
		MoveCharacters(m_fAngle, fAngle, fTime);
		m_fAngle = fAngle;
	}
	else if(m_nState == UNI_CIRCLE)
	{
		float fAngle = fTime * m_fTurnSpeed + m_fAngle;
		WrapAngle(fAngle);
		MoveCharacters(m_fAngle, fAngle, fTime);
		m_fAngle = fAngle;
		m_fCircleTime += fTime;
	}
	else if(m_nState == UNI_FIRE)
		AimCharacters(fTime);
}


void CBossControllerMap24Unipsycho::AimCharacters(float fTime)
{
	HOBJECT hPlayer = g_pCharMgr->GetFirst(CHAR_PLAYER);
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
	if(pPlayer)
	{
		DVector vPlayer;
		g_pServerDE->GetObjectPos(pPlayer->m_hObject, &vPlayer);
		for(int i=0; i < UNI_CHARACTERS; i++)
		{
			if(m_pCharacters[i] && m_pCharacters[i]->IsDead() != true)
				m_pCharacters[i]->TurnToPoint(&vPlayer, fTime, 1.5f);
		}
	}
}


void CBossControllerMap24Unipsycho::GetCirclePos(float fAngle, DVector *pPos)
{
	pPos->x = -((float)sin(fAngle) * m_fRadius);
	pPos->z = (float)cos(fAngle) * m_fRadius;
	pPos->y = 0.0f;
	pPos->x = m_vRoomCenter.x + pPos->x;
	pPos->y = m_vRoomCenter.y;
	pPos->z = m_vRoomCenter.z + pPos->z;
	pPos->y += 55.0f;
}


void CBossControllerMap24Unipsycho::GetCircleRotation(float fAngle, DRotation *pRot)
{
	((Rotation*)pRot)->SetAxis(&g_vUp, -fAngle - MATH_HALFPI);
}


bool CBossControllerMap24Unipsycho::AllPipesHit()
{
	for(int i=0; i < UNI_PIPES; i++)
	{
		if(!m_bPipesHit[i])
			return false;
	}
	return true;
}


void CBossControllerMap24Unipsycho::HitPipes(float fFrom, float fTo)
{
	if(fFrom > fTo)
	{
		float fStart = fFrom - MATH_CIRCLE;
		do
		{
			HitPipes(fStart, fTo);
			fTo += MATH_CIRCLE;
		} while(fFrom > fTo);
	}

	for(int i=0; i < UNI_PIPES; i++)
	{
		if(m_fPipeAngles[i] > fFrom && m_fPipeAngles[i] <= fTo)
			HitPipe(i);
	}
}


void CBossControllerMap24Unipsycho::HitPipe(int nPipe)
{
	if(m_bPipesHit[nPipe] != true)
	{
		m_bPipesHit[nPipe] = true;
		if(AllPipesHit() == true)
			StartRing();
	}
}


void CBossControllerMap24Unipsycho::ClearPipe(int nPipe)
{
	if(m_bPipesHit[nPipe])
		m_bPipesHit[nPipe] = false;
}


bool CBossControllerMap24Unipsycho::IsMoving()
{
	return m_nState == UNI_CIRCLE || m_nState == UNI_SLOWDOWN;
}


bool CBossControllerMap24Unipsycho::IsFiring()
{
	return m_nState == UNI_FIRE;
}


void CBossControllerMap24Unipsycho::OnCharacterHurt(CBossCharacterMap24Unipsycho *pCharacter)
{
	if(!pCharacter || pCharacter->IsDead() == true)
		return;

	if(m_nState == UNI_CIRCLE)
	{
		pCharacter->PlayPain();
		if(m_fCircleTime >= s_fMinimumCircleTime)
			SetState(UNI_SLOWDOWN);
	}
	else if(m_nState == UNI_SLOWDOWN)
		pCharacter->PlayPain();
}


void CBossControllerMap24Unipsycho::OnCharacterDead(CBossCharacterMap24Unipsycho *pCharacter)
{
	if(!pCharacter || pCharacter->IsDead() == true)
		return;
	if(m_pCharacters[0]->IsDead() == true && m_pCharacters[1]->IsDead() == true)
		return;

	if(pCharacter == m_pCharacters[0])
		m_pCharacters[0]->ClearHealth();
	else if(pCharacter == m_pCharacters[1])
		m_pCharacters[1]->ClearHealth();
	else
		return;

	if(m_pCharacters[0]->IsDead() == true && m_pCharacters[1]->IsDead() == true)
	{
		SetState(UNI_ENDING);
	}
	else
	{
		m_fTurnSpeed = s_fOneDeadSpeedup * m_fTurnSpeed;
		if(m_nState == UNI_CIRCLE)
			SetState(UNI_SLOWDOWN);
	}
}


bool CBossControllerMap24Unipsycho::IsPipeHit(int nPipe)
{
	return m_bPipesHit[nPipe];
}


DVector* CBossControllerMap24Unipsycho::GetPipePos(int nPipe)
{
	return &m_vPipes[nPipe];
}


float CBossControllerMap24Unipsycho::GetRingRadius()
{
	if(!m_bRing)
		return 0.0f;

	return m_fRingRadius;
}


void CBossControllerMap24Unipsycho::StartRing()
{
	m_bRing = true;
	m_fRingRadius = 16.0f;
	m_bRingHit = false;
	m_fRingTime = 0.0f;
}


void CBossControllerMap24Unipsycho::PushPlayer(CPlayerObj *pPlayer, float fSpeed, float fUp)
{
	DVector vPos;
	Direction vDir;

	g_pServerDE->GetObjectPos(pPlayer->m_hObject, &vPos);
	vDir.x = vPos.x - m_vRoomCenter.x;
	vDir.y = 0.0f;
	vDir.z = vPos.z - m_vRoomCenter.z;
	if(vDir.NormalizeXZ() >= 0.001f)
	{
		vDir.x *= fSpeed;
		vDir.y = fUp;
		vDir.z *= fSpeed;
		pPlayer->AddVelocity(&vDir);
	}
}


void CBossControllerMap24Unipsycho::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBossController::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToMessageVector(hWrite, &m_vRoomCenter);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vRadiusPoint);
	for(int i=0; i < UNI_PIPES; i++)
	{
		g_pServerDE->WriteToMessageVector(hWrite, &m_vPipes[i]);
		SaveFloat(hWrite, m_fPipeAngles[i]);
		g_pServerDE->WriteToMessageByte(hWrite, m_bPipesHit[i]);
		g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hPipes[i]);
	}
	SaveFloat(hWrite, m_fMoveRate);
	g_pServerDE->WriteToMessageString(hWrite, m_Cinematic);
	SaveFloat(hWrite, m_fRadius);
	SaveFloat(hWrite, m_fTurnSpeed);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nState);
	SaveFloat(hWrite, m_fAngle);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRing);
	SaveFloat(hWrite, m_fRingRadius);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRingHit);
	SaveFloat(hWrite, m_fRingTime);
	SaveFloat(hWrite, m_fCircleTime);
	m_Slowdown.Save(hWrite);
	SaveFloat(hWrite, m_fFireTime);
	SaveFloat(hWrite, m_fEndTime);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hCharacters[0]);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hCharacters[1]);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hFlame);
}


void CBossControllerMap24Unipsycho::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBossController::LoadObject(hRead, dwParam);

	g_pServerDE->ReadFromMessageVector(hRead, &m_vRoomCenter);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vRadiusPoint);
	for(int i=0; i < UNI_PIPES; i++)
	{
		g_pServerDE->ReadFromMessageVector(hRead, &m_vPipes[i]);
		m_fPipeAngles[i] = g_pServerDE->ReadFromMessageFloat(hRead);
		m_bPipesHit[i] = g_pServerDE->ReadFromMessageByte(hRead) != 0;
		m_hPipes[i] = LoadHandle(hRead);
		HOBJECT hObject = m_hPipes[i];
		m_pPipes[i] = CBossEffectMap24UnipsychoPipe::FromHandle(hObject);
	}
	m_fMoveRate = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Cinematic.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_fRadius = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTurnSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nState = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fAngle = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bRing = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fRingRadius = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bRingHit = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fRingTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fCircleTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Slowdown.Load(hRead);
	m_fFireTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fEndTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_hCharacters[0] = LoadHandle(hRead);
	m_hCharacters[1] = LoadHandle(hRead);
	m_hFlame = LoadHandle(hRead);
	{
		HOBJECT hObject = m_hCharacters[0];
		m_pCharacters[0] = CBossCharacterMap24Unipsycho::FromHandle(hObject);
	}
	{
		HOBJECT hObject = m_hCharacters[1];
		m_pCharacters[1] = CBossCharacterMap24Unipsycho::FromHandle(hObject);
	}
	{
		HOBJECT hObject = m_hFlame;
		m_pFlame = CBossEffectMap24UnipsychoFlame::FromHandle(hObject);
	}
}


BEGIN_CLASS(CBossCharacterMap24Unipsycho)
END_CLASS_DEFAULT_FLAGS(CBossCharacterMap24Unipsycho, CBossCharacter, NULL, NULL, CF_HIDDEN)

IMPLEMENT_GAMECLASS(CBossCharacterMap24Unipsycho)


static DamageBar	s_DamageBar(2, 800.0f, "Unipsycho", 999.0f);		// 0x101504f8

static char	*s_PainSounds[] =				// 0x1012bf70
{
	"sounds/monsters/unipsycho/unipain1.wav",
	"sounds/monsters/unipsycho/unipain2.wav",
	"sounds/monsters/unipsycho/unipain3.wav",
	0
};

static char	*s_DeathSounds[] =				// 0x1012bf80
{
	"sounds/monsters/unipsycho/unideath1.wav",
	"sounds/monsters/unipsycho/unideath2.wav",
	0
};

static char	*s_AttackSounds[] =				// 0x1012bf8c
{
	"sounds/monsters/unipsycho/uniattack1.wav",
	"sounds/monsters/unipsycho/uniattack2.wav",
	0
};

static char	*s_AmbientSounds[] =			// 0x1012bf98
{
	"sounds/monsters/unipsycho/uniambient1.wav",
	"sounds/monsters/unipsycho/uniambient2.wav",
	0
};

static char	*s_SightSounds[] =				// 0x1012bfa4
{
	"sounds/monsters/unipsycho/unisight1.wav",
	0
};

static char	*s_Sprites[] = {0};				// 0x10150524

static int	s_nTouches = 0;					// 0x10150528


static inline void CacheFileList(DDWORD nType, char **ppNames)
{
	while(ppNames && *ppNames)
	{
		g_CacheList.Add(nType, *ppNames);
		ppNames++;
	}
}


CBossCharacterMap24Unipsycho::CBossCharacterMap24Unipsycho()
	: m_fTouchTime(0.0f), m_fPushTime(0.0f)
{
	m_hController = 0;
	m_hAttack = (HMODELANIM)-1;
	m_hRun = (HMODELANIM)-1;
	m_hDeath = (HMODELANIM)-1;
	m_hPain = (HMODELANIM)-1;
	m_fHealth = 800.0f;
}


CBossCharacterMap24Unipsycho::~CBossCharacterMap24Unipsycho()
{
}


void CBossCharacterMap24Unipsycho::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType != 3)
	{
		CBossCharacter::PreCreate(pCreate, nType);
		pCreate->SetName("CBossCharacterMap24Unipsycho");
		*pCreate->m_pFlags |= 0x1292000;
	}
	CacheFiles();
}


void CBossCharacterMap24Unipsycho::InitialUpdate(int nType)
{
	CBossCharacter::InitialUpdate(nType);

	m_hRun = GetAnim(m_hObject, "run");
	m_hAttack = GetAnim(m_hObject, "attacka");
	m_hPain = GetAnim(m_hObject, "paina");
	m_hDeath = GetAnim(m_hObject, "deathb");

	if(nType != 3)
	{
		DVector vMax(15.0f, 35.0f, 15.0f);
		DVector vMin(-15.0f, -35.0f, -15.0f);
		SetDims(&vMin, &vMax, false);
		g_pPhysicsLT->SetClipToFlags(m_hObject, 0x4023);
		g_pPhysicsLT->SetClipFlags(m_hObject, 0x42);

		ObjectMessage msg(this);
		msg.WriteByte(0x55);
		msg.WriteByte(1);
		SetNext(m_hObject, 0.001f);
	}
}


void CBossCharacterMap24Unipsycho::Update()
{
	if(!m_hController)
		return;
	CBossControllerMap24Unipsycho *pController = GetController();
	if(!pController)
		return;

	m_fTouchTime += g_pServerDE->GetFrameTime();
	m_fPushTime += g_pServerDE->GetFrameTime();
	if(IsDead() == true)
		return;

	if(pController->IsMoving() == true)
	{
		DVector vPos;
		GetPos(m_hObject, &vPos);
		SphereList list(&vPos, 20.0f);
		HOBJECT hObject = 0;
		while(list.GetNextObject(&hObject))
		{
			CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject);
			if(pPlayer)
				TouchPlayer(pPlayer, 0.0f);
		}
	}

	if(pController->IsFiring() == true)
		g_pServerDE->SetObjectUserFlags(m_hObject, 1);
	else
		g_pServerDE->SetObjectUserFlags(m_hObject, 0);
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CBossCharacterMap24Unipsycho::TouchNotify(ObjectRef hObject, float fForce)
{
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject.m_hObject);
	if(pPlayer)
	{
		TouchPlayer(pPlayer, fForce);
		return;
	}

	CBossCharacterMap24Unipsycho *pOther = FromHandle(hObject.m_hObject);
	if(pOther)
		DebugPrintf("Gibbing other unipsycho now %p.", pOther);
}


void CBossCharacterMap24Unipsycho::PlayAttackSound()
{
	DVector vPos;
	SoundInfo sound;
	int nSound = RandomInt(0, 1);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	sound.Play3D(s_AttackSounds[nSound], &vPos, 0, SOUNDRADIUS_LARGE, 0);
}


void CBossCharacterMap24Unipsycho::PlayDeathSound()
{
	DVector vPos;
	SoundInfo sound;
	int nSound = RandomInt(0, 1);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	sound.Play3D(s_DeathSounds[nSound], &vPos, 0, SOUNDRADIUS_LARGE, 0);
}


void CBossCharacterMap24Unipsycho::PlayPainSound()
{
	DVector vPos;
	SoundInfo sound;
	int nSound = RandomInt(0, 2);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	sound.Play3D(s_PainSounds[nSound], &vPos, 0, SOUNDRADIUS_LARGE, 0);
}


void CBossCharacterMap24Unipsycho::CacheFiles()
{
	CacheFileList(3, s_PainSounds);
	CacheFileList(3, s_DeathSounds);
	CacheFileList(3, s_AttackSounds);
	CacheFileList(3, s_SightSounds);
	CacheFileList(3, s_AmbientSounds);
	CacheFileList(1, s_Sprites);
}


void CBossCharacterMap24Unipsycho::ModelStringKey(void *pData)
{
	ArgList *pArgs = (ArgList*)pData;

	if(!pArgs || !pArgs->argv || pArgs->argc < 1)
		return;

	for(int i=0; i < pArgs->argc; i++)
	{
		if(stricmp(pArgs->argv[i], "shoot_left") == 0)
		{
			DVector vPos;
			g_pServerDE->GetObjectPos(m_hObject, &vPos);
			Shoot(&vPos);
			PlayAttackSound();
		}
		else if(stricmp(pArgs->argv[i], "shoot_right") == 0)
		{
			DVector vPos;
			g_pServerDE->GetObjectPos(m_hObject, &vPos);
			Shoot(&vPos);
			PlayAttackSound();
		}
		else
			m_Anim.OnStringKey(pArgs->argv[i], this);
	}
}


void CBossCharacterMap24Unipsycho::Shoot(DVector *pPos)
{
	ObjectCreate create;

	*create.m_pPos = *pPos;
	CProjectileUni *pProjectile = CProjectileUni::Create(&create);
	if(pProjectile)
	{
		Rotation rRot;
		DVector vDir;
		g_pServerDE->GetObjectRotation(m_hObject, &rRot);
		rRot.GetForward(&vDir);
		pProjectile->Launch(CBossControllerMap24Unipsycho::GetProjectileSpeed(), &vDir,
			CBossControllerMap24Unipsycho::GetProjectileTurnSpeed(), m_hObject);
	}
}


void CBossCharacterMap24Unipsycho::Unknown20(DamageInfo *pDamage)
{
	if(!m_hController)
		return;
	CBossControllerMap24Unipsycho *pController = GetController();
	if(!pController)
		return;
	if(IsDead() == true)
		return;

	m_fHealth -= pDamage->m_fDamage;
	if(m_fHealth < 0.0f)
		m_fHealth = 0.0f;
	ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
	if(m_fHealth <= 0.0f)
	{
		Die();
		PlayPainSound();
	}
	else
	{
		pController->OnCharacterHurt(this);
		PlayPainSound();
	}
}


bool CBossCharacterMap24Unipsycho::IsDead()
{
	return m_fHealth == UNI_DEAD_HEALTH;
}


void CBossCharacterMap24Unipsycho::Die()
{
	if(!m_hController)
		return;
	CBossControllerMap24Unipsycho *pController = GetController();
	if(!pController)
		return;

	pController->OnCharacterDead(this);
	m_Anim.PlayFinal(m_hDeath, this);
	SetFlags(m_hObject, GetFlags(m_hObject) & ~0x2000);
	SetFlags(m_hObject, GetFlags(m_hObject) & ~0x10000);
	ShowDamageBar(&m_hObject, 0.0f, &s_DamageBar);
	HideDamageBar(&m_hObject);
	PlayDeathSound();
}


void CBossCharacterMap24Unipsycho::TouchPlayer(CPlayerObj *pPlayer, float fForce)
{
	DebugPrintf("Touched Player %d", s_nTouches++);

	if(m_fTouchTime >= 0.5f)
	{
		pPlayer->DamageTouch();
		m_fTouchTime = 0.0f;
	}

	if(m_fPushTime >= 0.1f)
	{
		DVector vPlayer, vPos, vVel;
		Direction vDir;
		g_pServerDE->GetObjectPos(pPlayer->m_hObject, &vPlayer);
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		vDir.x = vPlayer.x - vPos.x;
		vDir.z = vPlayer.z - vPos.z;
		vDir.NormalizeXZ();
		vVel.x = vDir.x * 600.0f;
		vVel.y = 200.0f;
		vVel.z = vDir.z * 600.0f;
		pPlayer->AddVelocity(&vVel);
		m_fPushTime = 0.0f;
	}
}


void CBossCharacterMap24Unipsycho::SetController(HOBJECT hController)
{
	m_hController = hController;
}


void CBossCharacterMap24Unipsycho::PlayAttack()
{
	m_Anim.SetLooping(m_hAttack, this);
}


void CBossCharacterMap24Unipsycho::PlayRun()
{
	m_Anim.SetLooping(m_hRun, this);
	ShowDamageBar(&m_hObject, m_fHealth, &s_DamageBar);
}


void CBossCharacterMap24Unipsycho::PlayPain()
{
	if(!m_Anim.IsPlayingOnce())
		m_Anim.PlayOnce(m_hPain, this);
}


CBossControllerMap24Unipsycho* CBossCharacterMap24Unipsycho::GetController()
{
	HOBJECT hController = m_hController;
	return CBossControllerMap24Unipsycho::FromHandle(hController);
}


void CBossCharacterMap24Unipsycho::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBossCharacter::SaveObject(hWrite, dwParam);

	SaveFloat(hWrite, m_fTouchTime);
	SaveFloat(hWrite, m_fPushTime);
	m_Anim.Save(hWrite, dwParam);
	((SoundPlayer*)&m_Sound)->Save(hWrite);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hController);
}


void CBossCharacterMap24Unipsycho::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBossCharacter::LoadObject(hRead, dwParam);

	m_fTouchTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fPushTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Anim.Load(hRead, dwParam);
	((SoundPlayer*)&m_Sound)->Load(hRead);
	m_hController = LoadHandle(hRead);
}


BEGIN_CLASS(CBossEffectMap24UnipsychoPipe)
END_CLASS_DEFAULT_FLAGS(CBossEffectMap24UnipsychoPipe, CBossEffect, NULL, NULL, CF_HIDDEN)

IMPLEMENT_GAMECLASS(CBossEffectMap24UnipsychoPipe)

BEGIN_CLASS(CBossEffectMap24UnipsychoFlame)
END_CLASS_DEFAULT_FLAGS(CBossEffectMap24UnipsychoFlame, CBossEffect, NULL, NULL, CF_HIDDEN)

IMPLEMENT_GAMECLASS(CBossEffectMap24UnipsychoFlame)


CBossEffectMap24UnipsychoPipe::CBossEffectMap24UnipsychoPipe()
{
	m_hController = 0;
	m_hBox = 0;
	m_pSound = 0;
	m_bHit = true;
}


CBossEffectMap24UnipsychoPipe::~CBossEffectMap24UnipsychoPipe()
{
	if(m_hBox)
	{
		g_pServerDE->RemoveObject(m_hBox);
		m_hBox = 0;
	}
	if(m_pSound)
	{
		delete m_pSound;
		m_pSound = 0;
	}
}


void CBossEffectMap24UnipsychoPipe::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBossEffect::PreCreate(pCreate, nType);
	CacheSoundProfile("unifirepipe");
}


void CBossEffectMap24UnipsychoPipe::InitialUpdate(int nType)
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	m_pSound = CreateSoundState(m_hObject, "unifirepipe");

	DVector vMin, vMax;
	vMax.x = vMax.y = vMax.z = 10.0f;
	vMin.x = vMin.y = vMin.z = -10.0f;
	g_pServerDE->Physics()->SetObjectDims(m_hObject, &vMin, &vMax, 0);
}


void CBossEffectMap24UnipsychoPipe::Update()
{
	if(!m_hController)
		return;

	float fTime = LimitFrameTime(g_pServerDE->GetFrameTime());
	if(m_pSound)
		m_pSound->Update(fTime);
	CheckHit();
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CBossEffectMap24UnipsychoPipe::OnBoxRemoved(HOBJECT hBox)
{
	if(hBox == m_hBox)
		m_hBox = 0;
}


void CBossEffectMap24UnipsychoPipe::Unknown20(DamageInfo *pDamage)
{
	if(GetController())
		GetController()->ClearPipe(m_nPipe);
}


void CBossEffectMap24UnipsychoPipe::SetController(HOBJECT hController, int nPipe)
{
	m_hController = hController;
	m_nPipe = nPipe;
	if(!hController)
		return;

	CBossControllerMap24Unipsycho *pController = GetController();
	m_bHit = pController->IsPipeHit(nPipe);
	DVector vPos = *pController->GetPipePos(nPipe);
	DVector vMin, vMax;
	vMin.x = vMin.y = vMin.z = -32.0f;
	vMax.x = vMax.y = vMax.z = 32.0f;
	CBaseClass *pBox = AddHitBox(&vPos, &vMin, &vMax, m_hObject, 0x440);
	if(pBox)
		m_hBox = pBox->m_hObject;

	ObjectMessage msg(this);
	msg.WriteByte(0x55);
	msg.WriteByte(2);
	msg.WriteByte(nPipe);
}


void CBossEffectMap24UnipsychoPipe::CheckHit()
{
	CBossControllerMap24Unipsycho *pController = GetController();
	if(!pController)
		return;

	bool bHit = pController->IsPipeHit(m_nPipe);
	if(m_bHit == bHit)
		return;

	m_bHit = bHit;
	if(bHit == true)
		g_pServerDE->SetObjectUserFlags(m_hObject, 1);
	else
		g_pServerDE->SetObjectUserFlags(m_hObject, 0);
	if(m_pSound)
	{
		if(m_bHit == true)
			m_pSound->Start();
		else
			m_pSound->End();
	}
}


CBossControllerMap24Unipsycho* CBossEffectMap24UnipsychoPipe::GetController()
{
	HOBJECT hController = m_hController;
	return CBossControllerMap24Unipsycho::FromHandle(hController);
}


void CBossEffectMap24UnipsychoPipe::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hController);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nPipe);
	g_pServerDE->WriteToMessageByte(hWrite, m_bHit);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hBox);
}


void CBossEffectMap24UnipsychoPipe::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);

	m_hController = LoadHandle(hRead);
	m_nPipe = g_pServerDE->ReadFromMessageDWord(hRead);
	m_bHit = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_hBox = LoadHandle(hRead);
	m_pSound = CreateSoundState(m_hObject, "unifirepipe");
}


CBossEffectMap24UnipsychoFlame::CBossEffectMap24UnipsychoFlame()
{
	m_hController = 0;
}


CBossEffectMap24UnipsychoFlame::~CBossEffectMap24UnipsychoFlame()
{
}


void CBossEffectMap24UnipsychoFlame::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBossEffect::PreCreate(pCreate, nType);
}


void CBossEffectMap24UnipsychoFlame::InitialUpdate(int nType)
{
	ObjectMessage msg(this);
	msg.WriteByte(0x55);
	msg.WriteByte(3);
}


void CBossEffectMap24UnipsychoFlame::Update()
{
	if(m_hController)
	{
		SendRadius();
		g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	}
}


void CBossEffectMap24UnipsychoFlame::SetController(HOBJECT hController)
{
	m_hController = hController;
}


// The user flags have the bits of the radius.
void CBossEffectMap24UnipsychoFlame::SendRadius()
{
	CBossControllerMap24Unipsycho *pController = GetController();
	if(pController)
	{
		float fRadius = pController->GetRingRadius();
		g_pServerDE->SetObjectUserFlags(m_hObject, *(DDWORD*)&fRadius);
	}
}


CBossControllerMap24Unipsycho* CBossEffectMap24UnipsychoFlame::GetController()
{
	HOBJECT hController = m_hController;
	return CBossControllerMap24Unipsycho::FromHandle(hController);
}


void CBossEffectMap24UnipsychoFlame::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hController);
}


void CBossEffectMap24UnipsychoFlame::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);

	m_hController = LoadHandle(hRead);
}
