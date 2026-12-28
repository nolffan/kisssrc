// MusicMgr.cpp -- the songs that are in memory, and the one that plays.
//
// cshell.dll 0x200d8610 to 0x200d9fc0. The names are ours.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MusicMgr.h"
#include "ClientShell.h"
#include "ClientUtil.h"
#include "Settings.h"
#include "ShellParts.h"

MusicState*		GetGameMusic();			// 0x2002c150: of MenuMgr.cpp


// The text functions of the music have no effect in this version. 0x20041790.
void DebugPrintf(char *pFormat, ...)
{
}


// ----------------------------------------------------------------------- //
//	Song
// ----------------------------------------------------------------------- //

Song::Song()
{
	m_pFiles = 0;
	m_nSegment = -1;
	m_nTransition = -1;
}


Song::Song(SongFiles *pFiles)
{
	m_pFiles = pFiles;
	m_nSegment = -1;
	m_nTransition = -1;
}


Song::~Song()
{
}


bool Song::IsReady()
{
	return g_MusicPlayer.m_bInit;
}


int Song::LoadSegment(char *pName)
{
	if(!IsReady())
		return -1;
	return g_MusicPlayer.LoadSegment(pName, MUSIC_SEGMENT);
}


int Song::LoadTemplate(char *pName)
{
	if(!IsReady())
		return -1;
	return g_MusicPlayer.LoadSegment(pName, MUSIC_TEMPLATE);
}


int Song::LoadStyle(char *pName)
{
	if(!IsReady())
		return -1;
	return g_MusicPlayer.LoadStyle(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	Song::Load   [0x200d8700]
//
//	NOTE:		RETAIL BUG: each style puts its bands and motifs in the same
//				items, thus a second style loses the numbers of the first.
// ----------------------------------------------------------------------- //

bool Song::Load()
{
	if(!IsReady())
		return false;

	DebugPrintf("====== Loading Music %s", m_pFiles->m_Name);
	g_MusicPlayer.SetSong(m_pFiles->m_Name);

	SongFile *pFile = m_pFiles->m_Styles;
	m_pFiles->m_nStyles = 0;
	m_pFiles->m_nBands = 0;
	m_pFiles->m_nMotifs = 0;
	for(int i=0; i < NUM_INTENSITIES; i++, pFile++)
	{
		if(pFile->m_Name[0])
		{
			pFile->m_nItem = g_MusicPlayer.LoadStyle(pFile->m_Name);
			m_pFiles->m_nBands += g_MusicPlayer.LoadBands(pFile->m_nItem, m_pFiles->m_Bands);
			m_pFiles->m_nMotifs += g_MusicPlayer.LoadMotifs(pFile->m_nItem, m_pFiles->m_Motifs);
			m_pFiles->m_nStyles++;
		}
	}

	pFile = m_pFiles->m_DLS;
	m_pFiles->m_nDLS = 0;
	while(pFile->m_Name[0])
	{
		pFile->m_nItem = g_MusicPlayer.LoadDLS(pFile->m_Name);
		pFile++;
		m_pFiles->m_nDLS++;
	}

	pFile = m_pFiles->m_ChordMaps;
	m_pFiles->m_nChordMaps = 0;
	while(pFile->m_Name[0])
	{
		pFile->m_nItem = g_MusicPlayer.LoadChordMap(pFile->m_Name);
		pFile++;
		m_pFiles->m_nChordMaps++;
	}

	pFile = m_pFiles->m_Templates;
	m_pFiles->m_nTemplates = 0;
	while(pFile->m_Name[0])
	{
		pFile->m_nItem = g_MusicPlayer.LoadSegment(pFile->m_Name, MUSIC_TEMPLATE);
		pFile++;
		m_pFiles->m_nTemplates++;
	}

	SongSegment *pSegment = m_pFiles->m_Segments;
	m_pFiles->m_nSegments = 0;
	while(pSegment->m_Name[0])
	{
		pSegment->m_nSegment = g_MusicPlayer.LoadSegment(pSegment->m_Name, pSegment->m_nType);
		switch(pSegment->m_nType)
		{
			case MUSIC_MIDI:
				g_MusicPlayer.SetStandardMIDI(pSegment->m_nSegment);
				break;
		}
		pSegment++;
		m_pFiles->m_nSegments++;
	}
	return true;
}


void Song::Unload()
{
	int i;

	DebugPrintf("====== Unloading Music %s", m_pFiles->m_Name);
	for(i=0; i < NUM_INTENSITIES; i++)
	{
		if(m_pFiles->m_Styles[i].m_nItem != -1)
		{
			g_MusicPlayer.FreeStyle(m_pFiles->m_Styles[i].m_nItem);
			m_pFiles->m_Styles[i].m_nItem = -1;
		}
	}
	for(i=0; i < m_pFiles->m_nDLS; i++)
	{
		if(m_pFiles->m_DLS[i].m_nItem != -1)
		{
			g_MusicPlayer.FreeDLS(m_pFiles->m_DLS[i].m_nItem);
			m_pFiles->m_DLS[i].m_nItem = -1;
		}
	}
	for(i=0; i < m_pFiles->m_nChordMaps; i++)
	{
		if(m_pFiles->m_ChordMaps[i].m_nItem != -1)
		{
			g_MusicPlayer.FreeChordMap(m_pFiles->m_ChordMaps[i].m_nItem);
			m_pFiles->m_ChordMaps[i].m_nItem = -1;
		}
	}
	for(i=0; i < m_pFiles->m_nBands; i++)
	{
		if(m_pFiles->m_Bands[i].m_nBand != -1)
		{
			g_MusicPlayer.FreeBand(m_pFiles->m_Bands[i].m_nBand);
			m_pFiles->m_Bands[i].m_nBand = -1;
		}
	}
	for(i=0; i < m_pFiles->m_nSegments; i++)
	{
		if(m_pFiles->m_Segments[i].m_nSegment != -1)
		{
			g_MusicPlayer.FreeSegment(m_pFiles->m_Segments[i].m_nSegment, true);
			m_pFiles->m_Segments[i].m_nSegment = -1;
		}
	}
	for(i=0; i < m_pFiles->m_nTemplates; i++)
	{
		if(m_pFiles->m_Templates[i].m_nItem != -1)
		{
			g_MusicPlayer.FreeSegment(m_pFiles->m_Templates[i].m_nItem, true);
			m_pFiles->m_Templates[i].m_nItem = -1;
		}
	}
	if(m_nSegment != -1)
	{
		g_MusicPlayer.FreeSegment(m_nSegment, true);
		m_nSegment = -1;
	}
}


int Song::Compose(int nStyle, int nTemplate, int nChordMap)
{
	if(IsReady() && nStyle >= 0 && m_pFiles->m_Styles[nStyle].m_nItem != -1 &&
		nTemplate < m_pFiles->m_nTemplates && nTemplate >= 0 && nChordMap >= 0)
	{
		int nItem = m_pFiles->m_Templates[nTemplate].m_nItem;
		int nMap = nChordMap != -1 && nChordMap < m_pFiles->m_nChordMaps ? m_pFiles->m_ChordMaps[nChordMap].m_nItem : -1;
		return g_MusicPlayer.ComposeFromTemplate(m_pFiles->m_Styles[nStyle].m_nItem, nItem, nMap);
	}
	return 0;
}


int Song::Compose(int nStyle, int nChordMap)
{
	if(IsReady() && nStyle >= 0 && m_pFiles->m_Styles[nStyle].m_nItem != -1 &&
		nChordMap < m_pFiles->m_nChordMaps && nChordMap >= 0)
		return g_MusicPlayer.Compose(m_pFiles->m_Styles[nStyle].m_nItem, m_pFiles->m_ChordMaps[nChordMap].m_nItem);
	return 0;
}


bool Song::SetSegment(int nSegment)
{
	if(nSegment < m_pFiles->m_nSegments && nSegment >= 0)
	{
		m_nSegment = m_pFiles->m_Segments[nSegment].m_nSegment;
		return true;
	}
	return false;
}


bool Song::Play()
{
	if(!IsReady())
		return false;
	g_MusicPlayer.Play(m_nSegment);
	return true;
}


bool Song::Play(int nSegment)
{
	if(!IsReady())
		return false;
	g_MusicPlayer.Play(nSegment);
	m_nSegment = nSegment;
	return true;
}


bool Song::Stop()
{
	if(!IsReady())
		return false;
	if(m_nSegment != -1)
		g_MusicPlayer.Stop(m_nSegment);
	if(m_nTransition != -1)
		g_MusicPlayer.Stop(m_nTransition);
	return true;
}


int Song::PlayTransition(int nSegment, int nChordMap)
{
	if(IsReady() && nSegment != -1 && nChordMap < m_pFiles->m_nChordMaps && nChordMap >= 0)
		return g_MusicPlayer.PlayTransition(nSegment, m_pFiles->m_ChordMaps[nChordMap].m_nItem);
	return 0;
}


bool Song::PlayMotif(int nMotif)
{
	if(IsReady() && nMotif < m_pFiles->m_nMotifs && nMotif >= 0)
	{
		g_MusicPlayer.PlayMotif(m_pFiles->m_Motifs[nMotif].m_nItem);
		return true;
	}
	return false;
}


bool Song::ConnectDLS(int nDLS)
{
	if(IsReady() && nDLS < m_pFiles->m_nDLS && nDLS >= 0)
		return g_MusicPlayer.ConnectDLS(m_nSegment, m_pFiles->m_DLS[nDLS].m_nItem);
	return false;
}


bool Song::DownloadBand(int nBand)
{
	if(IsReady() && nBand < m_pFiles->m_nBands && nBand >= 0)
		return g_MusicPlayer.DownloadBand(m_pFiles->m_Bands[nBand].m_nBand);
	return false;
}


bool Song::UnloadBand(int nBand)
{
	if(IsReady() && nBand < m_pFiles->m_nBands && nBand >= 0)
		return g_MusicPlayer.UnloadBand(m_pFiles->m_Bands[nBand].m_nBand);
	return false;
}


void Song::SetGroove(char nLevel)
{
	if(IsReady())
		g_MusicPlayer.SetGroove(nLevel);
}


void Song::SetRepeats(int nSegment, int nRepeats)
{
	if(IsReady())
		g_MusicPlayer.SetRepeats(nSegment, nRepeats);
}


SongFiles::SongFiles()
{
	int i;

	memset(m_Styles, 0, sizeof(m_Styles));
	memset(m_DLS, 0, sizeof(m_DLS));
	memset(m_Bands, 0, sizeof(m_Bands));
	memset(m_Motifs, 0, sizeof(m_Motifs));
	memset(m_ChordMaps, 0, sizeof(m_ChordMaps));
	memset(m_Templates, 0, sizeof(m_Templates));
	memset(m_Segments, 0, sizeof(m_Segments));

	for(i=0; i < NUM_INTENSITIES; i++)
		m_Styles[i].m_nItem = -1;
	for(i=0; i < 1; i++)
		m_DLS[i].m_nItem = -1;
	for(i=0; i < NUM_BANDS; i++)
	{
		m_Bands[i].m_nBand = -1;
		m_Bands[i].m_Unknown20 = -1;
	}
	for(i=0; i < NUM_MOTIFS; i++)
		m_Motifs[i].m_nItem = -1;
	for(i=0; i < NUM_CHORDMAPS; i++)
		m_ChordMaps[i].m_nItem = -1;
	for(i=0; i < NUM_TEMPLATES; i++)
		m_Templates[i].m_nItem = -1;
	for(i=0; i < NUM_SEGMENTS; i++)
		m_Segments[i].m_nSegment = -1;

	strcpy(m_Bands[0].m_Name, "sEaRcH");
}


// ----------------------------------------------------------------------- //
//	MusicMgr
// ----------------------------------------------------------------------- //

MusicMgr::MusicMgr()
{
	m_pPlaying = 0;
	m_pReady = 0;
	m_nIntensity = 0;
	m_nNextNumber = 0;
	m_bKeep = false;
	m_nKeepIntensity = 0;
	m_PlayingName[0] = 0;
	m_ReadyName[0] = 0;
	for(int i=0; i < MAX_SONGS; i++)
		m_Names[i][0] = 0;
	m_nOldVolume = 0;
	g_pCommonLT->SetConVar2("music_test", "0", 0);
}


void MusicMgr::Init()
{
	if(!g_MusicPlayer.m_bInit)
	{
		m_bFading = false;
		m_pPlaying = 0;
		m_pReady = 0;
		memset(m_pSongs, 0, sizeof(m_pSongs));

		if(g_pSettings->m_Group1110[7].IsOn())
			return;

		g_MusicPlayer.Init();
		m_nIntensity = 0;
		m_nOldIntensity = 0;
		SetMasterVolume((int)g_pSettings->m_Group1110[8].m_fValue);

		if(m_bKeep)
		{
			for(int i=0; i < MAX_SONGS; i++)
			{
				if(m_Names[i][0])
					LoadSong(m_Names[i], m_nNameFlags[i]);
			}
			if(m_ReadyName[0])
				Play(m_ReadyName);
			if(m_PlayingName[0])
				SetVolume(m_nKeepIntensity);
		}
		m_bKeep = true;
	}
}


void MusicMgr::Term()
{
	DeleteSongs();
	g_MusicPlayer.Term();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	MusicMgr::CreateSong   [0x200d9050]
//	PURPOSE:	Finds the files of a song. The number at the end of the name
//				of a file, 1 and more, is its place in the table.
//
//	NOTE:		RETAIL BUG: it does not free the list of files.
// ----------------------------------------------------------------------- //

int MusicMgr::CreateSong(char *pName)
{
	if(!pName || !pName[0] || !g_MusicPlayer.m_bInit)
		return -1;

	int nSong;
	for(nSong=0; nSong < MAX_SONGS; nSong++)
	{
		if(!m_pSongs[nSong])
			break;
	}
	if(nSong == MAX_SONGS)
		return -1;

	Song *pSong = new Song;
	if(!pSong)
		return -1;

	SongFiles *pFiles = new SongFiles;
	pSong->m_pFiles = pFiles;
	if(!pFiles)
	{
		FreeSong(pSong);
		return -1;
	}

	bool bStyle = false;
	bool bChordMap = false;
	char name[0x80];				// first the folder, then the name of each file
	strcpy(pFiles->m_Name, pName);
	sprintf(name, "music/%s/", pName);

	FileEntry *pFile = g_pClientDE->GetFileList(name);
#ifdef KISSSRC_MODERN
	FileEntry *pFileList = pFile;
#endif
	while(pFile)
	{
		char ext[8];
		_splitpath(pFile->m_pFullFilename, 0, 0, name, ext);

		int nItem = -1;
		char *pDigits = name + strlen(name) - 1;
		while(*pDigits)
		{
			if(*pDigits < '0' || *pDigits > '9')
				break;
			pDigits--;
		}
		pDigits++;
		if(*pDigits)
			nItem = atoi(pDigits) - 1;

		char nOld = *pDigits;
		*pDigits = 0;
		if(nItem < 0)
			nItem = 0;

		if(stricmp(ext, ".sty") == 0)
		{
			if(nItem < NUM_INTENSITIES)
			{
				*pDigits = nOld;
				sprintf(pSong->m_pFiles->m_Styles[nItem].m_Name, "%s%s", name, ext);
				bStyle = true;
			}
		}
		else if(stricmp(ext, ".cdm") == 0)
		{
			if(nItem < NUM_CHORDMAPS)
			{
				*pDigits = nOld;
				sprintf(pSong->m_pFiles->m_ChordMaps[nItem].m_Name, "%s%s", name, ext);
				bChordMap = true;
			}
		}
		else if(stricmp(ext, ".tpl") == 0)
		{
			if(nItem < NUM_TEMPLATES)
			{
				*pDigits = nOld;
				sprintf(pSong->m_pFiles->m_Templates[nItem].m_Name, "%s%s", name, ext);
			}
		}
		else if(stricmp(ext, ".sgm") == 0)
		{
			if(nItem < NUM_SEGMENTS)
			{
				*pDigits = nOld;
				sprintf(pSong->m_pFiles->m_Segments[nItem].m_Name, "%s%s", name, ext);
			}
		}
		else if(stricmp(ext, ".dls") == 0)
		{
			if(nItem < 1)
			{
				*pDigits = nOld;
				sprintf(pSong->m_pFiles->m_DLS[nItem].m_Name, "%s%s", name, ext);
			}
		}
		pFile = pFile->m_pNext;
	}

#ifdef KISSSRC_MODERN
	if(pFileList)
		g_pClientDE->FreeFileList(pFileList);

#endif
	if(!bChordMap || !bStyle)
	{
		FreeSong(pSong);
		return -1;
	}

	pSong->m_nNumber = -1;
	pSong->m_nFlags = 0;
	pSong->m_Unknown14 = 0;
	pSong->m_Unknown18 = 0;
	pSong->m_pFiles->m_nStyles = 0;
	pSong->m_pFiles->m_nBands = 0;
	pSong->m_pFiles->m_nMotifs = 0;
	pSong->m_pFiles->m_nDLS = 0;
	pSong->m_pFiles->m_nChordMaps = 0;
	pSong->m_pFiles->m_nTemplates = 0;
	pSong->m_pFiles->m_nSegments = 0;
	m_pSongs[nSong] = pSong;
	return nSong;
}


void MusicMgr::FreeSong(Song *pSong)
{
	if(pSong)
	{
		if(pSong->m_pFiles)
			delete pSong->m_pFiles;
		delete pSong;
	}
}


void MusicMgr::DeleteSong(int nSong)
{
	if(nSong < 0 || nSong >= MAX_SONGS || !m_pSongs[nSong])
		return;

	if(m_pPlaying == m_pSongs[nSong])
		Stop();
	if(m_pReady == m_pSongs[nSong])
		SetReadySong(0);

	if(m_pSongs[nSong])
	{
		m_pSongs[nSong]->Unload();
		DebugPrintf("destroyMusic(): %s", m_pSongs[nSong]->m_pFiles->m_Name);
		if(m_pSongs[nSong]->m_pFiles)
			delete m_pSongs[nSong]->m_pFiles;
		delete m_pSongs[nSong];
		m_pSongs[nSong] = 0;
	}

	if(m_pNextReady == m_pSongs[nSong])
		m_pNextReady = 0;
	m_pSongs[nSong] = 0;
}


void MusicMgr::DeleteSongs()
{
	for(int i=0; i < MAX_SONGS; i++)
		DeleteSong(i);
}


int MusicMgr::FindSong(char *pName)
{
	for(int i=0; i < MAX_SONGS; i++)
	{
		if(m_pSongs[i] && m_pSongs[i]->m_pFiles && stricmp(pName, m_pSongs[i]->m_pFiles->m_Name) == 0)
			return i;
	}
	return -1;
}


Song* MusicMgr::GetSong(int nSong)
{
	if(nSong < 0 || nSong >= MAX_SONGS || !m_pSongs[nSong])
		return 0;
	return m_pSongs[nSong];
}


Song* MusicMgr::GetSong(char *pName)
{
	return GetSong(FindSong(pName));
}


int MusicMgr::LoadSong(char *pName, int nFlags)
{
	if(!pName || !pName[0] || !g_MusicPlayer.m_bInit)
		return -1;

	int nSong = FindSong(pName);
	if(nSong != -1)
		return nSong;

	nSong = CreateSong(pName);
	Song *pSong = GetSong(nSong);
	if(pSong)
	{
		pSong->Load();
		pSong->m_nNumber = m_nNextNumber;
		m_nNextNumber++;

		if(m_bKeep)
		{
			for(int i=0; i < MAX_SONGS; i++)
			{
				if(!m_Names[i][0])
				{
					strcpy(m_Names[i], pSong->m_pFiles->m_Name);
					m_nNameFlags[i] = nFlags;
					break;
				}
				if(stricmp(m_Names[i], pSong->m_pFiles->m_Name) == 0)
					break;
			}
		}
		pSong->m_nFlags = nFlags;
	}
	return nSong;
}


void MusicMgr::UnloadSong(char *pName)
{
	int nSong = FindSong(pName);
	if(nSong == -1)
		return;

	if(m_pReady == m_pSongs[nSong])
		SetReadySong(0);
	if(m_bKeep)
	{
		for(int i=0; i < MAX_SONGS; i++)
		{
			if(stricmp(m_Names[i], m_pSongs[nSong]->m_pFiles->m_Name) == 0)
			{
				m_Names[i][0] = 0;
				break;
			}
		}
	}
	DeleteSong(nSong);
}


void MusicMgr::UnloadSongs(int nFlags)
{
	for(int i=0; i < MAX_SONGS; i++)
	{
		if(m_pSongs[i] && m_pSongs[i]->m_pFiles && (m_pSongs[i]->m_nFlags & nFlags))
			UnloadSong(m_pSongs[i]->m_pFiles->m_Name);
	}
}


bool MusicMgr::StartSong(Song *pSong)
{
	if(!g_MusicPlayer.m_bInit)
		return false;

	if(m_nOldVolume)
	{
		SetMasterVolume(m_nOldVolume);
		m_nOldVolume = 0;
	}

	if(pSong->m_pFiles->m_Styles[m_nIntensity - 1].m_nItem == -1)
	{
		ConsolePrintf("MUSIC ERROR: Invalid intensity (%d) for \"%s\"", m_nIntensity, pSong->m_pFiles->m_Name);
		return false;
	}

	bool bNew = pSong != m_pPlaying;
	if(m_pPlaying)
	{
		if(m_pPlaying == pSong && m_nOldIntensity == m_nIntensity)
			return true;
		Stop();
	}

	int nSegment = pSong->Compose(m_nIntensity - 1, 0, 0);
	if(nSegment == -1)
		return false;

	pSong->SetRepeats(nSegment, 999);
	g_MusicPlayer.FreeSegment(pSong->m_nSegment, bNew);
	pSong->m_nSegment = nSegment;
	pSong->ConnectDLS(0);
	g_MusicPlayer.Play(pSong->m_nSegment);
	SetPlayingSong(pSong);
	SetReadySong(pSong);
	m_nOldIntensity = m_nIntensity;
	return true;
}


bool MusicMgr::PlayNow(int nSong)
{
	if(!g_MusicPlayer.m_bInit || nSong < 0 || nSong >= MAX_SONGS || !m_pSongs[nSong])
		return false;

	if(m_pReady != m_pSongs[nSong])
		g_MusicPlayer.SetSong(m_pSongs[nSong]->m_pFiles->m_Name);
	return StartSong(m_pSongs[nSong]);
}


bool MusicMgr::PlayNow(char *pName)
{
	return PlayNow(FindSong(pName));
}


bool MusicMgr::PlayReady()
{
	if(!m_pReady)
		return false;
	return StartSong(m_pReady);
}


void MusicMgr::SetReady(Song *pSong)
{
	if(m_bFading)
	{
		m_pNextReady = pSong;
		return;
	}

	if(g_MusicPlayer.m_bInit && pSong && m_pReady != pSong)
	{
		DebugPrintf("READY: %s", pSong->m_pFiles->m_Name);
		g_MusicPlayer.SetSong(pSong->m_pFiles->m_Name);
		SetReadySong(pSong);
		m_nIntensity = 0;
	}
}


void MusicMgr::SetReady(int nSong)
{
	if(g_MusicPlayer.m_bInit && nSong >= 0 && nSong < MAX_SONGS && m_pSongs[nSong])
		SetReady(m_pSongs[nSong]);
}


void MusicMgr::Play(char *pName)
{
	SetReady(FindSong(pName));
}


void MusicMgr::Stop()
{
	if(m_pPlaying)
	{
		m_pPlaying->Stop();
		SetPlayingSong(0);
	}
}


void MusicMgr::SetVolume(char nIntensity)
{
	if(m_bFading)
	{
		m_nNextIntensity = nIntensity;
		return;
	}

	if(nIntensity < 0 || nIntensity >= NUM_INTENSITIES)
		return;

	int nOld = m_nIntensity;
	if(nIntensity == nOld)
		return;

	m_nIntensity = nIntensity;
	if(nIntensity)
	{
		if(m_pReady && !StartSong(m_pReady))
			m_nIntensity = nOld;
	}
	else
	{
		for(int i=0; i < MAX_SONGS; i++)
		{
			if(m_pSongs[i])
				m_pSongs[i]->Stop();
		}
		SetPlayingSong(0);
	}

	if(m_bKeep)
		m_nKeepIntensity = m_nIntensity;
}


void MusicMgr::SetGroove(char nLevel)
{
	if(g_MusicPlayer.m_bInit)
		g_MusicPlayer.SetGroove(nLevel);
}


void MusicMgr::SetBoundary(char nBoundary)
{
	if(g_MusicPlayer.m_bInit)
		g_MusicPlayer.SetBoundary(nBoundary);
}


char MusicMgr::GetBoundary()
{
	if(!g_MusicPlayer.m_bInit)
		return 0;
	return g_MusicPlayer.GetBoundary();
}


void MusicMgr::SetMasterVolume(int nVolume)
{
	if(g_MusicPlayer.m_bInit)
		g_MusicPlayer.SetVolume(nVolume);
}


int MusicMgr::GetMasterVolume()
{
	if(!g_MusicPlayer.m_bInit)
		return 0;
	return g_MusicPlayer.GetVolume();
}


void MusicMgr::Pause()
{
	if(g_MusicPlayer.m_bInit && m_pPlaying && m_pPlaying->m_nSegment != -1)
		g_MusicPlayer.Pause(m_pPlaying->m_nSegment);
}


void MusicMgr::Resume()
{
	if(g_MusicPlayer.m_bInit && m_pPlaying && m_pPlaying->m_nSegment != -1)
	{
		if(m_nOldVolume)
		{
			SetMasterVolume(m_nOldVolume);
			m_nOldVolume = 0;
		}
		g_MusicPlayer.Resume(m_pPlaying->m_nSegment);
	}
}


void MusicMgr::SaveState(MusicState *pState)
{
	if(pState)
	{
		if(m_pPlaying)
		{
			pState->m_nNumber = m_pPlaying->m_nNumber;
			strcpy(pState->m_Name, m_pPlaying->m_pFiles->m_Name);
		}
		else
			pState->m_Name[0] = 0;
		pState->m_pPlaying = m_pPlaying;
		pState->m_pReady = m_pReady;
		pState->m_nIntensity = m_nIntensity;
		pState->m_nBoundary = g_MusicPlayer.GetBoundary();
	}
}


bool MusicMgr::RestoreState(MusicState *pState)
{
	if(!pState)
		return false;

	Song *pSong = GetSong(pState->m_Name);
	if(!pSong)
		return false;
	if(pState->m_nNumber != pSong->m_nNumber)
		return false;

	SetReady(pState->m_pReady);
	m_nIntensity = pState->m_nIntensity;
	if(m_bKeep)
		m_nKeepIntensity = pState->m_nIntensity;
	SetPlayingSong(pSong);
	g_MusicPlayer.SetBoundary(pState->m_nBoundary);
	return true;
}


void MusicMgr::SetPlayingSong(Song *pSong)
{
	m_pPlaying = pSong;
	if(m_bKeep)
	{
		if(pSong)
			strcpy(m_PlayingName, pSong->m_pFiles->m_Name);
		else
			m_PlayingName[0] = 0;
	}
}


void MusicMgr::SetReadySong(Song *pSong)
{
	m_pReady = pSong;
	if(m_bKeep)
	{
		if(pSong)
		{
			if(pSong->m_pFiles)
				strcpy(m_ReadyName, pSong->m_pFiles->m_Name);
		}
		else
			m_ReadyName[0] = 0;
	}
}


void MusicMgr::Reset()
{
	m_bFading = true;
	m_pNextReady = 0;
	m_nNextIntensity = -1;
}


void MusicMgr::ReadLevelMusic()
{
	if(m_bFading)
	{
		m_bFading = false;
		if(m_pNextReady)
			SetReady(m_pNextReady);
		if(m_nNextIntensity != -1)
			SetVolume(m_nNextIntensity);
	}
}


void MusicMgr::FadeOut(float fTime)
{
}


void MusicMgr::ClearCache()
{
	g_MusicPlayer.ClearCache();
}


void MusicMgr::Unknown9d80(int p1)
{
}


// In the menus, the music of the game is not the music that plays.
void MusicMgr::Save(HMESSAGEWRITE hWrite)
{
	g_pClientDE->WriteToMessageByte(hWrite, m_Unknown28);

	if(g_pClientShell->m_pMenuMgr->m_nState == 2)
	{
		MusicState *pState = GetGameMusic();
		char empty[1];
		empty[0] = 0;
		if(pState)
		{
			g_pClientDE->WriteToMessageDWord(hWrite, pState->m_nIntensity);
			if(pState->m_pPlaying)
				g_pClientDE->WriteToMessageString(hWrite, pState->m_pPlaying->m_pFiles->m_Name);
			else
				g_pClientDE->WriteToMessageString(hWrite, empty);
			if(pState->m_pReady)
				g_pClientDE->WriteToMessageString(hWrite, pState->m_pReady->m_pFiles->m_Name);
			else
				g_pClientDE->WriteToMessageString(hWrite, empty);
		}
		else
		{
			g_pClientDE->WriteToMessageDWord(hWrite, 0);
			g_pClientDE->WriteToMessageString(hWrite, empty);
			g_pClientDE->WriteToMessageString(hWrite, empty);
		}
	}
	else
	{
		g_pClientDE->WriteToMessageDWord(hWrite, m_nKeepIntensity);
		g_pClientDE->WriteToMessageString(hWrite, m_PlayingName);
		g_pClientDE->WriteToMessageString(hWrite, m_ReadyName);
	}

	for(int i=0; i < MAX_SONGS; i++)
	{
		g_pClientDE->WriteToMessageString(hWrite, m_Names[i]);
		g_pClientDE->WriteToMessageDWord(hWrite, m_nNameFlags[i]);
	}
}


void MusicMgr::Load(HMESSAGEREAD hRead)
{
	UnloadSongs(SONG_LEVEL);
	Reset();

	m_Unknown28 = g_pClientDE->ReadFromMessageByte(hRead) != 0;
	m_nKeepIntensity = g_pClientDE->ReadFromMessageDWord(hRead);
	strcpy(m_PlayingName, g_pClientDE->ReadFromMessageString(hRead));
	strcpy(m_ReadyName, g_pClientDE->ReadFromMessageString(hRead));
	for(int i=0; i < MAX_SONGS; i++)
	{
		char *pName = g_pClientDE->ReadFromMessageString(hRead);
		int nFlags = g_pClientDE->ReadFromMessageDWord(hRead);
		LoadSong(pName, nFlags);
	}
	Play(m_PlayingName);
	SetVolume(m_nKeepIntensity);
}
