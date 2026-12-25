// MusicPlayer.h -- the objects of DirectMusic: the performance, the port, and lists of what is in memory.
//
// cshell.dll 0x200ce1b0 to 0x200d1970. The names are ours. Everything has a
// number, which is its index in a list. -1 is "none". The retail code has no
// optimization: ClientShellDLL.dsp compiles MusicPlayer.cpp with /Od.

#ifndef __MUSICPLAYER_H__
#define __MUSICPLAYER_H__

#include <windows.h>
#include <string.h>
#include <objbase.h>
#include <dmusici.h>
#include "ClientGlobals.h"

#define MAX_MUSIC_PATH		0x104
#define MAX_MUSIC_ITEMS		10000

// A list of pointers with a fixed size. The index of an item does not change. The size is 0x0c.
template<class T>
class MusicItemList
{
	public:

		MusicItemList()
		{
			m_nMax = 0;
			m_nCount = 0;
			m_pItems = 0;
		}

		~MusicItemList()
		{
			DeleteAll();
			if(m_pItems)
			{
				delete m_pItems;
				m_pItems = 0;
			}
		}

		void		Init(int nMax)
		{
			if(nMax < 1)
				nMax = 1;
			if(nMax > MAX_MUSIC_ITEMS)
				nMax = MAX_MUSIC_ITEMS;
			m_nMax = nMax;
			if(m_pItems)
			{
				delete m_pItems;
				m_pItems = 0;
			}
			m_pItems = new T*[m_nMax];
			memset(m_pItems, 0, m_nMax * sizeof(T*));
			m_nCount = 0;
		}

		int			GetCount()			{return m_nCount;}

		// FALSE if the list is full.
		char		Add(T *pItem)
		{
			if(m_nCount >= m_nMax)
				return FALSE;
			for(int i=0; i < m_nMax; i++)
			{
				if(m_pItems[i] == 0)
				{
					m_pItems[i] = pItem;
					break;
				}
			}
			m_nCount++;
			return TRUE;
		}

		void		Remove(int nItem)
		{
			if(nItem < 0 || nItem >= m_nMax)
				return;
			if(m_pItems[nItem])
			{
				delete m_pItems[nItem];
				m_pItems[nItem] = 0;
			}
			m_pItems[nItem] = 0;
			m_nCount--;
		}

		T*			Get(int nItem)
		{
			if(nItem < 0 || nItem >= m_nMax)
				return 0;
			return m_pItems[nItem];
		}

		int			Find(T *pItem)
		{
			for(int i=0; i < m_nMax; i++)
			{
				if(pItem == m_pItems[i])
					return i;
			}
			return -1;
		}

		// RETAIL BUG: it looks only at the first m_nCount items, but the
		// list can have empty items between the others.
		void		DeleteAll()
		{
			for(int i=0; i < m_nCount; i++)
			{
				if(m_pItems[i])
				{
					delete m_pItems[i];
					m_pItems[i] = 0;
				}
			}
			m_nCount = 0;
		}

		int			m_nMax;				// +0x00
		int			m_nCount;			// +0x04
		T			**m_pItems;			// +0x08
};

enum MusicSegmentType
{
	MUSIC_SEGMENT,
	MUSIC_MIDI,
	MUSIC_MOTIF,
	MUSIC_TEMPLATE,
	MUSIC_BAND,
	MUSIC_COMPOSE,
	MUSIC_TRANSITION
};

// The size is 0x20.
struct MusicSegment
{
					MusicSegment()		{m_pSegment = 0;}		// 0x200cefc6

	IDirectMusicSegment		*m_pSegment;	// +0x00
	int						m_nType;		// +0x04: MusicSegmentType
	MUSIC_TIME				m_mtPause;		// +0x08: the time of the pause
	REFERENCE_TIME			m_rtPause;		// +0x10
	int						m_Unknown18[2];
};

struct MusicStyle
{
					MusicStyle()		{m_pStyle = 0;}			// 0x200cf3f4

	IDirectMusicStyle		*m_pStyle;
};

struct MusicChordMap
{
					MusicChordMap()		{m_pChordMap = 0;}		// 0x200cf724

	IDirectMusicChordMap	*m_pChordMap;
};

struct MusicDLS
{
					MusicDLS()			{m_pCollection = 0;}	// 0x200cf9f8

	IDirectMusicCollection	*m_pCollection;
};

struct MusicBand
{
					MusicBand()			{m_pBand = 0;}			// 0x200cfd5d

	IDirectMusicBand		*m_pBand;
};

// A band to load, and its number in the list. The size is 0x28.
struct SongBand
{
	char			m_Name[0x20];
	int				m_Unknown20;
	int				m_nBand;				// +0x24
};

// A file to load, and its number in the list. The size is 0x24.
struct SongFile
{
	char			m_Name[0x20];
	int				m_nItem;				// +0x20
};

// The size is 0x480.
class MusicPlayer
{
	public:

						MusicPlayer();						// 0x200ce1ef
						~MusicPlayer();						// 0x200ce2b0
		void			Init();								// 0x200ce33a
		void			Term();								// 0x200ce469
		bool			CreatePerformance();				// 0x200ce646
		bool			CreatePort();						// 0x200ce869: a port with DLS
		bool			CreateLoader();						// 0x200ceb4a
		bool			SetSong(char *pName);				// 0x200cebac: the folder of the files
		void			ReportError(bool bTerm);			// 0x200cecd1: m_hResult

		int				AddSegment(int nType);				// 0x200cefdd
		void			FreeSegment(int nSegment, bool bUnload);	// 0x200cf145
		IDirectMusicSegment*	GetSegment(int nSegment);	// 0x200cf272
		int				LoadSegment(char *pName, int nType);	// 0x200cf2af
		int				AddStyle();							// 0x200cf40b
		void			FreeStyle(int nStyle);				// 0x200cf4e9
		IDirectMusicStyle*		GetStyle(int nStyle);		// 0x200cf562
		int				LoadStyle(char *pName);				// 0x200cf59f
		int				AddChordMap();						// 0x200cf73b
		void			FreeChordMap(int nChordMap);		// 0x200cf819
		IDirectMusicChordMap*	GetChordMap(int nChordMap);	// 0x200cf892
		int				LoadChordMap(char *pName);			// 0x200cf8cf
		int				AddDLS();							// 0x200cfa0f
		void			FreeDLS(int nDLS);					// 0x200cfaed
		IDirectMusicCollection*	GetDLS(int nDLS);			// 0x200cfb6a
		int				LoadDLS(char *pName);				// 0x200cfba7
		bool			ConnectDLS(int nSegment, int nDLS);	// 0x200cfcdc
		int				AddBand();							// 0x200cfd74
		void			FreeBand(int nBand);				// 0x200cfe52
		IDirectMusicBand*		GetBand(int nBand);			// 0x200cff01
		int				LoadBands(int nStyle, SongBand *pBands);	// 0x200cff3e: gives the number of bands
		int				LoadBands(MusicStyle *pStyle, SongBand *pBands);	// 0x200cff86
		bool			DownloadBand(int nBand);			// 0x200d0093
		bool			UnloadBand(int nBand);				// 0x200d00d3
		int				LoadMotifs(int nStyle, SongFile *pMotifs);			// 0x200d0113
		int				LoadMotifs(MusicStyle *pStyle, SongFile *pMotifs);	// 0x200d015b

		int				ComposeFromTemplate(int nStyle, int nTemplate, int nChordMap);	// 0x200d023d
		int				Compose(int nStyle, int nChordMap);	// 0x200d032c
		void			Play(int nSegment);					// 0x200d0451
		void			Stop(int nSegment);					// 0x200d04d0: it stops all
		int				ComposeTransition(int nFrom, MUSIC_TIME mtTime, int nTo, int nChordMap);	// 0x200d0512
		int				PlayTransition(int nSegment, int nChordMap);	// 0x200d05e3
		void			PlayMotif(int nSegment);			// 0x200d069b
		void			SetGroove(char nLevel);				// 0x200d06e8
		void			SetVolume(int nVolume);				// 0x200d0733: 0 to 100
		int				GetVolume();						// 0x200d07aa
		void			SetRepeats(int nSegment, int nRepeats);	// 0x200d07be
		void			Pause(int nSegment);				// 0x200d07f4
		void			Resume(int nSegment);				// 0x200d084a
		void			SetBoundary(char nBoundary);		// 0x200d08aa: when a segment starts. 0 default, 1 beat, 2 measure
		char			GetBoundary();						// 0x200d08fe
		void			ClearCache();						// 0x200d094b
		void			SetStandardMIDI(int nSegment);		// 0x200d097f
		void			ToChar(WCHAR *pText);				// 0x200d09be: into m_Text
		void			ToWide(char *pText);				// 0x200d09ee: into m_WideText

		bool			m_bInit;				// +0x000
		char			m_nGroove;				// +0x001
		char			m_Text[MAX_MUSIC_PATH];			// +0x002
		WCHAR			m_WideText[MAX_MUSIC_PATH];		// +0x106
		char			m_Path[MAX_MUSIC_PATH];			// +0x30e: "music\\<song>\\"
		HRESULT			m_hResult;				// +0x414
		char			*m_pError;				// +0x418: the name of m_hResult
		IDirectMusic			*m_pDirectMusic;	// +0x41c
		IDirectMusicPerformance	*m_pPerformance;	// +0x420
		IDirectMusicComposer	*m_pComposer;		// +0x424
		IDirectMusicPort		*m_pPort;			// +0x428
		IDirectMusicLoader		*m_pLoader;			// +0x42c
		MusicItemList<MusicStyle>		m_Styles;		// +0x430
		MusicItemList<MusicDLS>			m_DLS;			// +0x43c
		MusicItemList<MusicSegment>		m_Segments;		// +0x448
		MusicItemList<MusicBand>		m_Bands;		// +0x454
		MusicItemList<MusicChordMap>	m_ChordMaps;	// +0x460
		int				m_Unknown46c;
		int				m_nPlaying;				// +0x470: the last segment that started
		int				m_nVolume;				// +0x474
		long			m_lMasterVolume;		// +0x478: from before a change
		DDWORD			m_dwBoundary;			// +0x47c: DMUS_SEGF_
};

extern MusicPlayer	g_MusicPlayer;		// 0x201c8e00

#endif  // __MUSICPLAYER_H__
