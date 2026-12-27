// EventMonster.cpp -- the events of the monsters.
//
// object.lto 0x100c22a0 to 0x100c2b60. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "BaseMonster.h"
#include "CharMgr.h"
#include "CinematicEvent.h"
#include "MonsterSpawner.h"
#include "ObjectGroup.h"
#include "Print.h"
#include "ServerShell.h"
#include "MsgIds.h"

#define MAX_AWAKE	8		// Only so many monsters start to hunt at one time.


class CCinematicEventWakeMonsterGroup : public CCinematicEvent
{
	public:

						CCinematicEventWakeMonsterGroup()	{}
						CCinematicEventWakeMonsterGroup(char *pGroup);
						~CCinematicEventWakeMonsterGroup()	{}	// 0x100c23b0

		virtual char*	GetName()	{return "CCinematicEventWakeMonsterGroup";}	// 0x100c23c0
		virtual void	Start();				// 0x100c2690
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100c1be0

		char		m_Group[127];		// +0x108
};

DECLARE_EVENT(CCinematicEventWakeMonsterGroup)
REGISTER_COMMAND(CCinematicEventWakeMonsterGroup, "wake_monster_group")
REGISTER_EVENT(CCinematicEventWakeMonsterGroup)


class CCinematicEventDisableAI : public CCinematicEvent
{
	public:

						CCinematicEventDisableAI()	{}
						CCinematicEventDisableAI(char *pName, bool bDisable);
						~CCinematicEventDisableAI()	{}	// 0x100c24f0

		virtual char*	GetName()	{return "CCinematicEventDisableAI";}	// 0x100c2500
		virtual void	Start();				// 0x100c28a0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100c2990
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100c29d0

		char		m_Name[127];		// +0x108: the argument
		bool		m_bDisable;		// +0x187
};

DECLARE_EVENT(CCinematicEventDisableAI)
REGISTER_COMMAND(CCinematicEventDisableAI, "disable_ai")
REGISTER_EVENT(CCinematicEventDisableAI)


class CCinematicEventDisableTargetting : public CCinematicEvent
{
	public:

						CCinematicEventDisableTargetting()	{}
						CCinematicEventDisableTargetting(char *pName, bool bDisable);
						~CCinematicEventDisableTargetting()	{}	// 0x100c2630

		virtual char*	GetName()	{return "CCinematicEventDisableTargetting";}	// 0x100c2640
		virtual void	Start();				// 0x100c2a70
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100c2990
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100c29d0

		char		m_Name[127];		// +0x108: the argument
		bool		m_bDisable;		// +0x187
};

DECLARE_EVENT(CCinematicEventDisableTargetting)
REGISTER_COMMAND(CCinematicEventDisableTargetting, "disable_targetting")
REGISTER_EVENT(CCinematicEventDisableTargetting)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWakeMonsterGroup::CCinematicEventWakeMonsterGroup   [0x100c2650]
// ----------------------------------------------------------------------- //
CCinematicEventWakeMonsterGroup::CCinematicEventWakeMonsterGroup(char *pGroup)
{
	strncpy(m_Group, pGroup, sizeof(m_Group)-1);
	m_Group[sizeof(m_Group)-1] = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWakeMonsterGroup::Start   [0x100c2690]
// ----------------------------------------------------------------------- //
void CCinematicEventWakeMonsterGroup::Start()
{
	if(g_pServerShell->m_GameInfo.m_nType != 0)
		return;

	HOBJECT hPlayer = g_pCharMgr->GetFirst(0);
	ObjectGroup *pGroup = g_pObjectGroupMgr->FindGroup(m_Group);
	if(!pGroup)
		return;

	int nAwake = 0;
	for(HOBJECT hObject = pGroup->GetFirst(); hObject; hObject = pGroup->GetNext())
	{
		CBaseMonster *pMonster = CBaseMonster::Get(hObject);
		if(pMonster && !pMonster->Unknown24())
		{
			pMonster->SetEnemy(hPlayer);
			if(nAwake < MAX_AWAKE)
			{
				pMonster->Unknown45();
				nAwake++;
			}
		}
		else
		{
			if(CMonsterSpawner::Get(hObject))
			{
				HMESSAGEWRITE hWrite = g_pServerDE->StartMessageToObject(0, hObject, MID_TRIGGER);
				g_pServerDE->WriteToMessageObject(hWrite, hPlayer);
				g_pServerDE->EndMessage(hWrite);
			}
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventWakeMonsterGroup   [0x100c27e0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventWakeMonsterGroup(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
		PrintAll("%s Wrong number of arguments to command \"WakeMonsterGroup\".", pContext);

	return new CCinematicEventWakeMonsterGroup(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDisableAI::CCinematicEventDisableAI   [0x100c2860]
// ----------------------------------------------------------------------- //
CCinematicEventDisableAI::CCinematicEventDisableAI(char *pName, bool bDisable)
{
	strncpy(m_Name, pName, sizeof(m_Name)-1);
	m_Name[sizeof(m_Name)-1] = 0;
	m_bDisable = bDisable;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDisableAI::Start   [0x100c28a0]
// ----------------------------------------------------------------------- //
void CCinematicEventDisableAI::Start()
{
	if(g_pServerShell->m_GameInfo.m_nType == 0)
		SetAIPaused(m_bDisable);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventDisableAI   [0x100c28c0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventDisableAI(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
		PrintAll("%s Wrong number of arguments to command \"disable_ai\".", pContext);

	bool bDisable;
	if(stricmp(ppArgs[0], "TRUE") == 0)
		bDisable = true;
	else if(stricmp(ppArgs[0], "FALSE") == 0)
		bDisable = false;
	else
	{
		PrintAll("%s Invalid parameter to command \"disable_ai\", use \"TRUE\" or \"FALSE\"", pContext);
		return 0;
	}

	return new CCinematicEventDisableAI(ppArgs[0], bDisable);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDisableAI::Save   [0x100c2990]
// ----------------------------------------------------------------------- //
void CCinematicEventDisableAI::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDisable);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDisableAI::Load   [0x100c29d0]
// ----------------------------------------------------------------------- //
void CCinematicEventDisableAI::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Name, g_pServerDE->ReadFromMessageString(hRead));
	m_bDisable = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDisableTargetting::CCinematicEventDisableTargetting   [0x100c2a30]
// ----------------------------------------------------------------------- //
CCinematicEventDisableTargetting::CCinematicEventDisableTargetting(char *pName, bool bDisable)
{
	strncpy(m_Name, pName, sizeof(m_Name)-1);
	m_Name[sizeof(m_Name)-1] = 0;
	m_bDisable = bDisable;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDisableTargetting::Start   [0x100c2a70]
// ----------------------------------------------------------------------- //
void CCinematicEventDisableTargetting::Start()
{
	if(g_pServerShell->m_GameInfo.m_nType == 0)
		SetAIBlind(m_bDisable);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventDisableTargetting   [0x100c2a90]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventDisableTargetting(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
		PrintAll("%s Wrong number of arguments to command \"disable_ai\".", pContext);

	bool bDisable;
	if(stricmp(ppArgs[0], "TRUE") == 0)
		bDisable = true;
	else if(stricmp(ppArgs[0], "FALSE") == 0)
		bDisable = false;
	else
	{
		PrintAll("%s Invalid parameter to command \"disable_ai\", use \"TRUE\" or \"FALSE\"", pContext);
		return 0;
	}

	return new CCinematicEventDisableTargetting(ppArgs[0], bDisable);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDisableTargetting::Save   [0x100c2990]
// ----------------------------------------------------------------------- //
void CCinematicEventDisableTargetting::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDisable);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventDisableTargetting::Load   [0x100c29d0]
// ----------------------------------------------------------------------- //
void CCinematicEventDisableTargetting::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Name, g_pServerDE->ReadFromMessageString(hRead));
	m_bDisable = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWakeMonsterGroup::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventWakeMonsterGroup::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Group);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWakeMonsterGroup::Load   [0x100c1be0]
// ----------------------------------------------------------------------- //
void CCinematicEventWakeMonsterGroup::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Group, g_pServerDE->ReadFromMessageString(hRead));
}
