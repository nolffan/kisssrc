// EventStreamSound.cpp -- the events of the sounds that the game plays from the disk.
//
// object.lto 0x100bca80 to 0x100bd360. The names of the events and of the commands are in the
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

#define STREAM_FLAGS	(PLAYSOUND_GETHANDLE | PLAYSOUND_TIME | PLAYSOUND_FILESTREAM)

// The same as CopyPathName, for a group.
inline void CopyPath32(char *pDest, char *pSrc)
{
	unsigned int i, j;
	for(i=0, j=0; i < 31 && pSrc[i]; i++, j++)
	{
		if(pSrc[i] == '\\')
		{
			pDest[j] = '/';
			if(pSrc[i+1] == '\\')
				i++;
		}
		else
			pDest[j] = pSrc[i];
	}

	if(i < 31)
		pDest[j] = 0;
	else
		pDest[31] = 0;
}


class CCinematicEventStreamSound : public CCinematicEvent
{
	public:

						CCinematicEventStreamSound()	{}
						CCinematicEventStreamSound(char *pGroup, char *pSound, int nType);
						~CCinematicEventStreamSound();	// 0x100bce80

		virtual char*	GetName()	{return "CCinematicEventStreamSound";}	// 0x100bcbe0
		virtual void	Start();				// 0x100bce90
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd0f0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100bd140

		char		m_Group[32];		// +0x108: a group of objects, or "player"
		char		m_Sound[127];		// +0x128
		int		m_nType;		// +0x1a8
};


class CCinematicEventStopStream : public CCinematicEvent
{
	public:

						CCinematicEventStopStream()	{}
						CCinematicEventStopStream(char *pSound);

		virtual char*	GetName()	{return "CCinematicEventStopStream";}	// 0x100bcca0
		virtual void	Start();				// 0x100bd240
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100c1be0

		char		m_Sound[127];		// +0x108
};

DECLARE_EVENT(CCinematicEventStreamSound)
DECLARE_EVENT(CCinematicEventStopStream)
REGISTER_COMMAND(CCinematicEventStreamSound, "streamsound")
REGISTER_COMMAND(CCinematicEventStopStream, "stopstream")
REGISTER_EVENT(CCinematicEventStreamSound)
REGISTER_EVENT(CCinematicEventStopStream)


#define MAX_STREAMS		4

// The sounds that the streamsound event started. The size is 0x210.
class StreamList
{
	public:

				StreamList()		{Clear();}		// 0x100bccc0

		void	Clear()
		{
			memset(m_hSounds, 0, sizeof(m_hSounds));
			m_nSounds = 0;
			for(int i=0; i < MAX_STREAMS; i++)
				m_Names[i][0] = 0;
		}

		void	Add(char *pName, HSOUNDDE hSound)
		{
			if(m_nSounds >= MAX_STREAMS || !pName)
				return;

			for(int i=0; i < MAX_STREAMS; i++)
			{
				if(!m_hSounds[i])
					break;
			}
			strncpy(m_Names[i], pName, PATHNAME_LEN-1);
			m_Names[i][PATHNAME_LEN-1] = 0;
			m_hSounds[i] = hSound;
			m_nSounds++;
		}

		void	Remove(HSOUNDDE hSound)
		{
			for(int i=0; i < MAX_STREAMS; i++)
			{
				if(m_hSounds[i] == hSound)
				{
					m_hSounds[i] = 0;
					m_nSounds--;
					break;
				}
			}
		}

		void	RemoveDone();					// 0x100bcd30

		bool	Stop(char *pName)
		{
			if(!pName)
				return false;

			for(int i=0; i < MAX_STREAMS; i++)
			{
				if(m_hSounds[i] && stricmp(m_Names[i], pName) == 0)
				{
					g_pServerDE->KillSound(m_hSounds[i]);
					m_hSounds[i] = 0;
					m_nSounds--;
					return true;
				}
			}
			return false;
		}

		char		m_Names[MAX_STREAMS][PATHNAME_LEN];		// +0x000
		HSOUNDDE	m_hSounds[MAX_STREAMS];					// +0x1fc
		int			m_nSounds;								// +0x20c
};

static StreamList	s_Streams;			// 0x10159a78


// ----------------------------------------------------------------------- //
//	ROUTINE:	ClearStreams   [0x100bccf0]
//	PURPOSE:	The level changes.
// ----------------------------------------------------------------------- //
void ClearStreams()
{
	s_Streams.Clear();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	UpdateStreams   [0x100bcd20]
// ----------------------------------------------------------------------- //
void UpdateStreams()
{
	s_Streams.RemoveDone();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	StreamList::RemoveDone   [0x100bcd30]
// ----------------------------------------------------------------------- //
void StreamList::RemoveDone()
{
	for(int i=0; i < MAX_STREAMS; i++)
	{
		if(m_hSounds[i])
		{
			DBOOL bDone;
			g_pServerDE->IsSoundDone(m_hSounds[i], &bDone);
			if(bDone == DTRUE)
				Remove(m_hSounds[i]);
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStreamSound::CCinematicEventStreamSound   [0x100bcdb0]
// ----------------------------------------------------------------------- //
CCinematicEventStreamSound::CCinematicEventStreamSound(char *pGroup, char *pSound, int nType)
{
	CopyPath32(m_Group, pGroup);
	CopyPathName(m_Sound, pSound);
	m_nType = nType;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStreamSound::~CCinematicEventStreamSound   [0x100bce80]
// ----------------------------------------------------------------------- //
CCinematicEventStreamSound::~CCinematicEventStreamSound()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStreamSound::Start   [0x100bce90]
// ----------------------------------------------------------------------- //
void CCinematicEventStreamSound::Start()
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
			PrintAll("%s Cant find object with group name \"%s\"", m_Context.m_Text, m_Group);
			return;
		}
		g_pServerDE->GetObjectPos(hObject, &vPos);
	}

	char *pSound = m_Sound;
	SoundInfo sound;
	HSOUNDDE hSound;
	if(m_nType == SOUND_AMBIENT)
		hSound = sound.PlayAmbient(pSound, &vPos, 2, 1, STREAM_FLAGS);
	else if(m_nType == SOUND_LOCAL)
		hSound = sound.PlayLocal(pSound, 2, STREAM_FLAGS);
	else
		hSound = sound.Play3D(pSound, &vPos, 2, 1, STREAM_FLAGS);

	if(hSound)
		s_Streams.Add(pSound, hSound);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventStreamSound   [0x100bd010]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventStreamSound(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2 && nArgs != 3)
	{
		PrintAll("%s Wrong number of arguments to command \"streamsound\"", pContext);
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

	return new CCinematicEventStreamSound(ppArgs[0], ppArgs[1], nType);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStreamSound::Save   [0x100bd0f0]
// ----------------------------------------------------------------------- //
void CCinematicEventStreamSound::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Group);
	g_pServerDE->WriteToMessageString(hWrite, m_Sound);
	g_pServerDE->WriteToMessageByte(hWrite, m_nType);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStreamSound::Load   [0x100bd140]
// ----------------------------------------------------------------------- //
void CCinematicEventStreamSound::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Group, g_pServerDE->ReadFromMessageString(hRead));
	strcpy(m_Sound, g_pServerDE->ReadFromMessageString(hRead));
	m_nType = g_pServerDE->ReadFromMessageByte(hRead);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStopStream::CCinematicEventStopStream   [0x100bd1d0]
// ----------------------------------------------------------------------- //
CCinematicEventStopStream::CCinematicEventStopStream(char *pSound)
{
	CopyPathName(m_Sound, pSound);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStopStream::Start   [0x100bd240]
// ----------------------------------------------------------------------- //
void CCinematicEventStopStream::Start()
{
	if(!s_Streams.Stop(m_Sound))
		PrintAll("Could not stop streaming sound %s.", m_Sound);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventStopStream   [0x100bd2d0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventStopStream(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Wrong number of arguments to command \"stopstream\"", pContext);
		return 0;
	}

	return new CCinematicEventStopStream(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStopStream::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventStopStream::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Sound);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventStopStream::Load   [0x100c1be0]
// ----------------------------------------------------------------------- //
void CCinematicEventStopStream::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Sound, g_pServerDE->ReadFromMessageString(hRead));
}


void RemoveDoneStreams()		// 0x100bcd20
{
	s_Streams.RemoveDone();
}
