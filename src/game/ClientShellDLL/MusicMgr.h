// MusicMgr.h -- the songs that are in memory, and the one that plays.
//
// cshell.dll 0x200d8610 to 0x200d9fc0. The names are ours. A song is a folder of
// "music/". Its files are those of DirectMusic: styles, chord maps, templates and segments.

#ifndef __MUSICMGR_H__
#define __MUSICMGR_H__

#include "ClientGlobals.h"
#include "MusicPlayer.h"
#include "Timer.h"

#define MAX_SONGS			6
#define MAX_SONG_NAME		0x80
#define NUM_INTENSITIES		20

#define NUM_CHORDMAPS		8
#define NUM_TEMPLATES		8
#define NUM_SEGMENTS		8
#define NUM_MOTIFS			8
#define NUM_BANDS			8

// Who loaded a song: bits. UnloadSongs unloads the songs of one of them.
#define SONG_LEVEL			0x01
#define SONG_MENU			0x02		// not sure

// A segment to load, and its number in the list. The size is 0x28.
struct SongSegment
{
	char			m_Name[0x20];
	int				m_nType;				// +0x20: MusicSegmentType
	int				m_nSegment;				// +0x24
};

// The files of a song. Each table has one more item, with an empty name, for the end. The size is 0xa74.
struct SongFiles
{
					SongFiles();			// 0x200d8dc0

	char			m_Name[MAX_SONG_NAME];
	SongFile		m_Styles[NUM_INTENSITIES + 1];		// +0x080: .sty, one for each intensity
	SongFile		m_DLS[2];							// +0x374: .dls
	SongBand		m_Bands[NUM_BANDS + 1];				// +0x3bc: of the styles
	SongFile		m_Motifs[NUM_MOTIFS + 1];			// +0x524: of the styles
	SongFile		m_ChordMaps[NUM_CHORDMAPS + 1];		// +0x668: .cdm
	SongFile		m_Templates[NUM_TEMPLATES + 1];		// +0x7ac: .tpl
	SongSegment		m_Segments[NUM_SEGMENTS + 1];		// +0x8f0: .sgm
	int				m_nStyles;				// +0xa58
	int				m_nDLS;					// +0xa5c
	int				m_nBands;				// +0xa60
	int				m_nMotifs;				// +0xa64
	int				m_nChordMaps;			// +0xa68
	int				m_nTemplates;			// +0xa6c
	int				m_nSegments;			// +0xa70
};

// The size is 0x1c.
class Song
{
	public:

						Song();								// 0x200d8610
						Song(SongFiles *pFiles);			// 0x200d8630
						~Song();							// 0x200d8650
		bool			IsReady();							// 0x200d8660: DirectMusic works

		int				LoadSegment(char *pName);			// 0x200d8670
		int				LoadTemplate(char *pName);			// 0x200d86a0
		int				LoadStyle(char *pName);				// 0x200d86d0
		bool			Load();								// 0x200d8700
		void			Unload();							// 0x200d88d0
		int				Compose(int nStyle, int nTemplate, int nChordMap);	// 0x200d8a70
		int				Compose(int nStyle, int nChordMap);	// 0x200d8b00
		bool			SetSegment(int nSegment);			// 0x200d8b60
		bool			Play();								// 0x200d8b90
		bool			Play(int nSegment);					// 0x200d8bb0
		bool			Stop();								// 0x200d8be0
		int				PlayTransition(int nSegment, int nChordMap);	// 0x200d8c20
		bool			PlayMotif(int nMotif);				// 0x200d8c70
		bool			ConnectDLS(int nDLS);				// 0x200d8cb0
		bool			DownloadBand(int nBand);			// 0x200d8d00
		bool			UnloadBand(int nBand);				// 0x200d8d40
		void			SetGroove(char nLevel);				// 0x200d8d80
		void			SetRepeats(int nSegment, int nRepeats);	// 0x200d8da0

		SongFiles		*m_pFiles;				// +0x00: it starts with the name
		int				m_nNumber;				// +0x04
		int				m_nSegment;				// +0x08: the segment that plays, or -1
		int				m_nTransition;			// +0x0c: not sure. Always -1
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
	char			m_nBoundary;			// +0x90: as MusicPlayer::SetBoundary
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
		void			SetGroove(char nLevel);				// 0x200d9a30
		void			SetBoundary(char nBoundary);		// 0x200d9a50: when a song starts, as MusicPlayer::SetBoundary
		char			GetBoundary();						// 0x200d9a70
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
		void			FadeOut(float fTime);				// 0x200d9d60: empty
		void			ClearCache();						// 0x200d9d70
		void			Unknown9d80(int p1);				// 0x200d9d80: empty
		void			Save(HMESSAGEWRITE hWrite);			// 0x200d9d90
		void			Load(HMESSAGEREAD hRead);			// 0x200d9ed0

		Song			*m_pSongs[MAX_SONGS];	// +0x000
		Song			*m_pPlaying;			// +0x018
		Song			*m_pReady;				// +0x01c
		int				m_nIntensity;			// +0x020
		int				m_nOldIntensity;		// +0x024
		bool			m_Unknown28;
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

// The console variable music_test keeps the music of the game in the menus.
inline bool IsMenuMusicOn()
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar("music_test");
	return !hVar || g_pCommonLT->GetVarValueFloat(hVar) == 0.0f;
}

#endif  // __MUSICMGR_H__
