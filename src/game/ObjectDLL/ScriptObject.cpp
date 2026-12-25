// ScriptObject.cpp -- CScriptObject, an object that has a script.
//
// object.lto 0x10041910 to 0x10042250.

#include "ScriptObject.h"
#include "FormatName.h"
#include "LevelVars.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "PropReader.h"
#include "ResetList.h"
#include "SaveLoad.h"


BEGIN_CLASS(CScriptObject)
	ADD_STRINGPROP_FLAG(command1, "", 0)
	ADD_STRINGPROP_FLAG(command2, "", 0)
	ADD_STRINGPROP_FLAG(command3, "", 0)
	ADD_STRINGPROP_FLAG(command4, "", 0)
	ADD_STRINGPROP_FLAG(command5, "", 0)
	ADD_STRINGPROP_FLAG(command6, "", 0)
	ADD_STRINGPROP_FLAG(command7, "", 0)
	ADD_STRINGPROP_FLAG(command8, "", 0)
	ADD_BOOLPROP_FLAG(play_once, 0, 0)
	ADD_BOOLPROP_FLAG(play_immediately, 0, 0)
	ADD_STRINGPROP_FLAG(lock_name, "", 0)
	ADD_REALPROP_FLAG(lock_lower, 1.0f, 0)
	ADD_REALPROP_FLAG(lock_upper, 1.0f, 0)
END_CLASS_DEFAULT_FLAGS(CScriptObject, CBaseClass, NULL, NULL, 0)


static int		s_nNextScript;			// 0x101533f4

static NamedList<CScriptObject>	s_List(200);		// 0x101531e0
static bool		s_bNew;		// 0x101533f0: PreCreate ran, but InitialUpdate did not


static void AddToList(CScriptObject *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CScriptObject *pItem)		// 0x1002f500
{
	if(pName && pItem)
		return stricmp(pName, pItem->GetName()) == 0;
	return false;
}


CScriptObject* CScriptObject::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static void RemoveFromList(CScriptObject *pItem)
{
	s_List.Remove(pItem);
}


static PreStart	s_Reset(ClearList);		// 0x101531d8


CScriptObject::CScriptObject()
{
	m_bPlayOnce = false;
	m_bPlayed = false;
	m_bDisabled = false;
	m_pScript = new ScriptCommands;
}


CScriptObject::~CScriptObject()
{
	if(s_bNew == true)
	{
		PrintAll("Invalid CScriptObject object \"%s\"", m_Name.m_Text);
		s_bNew = false;
	}

	RemoveFromList(this);

	if(m_pScript)
	{
		delete m_pScript;
		m_pScript = 0;
	}
}


void CScriptObject::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		s_bNew = true;
		*pCreate->m_pFlags = 0;

		PropReader prop;
		prop.GetString256(m_Name, "Name");
		m_Name.ToLower();
		prop.GetString16(m_LockName, "lock_var");
		prop.GetFloat(&m_fLockLower, "lock_lower");
		prop.GetFloat(&m_fLockUpper, "lock_upper");
		prop.GetByte((DBYTE*)&m_bPlayOnce, "play_once");

		FixedString<256> command;
		prop.GetString256(command, "command1");
		m_pScript->AddCommand(command);
		prop.GetString256(command, "command2");
		m_pScript->AddCommand(command);
		prop.GetString256(command, "command3");
		m_pScript->AddCommand(command);
		prop.GetString256(command, "command4");
		m_pScript->AddCommand(command);
		prop.GetString256(command, "command5");
		m_pScript->AddCommand(command);
		prop.GetString256(command, "command6");
		m_pScript->AddCommand(command);
		prop.GetString256(command, "command7");
		m_pScript->AddCommand(command);
		prop.GetString256(command, "command8");
		m_pScript->AddCommand(command);
	}
}


void CScriptObject::InitialUpdate(int nType)
{
	s_bNew = false;
	CBaseClass::InitialUpdate(nType);
	AddToList(this);

	char name[64];
	FormatName(name, " (CScriptObject %d: %s)", s_nNextScript, m_Name.m_Text);
	s_nNextScript++;
	m_pScript->SetName(name);
	if(m_pScript->HasCommands() == true)
	{
		if(!m_pScript->CreateScript())
			PrintAll("Error creating script for CScriptObject %s", m_Name.m_Text);
	}

	PropReader prop;
	bool bPlay = false;
	prop.GetByte((DBYTE*)&bPlay, "play_immediately");
	if(bPlay == true)
		Start();
}


void RunScriptObject(char *pName)
{
	if(pName && pName[0])
	{
		CScriptObject *pScript = CScriptObject::Find(pName);
		if(!pScript)
			PrintAll("Could not find script object with name \"%s\"", pName);
		else
			pScript->Start();
	}
}


void CScriptObject::Start()
{
	if(m_bDisabled == true)
		return;
	if(m_bPlayOnce == true && m_bPlayed == true)
		return;
	if(m_LockName.m_Text[0] && !IsLevelVarInRange(m_LockName, m_fLockLower, m_fLockUpper))
		return;

	if(m_pScript)
		m_pScript->Play();
	m_bPlayed = true;
}


void CScriptObject::Stop()
{
	if(m_pScript)
		m_pScript->Stop();
}


void CScriptObject::Enable()
{
	m_bDisabled = false;
}


void CScriptObject::Disable()
{
	m_bDisabled = true;
}


void CScriptObject::Reset()
{
	m_bPlayed = false;
}


char* CScriptObject::GetName()
{
	return m_Name;
}


void CScriptObject::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_bPlayOnce);
	g_pServerDE->WriteToMessageByte(hWrite, m_bPlayed);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDisabled);
	g_pServerDE->WriteToMessageString(hWrite, m_LockName);
	SaveFloat(hWrite, m_fLockLower);
	SaveFloat(hWrite, m_fLockUpper);
	m_pScript->Save(hWrite);
}


void CScriptObject::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bPlayOnce = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bPlayed = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bDisabled = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_LockName.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_fLockLower = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLockUpper = g_pServerDE->ReadFromMessageFloat(hRead);
	m_pScript->Load(hRead);
}
