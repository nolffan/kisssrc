// BossTiberius.cpp -- the controller and the nodes of the boss Tiberius.
//
// object.lto 0x10023870 to 0x100246d0. The names are ours, but for the names
// of the classes and of the properties.

#include "BossTiberius.h"
#include "BaseMonster.h"
#include "CharMgr.h"
#include "ObjectCreate.h"
#include "PlayerObj.h"
#include "PropReader.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "ScriptCommands.h"
#include "SphereList.h"


BEGIN_CLASS(CBossControllerTiberius)
	ADD_VECTORPROP_VAL_FLAG(tiberius_start, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_ROTATIONPROP_FLAG(tiberius_facing, 0)
	ADD_STRINGPROP_FLAG(ending_cinematic, "cinematics\\", 0)
END_CLASS_DEFAULT_FLAGS(CBossControllerTiberius, CBossController, NULL, NULL, 0)


CBossControllerTiberius::CBossControllerTiberius()
{
	m_nState = 0;
	m_nMonsters = 0;
	m_pCinematic = 0;
	m_fPitHeight = -1000.0f;
}


CBossControllerTiberius::~CBossControllerTiberius()
{
}


// Retail reads "pit_height", but the class does not have this property.
void CBossControllerTiberius::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBossController::PreCreate(pCreate, nType);

	if(nType == 1)
	{
		PropReader props;
		DVector vPit;
		char *pName;

		props.GetVector(&vPit, "pit_height");
		m_fPitHeight = vPit.y;
		props.GetString(&pName, "ending_cinematic");
		strcpy(m_Cinematic, pName);
		m_pCinematic = LoadScript(m_Cinematic);
	}
}


void CBossControllerTiberius::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);

	if(nType == 1)
	{
		PropReader props;
		DVector vStart;

		props.GetVector(&vStart, "tiberius_start");
		Rotation rFacing;
		m_vStart = vStart;
		props.GetRotation(&rFacing, "tiberius_facing");
		CBossCharacterTiberius *pCharacter = CBossCharacterTiberius::Spawn(&vStart, &rFacing, this);
		if(pCharacter)
			m_hCharacter.Set(pCharacter->m_hObject);
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CBossControllerTiberius::Update()
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	float fTime = g_pServerDE->GetFrameTime();
	if(fTime > 0.2f)
		fTime = 0.2f;

	DVector vPlayer;
	GetPlayerPos(&vPlayer);
	CheckPit(fTime, &vPlayer);

	// Retail does not look for a pointer that is 0.
	CBossCharacterTiberius *pCharacter = CBossCharacterTiberius::FromHandle(m_hCharacter.m_hObject);
	if(pCharacter->m_nState == TIBERIUS_DEAD)
	{
		if(!m_nMonsters)
			FindMonsters();
		KillMonster();
		if(!m_nMonsters)
		{
			PlayScript(m_Cinematic);
			pCharacter->SetState(TIBERIUS_OVER);
		}
	}
}


void CBossControllerTiberius::OnCommand(char *pCommand)
{
	if(m_hCharacter.m_hObject)
	{
		CBossCharacterTiberius *pCharacter = CBossCharacterTiberius::FromHandle(m_hCharacter.m_hObject);
		if(pCharacter)
		{
			if(stricmp(pCommand, "start") == 0 && !m_nState)
			{
				pCharacter->Start();
				m_nState = 1;
			}
		}
	}
}


void CBossControllerTiberius::DamagePlayer(float fDamage, HOBJECT *phAttacker)
{
	HOBJECT hPlayer = 0;
	GetPlayerObject(&hPlayer);
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
	if(pPlayer)
	{
		DamageInfo damage(*phAttacker, *phAttacker);
		damage.m_fDamage = fDamage;
		damage.m_vDir = g_vZero;
		damage.m_nType = 0x1000;
		damage.m_Unknown28 = 1;
		g_pServerDE->GetObjectPos(pPlayer->m_hObject, &damage.m_vPos);
		pPlayer->Unknown20(&damage);
	}
}


// A player in the pit gets damage, and goes up.
void CBossControllerTiberius::CheckPit(float fTime, DVector *pPlayerPos)
{
	if(m_nState == 3)
		return;

	m_PitTimer.Update(fTime);
	if(!m_PitTimer.IsActive() && pPlayerPos->y <= m_fPitHeight)
	{
		m_PitTimer.Start(0.4f);
		DVector vVel(0.0f, 1200.0f, 0.0f);
		HOBJECT hPlayer = 0;
		GetPlayerObject(&hPlayer);
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer)
		{
			pPlayer->AddVelocity(&vVel);
			DamagePlayer(15.0f, &m_hObject);
		}
	}
}


bool CBossControllerTiberius::FindMonsters()
{
	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	for(int i=0; i < MAX_TIBERIUSMONSTERS; i++)
		m_hMonsters[i].Clear();

	SphereList list(&vPos, 2000.0f);
	HOBJECT hObject = 0;
	while(list.GetNextObject(&hObject))
	{
		CBaseMonster *pMonster = CBaseMonster::FromHandle(hObject);
		if(pMonster && pMonster->m_fHealth != 0.0f)
		{
			DVector vMonster;				// retail does not use it
			g_pServerDE->GetObjectPos(pMonster->m_hObject, &vMonster);
			if(m_nMonsters < MAX_TIBERIUSMONSTERS)
			{
				m_hMonsters[m_nMonsters].Set(hObject);
				m_nMonsters++;
			}
		}
	}
	return m_nMonsters > 0;
}


void CBossControllerTiberius::KillMonster()
{
	if(!m_nMonsters)
		return;

	int i;
	for(i=0; i < MAX_TIBERIUSMONSTERS; i++)
	{
		if(m_hMonsters[i].m_hObject)
			break;
	}
	if(i == MAX_TIBERIUSMONSTERS)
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
		DamageInfo damage(100.0f, &g_vUp, &vPos, 0, 0, 4, 0);
		pMonster->Unknown20(&damage);
		m_hMonsters[i].Clear();
		m_nMonsters--;
	}
}


void CBossControllerTiberius::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBossController::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToMessageVector(hWrite, &m_vStart);
	SaveFloat(hWrite, m_fPitHeight);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nState);
	m_PitTimer.Save(hWrite);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hCharacter);
	g_pServerDE->WriteToMessageString(hWrite, m_Cinematic);
}


void CBossControllerTiberius::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBossController::LoadObject(hRead, dwParam);

	g_pServerDE->ReadFromMessageVector(hRead, &m_vStart);
	m_fPitHeight = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nState = g_pServerDE->ReadFromMessageDWord(hRead);
	m_PitTimer.Load(hRead);
	m_hCharacter.Set(LoadHandle(hRead));
	strcpy(m_Cinematic, g_pServerDE->ReadFromMessageString(hRead));
	m_pCinematic = LoadScript(m_Cinematic);
}


BEGIN_CLASS(tiberiusNode_t)
	PropDef_t("Net Node", PT_BOOL, DVector(0.0f, 0.0f, 0.0f), 0.0f, "", 0),
	PropDef_t("Jump Node", PT_BOOL, DVector(0.0f, 0.0f, 0.0f), 0.0f, "", 0),
	PropDef_t("Land Node", PT_BOOL, DVector(0.0f, 0.0f, 0.0f), 0.0f, "", 0),
END_CLASS_DEFAULT_FLAGS(tiberiusNode_t, CBossNode, NULL, NULL, CF_ALWAYSLOAD)


tiberiusNode_t::tiberiusNode_t(DBYTE nType) : CBossNode(nType)
{
}


tiberiusNode_t::~tiberiusNode_t()
{
}


void tiberiusNode_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBossNode::PreCreate(pCreate, nType);

	if(nType == 1)
	{
		PropReader props;

		props.GetBool(&m_bNet, "Net Node");
		props.GetBool(&m_bJump, "Jump Node");
		props.GetBool(&m_bLand, "Land Node");
		if(m_bNet)
			SetMgr(1);
		else
			SetMgr(0);
	}
}
