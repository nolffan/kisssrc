// EventLightning.cpp -- the events of the lightning.
//
// object.lto 0x100b7b90 to 0x100b8070. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "LevelEffectLightning.h"
#include "Print.h"


class CCinematicEventLightningOn : public CCinematicEvent
{
	public:

						CCinematicEventLightningOn();
						~CCinematicEventLightningOn();	// 0x100b7cd0

		virtual char*	GetName()	{return "CCinematicEventLightningOn";}	// 0x100b7c80
		virtual void	Start();				// 0x100b7ce0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventLightningOn)
REGISTER_COMMAND(CCinematicEventLightningOn, "lightning_on")
REGISTER_EVENT(CCinematicEventLightningOn)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLightningOn::CCinematicEventLightningOn   [0x100b7c90]
// ----------------------------------------------------------------------- //
CCinematicEventLightningOn::CCinematicEventLightningOn()
{

}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLightningOn::~CCinematicEventLightningOn   [0x100b7cd0]
// ----------------------------------------------------------------------- //
CCinematicEventLightningOn::~CCinematicEventLightningOn()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLightningOn::Start   [0x100b7ce0]
// ----------------------------------------------------------------------- //
void CCinematicEventLightningOn::Start()
{
	CLevelEffectLightning *pLightning = CLevelEffectLightning::Find(m_Name);
	if(!pLightning)
	{
		PrintAll("%s Could not find lightning with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pLightning->Start();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventLightningOn   [0x100b7d20]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventLightningOn(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"lightning_on\"", pContext);
		return 0;
	}

	CCinematicEventLightningOn *pEvent = new CCinematicEventLightningOn;
	pEvent->m_Name.Set(ppArgs[0]);
	return pEvent;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLightningOn::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventLightningOn::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLightningOn::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventLightningOn::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventLightningOff : public CCinematicEvent
{
	public:

						CCinematicEventLightningOff();
						~CCinematicEventLightningOff();	// 0x100b7f40

		virtual char*	GetName()	{return "CCinematicEventLightningOff";}	// 0x100b7ef0
		virtual void	Start();				// 0x100b7f50
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventLightningOff)
REGISTER_COMMAND(CCinematicEventLightningOff, "lightning_off")
REGISTER_EVENT(CCinematicEventLightningOff)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLightningOff::CCinematicEventLightningOff   [0x100b7f00]
// ----------------------------------------------------------------------- //
CCinematicEventLightningOff::CCinematicEventLightningOff()
{

}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLightningOff::~CCinematicEventLightningOff   [0x100b7f40]
// ----------------------------------------------------------------------- //
CCinematicEventLightningOff::~CCinematicEventLightningOff()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLightningOff::Start   [0x100b7f50]
// ----------------------------------------------------------------------- //
void CCinematicEventLightningOff::Start()
{
	CLevelEffectLightning *pLightning = CLevelEffectLightning::Find(m_Name);
	if(!pLightning)
	{
		PrintAll("%s Could not find lightning with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pLightning->Stop();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventLightningOff   [0x100b7f90]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventLightningOff(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"lightning_off\"", pContext);
		return 0;
	}

	CCinematicEventLightningOff *pEvent = new CCinematicEventLightningOff;
	pEvent->m_Name.Set(ppArgs[0]);
	return pEvent;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLightningOff::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventLightningOff::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventLightningOff::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventLightningOff::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}
