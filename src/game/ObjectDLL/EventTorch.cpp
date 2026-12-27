// EventTorch.cpp -- the events of a CTorch.
//
// object.lto 0x100bdab0 to 0x100bdf90. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "Print.h"
#include "Torch.h"


class CCinematicEventTorchOn : public CCinematicEvent
{
	public:

						CCinematicEventTorchOn();
						~CCinematicEventTorchOn();	// 0x100bdbf0

		virtual char*	GetName()	{return "CCinematicEventTorchOn";}	// 0x100bdba0
		virtual void	Start();				// 0x100bdc00
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventTorchOn)
REGISTER_COMMAND(CCinematicEventTorchOn, "torch_on")
REGISTER_EVENT(CCinematicEventTorchOn)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTorchOn::CCinematicEventTorchOn   [0x100bdbb0]
// ----------------------------------------------------------------------- //
CCinematicEventTorchOn::CCinematicEventTorchOn()
{

}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTorchOn::~CCinematicEventTorchOn   [0x100bdbf0]
// ----------------------------------------------------------------------- //
CCinematicEventTorchOn::~CCinematicEventTorchOn()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTorchOn::Start   [0x100bdc00]
// ----------------------------------------------------------------------- //
void CCinematicEventTorchOn::Start()
{
	CTorch *pTorch = CTorch::Find(m_Name);
	if(!pTorch)
	{
		PrintAll("%s Could not find torch with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pTorch->Start();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventTorchOn   [0x100bdc40]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventTorchOn(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"torch_on\"", pContext);
		return 0;
	}

	CCinematicEventTorchOn *pEvent = new CCinematicEventTorchOn;
	pEvent->m_Name.Set(ppArgs[0]);
	return pEvent;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTorchOn::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventTorchOn::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTorchOn::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventTorchOn::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventTorchOff : public CCinematicEvent
{
	public:

						CCinematicEventTorchOff();
						~CCinematicEventTorchOff();	// 0x100bde60

		virtual char*	GetName()	{return "CCinematicEventTorchOff";}	// 0x100bde10
		virtual void	Start();				// 0x100bde70
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventTorchOff)
REGISTER_COMMAND(CCinematicEventTorchOff, "torch_off")
REGISTER_EVENT(CCinematicEventTorchOff)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTorchOff::CCinematicEventTorchOff   [0x100bde20]
// ----------------------------------------------------------------------- //
CCinematicEventTorchOff::CCinematicEventTorchOff()
{

}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTorchOff::~CCinematicEventTorchOff   [0x100bde60]
// ----------------------------------------------------------------------- //
CCinematicEventTorchOff::~CCinematicEventTorchOff()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTorchOff::Start   [0x100bde70]
// ----------------------------------------------------------------------- //
void CCinematicEventTorchOff::Start()
{
	CTorch *pTorch = CTorch::Find(m_Name);
	if(!pTorch)
	{
		PrintAll("%s Could not find torch with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pTorch->Stop();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventTorchOff   [0x100bdeb0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventTorchOff(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"torch_off\"", pContext);
		return 0;
	}

	CCinematicEventTorchOff *pEvent = new CCinematicEventTorchOff;
	pEvent->m_Name.Set(ppArgs[0]);
	return pEvent;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTorchOff::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventTorchOff::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTorchOff::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventTorchOff::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}
