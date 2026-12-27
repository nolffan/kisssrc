// EventHellspore.cpp -- the events of the spores of hell.
//
// object.lto 0x100b5e00 to 0x100b62e0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "Hellspore.h"
#include "Print.h"


class CCinematicEventHellsporeOn : public CCinematicEvent
{
	public:

						CCinematicEventHellsporeOn();
						~CCinematicEventHellsporeOn();	// 0x100b5f40

		virtual char*	GetName()	{return "CCinematicEventHellsporeOn";}	// 0x100b5ef0
		virtual void	Start();				// 0x100b5f50
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventHellsporeOn)
REGISTER_COMMAND(CCinematicEventHellsporeOn, "hellspore_on")
REGISTER_EVENT(CCinematicEventHellsporeOn)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventHellsporeOn::CCinematicEventHellsporeOn   [0x100b5f00]
// ----------------------------------------------------------------------- //
CCinematicEventHellsporeOn::CCinematicEventHellsporeOn()
{

}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventHellsporeOn::~CCinematicEventHellsporeOn   [0x100b5f40]
// ----------------------------------------------------------------------- //
CCinematicEventHellsporeOn::~CCinematicEventHellsporeOn()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventHellsporeOn::Start   [0x100b5f50]
// ----------------------------------------------------------------------- //
void CCinematicEventHellsporeOn::Start()
{
	CHellspore *pSpore = CHellspore::Find(m_Name);
	if(!pSpore)
	{
		PrintAll("%s Could not find hellspore with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pSpore->Start();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventHellsporeOn   [0x100b5f90]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventHellsporeOn(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"hellspore_on\"", pContext);
		return 0;
	}

	CCinematicEventHellsporeOn *pEvent = new CCinematicEventHellsporeOn;
	pEvent->m_Name.Set(ppArgs[0]);
	return pEvent;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventHellsporeOn::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventHellsporeOn::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventHellsporeOn::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventHellsporeOn::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventHellsporeOff : public CCinematicEvent
{
	public:

						CCinematicEventHellsporeOff();
						~CCinematicEventHellsporeOff();	// 0x100b61b0

		virtual char*	GetName()	{return "CCinematicEventHellsporeOff";}	// 0x100b6160
		virtual void	Start();				// 0x100b61c0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventHellsporeOff)
REGISTER_COMMAND(CCinematicEventHellsporeOff, "hellspore_off")
REGISTER_EVENT(CCinematicEventHellsporeOff)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventHellsporeOff::CCinematicEventHellsporeOff   [0x100b6170]
// ----------------------------------------------------------------------- //
CCinematicEventHellsporeOff::CCinematicEventHellsporeOff()
{

}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventHellsporeOff::~CCinematicEventHellsporeOff   [0x100b61b0]
// ----------------------------------------------------------------------- //
CCinematicEventHellsporeOff::~CCinematicEventHellsporeOff()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventHellsporeOff::Start   [0x100b61c0]
// ----------------------------------------------------------------------- //
void CCinematicEventHellsporeOff::Start()
{
	CHellspore *pSpore = CHellspore::Find(m_Name);
	if(!pSpore)
	{
		PrintAll("%s Could not find hellspore with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pSpore->Stop();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventHellsporeOff   [0x100b6200]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventHellsporeOff(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"hellspore_off\"", pContext);
		return 0;
	}

	CCinematicEventHellsporeOff *pEvent = new CCinematicEventHellsporeOff;
	pEvent->m_Name.Set(ppArgs[0]);
	return pEvent;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventHellsporeOff::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventHellsporeOff::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventHellsporeOff::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventHellsporeOff::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}
