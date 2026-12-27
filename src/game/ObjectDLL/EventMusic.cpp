// EventMusic.cpp -- the event that controls the music.
//
// object.lto 0x100ba920 to 0x100bb1e0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include <stdlib.h>
#include "CinematicEvent.h"
#include "IndexFile.h"
#include "Print.h"
#include "MsgIds.h"


class eventMusic_t : public CCinematicEvent
{
	public:

						eventMusic_t();
						~eventMusic_t();	// 0x100baa80

		virtual char*	GetName()	{return "eventMusic_t";}	// 0x100baa10
		virtual void	Start();				// 0x100baa90
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bb090
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100bb120

		char		m_Song[128];		// +0x108
		bool		m_bPlay;		// +0x188
		char		m_nIntensity;		// +0x189: -1: no change
		char		m_nGroove;		// +0x18a
		char		m_nTransition;		// +0x18b
		bool		m_bFadeOut;		// +0x18c
};

CCinematicEvent* ParseeventMusic_t(char *pContext, int nArgs, char **ppArgs);	// WorldProperties uses it
static CCinematicEvent* CreateeventMusic_t();
REGISTER_COMMAND(eventMusic_t, "music")
REGISTER_EVENT(eventMusic_t)


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventMusic_t::eventMusic_t   [0x100baa20]
// ----------------------------------------------------------------------- //
eventMusic_t::eventMusic_t()
{
	m_nIntensity = -1;
	m_nGroove = -1;
	m_nTransition = -1;
	m_Song[0] = 0;
	m_bPlay = false;
	m_bFadeOut = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventMusic_t::~eventMusic_t   [0x100baa80]
// ----------------------------------------------------------------------- //
eventMusic_t::~eventMusic_t()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventMusic_t::Start   [0x100baa90]
// ----------------------------------------------------------------------- //
void eventMusic_t::Start()
{
	if(m_nGroove != -1)
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_MUSIC_GROOVE);
		g_pServerDE->WriteToMessageByte(hWrite, m_nGroove);
		g_pServerDE->EndMessage(hWrite);
	}
	if(m_nTransition != -1)
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_MUSIC_TRANSITION);
		g_pServerDE->WriteToMessageByte(hWrite, m_nTransition);
		g_pServerDE->EndMessage(hWrite);
	}

	if(m_bPlay)
	{
		char nSong = g_pMusicIndices->FindFile(m_Song);
		if(nSong >= 0)
		{
			DBYTE nMsg = MID_MUSIC_PLAY + (m_nIntensity != -1);
			HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, nMsg);
			g_pServerDE->WriteToMessageByte(hWrite, nSong);
			g_pServerDE->EndMessage(hWrite);
		}
		else
		{
			DBYTE nMsg = MID_MUSIC_PLAY_STRING + (m_nIntensity != -1);
			HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, nMsg);
			g_pServerDE->WriteToMessageString(hWrite, m_Song);
			g_pServerDE->EndMessage(hWrite);
		}
	}
	else if(m_Song[0])
	{
		char nSong = g_pMusicIndices->FindFile(m_Song);
		if(nSong >= 0)
		{
			HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_MUSIC_READY);
			g_pServerDE->WriteToMessageByte(hWrite, nSong);
			g_pServerDE->EndMessage(hWrite);
		}
		else
		{
			HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_MUSIC_READY_STRING);
			g_pServerDE->WriteToMessageString(hWrite, m_Song);
			g_pServerDE->EndMessage(hWrite);
		}
	}

	if(m_nIntensity != -1)
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_MUSIC_INTENSITY);
		g_pServerDE->WriteToMessageByte(hWrite, m_nIntensity);
		g_pServerDE->EndMessage(hWrite);
	}
	if(m_bFadeOut)
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_MUSIC_FADEOUT);
		g_pServerDE->EndMessage(hWrite);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseeventMusic_t   [0x100bad50]
// ----------------------------------------------------------------------- //
CCinematicEvent* ParseeventMusic_t(char *pContext, int nArgs, char **ppArgs)
{
	bool bSong = false;
	eventMusic_t *pEvent = new eventMusic_t;

	for(int i=0; i < nArgs; )
	{
		if(stricmp(ppArgs[i], "play") == 0)
		{
			i++;
			strcpy(pEvent->m_Song, ppArgs[i]);
			i++;
			pEvent->m_bPlay = true;
			bSong = true;
		}
		else if(stricmp(ppArgs[i], "intensity") == 0)
		{
			i++;
			pEvent->m_nIntensity = atoi(ppArgs[i]);
			i++;
		}
		else if(stricmp(ppArgs[i], "groove") == 0)
		{
			i++;
			pEvent->m_nGroove = atoi(ppArgs[i]);
			i++;
		}
		else if(stricmp(ppArgs[i], "transition") == 0)
		{
			i++;
			if(stricmp(ppArgs[i], "instant") == 0)
				pEvent->m_nTransition = 0;
			else if(stricmp(ppArgs[i], "beat") == 0)
				pEvent->m_nTransition = 1;
			else if(stricmp(ppArgs[i], "measure") == 0)
				pEvent->m_nTransition = 2;
			else
				pEvent->m_nTransition = atoi(ppArgs[i]);
			if(pEvent->m_nTransition > 2)
				pEvent->m_nTransition = 0;
			i++;
		}
		else if(stricmp(ppArgs[i], "fadeout") == 0)
		{
			pEvent->m_bFadeOut = true;
			i++;
		}
		else if(stricmp(ppArgs[i], "rem") == 0)
			return pEvent;
		else
		{
			if(i == 0)
			{
				strcpy(pEvent->m_Song, ppArgs[0]);
				bSong = true;
			}
			i++;
		}

		if(bSong)
		{
			// The clients load the song now.
			char nSong = g_pMusicIndices->FindFile(pEvent->m_Song);
			if(nSong >= 0)
			{
				HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_MUSIC_LOAD);
				g_pServerDE->WriteToMessageByte(hWrite, nSong);
				g_pServerDE->EndMessage(hWrite);
			}
			else
			{
				HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_MUSIC_LOAD_STRING);
				g_pServerDE->WriteToMessageString(hWrite, pEvent->m_Song);
				g_pServerDE->EndMessage(hWrite);
			}
			bSong = false;
		}
	}

	return pEvent;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventMusic_t::Save   [0x100bb090]
// ----------------------------------------------------------------------- //
void eventMusic_t::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Song);
	g_pServerDE->WriteToMessageByte(hWrite, m_bPlay);
	g_pServerDE->WriteToMessageByte(hWrite, m_nIntensity);
	g_pServerDE->WriteToMessageByte(hWrite, m_nGroove);
	g_pServerDE->WriteToMessageByte(hWrite, m_nTransition);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFadeOut);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	eventMusic_t::Load   [0x100bb120]
// ----------------------------------------------------------------------- //
void eventMusic_t::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Song, g_pServerDE->ReadFromMessageString(hRead));
	m_bPlay = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
	m_nIntensity = g_pServerDE->ReadFromMessageByte(hRead);
	m_nGroove = g_pServerDE->ReadFromMessageByte(hRead);
	m_nTransition = g_pServerDE->ReadFromMessageByte(hRead);
	m_bFadeOut = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
}
