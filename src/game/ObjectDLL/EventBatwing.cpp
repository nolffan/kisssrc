// EventBatwing.cpp -- the event that removes a swarm of bats.
//
// object.lto 0x100b2470 to 0x100b26d0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "LeveleffectBatwing.h"
#include "Print.h"


class CCinematicEventBatwingOff : public CCinematicEvent
{
	public:

						CCinematicEventBatwingOff()	{}
						CCinematicEventBatwingOff(char *pName);
						~CCinematicEventBatwingOff();	// 0x100b25f0

		virtual char*	GetName()	{return "CCinematicEventBatwingOff";}	// 0x100b2590
		virtual void	Start();				// 0x100b2600
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100ba180

		FixedString<32>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventBatwingOff)
REGISTER_COMMAND(CCinematicEventBatwingOff, "batwing_off")
REGISTER_EVENT(CCinematicEventBatwingOff)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventBatwingOff::CCinematicEventBatwingOff   [0x100b25a0]
// ----------------------------------------------------------------------- //
CCinematicEventBatwingOff::CCinematicEventBatwingOff(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventBatwingOff::~CCinematicEventBatwingOff   [0x100b25f0]
// ----------------------------------------------------------------------- //
CCinematicEventBatwingOff::~CCinematicEventBatwingOff()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventBatwingOff::Start   [0x100b2600]
// ----------------------------------------------------------------------- //
void CCinematicEventBatwingOff::Start()
{
	CLeveleffectBatwing *pSwarm = CLeveleffectBatwing::Find(m_Name);
	if(!pSwarm)
	{
		PrintAll("%s Could not find batwing swarm with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pSwarm->KillAll();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventBatwingOff   [0x100b2640]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventBatwingOff(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"batwing_off\"", pContext);
		return 0;
	}

	return new CCinematicEventBatwingOff(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventBatwingOff::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventBatwingOff::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventBatwingOff::Load   [0x100ba180]
// ----------------------------------------------------------------------- //
void CCinematicEventBatwingOff::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}
