// EventTriggerGeneric.cpp -- the event that triggers a group of objects.
//
// object.lto 0x100bf390 to 0x100bf5f0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CharMgr.h"
#include "CinematicEvent.h"
#include "ObjectGroup.h"
#include "Print.h"

// TriggerBrushGeneric.cpp
void	TriggerGroup(ObjectGroup **ppGroup, char *pName, HOBJECT &hObject);	// 0x100300a0


class CCinematicEventTriggerGeneric : public CCinematicEvent
{
	public:

						CCinematicEventTriggerGeneric()	{}
						CCinematicEventTriggerGeneric(char *pName);
						~CCinematicEventTriggerGeneric();	// 0x100bf510

		virtual char*	GetName()	{return "CCinematicEventTriggerGeneric";}	// 0x100bf4b0
		virtual void	Start();				// 0x100bf520
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventTriggerGeneric)
REGISTER_COMMAND(CCinematicEventTriggerGeneric, "trigger_generic")
REGISTER_EVENT(CCinematicEventTriggerGeneric)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerGeneric::CCinematicEventTriggerGeneric   [0x100bf4c0]
// ----------------------------------------------------------------------- //
CCinematicEventTriggerGeneric::CCinematicEventTriggerGeneric(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerGeneric::~CCinematicEventTriggerGeneric   [0x100bf510]
// ----------------------------------------------------------------------- //
CCinematicEventTriggerGeneric::~CCinematicEventTriggerGeneric()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerGeneric::Start   [0x100bf520]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerGeneric::Start()
{
	ObjectGroup *pGroup = 0;
	HOBJECT hPlayer = 0;
	GetPlayerObject(&hPlayer);
	TriggerGroup(&pGroup, m_Name, hPlayer);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventTriggerGeneric   [0x100bf560]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventTriggerGeneric(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"trigger_generic\"", pContext);
		return 0;
	}

	return new CCinematicEventTriggerGeneric(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerGeneric::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerGeneric::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerGeneric::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerGeneric::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}
