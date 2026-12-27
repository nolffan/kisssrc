// EventLetterbox.cpp -- the event that shows the black areas of a cinematic.
//
// object.lto 0x100b7330 to 0x100b7590. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "CinematicScript.h"
#include "Print.h"


class CCinematicEventLetterbox : public CCinematicEvent
{
	public:

						CCinematicEventLetterbox()	{}
						CCinematicEventLetterbox(bool bOn);
						~CCinematicEventLetterbox();	// 0x100b7470

		virtual char*	GetName()	{return "CCinematicEventLetterbox";}	// 0x100b7440
		virtual void	Start();				// 0x100b7480
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bfc50
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b7550

		bool		m_bOn;		// +0x108
};

DECLARE_EVENT(CCinematicEventLetterbox)
REGISTER_COMMAND(CCinematicEventLetterbox, "letterbox")
REGISTER_EVENT(CCinematicEventLetterbox)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLetterbox::CCinematicEventLetterbox   [0x100b7450]
// ----------------------------------------------------------------------- //
CCinematicEventLetterbox::CCinematicEventLetterbox(bool bOn)
{
	m_bOn = bOn;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLetterbox::~CCinematicEventLetterbox   [0x100b7470]
// ----------------------------------------------------------------------- //
CCinematicEventLetterbox::~CCinematicEventLetterbox()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLetterbox::Start   [0x100b7480]
// ----------------------------------------------------------------------- //
void CCinematicEventLetterbox::Start()
{
	SetLetterbox(m_bOn);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventLetterbox   [0x100b7490]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventLetterbox(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"letterbox\"", pContext);
		return 0;
	}

	bool bOn;
	if(stricmp(ppArgs[0], "on") == 0)
		bOn = true;
	else if(stricmp(ppArgs[0], "off") == 0)
		bOn = false;
	else
	{
		PrintAll("%s Invalid argument to command \"letterbox\", use \"on\" or \"off\"", pContext);
		return 0;
	}

	return new CCinematicEventLetterbox(bOn);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLetterbox::Save   [0x100bfc50]
// ----------------------------------------------------------------------- //
void CCinematicEventLetterbox::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOn);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLetterbox::Load   [0x100b7550]
// ----------------------------------------------------------------------- //
void CCinematicEventLetterbox::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_bOn = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
}
