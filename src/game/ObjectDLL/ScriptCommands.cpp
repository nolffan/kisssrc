// ScriptCommands.cpp -- a script that an object of the level makes from its properties.
//
// object.lto 0x100c4090 to 0x100c43a0. The names are ours.

#include "CinematicScript.h"

extern ServerDE	*g_pServerDE;


ScriptCommands::ScriptCommands()
{
	m_bCreated = false;
}


ScriptCommands::~ScriptCommands()
{
	m_Commands.Clear();
}


void ScriptCommands::SetName(char *pName)
{
	if(m_bCreated == true)
		return;
	m_Name.Set(pName);
}


void ScriptCommands::AddCommand(char *pCommand)
{
	if(m_bCreated == true || !pCommand || !pCommand[0])
		return;

	CommandLine *pLine = m_Commands.Add();
	pLine->m_Text.Set(pCommand);
}


bool ScriptCommands::HasCommands()
{
	return m_Commands.m_pFirst != 0;
}


bool ScriptCommands::CreateScript()
{
	if(m_bCreated == true)
		return false;
	if(!m_Name.m_Text[0])
		return false;

	m_bCreated = ::CreateScript(m_Name, &m_Commands);
	m_Commands.Clear();
	return m_bCreated;
}


void ScriptCommands::Play()
{
	if(m_bCreated)
		PlayScript(m_Name);
}


void ScriptCommands::Stop()
{
	if(m_bCreated)
		StopScript(m_Name);
}


bool ScriptCommands::IsCreated()
{
	return m_bCreated;
}


void ScriptCommands::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_bCreated);
}


void ScriptCommands::Load(HMESSAGEREAD hRead)
{
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bCreated = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
}


void CommandLineList::Clear()
{
	while(m_pFirst)
	{
		CommandLine *pNext = m_pFirst->m_pNext;
		delete m_pFirst;
		m_pFirst = pNext;
	}
	m_nLines = 0;
}


CommandLine* CommandLineList::Add()
{
	if(!m_pFirst)
	{
		m_pFirst = new CommandLine;
		return m_pFirst;
	}

	CommandLine *pLast = m_pFirst;
	while(pLast->m_pNext)
		pLast = pLast->m_pNext;
	pLast->m_pNext = new CommandLine;
	return pLast->m_pNext;
}
