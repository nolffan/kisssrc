// EventUserInput.cpp -- the event that lets the player move in a cinematic.
//
// object.lto 0x100bfa30 to 0x100bfc90. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "CinematicScript.h"
#include "Print.h"


class CCinematicEventUserInput : public CCinematicEvent
{
	public:

						CCinematicEventUserInput()	{}
						CCinematicEventUserInput(bool bOn);
						~CCinematicEventUserInput();	// 0x100bfb70

		virtual char*	GetName()	{return "CCinematicEventUserInput";}	// 0x100bfb40
		virtual void	Start();				// 0x100bfb80
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bfc50
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b7550

		bool		m_bOn;		// +0x108
};

DECLARE_EVENT(CCinematicEventUserInput)
REGISTER_COMMAND(CCinematicEventUserInput, "user_input")
REGISTER_EVENT(CCinematicEventUserInput)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventUserInput::CCinematicEventUserInput   [0x100bfb50]
// ----------------------------------------------------------------------- //
CCinematicEventUserInput::CCinematicEventUserInput(bool bOn)
{
	m_bOn = bOn;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventUserInput::~CCinematicEventUserInput   [0x100bfb70]
// ----------------------------------------------------------------------- //
CCinematicEventUserInput::~CCinematicEventUserInput()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventUserInput::Start   [0x100bfb80]
// ----------------------------------------------------------------------- //
void CCinematicEventUserInput::Start()
{
	SetUserInput(m_bOn);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventUserInput   [0x100bfb90]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventUserInput(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"user_input\"", pContext);
		return 0;
	}

	bool bOn;
	if(stricmp(ppArgs[0], "on") == 0)
		bOn = true;
	else if(stricmp(ppArgs[0], "off") == 0)
		bOn = false;
	else
	{
		PrintAll("%s Invalid argument to command \"user_input\", use \"on\" or \"off\"", pContext);
		return 0;
	}

	return new CCinematicEventUserInput(bOn);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventUserInput::Save   [0x100bfc50]
// ----------------------------------------------------------------------- //
void CCinematicEventUserInput::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOn);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventUserInput::Load   [0x100b7550]
// ----------------------------------------------------------------------- //
void CCinematicEventUserInput::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_bOn = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
}
