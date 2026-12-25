// BossCathFatlady.cpp -- the boss "Fatlady" of the cathedral: its controller and its body.
//
// object.lto 0x10018c30 to 0x10019a00. The names are ours, but for the names
// of the classes and of the properties.

#include "BossCathFatlady.h"
#include "CinematicPoint.h"
#include "ObjectCalls.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "Print.h"
#include "PropReader.h"
#include "SaveLoad.h"


BEGIN_CLASS(CBossControllerCathFatlady)
	ADD_VECTORPROP_VAL_FLAG(fatlady_start, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_ROTATIONPROP_FLAG(fatlady_facing, 0)
	ADD_VECTORPROP_VAL_FLAG(stage_center, 0.0f, 0.0f, 0.0f, 0x4000)
END_CLASS_DEFAULT_FLAGS(CBossControllerCathFatlady, CBossController, NULL, NULL, 0)


CBossControllerCathFatlady::CBossControllerCathFatlady()
{
	ROT_INIT(m_rFacing);
	m_fTime = 0.0f;
	m_bActive = false;
	m_nState = CATHFATLADY_NONE;
	m_hCharacter = 0;
}


CBossControllerCathFatlady::~CBossControllerCathFatlady()
{
}


void CBossControllerCathFatlady::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 1)
	{
		PropReader props;
		props.GetVector(&m_vStart, "fatlady_start");
		props.GetRotation(&m_rFacing, "fatlady_facing");
		props.GetVector(&m_vStageCenter, "stage_center");
	}
}


void CBossControllerCathFatlady::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	CBossCharacterCathFatlady *pCharacter = CBossCharacterCathFatlady::Spawn(&m_vStart, &m_rFacing);
	if(!pCharacter)
	{
		ConsolePrintf("Error creating fatlady for boss encounter.");
		return;
	}

	m_hCharacter = pCharacter->m_hObject;
	pCharacter->m_hController = m_hObject;
	m_bActive = true;
	SetState(CATHFATLADY_HIDDEN);
}


void CBossControllerCathFatlady::Update()
{
	if(!m_bActive)
		return;
	if(m_nState == CATHFATLADY_DONE)
		return;
	if(!m_hCharacter)
		return;

	HOBJECT hCharacter = m_hCharacter;
	CBossCharacterCathFatlady *pCharacter = CBossCharacterCathFatlady::FromHandle(hCharacter);
	if(!pCharacter)
		return;

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	float fTime = LimitFrameTime(g_pServerDE->GetFrameTime());
	switch(m_nState)
	{
		case CATHFATLADY_HIDDEN:
			break;

		case CATHFATLADY_FADEIN:
		{
			m_fTime += fTime;
			float fAlpha = m_fTime * (1.0f/3.0f);
			if(fAlpha > 1.0f)
				fAlpha = 1.0f;
			pCharacter->SetAlpha(fAlpha);

			if(m_fTime >= 8.16f)
				pCharacter->Pose();
			else if(m_fTime >= 5.9f)
				pCharacter->Attack();
			else if(m_fTime >= 5.0f)
				pCharacter->Fall();
			break;
		}
	}
}


// The scripts of the level send the commands.
void CBossControllerCathFatlady::OnCommand(char *pCommand)
{
	if(m_bActive)
	{
		if(stricmp(pCommand, "fadein") == 0)
			SetState(CATHFATLADY_FADEIN);
		if(stricmp(pCommand, "start") == 0)
		{
			g_pServerDE->RemoveObject(m_hCharacter);
			m_hCharacter = 0;
			SetState(CATHFATLADY_DONE);
		}
	}
}


void CBossControllerCathFatlady::SetState(int nState)
{
	if(m_bActive && nState != m_nState && m_hCharacter)
	{
		m_nState = nState;
		if(nState == CATHFATLADY_HIDDEN)
		{
			HOBJECT hCharacter = m_hCharacter;
			CBossCharacterCathFatlady *pCharacter = CBossCharacterCathFatlady::FromHandle(hCharacter);
			if(pCharacter)
				pCharacter->SetAlpha(0.0f);
		}
		else if(nState == CATHFATLADY_FADEIN)
			m_fTime = 0.0f;
	}
}


void CBossControllerCathFatlady::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBossController::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToMessageByte(hWrite, m_bActive);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vStart);
	g_pServerDE->WriteToMessageRotation(hWrite, &m_rFacing);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vStageCenter);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nState);
	SaveFloat(hWrite, m_fTime);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hCharacter);
}


void CBossControllerCathFatlady::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBossController::LoadObject(hRead, dwParam);

	m_bActive = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	g_pServerDE->ReadFromMessageVector(hRead, &m_vStart);
	g_pServerDE->ReadFromMessageRotation(hRead, &m_rFacing);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vStageCenter);
	m_nState = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);

	HOBJECT hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	m_hCharacter = hObject;
}


BEGIN_CLASS(CBossCharacterCathFatlady)
END_CLASS_DEFAULT_FLAGS(CBossCharacterCathFatlady, CBossCharacter, NULL, NULL, CF_HIDDEN)

IMPLEMENT_GAMECLASS(CBossCharacterCathFatlady)


CBossCharacterCathFatlady::CBossCharacterCathFatlady()
{
	m_nState = 0;
	m_pWalker = BossWalker::Create(this);
	m_pWalker->SetParams(150.0f, 1.04719758f, 0.785398185f, 500.0f);
}


CBossCharacterCathFatlady::~CBossCharacterCathFatlady()
{
	if(m_pWalker)
	{
		delete m_pWalker;
		m_pWalker = 0;
	}
}


void CBossCharacterCathFatlady::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBossCharacter::PreCreate(pCreate, nType);

	pCreate->SetFilename("models\\creatures\\fatlady.abc");
	pCreate->SetSkinName("skins\\creatures\\fatlady.dtx");
	*pCreate->m_pNextUpdate = 0.001f;
	*pCreate->m_pFlags = 0x80089;
}


void CBossCharacterCathFatlady::InitialUpdate(int nType)
{
	DVector vMin, vMax;
	VEC_SET(vMin, -30.0f, -45.0f, -30.0f);
	VEC_SET(vMax, 30.0f, 45.0f, 30.0f);
	SetDims(&vMin, &vMax, false);

	g_pPhysicsLT->SetClipToFlags(m_hObject, 0x4023);
	g_pPhysicsLT->SetClipFlags(m_hObject, 2);
	Pose();
}


void CBossCharacterCathFatlady::Update()
{
	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > 0.2f)
		fTime = 0.2f;
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	if(m_nState == 2)
		m_pWalker->Update(fTime);
}


CBossCharacterCathFatlady* CBossCharacterCathFatlady::Spawn(DVector *pPos, DRotation *pRot)
{
	ObjectCreate create((DBYTE)OT_MODEL);

	*create.m_pPos = *pPos;
	*create.m_pRotation = *pRot;
	return Create(&create);
}


void CBossCharacterCathFatlady::SetAlpha(float fAlpha)
{
	if(fAlpha < 0.0f)
		fAlpha = 0.0f;
	else if(fAlpha > 1.0f)
		fAlpha = 1.0f;

	SetAlphaOf(m_hObject, fAlpha);
}


void CBossCharacterCathFatlady::Fall()
{
	if(m_nState != 1)
	{
		m_nState = 1;

		SetAlphaOf(m_hObject, 1.0f);
		SetFlags(m_hObject, GetFlags(m_hObject) | 0x20000);

		HMODELANIM hAnim = GetAnim(m_hObject, "Fall");
		g_pServerDE->SetModelAnimation(m_hObject, hAnim);
	}
}


void CBossCharacterCathFatlady::Attack()
{
	if(m_nState != 2)
	{
		m_nState = 2;
		HMODELANIM hAnim = GetAnim(m_hObject, "AttackB");
		g_pServerDE->SetModelAnimation(m_hObject, hAnim);

		CCinematicPoint *pPoint = FindCinematicPoint("ladyspot", 0);
		if(pPoint)
		{
			DVector vPos = *pPoint->GetPos();
			m_pWalker->SetGoal(&vPos);
		}
	}
}


void CBossCharacterCathFatlady::Pose()
{
	HMODELANIM hAnim = GetAnim(m_hObject, "Pose");
	g_pServerDE->SetModelAnimation(m_hObject, hAnim);
}


void CBossCharacterCathFatlady::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageDWord(hWrite, m_nState);
	m_pWalker->Save(hWrite);
}


void CBossCharacterCathFatlady::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_nState = g_pServerDE->ReadFromMessageDWord(hRead);
	if(!m_pWalker)
	{
		m_pWalker = BossWalker::Create(this);
		m_pWalker->SetParams(150.0f, 1.04719758f, 0.785398185f, 500.0f);
	}
	m_pWalker->Load(hRead);
}
