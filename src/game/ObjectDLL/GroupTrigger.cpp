// GroupTrigger.cpp -- CGroupTrigger, which runs commands when a group of objects is gone.
//
// object.lto 0x1002d7e0 to 0x1002df60.

#include "GroupTrigger.h"
#include "ObjectCreate.h"
#include "ObjectGroup.h"
#include "Print.h"
#include "PropReader.h"
#include "FormatString.h"


static char		s_GroupToTrack[GROUPNAME_LEN];		// 0x10150f28
static bool		s_bInvalid;							// 0x1015106c
static int		s_nTriggers;						// 0x10151070


BEGIN_CLASS(CGroupTrigger)
	ADD_STRINGPROP_FLAG(GroupToTrack, "", 0)
	ADD_LONGINTPROP_FLAG(TriggerCount, 1, 0)
	ADD_STRINGPROP_FLAG(Command1, "", 0)
	ADD_STRINGPROP_FLAG(Command2, "", 0)
	ADD_STRINGPROP_FLAG(Command3, "", 0)
	ADD_STRINGPROP_FLAG(Command4, "", 0)
END_CLASS_DEFAULT_FLAGS(CGroupTrigger, CBaseClass, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(CGroupTrigger)		// 0x1002da70


CGroupTrigger::CGroupTrigger(DBYTE nType) : CBaseClass(nType)
{
	m_nTriggerCount = 1;
	m_Unknown58 = 0;
	m_bTriggered = false;
	m_pCommands = new ScriptCommands;
}


CGroupTrigger::~CGroupTrigger()
{
	if(m_pCommands)
	{
		delete m_pCommands;
		m_pCommands = 0;
	}
}


void CGroupTrigger::PreCreate(ObjectCreate *pCreate, int nType)
{
	s_bInvalid = false;

	if(nType == 1)
	{
		PropReader prop;
		char *pName;
		char *pCommand;

		prop.GetString(&pName, "GroupToTrack");
		if(!pName || !pName[0])
			s_bInvalid = true;
		else if(strlen(pName) > GROUPNAME_LEN)
		{
			PrintAll("GroupToTrack in %s is > %i characters in length.", pCreate->m_pName, GROUPNAME_LEN);
			s_bInvalid = true;
		}
		else
		{
			strncpy(s_GroupToTrack, pName, GROUPNAME_LEN-1);
			s_GroupToTrack[GROUPNAME_LEN-1] = 0;
		}

		prop.GetString(&pCommand, "Command1");
		m_pCommands->AddCommand(pCommand);
		prop.GetString(&pCommand, "Command2");
		m_pCommands->AddCommand(pCommand);
		prop.GetString(&pCommand, "Command3");
		m_pCommands->AddCommand(pCommand);
		prop.GetString(&pCommand, "Command4");
		m_pCommands->AddCommand(pCommand);

		prop.GetLong(&m_nTriggerCount, "TriggerCount");
	}
}


void CGroupTrigger::InitialUpdate(int nType)
{
	if(s_bInvalid == true)
	{
		g_pServerDE->RemoveObject(m_hObject);
		return;
	}

	if(nType == 3)
		return;

	char name[256];
	FormatString(name, "(CGroupTrigger:%d)", s_nTriggers);
	s_nTriggers++;
	m_pCommands->SetName(name);

	if(m_pCommands->HasCommands() == true)
	{
		if(!m_pCommands->CreateScript())
			PrintAll("Error creating script for CGroupTrigger %s", name);
	}

	g_pObjectGroupMgr->SetTrigger(s_GroupToTrack, m_hObject);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void CGroupTrigger::Trigger()
{
	if(m_bTriggered == true)
		return;

	m_pCommands->Play();
	m_bTriggered = true;
}


void CGroupTrigger::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);
	m_pCommands->Save(hWrite);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nTriggerCount);
	g_pServerDE->WriteToMessageDWord(hWrite, m_Unknown58);
	g_pServerDE->WriteToMessageByte(hWrite, m_bTriggered);
}


void CGroupTrigger::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);
	m_pCommands->Load(hRead);
	m_nTriggerCount = g_pServerDE->ReadFromMessageDWord(hRead);
	m_Unknown58 = g_pServerDE->ReadFromMessageDWord(hRead);
	m_bTriggered = g_pServerDE->ReadFromMessageByte(hRead) != 0;
}
