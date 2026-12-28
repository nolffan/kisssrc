// MonsterSpawner.cpp -- CMonsterSpawner, a spawner that makes monsters.
//
// object.lto 0x10093920 to 0x100942d0.

#include "BaseMonster.h"
#include "MonsterSpawner.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "Print.h"
#include "PropReader.h"
#include "Random.h"
#include "SaveLoad.h"
#include "MonsterProps.h"



BEGIN_CLASS(CMonsterSpawner)
	ADD_BOOLPROP_FLAG(AttackActivator, 1, 0)
	ADD_BOOLPROP_FLAG(SpawnInvisible, 0, 0)
	ADD_BOOLPROP_FLAG(UseMonsterProps, 0, 0)
	ADD_LONGINTPROP_FLAG(MonsterProperties, 0, PF_GROUP1 | PF_GROUPOWNER)
	ADD_STRINGPROP_FLAG(StartScript, "", PF_GROUP1)
	ADD_BOOLPROP_FLAG(AlertGroup, 0, PF_GROUP1)
	ADD_REALPROP_FLAG(GroupAlertRange, 2048.0f, PF_GROUP1)
	ADD_BOOLPROP_FLAG(AlertNear, 1, PF_GROUP1)
	ADD_REALPROP_FLAG(NearAlertRange, 1024.0f, PF_GROUP1)
	ADD_BOOLPROP_FLAG(Deaf, 0, PF_GROUP1)
	ADD_BOOLPROP_FLAG(Invisible, 0, PF_GROUP1)
	ADD_BOOLPROP_FLAG(InstantPathing, 0, PF_GROUP1)
END_CLASS_DEFAULT_FLAGS(CMonsterSpawner, CBaseSpawner, NULL, NULL, 0)


IMPLEMENT_FROMHANDLE(CMonsterSpawner)		// 0x10093990


CMonsterSpawner::CMonsterSpawner(DBYTE nType) : CBaseSpawner(nType)
{
	m_bAttackActivator = true;
	m_bSpawnInvisible = false;
	m_bUseMonsterProps = false;
	m_bInstantPathing = false;
	m_StartScript[0] = 0;
}


CMonsterSpawner::~CMonsterSpawner()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMonsterSpawner::PreCreate   [0x10093a80]
// ----------------------------------------------------------------------- //

void CMonsterSpawner::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseSpawner::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
		pCreate->SetFilename("");
		pCreate->SetSkinName("");
		*pCreate->m_pFlags = 0;
	}

	if(nType == 1)
	{
		PropReader props;
		long nMiscFlags;
		char *pScript;

		props.GetByte(&m_bAttackActivator, "AttackActivator");
		props.GetByte(&m_bSpawnInvisible, "SpawnInvisible");
		nMiscFlags = 0;
		props.GetLong(&nMiscFlags, "MiscFlags");
		props.GetString(&pScript, "StartScript");
		if(pScript)
		{
			strncpy(m_StartScript, pScript, sizeof(m_StartScript)-1);
			m_StartScript[sizeof(m_StartScript)-1] = 0;
		}
		props.GetByte(&m_bAlertGroup, "AlertGroup");
		props.GetFloat(&m_fGroupAlertRange, "GroupAlertRange");
		props.GetByte(&m_bAlertNear, "AlertNear");
		props.GetFloat(&m_fNearAlertRange, "NearAlertRange");
		props.GetByte(&m_bDeaf, "Deaf");
		props.GetByte(&m_bInvisible, "Invisible");
		props.GetByte(&m_bUseMonsterProps, "UseMonsterProps");
		props.GetByte(&m_bInstantPathing, "InstantPathing");

		nMiscFlags |= 0x10;
		if(!CheckMiscFlags(g_LevelStats.m_nDifficulty, nMiscFlags))
			*pCreate->m_pUnknown04 |= 2;
	}
}


// The base class makes a monster and removes it. This corrects the count.
void CMonsterSpawner::InitialUpdate(int nType)		// 0x10093c90
{
	CBaseSpawner::InitialUpdate(nType);
	g_LevelStats.m_nMaxKills--;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMonsterSpawner::Update   [0x10093cb0]
// ----------------------------------------------------------------------- //

void CMonsterSpawner::Update()
{
	if(m_bRemove == 1)
	{
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	CheckActivator();
	bool bSpawn = CanSpawn();
	if(bSpawn == true)
	{
		HOBJECT hObject = Spawn();
		if(hObject)
		{
			InitMonster(hObject);
			if(m_bSpawnInvisible == 1)
				SetInvisible(hObject);
			SetMonsterProps(hObject);
			if(m_bDoSpawnEffect == 1)
			{
				DVector vPos;
				g_pServerDE->GetObjectPos(hObject, &vPos);
				SpawnEffect(&vPos);
			}
		}
		else
			DebugPrintf("Spawned NULL object??");
	}

	if(m_nSpawned >= m_nMaxSpawned)
	{
		m_bActive = false;
		g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
		return;
	}

	if(m_bStartWhenLooking == 1 && !bSpawn && !m_bStarted)
	{
		g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
		return;
	}

	::SetNextUpdate(m_hObject, Random(m_fMinTime, m_fMaxTime));
}


void CMonsterSpawner::OnMonsterDead(HOBJECT hObject)
{
	CBaseSpawner::OnObjectDead(hObject);
}


void CMonsterSpawner::InitMonster(HOBJECT hObject)		// 0x10093e00
{
	CBaseMonster *pMonster = CBaseMonster::Get(hObject);
	if(pMonster)
	{
		pMonster->m_hSpawner = m_hObject;
		pMonster->Unknown45();
		if(m_bAttackActivator == 1)
		{
			pMonster->m_hSpawner = m_hObject;
			CPlayerObj *pPlayer = CPlayerObj::Get(m_hActivator);
			if(!pPlayer || !pPlayer->m_Unknown140)
				pMonster->SetEnemy(m_hActivator);
		}
	}
}


void CMonsterSpawner::SetInvisible(HOBJECT hObject)		// 0x10093e90
{
	char model[128], skin[128];

	SetFlags(hObject, (GetFlags(hObject) & ~FLAG_SHADOW) | FLAG_ENVIRONMENTMAP);
	SetFlags2(hObject, GetFlags2(hObject) | 0x60);
	g_pServerDE->GetModelFilenames(hObject, model, 127, skin, 127);
	SetModelFiles(hObject, model, skin, "skins/invismap.dtx");
	g_pServerDE->SetObjectColor(hObject, 1.0f, 1.0f, 1.0f, 0.75f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMonsterSpawner::SaveObject   [0x10093f50]
//	NOTE:		Retail writes m_bUseMonsterProps at the end, not m_bInstantPathing.
// ----------------------------------------------------------------------- //

void CMonsterSpawner::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseSpawner::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAttackActivator);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSpawnInvisible);
	g_pServerDE->WriteToMessageByte(hWrite, m_bUseMonsterProps);
	g_pServerDE->WriteToMessageString(hWrite, m_StartScript);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAlertGroup);
	SaveFloat(hWrite, m_fGroupAlertRange);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAlertNear);
	SaveFloat(hWrite, m_fNearAlertRange);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDeaf);
#ifdef KISSSRC_MODERN
	g_pServerDE->WriteToMessageByte(hWrite, m_bInvisible);
	// (the first bit is what retail saves here)
	g_pServerDE->WriteToMessageByte(hWrite, (m_bUseMonsterProps ? 1 : 0) | (m_bInstantPathing ? 2 : 0));
#else
	g_pServerDE->WriteToMessageByte(hWrite, m_bInvisible);
	g_pServerDE->WriteToMessageByte(hWrite, m_bUseMonsterProps);
#endif
}


void CMonsterSpawner::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)		// 0x10094040
{
	CBaseSpawner::LoadObject(hRead, dwParam);
	char *pText;
	m_bAttackActivator = g_pServerDE->ReadFromMessageByte(hRead);
	m_bSpawnInvisible = g_pServerDE->ReadFromMessageByte(hRead);
	m_bUseMonsterProps = g_pServerDE->ReadFromMessageByte(hRead);
	pText = g_pServerDE->ReadFromMessageString(hRead);
	strncpy(m_StartScript, pText, sizeof(m_StartScript)-1);
	m_StartScript[sizeof(m_StartScript)-1] = 0;
	m_bAlertGroup = g_pServerDE->ReadFromMessageByte(hRead);
	m_fGroupAlertRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bAlertNear = g_pServerDE->ReadFromMessageByte(hRead);
	m_fNearAlertRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bDeaf = g_pServerDE->ReadFromMessageByte(hRead);
#ifdef KISSSRC_MODERN
	m_bInvisible = g_pServerDE->ReadFromMessageByte(hRead);
	m_bInstantPathing = (g_pServerDE->ReadFromMessageByte(hRead) & 2) != 0;
#else
	m_bInvisible = g_pServerDE->ReadFromMessageByte(hRead);
	m_bUseMonsterProps = g_pServerDE->ReadFromMessageByte(hRead);
#endif
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CMonsterSpawner::SetMonsterProps   [0x10094140]
// ----------------------------------------------------------------------- //

void CMonsterSpawner::SetMonsterProps(HOBJECT hObject)
{
	if(m_bUseMonsterProps == 1)
	{
		CBaseMonster *pMonster = CBaseMonster::Get(hObject);
		if(pMonster)
		{
			CopyMonsterProps(this, pMonster);
			if(m_bInvisible == 1)
				SetInvisible(hObject);
			if(m_bAttackActivator == 1 && m_bInstantPathing == 1)
				pMonster->ChaseObject(m_hActivator);
		}
	}
}
