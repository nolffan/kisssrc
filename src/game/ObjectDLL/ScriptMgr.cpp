// ScriptMgr.cpp -- CScriptMgr, which loads the scripts of the monsters, and CScriptRunner.
//
// object.lto 0x10096fd0 to 0x10097a60.

#include "BaseMonster.h"
#include "MsgIds.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PropReader.h"
#include "ScriptMgr.h"
#include "StrCopy.h"

CScriptMgr	*g_pScriptMgr;

BEGIN_CLASS(CScriptMgr)
	ADD_STRINGPROP(MasterScript, "")
END_CLASS_DEFAULT_FLAGS(CScriptMgr, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)

BEGIN_CLASS(CScriptRunner)
	ADD_STRINGPROP(TargetGroup, "")
	ADD_STRINGPROP(TargetMonster, "")
	ADD_STRINGPROP(ScriptName, "")
END_CLASS_DEFAULT(CScriptRunner, CBaseClass, NULL, NULL)


CScriptMgr::~CScriptMgr()
{
	m_Scripts.DeleteItems();
	g_pScriptMgr = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CScriptMgr::PreCreate   [0x10097200]
// ----------------------------------------------------------------------- //

void CScriptMgr::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	*pCreate->m_pFlags &= 0xfededffe;
	if(nType == 1)
	{
		PropReader props;
		char *pName;

		props.GetString(&pName, "MasterScript");
		if(strlen(pName) > SCRIPTPATH_LEN)
			PrintAll("ERROR: MasterScript name is longer than %i characters.", SCRIPTPATH_LEN);
		CopyPathName(m_MasterScript, pName);
	}
}


void CScriptMgr::InitialUpdate(int nType)
{
	g_pScriptMgr = this;
	m_bLoaded = false;
	g_pServerDE->SetNextUpdate(m_hObject, 0.1f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CScriptMgr::Update   [0x10097310]
// ----------------------------------------------------------------------- //

void CScriptMgr::Update()
{
	m_pMaster = new AIScript;
	if(!m_pMaster)
		PrintAll("Error:  could not load master script!");
	else
	{
		m_pMaster->Load(m_MasterScript);
		m_bLoaded = true;
	}

	g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CScriptRunner::PreCreate   [0x100975a0]
// ----------------------------------------------------------------------- //

void CScriptRunner::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType != 3)
	{
		pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
		*pCreate->m_pFlags &= 0xfededffe;
	}
	if(nType == 1)
	{
		PropReader props;
		char *pName;

		props.GetString(&pName, "TargetGroup");
		if(strlen(pName) > 64)
			PrintAll("CScriptRunner: TargetGroup name is longer than %i characters.", 64);
		strncpy(m_TargetGroup, pName, sizeof(m_TargetGroup)-1);
		m_TargetGroup[sizeof(m_TargetGroup)-1] = 0;

		props.GetString(&pName, "TargetMonster");
		if(strlen(pName) > 127)
#ifdef KISSSRC_MODERN
			PrintAll("CScriptRunner: TargetMonster name is longer than %i characters.", 127);
#else
			PrintAll("CScriptRunner: TargetGroup name is longer than %i characters.", 127);
#endif
		strncpy(m_TargetMonster, pName, sizeof(m_TargetMonster)-1);
		m_TargetMonster[sizeof(m_TargetMonster)-1] = 0;

		props.GetString(&pName, "ScriptName");
		if(strlen(pName) > 64)
#ifdef KISSSRC_MODERN
			PrintAll("CScriptRunner: ScriptName name is longer than %i characters.", 64);
#else
			PrintAll("CScriptRunner: ScriptName name is longer than %i characters.", 127);
#endif
		strncpy(m_ScriptName, pName, sizeof(m_ScriptName)-1);
		m_ScriptName[sizeof(m_ScriptName)-1] = 0;
	}
}


void CScriptRunner::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);
	if(nType != 3)
		g_pServerDE->SetNextUpdate(m_hObject, 0.0f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CScriptRunner::Run   [0x10097720]
// ----------------------------------------------------------------------- //

void CScriptRunner::Run()
{
	if(!g_pScriptMgr)
	{
		ConsolePrintf("CScriptRunner: NO CScriptMgr FOUND!!");
		return;
	}

	AIScript *pScript = g_pScriptMgr->FindScript(m_ScriptName);
	if(!pScript)
	{
		PrintAll("Could not find script %s.", m_ScriptName);
		return;
	}

	if(m_TargetGroup[0])
	{
		ObjectGroup *pGroup = g_pObjectGroupMgr->FindGroup(m_TargetGroup);
		if(pGroup)
		{
			for(HOBJECT hObject=pGroup->GetFirst(); hObject; hObject=pGroup->GetNext())
			{
				CBaseMonster *pMonster = CBaseMonster::Get(hObject);
				if(pMonster)
					pMonster->m_pScript->Start(pScript, pMonster);
			}
		}
	}

	if(m_TargetMonster[0])
	{
		ObjectList *pList = g_pServerDE->FindNamedObjects(m_TargetMonster);
		if(pList && pList->m_pFirstLink && pList->m_nInList > 0)
		{
			for(ObjectLink *pLink=pList->m_pFirstLink; pLink; pLink=pLink->m_pNext)
			{
				CBaseMonster *pMonster = CBaseMonster::Get(pLink->m_hObject);
				if(pMonster)
					pMonster->m_pScript->Start(pScript, pMonster);
			}
		}
		g_pServerDE->RelinquishList(pList);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CScriptRunner::ObjectMessageFn   [0x100978c0]
// ----------------------------------------------------------------------- //

DDWORD CScriptRunner::ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead)
{
	if(g_pServerDE && messageID == MID_TRIGGER && !m_bDone)
	{
		DebugPrintf("CScriptRunner triggered");
		m_bDone = true;
		Run();
	}
	return CBaseClass::ObjectMessageFn(hSender, messageID, hRead);
}


void CScriptRunner::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_TargetGroup);
	g_pServerDE->WriteToMessageString(hWrite, m_TargetMonster);
	g_pServerDE->WriteToMessageString(hWrite, m_ScriptName);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDone);
}


void CScriptRunner::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	strcpy(m_TargetGroup, g_pServerDE->ReadFromMessageString(hRead));
	strcpy(m_TargetMonster, g_pServerDE->ReadFromMessageString(hRead));
	strcpy(m_ScriptName, g_pServerDE->ReadFromMessageString(hRead));
	m_bDone = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
}
