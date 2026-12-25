// MusicMgr.h -- the songs that are in memory, and the one that plays.
//
// cshell.dll 0x200d8610 to 0x200da000. The names are ours. A song is a folder of
// "music/". Its files are those of DirectMusic: styles, chord maps, templates and segments.

#ifndef __MUSICMGR_H__
#define __MUSICMGR_H__

#include "ClientGlobals.h"
#include "Timer.h"

#define MAX_SONGS			6
#define MAX_SONG_NAME		0x80
#define NUM_INTENSITIES		20

struct SongFiles;

// Who loaded a song: bits. UnloadSongs unloads the songs of one of them.
#define SONG_LEVEL			0x01
#define SONG_MENU			0x02		// not sure

// The size is 0x1c.
class Song
{
	public:

		void			Stop();							// 0x200d8be0

		SongFiles		*m_pFiles;				// +0x00: it starts with the name
		int				m_nNumber;				// +0x04
		int				m_nSegment;				// +0x08: the segment that plays, or -1
		int				m_Unknown0c;
		int				m_nFlags;				// +0x10: SONG_
		int				m_Unknown14;
		int				m_Unknown18;
};

// What SaveState keeps. The size is 0x94.
struct MusicState
{
	char			m_Name[MAX_SONG_NAME];
	int				m_nNumber;				// +0x80
	Song			*m_pPlaying;			// +0x84
	Song			*m_pReady;				// +0x88
	int				m_nIntensity;			// +0x8c
	bool			m_bGroove;				// +0x90
};

// The size is 0x504.
class MusicMgr
{
	public:

						MusicMgr();							// 0x200d8ed0
		void			Init();								// 0x200d8f30
		void			Term();								// 0x200d9040
		int				CreateSong(char *pName);			// 0x200d9050: -1 for an error
		void			FreeSong(Song *pSong);				// 0x200d93c0
		void			DeleteSong(int nSong);				// 0x200d93f0
		void			DeleteSongs();						// 0x200d94b0
		int				FindSong(char *pName);				// 0x200d94d0: or -1
		Song*			GetSong(int nSong);					// 0x200d9510
		Song*			GetSong(char *pName);				// 0x200d9530
		int				LoadSong(char *pName, int nFlags);	// 0x200d9550
		void			UnloadSong(char *pName);			// 0x200d9660
		void			UnloadSongs(int nFlags);			// 0x200d96f0
		bool			StartSong(Song *pSong);				// 0x200d9730
		bool			PlayNow(int nSong);					// 0x200d9830
		bool			PlayNow(char *pName);				// 0x200d9880
		bool			PlayReady();						// 0x200d98b0
		void			SetReady(Song *pSong);				// 0x200d98c0
		void			SetReady(int nSong);				// 0x200d9930
		void			Play(char *pName);					// 0x200d9960: it plays when the intensity changes
		void			Stop();								// 0x200d9980
		void			SetVolume(char nIntensity);			// 0x200d99a0: the intensity, 0 to 19. 0 = silence
		void			SetTransition(int nTransition);		// 0x200d9a30
		void			SetLoop(char nGroove);				// 0x200d9a50: the groove level
		char			GetGroove();						// 0x200d9a70
		void			SetMasterVolume(int nVolume);		// 0x200d9a90
		int				GetMasterVolume();					// 0x200d9ab0
		void			Pause();							// 0x200d9ad0
		void			Resume();							// 0x200d9b00
		void			SaveState(MusicState *pState);		// 0x200d9b50
		bool			RestoreState(MusicState *pState);	// 0x200d9bd0
		void			SetPlayingSong(Song *pSong);		// 0x200d9c60
		void			SetReadySong(Song *pSong);			// 0x200d9cb0
		void			Reset();							// 0x200d9d00
		void			ReadLevelMusic();					// 0x200d9d20
		void			FadeOut(float fTime);				// 0x200d9d60
		void			Save(HMESSAGEWRITE hWrite);			// 0x200d9d90
		void			Load(HMESSAGEREAD hRead);			// 0x200d9ed0

		Song			*m_pSongs[MAX_SONGS];	// +0x000
		Song			*m_pPlaying;			// +0x018
		Song			*m_pReady;				// +0x01c
		int				m_nIntensity;			// +0x020
		int				m_nOldIntensity;		// +0x024
		DDWORD			m_Unknown28;
		int				m_nNextNumber;			// +0x02c

		// The state for the next Init. It is in use after the first Init.
		bool			m_bKeep;				// +0x030
		int				m_nKeepIntensity;		// +0x034
		char			m_PlayingName[MAX_SONG_NAME];	// +0x038
		char			m_ReadyName[MAX_SONG_NAME];		// +0x0b8
		char			m_Names[MAX_SONGS][MAX_SONG_NAME];	// +0x138
		int				m_nNameFlags[MAX_SONGS];	// +0x438

		bool			m_bFading;				// +0x450
		char			m_Unknown451[0x87];
		Song			*m_pNextReady;			// +0x4d8: after the fade
		int				m_Unknown4dc;
		int				m_nNextIntensity;		// +0x4e0
		int				m_Unknown4e4;
		Timer			m_FadeTimer;			// +0x4e8
		int				m_nOldVolume;			// +0x4fc
		int				m_Unknown500;
};

#endif  // __MUSICMGR_H__
