// EventAmbientSound.cpp -- the events of a CSoundAmbient.
//
// object.lto 0x100bc5c0 to 0x100bca80. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "Print.h"
#include "SoundAmbient.h"


class CCinematicEventAmbientSoundOn : public CCinematicEvent
{
	public:

						CCinematicEventAmbientSoundOn()	{}
						CCinematicEventAmbientSoundOn(char *pName);
						~CCinematicEventAmbientSoundOn();	// 0x100bc740

		virtual char*	GetName()	{return "CCinematicEventAmbientSoundOn";}	// 0x100bc6e0
		virtual void	Start();				// 0x100bc750
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventAmbientSoundOn)
REGISTER_COMMAND(CCinematicEventAmbientSoundOn, "sound_ambient_on")
REGISTER_EVENT(CCinematicEventAmbientSoundOn)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventAmbientSoundOn::CCinematicEventAmbientSoundOn   [0x100bc6f0]
// ----------------------------------------------------------------------- //
CCinematicEventAmbientSoundOn::CCinematicEventAmbientSoundOn(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventAmbientSoundOn::~CCinematicEventAmbientSoundOn   [0x100bc740]
// ----------------------------------------------------------------------- //
CCinematicEventAmbientSoundOn::~CCinematicEventAmbientSoundOn()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventAmbientSoundOn::Start   [0x100bc750]
// ----------------------------------------------------------------------- //
void CCinematicEventAmbientSoundOn::Start()
{
	CSoundAmbient *pSound = CSoundAmbient::Find(m_Name);
	if(!pSound)
	{
		PrintAll("%s Could not find ambient sound entity with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pSound->Start();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventAmbientSoundOn   [0x100bc790]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventAmbientSoundOn(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"sound_ambient_on\"", pContext);
		return 0;
	}

	return new CCinematicEventAmbientSoundOn(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventAmbientSoundOn::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventAmbientSoundOn::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventAmbientSoundOn::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventAmbientSoundOn::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventAmbientSoundOff : public CCinematicEvent
{
	public:

						CCinematicEventAmbientSoundOff()	{}
						CCinematicEventAmbientSoundOff(char *pName);
						~CCinematicEventAmbientSoundOff();	// 0x100bc9a0

		virtual char*	GetName()	{return "CCinematicEventAmbientSoundOff";}	// 0x100bc940
		virtual void	Start();				// 0x100bc9b0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventAmbientSoundOff)
REGISTER_COMMAND(CCinematicEventAmbientSoundOff, "sound_ambient_off")
REGISTER_EVENT(CCinematicEventAmbientSoundOff)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventAmbientSoundOff::CCinematicEventAmbientSoundOff   [0x100bc950]
// ----------------------------------------------------------------------- //
CCinematicEventAmbientSoundOff::CCinematicEventAmbientSoundOff(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventAmbientSoundOff::~CCinematicEventAmbientSoundOff   [0x100bc9a0]
// ----------------------------------------------------------------------- //
CCinematicEventAmbientSoundOff::~CCinematicEventAmbientSoundOff()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventAmbientSoundOff::Start   [0x100bc9b0]
// ----------------------------------------------------------------------- //
void CCinematicEventAmbientSoundOff::Start()
{
	CSoundAmbient *pSound = CSoundAmbient::Find(m_Name);
	if(!pSound)
	{
		PrintAll("%s Could not find ambient sound entity with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pSound->Stop();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventAmbientSoundOff   [0x100bc9f0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventAmbientSoundOff(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"sound_ambient_on\"", pContext);
		return 0;
	}

	return new CCinematicEventAmbientSoundOff(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventAmbientSoundOff::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventAmbientSoundOff::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventAmbientSoundOff::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventAmbientSoundOff::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}
