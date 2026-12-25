// TriggerCommand.cpp -- CTriggerCommand, a volume that runs commands.
//
// object.lto 0x1002e6a0 to 0x1002eb70.

#include "TriggerCommand.h"
#include "FormatString.h"
#include "ContainerCodes.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "PropReader.h"


static int		s_nCommands;		// 0x101511d8


BEGIN_CLASS(CTriggerCommand)
	ADD_STRINGPROP_FLAG(command1, "", 0)
	ADD_STRINGPROP_FLAG(command2, "", 0)
	ADD_STRINGPROP_FLAG(command3, "", 0)
	ADD_STRINGPROP_FLAG(command4, "", 0)
	ADD_BOOLPROP_FLAG(trigger_once, 0, 0)
END_CLASS_DEFAULT_FLAGS(CTriggerCommand, CTriggerBrush, NULL, NULL, 0)


CTriggerCommand::CTriggerCommand()
{
	m_bTriggered = false;
	m_bOnce = false;
	m_pCommands = new ScriptCommands;
}


CTriggerCommand::~CTriggerCommand()
{
	if(m_pCommands)
	{
		delete m_pCommands;
		m_pCommands = 0;
	}
}


void CTriggerCommand::PreCreate(ObjectCreate *pCreate, int nType)
{
	CTriggerBrush::PreCreate(pCreate, nType);

	*pCreate->m_pContainerCode = CC_TRIGGERCOMMAND;

	if(nType == 1)
	{
		PropReader prop;
		char command[256];

		command[0] = 0;
		prop.GetString256(command, "command1");
		m_pCommands->AddCommand(command);
		prop.GetString256(command, "command2");
		m_pCommands->AddCommand(command);
		prop.GetString256(command, "command3");
		m_pCommands->AddCommand(command);
		prop.GetString256(command, "command4");
		m_pCommands->AddCommand(command);
		prop.GetByte(&m_bOnce, "trigger_once");
	}
}


void CTriggerCommand::InitialUpdate(int nType)
{
	CTriggerBrush::InitialUpdate(nType);

	char name[256];
	FormatString(name, " (CTriggerCommand:%d)", s_nCommands);
	s_nCommands++;
	m_pCommands->SetName(name);

	if(m_pCommands->HasCommands() == true)
	{
		if(!m_pCommands->CreateScript())
			PrintAll("Error creating script for trigger brush %s", name);
	}

	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


void CTriggerCommand::Enter(HOBJECT &hObject)
{
	if(m_bTriggered == true && m_bOnce == 1)
		return;

	if(IsPlayer(hObject))
	{
		m_pCommands->Play();
		m_bTriggered = true;
	}
}


void CTriggerCommand::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CTriggerBrush::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOnce);
	g_pServerDE->WriteToMessageByte(hWrite, m_bTriggered);
	m_pCommands->Save(hWrite);
}


void CTriggerCommand::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CTriggerBrush::LoadObject(hRead, dwParam);
	m_bOnce = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bTriggered = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_pCommands->Load(hRead);
}
