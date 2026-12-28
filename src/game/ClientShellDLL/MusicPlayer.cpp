// MusicPlayer.cpp -- the objects of DirectMusic: the performance, the port, and lists of what is in memory.
//
// cshell.dll 0x200ce1b0 to 0x200d1970. The names are ours. The retail code
// has no optimization (/Od). Without optimization the names and the order of
// the local variables give the layout of the stack (the
// compiler uses a hash of the name), thus do not change them.

#include <windows.h>
#include <initguid.h>
#include <stdio.h>
#include "MusicPlayer.h"
#include "ClientGlobals.h"
#include "ClientUtil.h"
#include "MusicMgr.h"

#define MASTER_VOLUME_RANGE		2700

MusicPlayer		g_MusicPlayer;			// 0x201c8e00


MusicPlayer::MusicPlayer()
{
	m_bInit = false;
	m_hResult = S_OK;
	m_nGroove = 1;
	m_dwBoundary = DMUS_SEGF_MEASURE;
	m_nVolume = 100;
}


MusicPlayer::~MusicPlayer()
{
}


void MusicPlayer::Init()
{
	m_pDirectMusic = 0;
	m_pPerformance = 0;
	m_pLoader = 0;
	m_pPort = 0;
	m_Segments.Init(200);
	m_Styles.Init(20);
	m_DLS.Init(20);
	m_Bands.Init(20);
	m_ChordMaps.Init(20);
	m_Unknown46c = -1;

	if(FAILED(CoInitialize(0)))
	{
		Term();
		return;
	}
	if(!CreatePerformance())
	{
		ReportError(true);
		return;
	}
	if(!CreateLoader())
	{
		ReportError(true);
		return;
	}

	m_pPerformance->AddNotificationType(GUID_NOTIFICATION_SEGMENT);
	m_pPerformance->AddNotificationType(GUID_NOTIFICATION_MEASUREANDBEAT);
	m_bInit = true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	MusicPlayer::Term   [0x200ce469]
//
//	NOTE:		RETAIL BUG: the pointer to the performance becomes NULL at
//				the start, thus the performance is never closed or released.
//				The DLS collections, the chord maps and the composer stay too.
// ----------------------------------------------------------------------- //

void MusicPlayer::Term()
{
	int i;

	if(m_pPerformance)
	{
#ifdef KISSSRC_MODERN
		m_pPerformance->Stop(0, 0, 0, 0);
#else
		m_pPerformance->Stop(0, 0, 0, 0);
		m_pPerformance = 0;
#endif
	}

	for(i=0; m_Segments.GetCount(); i++)
		FreeSegment(i, true);
	for(i=0; m_Bands.GetCount(); i++)
		FreeBand(i);
	for(i=0; m_Styles.GetCount(); i++)
		FreeStyle(i);

	if(m_pPort)
	{
		m_pPort->Release();
		m_pPort = 0;
	}
	if(m_pPerformance)
	{
		m_pPerformance->RemovePort(0);
		m_pPerformance->CloseDown();
		m_pPerformance->Release();
		m_pPerformance = 0;
	}
	if(m_pLoader)
	{
		m_pLoader->Release();
		m_pLoader = 0;
	}
	if(m_pDirectMusic)
	{
		m_pDirectMusic->Release();
		m_pDirectMusic = 0;
	}
	m_bInit = false;
}


bool MusicPlayer::CreatePerformance()
{
	HRESULT hResult;

	m_hResult = CoCreateInstance(CLSID_DirectMusicComposer, 0, CLSCTX_INPROC, IID_IDirectMusicComposer, (void**)&m_pComposer);
	if(m_hResult != S_OK)
		return false;
	m_hResult = CoCreateInstance(CLSID_DirectMusicPerformance, 0, CLSCTX_INPROC, IID_IDirectMusicPerformance, (void**)&m_pPerformance);
	if(m_hResult != S_OK)
		return false;
	m_hResult = m_pPerformance->Init(&m_pDirectMusic, 0, 0);
	if(m_hResult != S_OK)
		return false;

	CreatePort();
	m_hResult = m_pPerformance->AddPort(m_pPort);
	if(m_hResult != S_OK)
		return false;

	if(m_pPort)
	{
		hResult = m_pPerformance->AssignPChannelBlock(0, m_pPort, 1);
		ConsolePrintf("AssignPChannelBlock(0,1): %d", hResult);
		hResult = m_pPerformance->AssignPChannelBlock(1, m_pPort, 1);
		ConsolePrintf("AssignPChannelBlock(1,1): %d", hResult);
		hResult = m_pPerformance->AssignPChannelBlock(2, m_pPort, 1);
		ConsolePrintf("AssignPChannelBlock(2,1): %d", hResult);
		m_pPort->Release();
		m_pPort = 0;
	}
	if(m_pPerformance)
		m_pPerformance->GetGlobalParam(GUID_PerfMasterVolume, &m_lMasterVolume, sizeof(m_lMasterVolume));
	return true;
}


// The default port, or the first port that has DLS.
bool MusicPlayer::CreatePort()
{
	HRESULT result = S_OK;
	DMUS_PORTPARAMS params;
	GUID guid;
	DMUS_PORTCAPS portCaps;

	m_hResult = m_pDirectMusic->GetDefaultPort(&guid);
	if(m_hResult != S_OK)
		return false;

	memset(&params, 0, sizeof(params));
	params.dwSize = sizeof(params);
	params.dwChannelGroups = 1;
	params.dwValidParams = DMUS_PORTPARAMS_CHANNELGROUPS;
	m_hResult = m_pDirectMusic->CreatePort(guid, &params, &m_pPort, 0);
	if(m_hResult != S_OK)
		return false;

	memset(&portCaps, 0, sizeof(portCaps));
	portCaps.dwSize = sizeof(portCaps);
	m_hResult = m_pPort->GetCaps(&portCaps);
	if(m_hResult != S_OK)
		return false;

	if(portCaps.dwClass != DMUS_PC_OUTPUTCLASS || !(portCaps.dwFlags & DMUS_PC_DLS))
	{
		m_pPort->Release();
		m_pPort = 0;

		for(int nPort=0; result == S_OK; nPort++)
		{
			memset(&portCaps, 0, sizeof(portCaps));
			portCaps.dwSize = sizeof(portCaps);
			result = m_pDirectMusic->EnumPort(nPort, &portCaps);
			if(result == S_OK && portCaps.dwClass == DMUS_PC_OUTPUTCLASS && (portCaps.dwFlags & DMUS_PC_DLS))
			{
				memcpy(&guid, &portCaps.guidPort, sizeof(guid));

				// RETAIL BUG: dwSize stays 0.
				memset(&params, 0, sizeof(params));
#ifdef KISSSRC_MODERN
				params.dwSize = sizeof(params);
#endif
				params.dwChannelGroups = 1;
				params.dwValidParams = DMUS_PORTPARAMS_CHANNELGROUPS;
				m_hResult = m_pDirectMusic->CreatePort(guid, &params, &m_pPort, 0);
				if(m_hResult != S_OK)
					return false;
				break;
			}
		}
	}

#ifdef KISSSRC_MODERN
	if(!m_pPort)
		return false;
#endif
	m_pPort->Activate(TRUE);
	return true;
}


bool MusicPlayer::CreateLoader()
{
	m_hResult = CoCreateInstance(CLSID_DirectMusicLoader, 0, CLSCTX_INPROC, IID_IDirectMusicLoader, (void**)&m_pLoader);
	if(m_hResult != S_OK)
		return false;
	m_pLoader->EnableCache(GUID_DirectMusicAllTypes, TRUE);
	return true;
}


// The file system gives the full name only of a file, thus it uses one that each song has.
bool MusicPlayer::SetSong(char *pName)
{
	char path[0x80];
	char *pBase;

	sprintf(m_Path, "music\\%s\\", pName);
	pBase = "chordmap1.cdm";
	sprintf(m_Text, "%s%s", m_Path, pBase);
	g_pClientDE->GetFullFilename(m_Text, path, sizeof(path));
	path[strlen(path) - strlen(pBase)] = 0;
	ToWide(path);

	m_hResult = m_pLoader->SetSearchDirectory(GUID_DirectMusicAllTypes, m_WideText, FALSE);
	if(m_hResult != S_OK)
	{
		ReportError(false);
		return false;
	}
	return true;
}


void MusicPlayer::ReportError(bool bTerm)
{
	switch(m_hResult)
	{
		case S_FALSE:
			m_pError = "S_FALSE";
			break;
		case S_OK:
			m_pError = "S_OK";
			break;
		case E_INVALIDARG:
			m_pError = "E_INVALIDARG";
			break;
		case E_POINTER:
			m_pError = "E_POINTER";
			break;
		case E_OUTOFMEMORY:
			m_pError = "E_OUTOFMEMORY";
			break;
		case E_FAIL:
			m_pError = "E_FAIL";
			break;
		case DMUS_E_NO_MASTER_CLOCK:
			m_pError = "DMUS_E_NO_MASTER_CLOCK";
			break;
		case DMUS_E_SEGMENT_INIT_FAILED:
			m_pError = "DMUS_E_SEGMENT_INIT_FAILED";
			break;
		case DMUS_E_TIME_PAST:
			m_pError = "DMUS_E_TIME_PAST";
			break;
		case DMUS_E_ALREADY_INITED:
			m_pError = "DMUS_E_ALREADY_INITED";
			break;
		case DMUS_E_NOT_INIT:
			m_pError = "DMUS_E_NOT_INIT";
			break;
		case DMUS_E_CANNOT_OPEN_PORT:
			m_pError = "DMUS_E_CANNOT_OPEN_PORT";
			break;
		case DMUS_E_LOADER_BADPATH:
			m_pError = "DMUS_E_LOADER_BADPATH";
			break;
		case DMUS_E_LOADER_NOCLASSID:
			m_pError = "DMUS_E_LOADER_NOCLASSID";
			break;
		case DMUS_E_LOADER_FAILEDOPEN:
			m_pError = "DMUS_E_LOADER_FAILEDOPEN";
			break;
		case DMUS_E_LOADER_FAILEDCREATE:
			m_pError = "DMUS_E_LOADER_FAILEDCREATE";
			break;
		case DMUS_S_PARTIALLOAD:
			m_pError = "DMUS_S_PARTIALLOAD";
			break;
		case DMUS_E_LOADER_FORMATNOTSUPPORTED:
			m_pError = "DMUS_E_LOADER_FORMATNOTSUPPORTED";
			break;
		case REGDB_E_CLASSNOTREG:
			m_pError = "REGDB_E_CLASSNOTREG";
			break;
		default:
			m_pError = "undefined";
			break;
	}

	if(m_hResult != S_FALSE)
	{
		if(g_pClientDE)
			ConsolePrintf("Direct Music Error: %s", m_pError);
		if(bTerm)
			Term();
	}
}


int MusicPlayer::AddSegment(int nType)
{
	MusicSegment *pItem = new MusicSegment;
	char *pTypeName;

	if(!m_Segments.Add(pItem))
	{
		delete pItem;
		return -1;
	}
	pItem->m_nType = nType;

	switch(nType)
	{
		case MUSIC_SEGMENT:
			pTypeName = "segment";
			break;
		case MUSIC_MIDI:
			pTypeName = "midi";
			break;
		case MUSIC_MOTIF:
			pTypeName = "motif";
			break;
		case MUSIC_TEMPLATE:
			pTypeName = "template";
			break;
		case MUSIC_BAND:
			pTypeName = "band";
			break;
		case MUSIC_COMPOSE:
			pTypeName = "compose";
			break;
		case MUSIC_TRANSITION:
			pTypeName = "transition";
			break;
		default:
			pTypeName = "gubs";
			break;
	}
	DebugPrintf("(%s) SEGMENT added: %d (%d)", pTypeName, m_Segments.Find(pItem), m_Segments.GetCount());
	return m_Segments.Find(pItem);
}


void MusicPlayer::FreeSegment(int nSegment, bool bUnload)
{
	char *pTypeName;

	MusicSegment *pItem = m_Segments.Get(nSegment);
	if(!pItem)
		return;

	if(pItem->m_pSegment)
	{
		if(bUnload)
			pItem->m_pSegment->SetParam(GUID_Unload, 0xffffffff, 0, 0, m_pPerformance);
		pItem->m_pSegment->Release();
	}

	switch(pItem->m_nType)
	{
		case MUSIC_SEGMENT:
			pTypeName = "segment";
			break;
		case MUSIC_MIDI:
			pTypeName = "midi";
			break;
		case MUSIC_MOTIF:
			pTypeName = "motif";
			break;
		case MUSIC_TEMPLATE:
			pTypeName = "template";
			break;
		case MUSIC_BAND:
			pTypeName = "band";
			break;
		case MUSIC_COMPOSE:
			pTypeName = "compose";
			break;
		case MUSIC_TRANSITION:
			pTypeName = "transition";
			break;
		default:
			pTypeName = "gubs";
			break;
	}
	DebugPrintf("(%s) SEGMENT removed: %d (%d)", pTypeName, nSegment, m_Segments.GetCount() - 1);
	m_Segments.Remove(nSegment);
}


IDirectMusicSegment* MusicPlayer::GetSegment(int nSegment)
{
	if(nSegment == -1)
		return 0;

	MusicSegment *pItem = m_Segments.Get(nSegment);
	if(!pItem)
		return 0;
	return pItem->m_pSegment;
}


int MusicPlayer::LoadSegment(char *pName, int nType)
{
	DMUS_OBJECTDESC dmDesc;

	int nIndex = AddSegment(nType);
	if(nIndex == -1)
		return -1;

	MusicSegment *pItem = m_Segments.Get(nIndex);
	if(!pItem)
		return -1;

	dmDesc.guidClass = CLSID_DirectMusicSegment;
	dmDesc.dwSize = sizeof(DMUS_OBJECTDESC);
	ToWide(pName);
	wcscpy(dmDesc.wszFileName, m_WideText);
	dmDesc.dwValidData = DMUS_OBJ_CLASS | DMUS_OBJ_FILENAME;

	m_hResult = m_pLoader->GetObject(&dmDesc, IID_IDirectMusicSegment, (void**)&pItem->m_pSegment);
	if(m_hResult != S_OK && m_hResult != DMUS_S_PARTIALLOAD)
	{
		ReportError(true);
		return -1;
	}
	return nIndex;
}


int MusicPlayer::AddStyle()
{
	MusicStyle *pItem = new MusicStyle;

	if(!m_Styles.Add(pItem))
	{
		delete pItem;
		return -1;
	}
	DebugPrintf("STYLE added: %d (%d)", m_Styles.Find(pItem), m_Styles.GetCount());
	return m_Styles.Find(pItem);
}


void MusicPlayer::FreeStyle(int nStyle)
{
	MusicStyle *pItem = m_Styles.Get(nStyle);
	if(!pItem)
		return;

	if(pItem->m_pStyle)
		pItem->m_pStyle->Release();
	DebugPrintf("STYLE removed: %d (%d)", nStyle, m_Styles.GetCount() - 1);
	m_Styles.Remove(nStyle);
}


IDirectMusicStyle* MusicPlayer::GetStyle(int nStyle)
{
	if(nStyle == -1)
		return 0;

	MusicStyle *pItem = m_Styles.Get(nStyle);
	if(!pItem)
		return 0;
	return pItem->m_pStyle;
}


// The name can be the name in the file, or the name of the file.
int MusicPlayer::LoadStyle(char *pName)
{
	DMUS_OBJECTDESC desc;
	int nItem;
	MusicStyle *pItem;

	nItem = AddStyle();
	pItem = m_Styles.Get(nItem);
	if(!pItem)
		return -1;

	desc.dwSize = sizeof(DMUS_OBJECTDESC);
	desc.guidClass = CLSID_DirectMusicStyle;
	ToWide(pName);
	wcscpy(desc.wszName, m_WideText);
	desc.dwValidData = DMUS_OBJ_CLASS | DMUS_OBJ_NAME;
	if(FAILED(m_pLoader->GetObject(&desc, IID_IDirectMusicStyle, (void**)&pItem->m_pStyle)))
	{
		wcscpy(desc.wszFileName, m_WideText);
		desc.dwValidData = DMUS_OBJ_CLASS | DMUS_OBJ_FILENAME;
		m_hResult = m_pLoader->GetObject(&desc, IID_IDirectMusicStyle, (void**)&pItem->m_pStyle);
		if(m_hResult != S_OK)
		{
			ReportError(false);
			return -1;
		}
	}
	return nItem;
}


int MusicPlayer::AddChordMap()
{
	MusicChordMap *pItem = new MusicChordMap;

	if(!m_ChordMaps.Add(pItem))
	{
		delete pItem;
		return -1;
	}
	DebugPrintf("CHORDMAP added: %d (%d)", m_ChordMaps.Find(pItem), m_ChordMaps.GetCount());
	return m_ChordMaps.Find(pItem);
}


void MusicPlayer::FreeChordMap(int nChordMap)
{
	MusicChordMap *pItem = m_ChordMaps.Get(nChordMap);
	if(!pItem)
		return;

	if(pItem->m_pChordMap)
		pItem->m_pChordMap->Release();
	DebugPrintf("CHORDMAP removed: %d (%d)", nChordMap, m_ChordMaps.GetCount() - 1);
	m_ChordMaps.Remove(nChordMap);
}


IDirectMusicChordMap* MusicPlayer::GetChordMap(int nChordMap)
{
	if(nChordMap == -1)
		return 0;

	MusicChordMap *pItem = m_ChordMaps.Get(nChordMap);
	if(!pItem)
		return 0;
	return pItem->m_pChordMap;
}


int MusicPlayer::LoadChordMap(char *pName)
{
	int nItem;
	MusicChordMap *pItem;
	DMUS_OBJECTDESC dmDesc;

	nItem = AddChordMap();
	if(nItem == -1)
		return 0;

	pItem = m_ChordMaps.Get(nItem);
	if(!pItem)
		return 0;

	ToWide(pName);
	dmDesc.dwSize = sizeof(DMUS_OBJECTDESC);
	dmDesc.guidClass = CLSID_DirectMusicChordMap;
	dmDesc.dwValidData = DMUS_OBJ_CLASS | DMUS_OBJ_FILENAME;
	wcscpy(dmDesc.wszFileName, m_WideText);

	m_hResult = m_pLoader->GetObject(&dmDesc, IID_IDirectMusicChordMap, (void**)&pItem->m_pChordMap);
	if(m_hResult != S_OK)
	{
		ReportError(false);
		return -1;
	}
	return nItem;
}


int MusicPlayer::AddDLS()
{
	MusicDLS *pItem = new MusicDLS;

	if(!m_DLS.Add(pItem))
	{
		delete pItem;
		return -1;
	}
	DebugPrintf("DLS added: %d (%d)", m_DLS.Find(pItem), m_DLS.GetCount());
	return m_DLS.Find(pItem);
}


void MusicPlayer::FreeDLS(int nDLS)
{
	IDirectMusicCollection *pCollection;

	if(!m_DLS.Get(nDLS))
		return;

	DebugPrintf("DLS removed: %d (%d)", nDLS, m_DLS.GetCount() - 1);
	pCollection = GetDLS(nDLS);
	if(pCollection)
		pCollection->Release();
	m_DLS.Remove(nDLS);
}


IDirectMusicCollection* MusicPlayer::GetDLS(int nDLS)
{
	if(nDLS == -1)
		return 0;

	MusicDLS *pItem = m_DLS.Get(nDLS);
	if(!pItem)
		return 0;
	return pItem->m_pCollection;
}


int MusicPlayer::LoadDLS(char *pName)
{
	int nIndex;
	MusicDLS *pItem;
	DMUS_OBJECTDESC dmDesc;

	nIndex = AddDLS();
	if(nIndex == -1)
		return 0;

	pItem = m_DLS.Get(nIndex);
	if(!pItem)
		return 0;

	ToWide(pName);
	dmDesc.dwSize = sizeof(DMUS_OBJECTDESC);
	dmDesc.guidClass = CLSID_DirectMusicCollection;
	dmDesc.dwValidData = DMUS_OBJ_CLASS | DMUS_OBJ_FILENAME;
	wcscpy(dmDesc.wszFileName, m_WideText);

	m_hResult = m_pLoader->GetObject(&dmDesc, IID_IDirectMusicCollection, (void**)&pItem->m_pCollection);
	if(m_hResult != S_OK)
	{
		ReportError(false);
		return -1;
	}
	return nIndex;
}


// The segment uses the instruments of the collection.
bool MusicPlayer::ConnectDLS(int nSegment, int nDLS)
{
	IDirectMusicSegment *pSegment = GetSegment(nSegment);
	if(!pSegment)
		return false;
	IDirectMusicCollection *pCollection = GetDLS(nDLS);
	if(!pCollection)
		return false;

	m_hResult = pSegment->SetParam(GUID_ConnectToDLSCollection, 0xffffffff, 0, 0, pCollection);
	if(m_hResult != S_OK)
	{
		ReportError(false);
		return false;
	}
	return true;
}


int MusicPlayer::AddBand()
{
	MusicBand *pItem = new MusicBand;

	if(!m_Bands.Add(pItem))
	{
		delete pItem;
		return -1;
	}
	DebugPrintf("BAND added: %d (%d)", m_Bands.Find(pItem), m_Bands.GetCount());
	return m_Bands.Find(pItem);
}


void MusicPlayer::FreeBand(int nBand)
{
	HRESULT hr;

	MusicBand *pItem = m_Bands.Get(nBand);
	if(!pItem)
		return;

	hr = 1234;
	if(pItem->m_pBand)
	{
		if(m_pPerformance)
			hr = pItem->m_pBand->Unload(m_pPerformance);
		hr = pItem->m_pBand->Release();
	}
	DebugPrintf("BAND removed: %d (%d)", nBand, m_Bands.GetCount() - 1);
	m_Bands.Remove(nBand);
}


IDirectMusicBand* MusicPlayer::GetBand(int nBand)
{
	if(nBand == -1)
		return 0;

	MusicBand *pItem = m_Bands.Get(nBand);
	if(!pItem)
		return 0;
	return pItem->m_pBand;
}


int MusicPlayer::LoadBands(int nStyle, SongBand *pBands)
{
	if(pBands)
	{
		MusicStyle *pStyle = m_Styles.Get(nStyle);
		if(!pStyle)
			return 0;
		return LoadBands(pStyle, pBands);
	}
	return 0;
}


// A band with the name "sEaRcH" is the first band of the style.
int MusicPlayer::LoadBands(MusicStyle *pStyle, SongBand *pBands)
{
	MusicBand *pItem;
	int nBands = 0;

	for(; pBands->m_Name[0]; pBands++)
	{
		pBands->m_nBand = AddBand();
		if(pBands->m_nBand != -1)
		{
			pItem = m_Bands.Get(pBands->m_nBand);
			if(!pItem)
				continue;

			if(!strcmp(pBands->m_Name, "sEaRcH"))
			{
				pStyle->m_pStyle->EnumBand(0, m_WideText);
				ToChar(m_WideText);
			}
			else
				ToWide(pBands->m_Name);

			m_hResult = pStyle->m_pStyle->GetBand(m_WideText, &pItem->m_pBand);
			if(m_hResult != S_OK)
			{
				ReportError(false);
				return nBands;
			}
			nBands++;
		}
	}
	return nBands;
}


bool MusicPlayer::DownloadBand(int nBand)
{
	IDirectMusicBand *pBand = GetBand(nBand);
	if(!pBand)
		return false;
	pBand->Download(m_pPerformance);
	return true;
}


bool MusicPlayer::UnloadBand(int nBand)
{
	IDirectMusicBand *pBand = GetBand(nBand);
	if(!pBand)
		return false;
	pBand->Unload(m_pPerformance);
	return true;
}


int MusicPlayer::LoadMotifs(int nStyle, SongFile *pMotifs)
{
	if(pMotifs)
	{
		MusicStyle *pStyle = m_Styles.Get(nStyle);
		if(!pStyle)
			return 0;
		return LoadMotifs(pStyle, pMotifs);
	}
	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	MusicPlayer::LoadMotifs   [0x200d015b]
//
//	NOTE:		RETAIL BUG: after an error it goes to the next item of the
//				table, but not to the next motif. If the error stays, the
//				loop does not stop at the end of the table.
// ----------------------------------------------------------------------- //

int MusicPlayer::LoadMotifs(MusicStyle *pStyle, SongFile *pMotifs)
{
#ifdef KISSSRC_MODERN
	MusicSegment *pItem;
	int nMotifs = 0;

	// (retail tries a motif that does not load again and again)
	for(int nIndex=0; nIndex < 8; nIndex++)
	{
		m_hResult = pStyle->m_pStyle->EnumMotif(nIndex, m_WideText);
		if(m_hResult != S_OK)
			break;

		int nItem = AddSegment(MUSIC_MOTIF);
		if(nItem == -1)
			break;
		pItem = m_Segments.Get(nItem);
		if(pStyle->m_pStyle->GetMotif(m_WideText, &pItem->m_pSegment) != S_OK)
		{
			FreeSegment(nItem, false);
			continue;
		}
		pMotifs->m_nItem = nItem;
		pMotifs++;
		nMotifs++;
	}
	return nMotifs;

	for(; nMotifs < 8; pMotifs++)
	{
#else
	MusicSegment *pItem;
	int nMotifs = 0;

	for(; nMotifs < 8; pMotifs++)
	{
#endif
		m_hResult = pStyle->m_pStyle->EnumMotif(nMotifs, m_WideText);
		if(m_hResult != S_OK)
		{
			ReportError(false);
			return nMotifs;
		}

		pMotifs->m_nItem = AddSegment(MUSIC_MOTIF);
		if(pMotifs->m_nItem == -1)
			continue;
		pItem = m_Segments.Get(pMotifs->m_nItem);
		if(!pItem)
			continue;
		if(pStyle->m_pStyle->GetMotif(m_WideText, &pItem->m_pSegment) != S_OK)
			continue;
		nMotifs++;
	}
	return nMotifs;
}


int MusicPlayer::ComposeFromTemplate(int nStyle, int nTemplate, int nChordMap)
{
	IDirectMusicStyle *lpStyle;
	int nIndex;
	IDirectMusicSegment *pTemplateSegment;
	IDirectMusicChordMap *pChordMap;
	MusicSegment *pItem;

	lpStyle = GetStyle(nStyle);
	if(!lpStyle)
		return -1;
	pTemplateSegment = GetSegment(nTemplate);
	if(!pTemplateSegment)
		return -1;
	pChordMap = GetChordMap(nChordMap);

	nIndex = AddSegment(MUSIC_COMPOSE);
	if(nIndex == -1)
		return -1;
	pItem = m_Segments.Get(nIndex);
	if(!pItem)
		return -1;

	m_hResult = m_pComposer->ComposeSegmentFromTemplate(lpStyle, pTemplateSegment, 0, pChordMap, &pItem->m_pSegment);
	if(m_hResult != S_OK)
	{
		ReportError(false);
		FreeSegment(nIndex, true);
		return -1;
	}
	return nIndex;
}


int MusicPlayer::Compose(int nStyle, int nChordMap)
{
	IDirectMusicStyle *lpStyle;
	WORD wType;
	WORD wMeasures;
	int nIndex;
	WORD wActivity;
	BYTE bEnds;
	IDirectMusicChordMap *pChordMap;
	MusicSegment *pItem;
	BYTE bIntro;

	lpStyle = GetStyle(nStyle);
	if(!lpStyle)
		return -1;
	pChordMap = GetChordMap(nChordMap);
	if(!pChordMap)
		return -1;

	nIndex = AddSegment(MUSIC_COMPOSE);
	if(nIndex == -1)
		return -1;
	pItem = m_Segments.Get(nIndex);
	if(!pItem)
		return -1;

	wMeasures = 8;
	wType = DMUS_SHAPET_LOOPABLE;
	wActivity = 0;
	bIntro = FALSE;
	bEnds = FALSE;
	pItem->m_pSegment = 0;
	m_hResult = m_pComposer->ComposeSegmentFromShape(lpStyle, wMeasures, wType, wActivity, bIntro, bEnds, pChordMap, &pItem->m_pSegment);
	if(m_hResult != S_OK)
	{
		ReportError(false);
		FreeSegment(nIndex, true);
		return -1;
	}
	return nIndex;
}


void MusicPlayer::Play(int nSegment)
{
	IDirectMusicSegment *pSegment = GetSegment(nSegment);
	if(!pSegment)
		return;

	pSegment->SetParam(GUID_Download, 0xffffffff, 0, 0, m_pPerformance);
	m_pPerformance->PlaySegment(pSegment, m_dwBoundary, 0, 0);
	m_nPlaying = nSegment;
}


void MusicPlayer::Stop(int nSegment)
{
	m_pPerformance->Stop(0, 0, 0, m_dwBoundary);
	m_Unknown46c = -1;
}


int MusicPlayer::ComposeTransition(int nFrom, MUSIC_TIME mtTime, int nTo, int nChordMap)
{
	IDirectMusicSegment *pNext;
	int nIndex;
	IDirectMusicSegment *pFrom;
	IDirectMusicChordMap *pChordMap;
	MusicSegment *pItem;

	pFrom = GetSegment(nFrom);
	if(!pFrom)
		return -1;
	pNext = GetSegment(nTo);
	if(!pNext)
		return -1;
	pChordMap = GetChordMap(nChordMap);
	if(!pChordMap)
		return -1;

	nIndex = AddSegment(MUSIC_TRANSITION);
	if(nIndex == -1)
		return -1;
	pItem = m_Segments.Get(nIndex);
	if(!pItem)
		return -1;

	m_pComposer->ComposeTransition(pFrom, pNext, mtTime, DMUS_COMMANDT_ENDANDINTRO,
		DMUS_COMPOSEF_MODULATE | DMUS_COMPOSEF_MEASURE, pChordMap, &pItem->m_pSegment);
	return nIndex;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	MusicPlayer::PlayTransition   [0x200d05e3]
//
//	NOTE:		RETAIL BUG: it does not give the chord map to DirectMusic.
// ----------------------------------------------------------------------- //

int MusicPlayer::PlayTransition(int nSegment, int nChordMap)
{
	int nIndex;
	IDirectMusicSegment *pSeg;
	IDirectMusicChordMap *pChordMap;
	MusicSegment *pItem;

	pSeg = GetSegment(nSegment);
	if(!pSeg)
		return -1;
	pChordMap = GetChordMap(nChordMap);
	if(!pChordMap)
		return -1;

	nIndex = AddSegment(MUSIC_TRANSITION);
	if(nIndex == -1)
		return -1;
	pItem = m_Segments.Get(nIndex);
	if(!pItem)
		return -1;

	m_pComposer->AutoTransition(m_pPerformance, pSeg, DMUS_COMMANDT_END,
		DMUS_COMPOSEF_MODULATE | DMUS_COMPOSEF_MEASURE, 0, &pItem->m_pSegment, 0, 0);
	return nIndex;
}


void MusicPlayer::PlayMotif(int nSegment)
{
	IDirectMusicSegment *pSegment = GetSegment(nSegment);
	if(!pSegment)
		return;

	m_pPerformance->PlaySegment(pSegment, DMUS_SEGF_SECONDARY | DMUS_SEGF_GRID, 0, 0);
}


void MusicPlayer::SetGroove(char nLevel)
{
	m_nGroove = nLevel;
	if(m_pPerformance)
		m_pPerformance->SetGlobalParam(GUID_PerfMasterGrooveLevel, &m_nGroove, sizeof(m_nGroove));
}


void MusicPlayer::SetVolume(int nVolume)
{
	int nRange;

	m_nVolume = nVolume;
	nRange = -(m_lMasterVolume + MASTER_VOLUME_RANGE);
	nVolume = nRange - nRange * nVolume / 100;
	if(m_pPerformance)
		m_pPerformance->SetGlobalParam(GUID_PerfMasterVolume, &nVolume, sizeof(nVolume));
}


int MusicPlayer::GetVolume()
{
	return m_nVolume;
}


void MusicPlayer::SetRepeats(int nSegment, int nRepeats)
{
	IDirectMusicSegment *pSegment = GetSegment(nSegment);
	if(!pSegment)
		return;
	pSegment->SetRepeats(nRepeats);
}


void MusicPlayer::Pause(int nSegment)
{
	MusicSegment *pItem = m_Segments.Get(nSegment);

	m_pPerformance->GetTime(&pItem->m_rtPause, &pItem->m_mtPause);
	Stop(nSegment);
}


void MusicPlayer::Resume(int nSegment)
{
	MusicSegment *pItem = m_Segments.Get(nSegment);
	IDirectMusicSegment *pSeg = GetSegment(nSegment);

	pSeg->SetStartPoint(pItem->m_mtPause);
	Play(nSegment);
	pSeg->SetStartPoint(0);
}


void MusicPlayer::SetBoundary(char nBoundary)
{
	switch((BYTE)nBoundary)
	{
		case 0:
			m_dwBoundary = DMUS_SEGF_DEFAULT;
			break;
		case 1:
			m_dwBoundary = DMUS_SEGF_BEAT;
			break;
		case 2:
			m_dwBoundary = DMUS_SEGF_MEASURE;
			break;
	}
}


char MusicPlayer::GetBoundary()
{
	char nBoundary = 0;

	switch(m_dwBoundary)
	{
		case DMUS_SEGF_DEFAULT:
			nBoundary = 0;
			break;
		case DMUS_SEGF_BEAT:
			nBoundary = 1;
			break;
		case DMUS_SEGF_MEASURE:
			nBoundary = 2;
			break;
	}
	return nBoundary;
}


void MusicPlayer::ClearCache()
{
	if(m_pLoader)
		m_pLoader->ClearCache(GUID_DirectMusicAllTypes);
}


void MusicPlayer::SetStandardMIDI(int nSegment)
{
	IDirectMusicSegment *pSegment = GetSegment(nSegment);
	pSegment->SetParam(GUID_StandardMIDIFile, 0xffffffff, 0, 0, m_pPerformance);
}


void MusicPlayer::ToChar(WCHAR *pText)
{
	WideCharToMultiByte(CP_ACP, 0, pText, MAX_MUSIC_PATH, m_Text, MAX_MUSIC_PATH, 0, 0);
}


// RETAIL BUG: the size of the buffer is in bytes, but it must be in characters.
void MusicPlayer::ToWide(char *pText)
{
#ifdef KISSSRC_MODERN
	if(!MultiByteToWideChar(CP_ACP, 0, pText, -1, m_WideText, sizeof(m_WideText) / sizeof(m_WideText[0])))
		m_WideText[0] = 0;
#else
	MultiByteToWideChar(CP_ACP, 0, pText, MAX_MUSIC_PATH, m_WideText, sizeof(m_WideText));
#endif
}
