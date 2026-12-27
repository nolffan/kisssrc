// EventSound.cpp -- the event that plays a sound at an object.
//
// object.lto 0x100bc0c0 to 0x100bc5c0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CharMgr.h"
#include "CinematicEvent.h"
#include "ObjectGroup.h"
#include "Print.h"
#include "Sound.h"

// The values of m_nType.
enum
{
	SOUND_3D,
	SOUND_AMBIENT,
	SOUND_LOCAL
};


class CCinematicEventSound : public CCinematicEvent
{
	public:

						CCinematicEventSound()	{}
						CCinematicEventSound(char *pGroup, char *pSound, int nType);
						~CCinematicEventSound();	// 0x100bc290

		virtual char*	GetName()	{return "CCinematicEventSound";}	// 0x100bc1f0
		virtual void	Start();				// 0x100bc2a0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bc4c0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100bc510

		FixedString<32>		m_Group;		// +0x108: a group of objects, or "player"
		FixedString<256>		m_Sound;		// +0x128
		int		m_nType;		// +0x228
};

DECLARE_EVENT(CCinematicEventSound)
REGISTER_COMMAND(CCinematicEventSound, "sound")
REGISTER_EVENT(CCinematicEventSound)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSound::CCinematicEventSound   [0x100bc200]
// ----------------------------------------------------------------------- //
CCinematicEventSound::CCinematicEventSound(char *pGroup, char *pSound, int nType)
{
	m_Group.Set(pGroup);
	m_Sound.Set(pSound);
	m_nType = nType;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSound::~CCinematicEventSound   [0x100bc290]
// ----------------------------------------------------------------------- //
CCinematicEventSound::~CCinematicEventSound()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSound::Start   [0x100bc2a0]
// ----------------------------------------------------------------------- //
void CCinematicEventSound::Start()
{
	DVector vPos;
	if(stricmp(m_Group, "player") == 0)
		GetPlayerPos(&vPos);
	else
	{
		ObjectGroup *pGroup = g_pObjectGroupMgr->FindGroup(m_Group);
		HOBJECT hObject = pGroup ? pGroup->GetFirst() : 0;
		if(!hObject)
		{
			PrintAll("%s Cant find object with group name \"%s\"", m_Context.m_Text, m_Group.m_Text);
			return;
		}
		g_pServerDE->GetObjectPos(hObject, &vPos);
	}

	SoundInfo sound;
	if(m_nType == SOUND_AMBIENT)
		sound.PlayAmbient(m_Sound, &vPos, 2, 1, 0);
	else if(m_nType == SOUND_LOCAL)
		sound.PlayLocal(m_Sound, 2, 0);
	else
		sound.Play3D(m_Sound, &vPos, 2, 1, 0);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventSound   [0x100bc3e0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventSound(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2 && nArgs != 3)
	{
		PrintAll("%s Wrong number of arguments to command \"sound\"", pContext);
		return 0;
	}

	int nType = SOUND_3D;
	if(nArgs == 3)
	{
		if(stricmp(ppArgs[2], "ambient") == 0)
			nType = SOUND_AMBIENT;
		else if(stricmp(ppArgs[2], "local") == 0)
			nType = SOUND_LOCAL;
		else
		{
			PrintAll("%s Invalid 3rd argument given. Only valid values are \"ambient\" and \"local\"", pContext);
			return 0;
		}
	}

	return new CCinematicEventSound(ppArgs[0], ppArgs[1], nType);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSound::Save   [0x100bc4c0]
// ----------------------------------------------------------------------- //
void CCinematicEventSound::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Group);
	g_pServerDE->WriteToMessageString(hWrite, m_Sound);
	g_pServerDE->WriteToMessageByte(hWrite, m_nType);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventSound::Load   [0x100bc510]
// ----------------------------------------------------------------------- //
void CCinematicEventSound::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Group.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_Sound.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_nType = g_pServerDE->ReadFromMessageByte(hRead);
}
