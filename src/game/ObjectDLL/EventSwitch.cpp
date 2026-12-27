// EventSwitch.cpp -- the events of a CSwitch.
//
// object.lto 0x100bd360 to 0x100bdab0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "Print.h"
#include "Switch.h"


class CCinematicEventSwitchUse : public CCinematicEvent
{
	public:

						CCinematicEventSwitchUse()	{}
						CCinematicEventSwitchUse(char *pName);
						~CCinematicEventSwitchUse();	// 0x100bd4e0

		virtual char*	GetName()	{return "CCinematicEventSwitchUse";}	// 0x100bd480
		virtual void	Start();				// 0x100bd4f0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventSwitchUse)
REGISTER_COMMAND(CCinematicEventSwitchUse, "switch_use")
REGISTER_EVENT(CCinematicEventSwitchUse)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchUse::CCinematicEventSwitchUse   [0x100bd490]
// ----------------------------------------------------------------------- //
CCinematicEventSwitchUse::CCinematicEventSwitchUse(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchUse::~CCinematicEventSwitchUse   [0x100bd4e0]
// ----------------------------------------------------------------------- //
CCinematicEventSwitchUse::~CCinematicEventSwitchUse()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchUse::Start   [0x100bd4f0]
// ----------------------------------------------------------------------- //
void CCinematicEventSwitchUse::Start()
{
	CSwitch *pSwitch = CSwitch::Find(m_Name);
	if(!pSwitch)
	{
		PrintAll("%s Could not find switch with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pSwitch->TurnOn();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventSwitchUse   [0x100bd530]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventSwitchUse(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"switch_use\"", pContext);
		return 0;
	}

	return new CCinematicEventSwitchUse(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchUse::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventSwitchUse::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchUse::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventSwitchUse::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventSwitchBack : public CCinematicEvent
{
	public:

						CCinematicEventSwitchBack()	{}
						CCinematicEventSwitchBack(char *pName);
						~CCinematicEventSwitchBack();	// 0x100bd770

		virtual char*	GetName()	{return "CCinematicEventSwitchBack";}	// 0x100bd710
		virtual void	Start();				// 0x100bd780
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventSwitchBack)
REGISTER_COMMAND(CCinematicEventSwitchBack, "switch_back")
REGISTER_EVENT(CCinematicEventSwitchBack)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchBack::CCinematicEventSwitchBack   [0x100bd720]
// ----------------------------------------------------------------------- //
CCinematicEventSwitchBack::CCinematicEventSwitchBack(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchBack::~CCinematicEventSwitchBack   [0x100bd770]
// ----------------------------------------------------------------------- //
CCinematicEventSwitchBack::~CCinematicEventSwitchBack()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchBack::Start   [0x100bd780]
// ----------------------------------------------------------------------- //
void CCinematicEventSwitchBack::Start()
{
	CSwitch *pSwitch = CSwitch::Find(m_Name);
	if(!pSwitch)
	{
		PrintAll("%s Could not find switch with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pSwitch->TurnOff();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventSwitchBack   [0x100bd7c0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventSwitchBack(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"switch_back\"", pContext);
		return 0;
	}

	return new CCinematicEventSwitchBack(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchBack::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventSwitchBack::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchBack::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventSwitchBack::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventSwitchReset : public CCinematicEvent
{
	public:

						CCinematicEventSwitchReset()	{}
						CCinematicEventSwitchReset(char *pName);
						~CCinematicEventSwitchReset();	// 0x100bd9d0

		virtual char*	GetName()	{return "CCinematicEventSwitchReset";}	// 0x100bd970
		virtual void	Start();				// 0x100bd9e0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventSwitchReset)
REGISTER_COMMAND(CCinematicEventSwitchReset, "switch_reset")
REGISTER_EVENT(CCinematicEventSwitchReset)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchReset::CCinematicEventSwitchReset   [0x100bd980]
// ----------------------------------------------------------------------- //
CCinematicEventSwitchReset::CCinematicEventSwitchReset(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchReset::~CCinematicEventSwitchReset   [0x100bd9d0]
// ----------------------------------------------------------------------- //
CCinematicEventSwitchReset::~CCinematicEventSwitchReset()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchReset::Start   [0x100bd9e0]
// ----------------------------------------------------------------------- //
void CCinematicEventSwitchReset::Start()
{
	CSwitch *pSwitch = CSwitch::Find(m_Name);
	if(!pSwitch)
	{
		PrintAll("%s Could not find switch with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pSwitch->SetOff();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventSwitchReset   [0x100bda20]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventSwitchReset(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"switch_reset\"", pContext);
		return 0;
	}

	return new CCinematicEventSwitchReset(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchReset::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventSwitchReset::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSwitchReset::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventSwitchReset::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}
