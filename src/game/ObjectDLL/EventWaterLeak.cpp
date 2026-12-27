// EventWaterLeak.cpp -- the events of a CWaterLeak and of a CLeak.
//
// object.lto 0x100c0820 to 0x100c0da0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "Leak.h"
#include "Print.h"
#include "WaterLeak.h"


class CCinematicEventWaterLeakOn : public CCinematicEvent
{
	public:

						CCinematicEventWaterLeakOn()	{}
						CCinematicEventWaterLeakOn(char *pName);
						~CCinematicEventWaterLeakOn();	// 0x100c09f0

		virtual char*	GetName()	{return "CCinematicEventWaterLeakOn";}	// 0x100c0940
		virtual void	Start();				// 0x100c0a00
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventWaterLeakOn)
REGISTER_COMMAND(CCinematicEventWaterLeakOn, "water_leak_on")
REGISTER_EVENT(CCinematicEventWaterLeakOn)
static ScriptCommand s_CommandCCinematicEventWaterLeakOn2("leak_on", ParseCCinematicEventWaterLeakOn);


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterLeakOn::CCinematicEventWaterLeakOn   [0x100c09a0]
// ----------------------------------------------------------------------- //
CCinematicEventWaterLeakOn::CCinematicEventWaterLeakOn(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterLeakOn::~CCinematicEventWaterLeakOn   [0x100c09f0]
// ----------------------------------------------------------------------- //
CCinematicEventWaterLeakOn::~CCinematicEventWaterLeakOn()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterLeakOn::Start   [0x100c0a00]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterLeakOn::Start()
{
	CWaterLeak *pWaterLeak = CWaterLeak::Find(m_Name);
	if(pWaterLeak)
	{
		pWaterLeak->Start();
		return;
	}

	CLeak *pLeak = CLeak::Find(m_Name);
	if(pLeak)
	{
		pLeak->Start();
		return;
	}
	PrintAll("%s Could not find leak with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventWaterLeakOn   [0x100c0a50]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventWaterLeakOn(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"water_leak_on\" or \"leak_on\"", pContext);
		return 0;
	}

	return new CCinematicEventWaterLeakOn(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterLeakOn::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterLeakOn::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterLeakOn::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterLeakOn::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventWaterLeakOff : public CCinematicEvent
{
	public:

						CCinematicEventWaterLeakOff()	{}
						CCinematicEventWaterLeakOff(char *pName);
						~CCinematicEventWaterLeakOff();	// 0x100c0cb0

		virtual char*	GetName()	{return "CCinematicEventWaterLeakOff";}	// 0x100c0c00
		virtual void	Start();				// 0x100c0cc0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventWaterLeakOff)
REGISTER_COMMAND(CCinematicEventWaterLeakOff, "water_leak_off")
REGISTER_EVENT(CCinematicEventWaterLeakOff)
static ScriptCommand s_CommandCCinematicEventWaterLeakOff2("leak_off", ParseCCinematicEventWaterLeakOff);


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterLeakOff::CCinematicEventWaterLeakOff   [0x100c0c60]
// ----------------------------------------------------------------------- //
CCinematicEventWaterLeakOff::CCinematicEventWaterLeakOff(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterLeakOff::~CCinematicEventWaterLeakOff   [0x100c0cb0]
// ----------------------------------------------------------------------- //
CCinematicEventWaterLeakOff::~CCinematicEventWaterLeakOff()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterLeakOff::Start   [0x100c0cc0]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterLeakOff::Start()
{
	CWaterLeak *pWaterLeak = CWaterLeak::Find(m_Name);
	if(pWaterLeak)
	{
		pWaterLeak->Stop();
		return;
	}

	CLeak *pLeak = CLeak::Find(m_Name);
	if(pLeak)
	{
		pLeak->Stop();
		return;
	}
	PrintAll("%s Could not find leak with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventWaterLeakOff   [0x100c0d10]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventWaterLeakOff(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"water_leak_off\" or \"leak_off\"", pContext);
		return 0;
	}

	return new CCinematicEventWaterLeakOff(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterLeakOff::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterLeakOff::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterLeakOff::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterLeakOff::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}
