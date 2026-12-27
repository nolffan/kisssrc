// EventHint.cpp -- the event that shows a page with a hint.
//
// object.lto 0x100b62e0 to 0x100b65e0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "IndexFile.h"
#include "Print.h"
#include "MsgIds.h"


class eventInfoMessage_t : public CCinematicEvent
{
	public:

						eventInfoMessage_t();
						~eventInfoMessage_t();	// 0x100b6420

		virtual char*	GetName()	{return "eventInfoMessage_t";}	// 0x100b63d0
		virtual void	Start();				// 0x100b6430
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100c1be0

		char		m_Filename[64];		// +0x108
};

DECLARE_EVENT(eventInfoMessage_t)
REGISTER_COMMAND(eventInfoMessage_t, "hint")
REGISTER_EVENT(eventInfoMessage_t)


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventInfoMessage_t::eventInfoMessage_t   [0x100b63e0]
// ----------------------------------------------------------------------- //
eventInfoMessage_t::eventInfoMessage_t()
{

}


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventInfoMessage_t::~eventInfoMessage_t   [0x100b6420]
// ----------------------------------------------------------------------- //
eventInfoMessage_t::~eventInfoMessage_t()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventInfoMessage_t::Start   [0x100b6430]
// ----------------------------------------------------------------------- //
void eventInfoMessage_t::Start()
{
	char *pName = m_Filename;
	char nFile = g_pMessageIndices->FindFile(pName);
	if(nFile >= 0)
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_INFO_MESSAGE);
		g_pServerDE->WriteToMessageByte(hWrite, nFile);
		g_pServerDE->EndMessage(hWrite);
	}
	else
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_INFO_MESSAGE_STRING);
		g_pServerDE->WriteToMessageString(hWrite, pName);
		g_pServerDE->EndMessage(hWrite);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseeventInfoMessage_t   [0x100b6520]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseeventInfoMessage_t(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("Wrong number of params to \"hint\".  Format: hint <filename>");
		return 0;
	}

	eventInfoMessage_t *pEvent = new eventInfoMessage_t;
	strcpy(pEvent->m_Filename, ppArgs[0]);
	return pEvent;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventInfoMessage_t::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void eventInfoMessage_t::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Filename);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventInfoMessage_t::Load   [0x100c1be0]
// ----------------------------------------------------------------------- //
void eventInfoMessage_t::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Filename, g_pServerDE->ReadFromMessageString(hRead));
}
