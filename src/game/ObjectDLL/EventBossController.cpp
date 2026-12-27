// EventBossController.cpp -- the event that gives a command to the controller of a boss.
//
// object.lto 0x100b4190 to 0x100b4530. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "Boss.h"
#include "CinematicEvent.h"
#include "Print.h"
#include "Rotation.h"


class CCinematicEventBossController : public CCinematicEvent
{
	public:

						CCinematicEventBossController()	{}
						CCinematicEventBossController(char *pName, char *pCommand);
						~CCinematicEventBossController();	// 0x100b4360

		virtual char*	GetName()	{return "CCinematicEventBossController";}	// 0x100b42c0
		virtual void	Start();				// 0x100b4370
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b4450
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b4490

		FixedString<256>		m_Name;		// +0x108
		FixedString<256>		m_Command;		// +0x208
};

DECLARE_EVENT(CCinematicEventBossController)
REGISTER_COMMAND(CCinematicEventBossController, "boss_controller")
REGISTER_EVENT(CCinematicEventBossController)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventBossController::CCinematicEventBossController   [0x100b42d0]
// ----------------------------------------------------------------------- //
CCinematicEventBossController::CCinematicEventBossController(char *pName, char *pCommand)
{
	m_Name.Set(pName);
	m_Command.Set(pCommand);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventBossController::~CCinematicEventBossController   [0x100b4360]
// ----------------------------------------------------------------------- //
CCinematicEventBossController::~CCinematicEventBossController()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventBossController::Start   [0x100b4370]
// ----------------------------------------------------------------------- //
void CCinematicEventBossController::Start()
{
	HOBJECT hObject = 0;
	((ObjectFinder*)&hObject)->Find(m_Name);
	CBossController *pBoss = CBossController::FromHandle(hObject);
	if(!pBoss)
	{
		PrintAll("%s Could not find boss controller with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pBoss->OnCommand(m_Command);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventBossController   [0x100b43d0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventBossController(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2)
	{
		PrintAll("%s Wrong number of arguments to command \"boss_controller\"", pContext);
		return 0;
	}

	return new CCinematicEventBossController(ppArgs[0], ppArgs[1]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventBossController::Save   [0x100b4450]
// ----------------------------------------------------------------------- //
void CCinematicEventBossController::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_Command);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventBossController::Load   [0x100b4490]
// ----------------------------------------------------------------------- //
void CCinematicEventBossController::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_Command.Set(g_pServerDE->ReadFromMessageString(hRead));
}
