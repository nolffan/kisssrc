// SaveFile.cpp -- the file "gameinfo.nmc" of a saved game, and the folder of the saved games.
//
// object.lto 0x100cf510 to 0x100d1770.
//
// NOTE: some functions that read have the messages of the functions that write.

#include "SaveFile.h"
#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include "Print.h"
#include "SaveLoad.h"
#include "StrCopy.h"
#ifdef CLIENTSHELL
#include "ClientShell.h"
#include "MsgIds.h"
#include "Settings.h"
#endif

SaveIO	g_SaveIO;			// 0x1015b4e4


// ----------------------------------------------------------------------- //
//	SaveIO   [0x100cf510 to 0x100cf6c0]
// ----------------------------------------------------------------------- //

bool SaveIO::WriteFloat(HANDLE hFile, float fVal)
{
	DWORD nBytes = 0;

	::WriteFile(hFile, &fVal, sizeof(fVal), &nBytes, 0);
	return nBytes == sizeof(fVal) ? true : false;
}


bool SaveIO::ReadFloat(HANDLE hFile, float *pVal)
{
	DWORD nBytes = 0;
	float fVal = 0.0f;

	::ReadFile(hFile, &fVal, sizeof(fVal), &nBytes, 0);
	*pVal = fVal;
	return nBytes == sizeof(fVal) ? true : false;
}


bool SaveIO::WriteByte(HANDLE hFile, DBYTE nVal)
{
	DWORD nBytes = 0;

	::WriteFile(hFile, &nVal, sizeof(nVal), &nBytes, 0);
	return nBytes == sizeof(nVal) ? true : false;
}


bool SaveIO::ReadByte(HANDLE hFile, DBYTE *pVal)
{
	DWORD nBytes = 0;
	DBYTE nVal = 0;

	::ReadFile(hFile, &nVal, sizeof(nVal), &nBytes, 0);
	*pVal = nVal;
	return nBytes == sizeof(nVal) ? true : false;
}


bool SaveIO::WriteInt(HANDLE hFile, int nVal)
{
	DWORD nBytes = 0;

	::WriteFile(hFile, &nVal, sizeof(nVal), &nBytes, 0);
	return nBytes == sizeof(nVal) ? true : false;
}


bool SaveIO::ReadInt(HANDLE hFile, int *pVal)
{
	DWORD nBytes = 0;
	int nVal = 0;

	::ReadFile(hFile, &nVal, sizeof(nVal), &nBytes, 0);
	*pVal = nVal;
	return nBytes == sizeof(nVal) ? true : false;
}


bool SaveIO::WriteWord(HANDLE hFile, D_WORD nVal)
{
	DWORD nBytes = 0;

	::WriteFile(hFile, &nVal, sizeof(nVal), &nBytes, 0);
	return nBytes == sizeof(nVal) ? true : false;
}


bool SaveIO::ReadWord(HANDLE hFile, D_WORD *pVal)
{
	DWORD nBytes = 0;
	D_WORD nVal = 0;

	::ReadFile(hFile, &nVal, sizeof(nVal), &nBytes, 0);
	*pVal = nVal;
	return nBytes == sizeof(nVal) ? true : false;
}


bool SaveIO::WriteLong(HANDLE hFile, long nVal)
{
	DWORD nBytes = 0;

	::WriteFile(hFile, &nVal, sizeof(nVal), &nBytes, 0);
	return nBytes == sizeof(nVal) ? true : false;
}


bool SaveIO::ReadLong(HANDLE hFile, long *pVal)
{
	DWORD nBytes = 0;
	long nVal = 0;

	::ReadFile(hFile, &nVal, sizeof(nVal), &nBytes, 0);
	*pVal = nVal;
	return nBytes == sizeof(nVal) ? true : false;
}


bool SaveIO::WriteDWord(HANDLE hFile, DDWORD nVal)
{
	DWORD nBytes = 0;

	::WriteFile(hFile, &nVal, sizeof(nVal), &nBytes, 0);
	return nBytes == sizeof(nVal) ? true : false;
}


bool SaveIO::ReadDWord(HANDLE hFile, DDWORD *pVal)
{
	DWORD nBytes = 0;
	DDWORD nVal = 0;

	::ReadFile(hFile, &nVal, sizeof(nVal), &nBytes, 0);
	*pVal = nVal;
	return nBytes == sizeof(nVal) ? true : false;
}


bool SaveIO::WriteRaw(HANDLE hFile, void *pData, DDWORD nLen)
{
	DWORD nBytes = 0;

	::WriteFile(hFile, pData, nLen, &nBytes, 0);
	return nBytes == nLen ? true : false;
}


bool SaveIO::ReadRaw(HANDLE hFile, void *pData, DDWORD nLen)
{
	DWORD nBytes = 0;

	::ReadFile(hFile, pData, nLen, &nBytes, 0);
	return nBytes == nLen ? true : false;
}


// ----------------------------------------------------------------------- //
//	SaveHeader   [0x100cf6c0, 0x100cf770]
// ----------------------------------------------------------------------- //

bool SaveHeader::Write(HANDLE hFile)
{
	if(!g_SaveIO.WriteRaw(hFile, m_Tag, sizeof(m_Tag)))
	{
		ConsolePrintf("Error writing save file tag bytes.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nVersion))
	{
		ConsolePrintf("Error writing save file version bytes.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nDirOffset))
	{
		ConsolePrintf("Error writing save file dir offset.");
		return false;
	}

	if(!g_SaveIO.WriteRaw(hFile, m_Padding, sizeof(m_Padding)))
	{
		ConsolePrintf("Error writing padding bytes.");
		return false;
	}

	return true;
}


bool SaveHeader::Read(HANDLE hFile)
{
	if(!g_SaveIO.ReadRaw(hFile, m_Tag, sizeof(m_Tag)))
	{
		ConsolePrintf("Error writing save file tag bytes.");
		return false;
	}

	if(stricmp(m_Tag, "NMC") != 0)
	{
		ConsolePrintf("Incorrect save file tag bytes.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, &m_nVersion))
	{
		ConsolePrintf("Error writing save file version bytes.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, &m_nDirOffset))
	{
		ConsolePrintf("Error writing save file dir offset.");
		return false;
	}

	if(!g_SaveIO.ReadRaw(hFile, m_Padding, sizeof(m_Padding)))
	{
		ConsolePrintf("Error writing padding bytes.");
		return false;
	}

	return true;
}


// ----------------------------------------------------------------------- //
//	SaveDirEntry   [0x100cf850, 0x100cf900]
// ----------------------------------------------------------------------- //

bool SaveDirEntry::Write(HANDLE hFile)
{
	if(!g_SaveIO.WriteRaw(hFile, m_Name, sizeof(m_Name)))
	{
		ConsolePrintf("Error writting dir entry name.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nOffset))
	{
		ConsolePrintf("Error writing dir entry offset.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nSize))
	{
		ConsolePrintf("Error writing dir entry size.");
		return false;
	}

	if(!g_SaveIO.WriteByte(hFile, m_nType))
	{
		ConsolePrintf("Error writing dir entry type.");
		return false;
	}

	return true;
}


bool SaveDirEntry::Read(HANDLE hFile)
{
	if(!g_SaveIO.ReadRaw(hFile, m_Name, sizeof(m_Name)))
	{
		ConsolePrintf("Error reading dir entry name.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, &m_nOffset))
	{
		ConsolePrintf("Error reading dir entry offset.");
		return false;
	}

	if(!g_SaveIO.ReadDWord(hFile, &m_nSize))
	{
		ConsolePrintf("Error reading dir entry size.");
		return false;
	}

	DBYTE nType;
	if(!g_SaveIO.ReadByte(hFile, &nType))
	{
		ConsolePrintf("Error writing dir entry type.");
		return false;
	}
	m_nType = nType;

	return true;
}


// ----------------------------------------------------------------------- //
//	SaveDirectory   [0x100cf9c0, 0x100cfa40]
// ----------------------------------------------------------------------- //

bool SaveDirectory::Write(HANDLE hFile)
{
	if(!g_SaveIO.WriteRaw(hFile, "NTA", 3))
	{
		ConsolePrintf("Error writing directory tag.");
		return false;
	}

	if(!g_SaveIO.WriteDWord(hFile, m_nEntries))
	{
		ConsolePrintf("Error writing num dir entries.");
		return false;
	}

	for(SaveDirEntry *pEntry = m_pFirst; pEntry; pEntry = pEntry->m_pNext)
	{
		if(!pEntry->Write(hFile))
			return false;
	}

	return true;
}


bool SaveDirectory::Read(HANDLE hFile)
{
	Clear();

	char tag[4];
	if(!g_SaveIO.ReadRaw(hFile, tag, 3))
	{
		ConsolePrintf("Error reading directory tag.");
		return false;
	}

	DDWORD nEntries;
	if(!g_SaveIO.ReadDWord(hFile, &nEntries))
	{
		ConsolePrintf("Error reading num dir entries.");
		return false;
	}

	for(DDWORD i=0; i < nEntries; i++)
	{
		SaveDirEntry *pEntry = new SaveDirEntry;
		if(pEntry)
		{
			if(!pEntry->Read(hFile))
			{
				delete pEntry;
				return false;
			}
			AddLast(pEntry);
		}
	}

	return true;
}


#ifdef CLIENTSHELL
void SendSaveGame(char *pPlayer, char *pSaveName, int nUnknown)
{
	HMESSAGEWRITE hWrite = g_pGameDE->StartMessage(MID_SAVE_GAME);
	g_pGameDE->WriteToMessageString(hWrite, pPlayer);
	g_pGameDE->WriteToMessageString(hWrite, pSaveName);
	g_pGameDE->WriteToMessageByte(hWrite, nUnknown);
	g_pClientShell->Save(hWrite);
	g_pGameDE->EndMessage(hWrite);
}


void SendLoadGame(char *pPlayer, char *pSaveName, char *pWorld, int nMode)
{
	HMESSAGEWRITE hWrite = g_pGameDE->StartMessage(MID_LOAD_GAME);
	g_pGameDE->WriteToMessageByte(hWrite, nMode);
	g_LevelStats.WriteStart(hWrite);
	g_pGameDE->WriteToMessageString(hWrite, pWorld);
	if(!pSaveName)
		g_pGameDE->WriteToMessageString(hWrite, "AutoSave");
	else
		g_pGameDE->WriteToMessageString(hWrite, pSaveName);
	if(nMode != 7)
		g_pGameDE->WriteToMessageString(hWrite, pPlayer);
	g_pGameDE->EndMessage(hWrite);
}
#endif  // CLIENTSHELL


// ----------------------------------------------------------------------- //
//	SaveFolder   [0x100cfb60 to 0x100d00a0]
// ----------------------------------------------------------------------- //

SaveFolder::SaveFolder(char *pPlayer)
{
	SetPlayer(pPlayer);
}


SaveFolder::~SaveFolder()
{
	m_List.Clear();
}


int SaveFolder::SetPlayer(char *pPlayer)
{
	m_List.Clear();
	strncpy(m_Player, pPlayer, SAVEPATH_LEN-1);
	m_Player[SAVEPATH_LEN-1] = 0;

	char path[SAVEPATH_LEN];
	_snprintf(path, SAVEPATH_LEN-1, "save\\%s\\", pPlayer);

	FileEntry *pList = g_pGameDE->GetFileList(path);
	if(pList)
	{
		FileEntry *pFile = pList;
		while(pFile)
		{
			if(pFile->m_Type == TYPE_DIRECTORY)
				Add(0, pFile->m_pBaseFilename);
			pFile = pFile->m_pNext;
		}
#ifdef KISSSRC_MODERN
		g_pGameDE->FreeFileList(pList);
#endif

		return SAVEFOLDER_OK;
	}

	return CreatePlayerFolder(pPlayer);
}


SaveFolderNode* SaveFolder::Add(int nType, char *pName)
{
	SaveFolderNode *pNode = new SaveFolderNode;
	if(!pNode)
		return 0;

	m_List.AddFirst(pNode);
	pNode->m_nType = nType;

	if(!pName)
	{
		pNode->m_Name[0] = 0;
		return pNode;
	}

	strncpy(pNode->m_Name, pName, sizeof(pNode->m_Name)-1);
	pNode->m_Name[sizeof(pNode->m_Name)-1] = 0;
	return pNode;
}


int SaveFolder::GetGamePath(char *pDrive, char *pDir)
{
	char path[SAVEPATH_LEN];

	if(GetGameFolder(path, SAVEPATH_LEN))
		return SAVEFOLDER_NOGAMEFOLDER;

	_splitpath(path, pDrive, pDir, 0, 0);
	return SAVEFOLDER_OK;
}


int SaveFolder::CreatePlayerFolder(char *pPlayer)
{
	char drive[4];
	char dir[_MAX_DIR];
	char path[SAVEPATH_LEN];

	int nResult = GetGamePath(drive, dir);
	if(nResult)
	{
		m_List.Clear();
		return nResult;
	}

	_snprintf(path, SAVEPATH_LEN-1, "%s%ssave", drive, dir);
	if(_access(path, 0) == -1 && _mkdir(path) == -1)
	{
		m_List.Clear();
		return SAVEFOLDER_NOSAVEFOLDER;
	}

	_snprintf(path, SAVEPATH_LEN-1, "%s%ssave\\%s", drive, dir, pPlayer);
	if(_access(path, 0) == -1 && _mkdir(path) == -1)
	{
		m_List.Clear();
		return SAVEFOLDER_NOPLAYERFOLDER;
	}

	return SAVEFOLDER_OK;
}


#ifdef CLIENTSHELL
bool SaveFolder::HasGame(char *pSaveName)
{
	if(pSaveName)
	{
		for(SaveFolderNode *pNode = m_List.m_pFirst; pNode; pNode = pNode->m_pNext)
		{
			char name[_MAX_FNAME];
			_splitpath(pNode->m_Name, 0, 0, name, 0);
			if(stricmp(pSaveName, name) == 0)
				return true;
		}
	}
	return false;
}
#endif  // CLIENTSHELL


int SaveFolder::Prepare(char *pSaveName)
{
	char drive[4];
	char dir[_MAX_DIR];
	char path[SAVEPATH_LEN];
	int nResult;

	nResult = CreatePlayerFolder(m_Player);
	if(nResult)
		return nResult;

	nResult = GetGamePath(drive, dir);
	if(nResult)
		return nResult;

	_snprintf(path, SAVEPATH_LEN-1, "%s%ssave\\%s\\%s", drive, dir, m_Player, pSaveName);
	if(_access(path, 0) == -1 && _mkdir(path) == -1)
		return SAVEFOLDER_NOGAMESAVEFOLDER;

	return SAVEFOLDER_OK;
}


#ifdef CLIENTSHELL
// Asks the server to save the game. Then writes a picture of the screen.
int SaveFolder::SaveGame(char *pSaveName, bool bReplace, int nUnknown)
{
	if(!pSaveName)
		return SAVEFOLDER_NONAME;

	if(HasGame(pSaveName) == true && !bReplace)
		return SAVEFOLDER_EXISTS;

	int nResult = Prepare(pSaveName);
	if(nResult)
		return nResult;

	SendSaveGame(m_Player, pSaveName, nUnknown);

	if(g_pClientShell->m_nPlayerState == PLAYERSTATE_ALIVE)
	{
		char dir[0x400];
		char path[0x400];
		GetFolder(pSaveName, dir, sizeof(dir)-1);
		_snprintf(path, sizeof(path)-1, "%s\\%s.pcx", dir, pSaveName);
		g_pClientDE->RenderUnknownEC(path, (void*)242, (void*)182);
	}
	return SAVEFOLDER_OK;
}


int SaveFolder::DeleteGame(char *pPlayer, char *pSaveName)
{
	char drive[4];
	char folder[SAVEPATH_LEN];
	char relFolder[SAVEPATH_LEN];
	char dir[_MAX_DIR];
	char path[SAVEPATH_LEN];

	int nResult = GetGamePath(drive, dir);
	if(nResult)
		return nResult;

	_snprintf(folder, SAVEPATH_LEN-1, "%s%ssave\\%s\\%s", drive, dir, pPlayer, pSaveName);
	if(_access(folder, 0) == -1)
		return SAVEFOLDER_NOGAME;

	GetRelativeFolder(pSaveName, relFolder, SAVEPATH_LEN-1);
	// Retail does not free the list.
	FileEntry *pList = g_pGameDE->GetFileList(relFolder);
	if(pList)
	{
		FileEntry *pFile = pList;
		while(pFile)
		{
			_snprintf(path, SAVEPATH_LEN-1, "%s\\%s", folder, pFile->m_pBaseFilename);
			if(pFile->m_Type == TYPE_FILE && remove(path) == -1)
#ifdef KISSSRC_MODERN
			{
				g_pGameDE->FreeFileList(pList);
				return SAVEFOLDER_CANNOTDELETE;
			}
#else
				return SAVEFOLDER_CANNOTDELETE;
#endif
			pFile = pFile->m_pNext;
		}
#ifdef KISSSRC_MODERN
		g_pGameDE->FreeFileList(pList);
#endif
	}

	return _rmdir(folder) == -1 ? SAVEFOLDER_CANNOTDELETEFOLDER : SAVEFOLDER_OK;
}


// Asks the server to start a level. Without pWorld, it is the level of the saved game.
int SaveFolder::StartLevel(char *pSaveName, char *pWorld, int nMode, int nUnused)
{
	char drive[4];
	char dir[_MAX_DIR];
	char path[SAVEPATH_LEN];		// Retail does not use it.

	GetGamePath(drive, dir);
	_snprintf(path, SAVEPATH_LEN-1, "%s%s%s\\%s\\", drive, dir, m_Player, pSaveName);

	SaveFile file;
	if(!pWorld)
	{
		if(!file.Load(pSaveName, m_Player, (int)pWorld, 4))
			return SAVEFOLDER_CANNOTLOAD;
		pWorld = file.m_Info.m_LastWorld;
		strncpy(m_Unknown10c, file.m_Info.m_LastWorld, SAVEPATH_LEN-1);
		m_Unknown10c[SAVEPATH_LEN-1] = 0;
	}
	else
	{
		strncpy(m_Unknown10c, pWorld, SAVEPATH_LEN-1);
		m_Unknown10c[SAVEPATH_LEN-1] = 0;
	}

	if(!pWorld)
		return SAVEFOLDER_NOWORLD;

	if(!pSaveName)
		pSaveName = "AutoSave";
	if(stricmp(pSaveName, "__LastSave") != 0)
		file.CopyToLastSave(pSaveName, m_Player);

	SendLoadGame(m_Player, pSaveName, m_Unknown10c, nMode);
	return SAVEFOLDER_OK;
}


void SaveFolder::GetRelativeFolder(char *pSaveName, char *pBuf, int nLen)
{
	_snprintf(pBuf, nLen, "save\\%s\\%s", m_Player, pSaveName);
}
#endif  // CLIENTSHELL


void SaveFolder::GetFolder(char *pSaveName, char *pBuf, int nLen)
{
	char drive[4];
	char dir[_MAX_DIR];

	GetGamePath(drive, dir);
	_snprintf(pBuf, nLen, "%s%ssave\\%s\\%s", drive, dir, m_Player, pSaveName);
}


#ifdef CLIENTSHELL
// 0x200aeb90. No function calls it.
DBOOL GetFullPath(char *pName, char *pBuf, int nLen)
{
	return g_pClientDE->GetFullFilename(pName, pBuf, nLen) == LT_OK;
}
#endif


// ----------------------------------------------------------------------- //
//	PlayerStats and SaveItemList   [0x100d00a0 to 0x100d0580]
// ----------------------------------------------------------------------- //

void PlayerStats::Init()
{
	m_nPlayerArmor = 0;
	m_fHealth = 0.0f;
	m_nWeapon = 0;
	LevelStats::Init();
}


void PlayerStats::CopyPlayer(PlayerStats *pOther)
{
	LevelStats::Copy(pOther);
	m_nPlayerArmor = pOther->m_nPlayerArmor;
	m_fHealth = pOther->m_fHealth;
	m_nWeapon = pOther->m_nWeapon;

	m_Items.Clear();
	for(SaveItem *pItem = pOther->m_Items.m_pFirst; pItem; pItem = pItem->m_pNext)
		m_Items.Add(pItem->m_nID, pItem->m_nCount);
}


SaveItem* SaveItemList::Add(int nID, int nCount)
{
	SaveItem *pItem = new SaveItem;
	if(!pItem)
		return 0;

	AddFirst(pItem);
	pItem->m_nID = nID;
	pItem->m_nCount = nCount;
	return pItem;
}


void PlayerStats::ClearItems()
{
	m_Items.Clear();
}


bool PlayerStats::WriteFile(HANDLE hFile)
{
	LevelStats::WriteFile(hFile);

	if(!g_SaveIO.WriteDWord(hFile, m_nPlayerArmor))
	{
		ConsolePrintf("Error writing save world object armor flags.");
		return false;
	}

	if(!g_SaveIO.WriteFloat(hFile, m_fHealth))
	{
		ConsolePrintf("Error writing save world object health.");
		return false;
	}

	if(!g_SaveIO.WriteByte(hFile, m_nWeapon))
	{
		ConsolePrintf("Error writing save world object selected weapon.");
		return false;
	}

	g_SaveIO.WriteInt(hFile, m_Items.m_nItems);
	for(SaveItem *pItem = m_Items.m_pFirst; pItem; pItem = pItem->m_pNext)
	{
		if(!g_SaveIO.WriteByte(hFile, pItem->m_nID))
		{
			ConsolePrintf("Error writing save world object item type.");
			return false;
		}

		if(!g_SaveIO.WriteInt(hFile, pItem->m_nCount))
		{
			ConsolePrintf("Error writing save world object item count.");
			return false;
		}
	}

	return true;
}


bool PlayerStats::ReadFile(HANDLE hFile)
{
	LevelStats::ReadFile(hFile);

	if(!g_SaveIO.ReadDWord(hFile, &m_nPlayerArmor))
	{
		ConsolePrintf("Error reading save world object armor flags.");
		return false;
	}

	if(!g_SaveIO.ReadFloat(hFile, &m_fHealth))
	{
		ConsolePrintf("Error reading save world object health.");
		return false;
	}

	DBYTE nWeapon;
	if(!g_SaveIO.ReadByte(hFile, &nWeapon))
	{
		ConsolePrintf("Error reading save world object selected weapon.");
		return false;
	}
	m_nWeapon = nWeapon;

	m_Items.Clear();

	int nItems = 0;
	if(!g_SaveIO.ReadInt(hFile, &nItems))
	{
		ConsolePrintf("Error reading save world object num items.");
		return false;
	}

	for(; nItems > 0; nItems--)
	{
		DBYTE nID;
		int nCount;

		if(!g_SaveIO.ReadByte(hFile, &nID))
		{
			ConsolePrintf("Error reading save world object item type.");
			return false;
		}

		if(!g_SaveIO.ReadInt(hFile, &nCount))
		{
			ConsolePrintf("Error reading save world object item count.");
			return false;
		}

		m_Items.Add(nID, nCount);
	}

	return true;
}


int PlayerStats::GetSize()
{
	int nSize = LevelStats::GetSize() + 13;
	nSize += m_Items.m_nItems * 4 + m_Items.m_nItems;
	return nSize;
}


#ifndef CLIENTSHELL
void PlayerStats::Write(HMESSAGEWRITE hWrite)
{
	LevelStats::Write(hWrite);
	g_pGameDE->WriteToMessageDWord(hWrite, m_nPlayerArmor);
	SaveFloat(hWrite, m_fHealth);
	g_pGameDE->WriteToMessageByte(hWrite, m_nWeapon);
	m_Items.Write(hWrite);
}


void PlayerStats::Read(HMESSAGEREAD hRead)
{
	LevelStats::Read(hRead);
	m_nPlayerArmor = g_pGameDE->ReadFromMessageDWord(hRead);
	m_fHealth = g_pGameDE->ReadFromMessageFloat(hRead);
	m_nWeapon = g_pGameDE->ReadFromMessageByte(hRead);
	m_Items.Read(hRead);
}
#endif  // CLIENTSHELL


// ----------------------------------------------------------------------- //
//	SaveWorld   [0x100d0580 to 0x100d08f0]
// ----------------------------------------------------------------------- //

void SaveWorld::Init()
{
	m_Stats0.Init();
	m_Stats1.Init();
	m_Stats2.Init();
	m_World[0] = 0;
}


void SaveWorld::Copy(SaveWorld *pOther)
{
	m_Stats0.CopyPlayer(&pOther->m_Stats0);
	m_Stats1.CopyPlayer(&pOther->m_Stats1);
	m_Stats2.CopyPlayer(&pOther->m_Stats2);
	CopyPathName(m_World, pOther->m_World);
}


void SaveWorld::ClearItems()
{
	m_Stats0.ClearItems();
	m_Stats1.ClearItems();
	m_Stats2.ClearItems();
}


bool SaveWorld::WriteFile(HANDLE hFile)
{
	if(!g_SaveIO.WriteRaw(hFile, "KEW", 3))
	{
		ConsolePrintf("Error writing save level object tag.");
		return false;
	}

	if(!g_SaveIO.WriteRaw(hFile, m_World, MAX_WORLDNAME))
	{
		ConsolePrintf("Error writing save world object world name.");
		return false;
	}

	m_Stats0.WriteFile(hFile);
	m_Stats1.WriteFile(hFile);
	m_Stats2.WriteFile(hFile);

	if(!g_SaveIO.WriteRaw(hFile, "END", 3))
	{
		ConsolePrintf("Error writing END tag.");
		return false;
	}

	return true;
}


bool SaveWorld::ReadFile(HANDLE hFile)
{
	char tag[4];

	if(!g_SaveIO.ReadRaw(hFile, tag, 3))
	{
		ConsolePrintf("Error reading save level object tag.");
		return false;
	}

	if(!g_SaveIO.ReadRaw(hFile, m_World, MAX_WORLDNAME))
	{
		ConsolePrintf("Error reading save world object world name.");
		return false;
	}

	m_Stats0.ReadFile(hFile);
	m_Stats1.ReadFile(hFile);
	m_Stats2.ReadFile(hFile);

	if(!g_SaveIO.ReadRaw(hFile, tag, 3))
	{
		ConsolePrintf("Error reading end of level tag.");
		return false;
	}

	return true;
}


int SaveWorld::GetSize()
{
	int nSize = m_Stats0.GetSize();
	nSize += m_Stats1.GetSize();
	nSize += m_Stats2.GetSize();
	return nSize + MAX_WORLDNAME + 6;
}


#ifndef CLIENTSHELL
void SaveWorld::Write(HMESSAGEWRITE hWrite)
{
	m_Stats0.Write(hWrite);
	m_Stats1.Write(hWrite);
	m_Stats2.Write(hWrite);
	g_pGameDE->WriteToMessageString(hWrite, m_World);
}


void SaveWorld::Read(HMESSAGEREAD hRead)
{
	m_Stats0.Read(hRead);
	m_Stats1.Read(hRead);
	m_Stats2.Read(hRead);
	char *pWorld = g_pGameDE->ReadFromMessageString(hRead);
	strncpy(m_World, pWorld, MAX_WORLDNAME-1);
	m_World[MAX_WORLDNAME-1] = 0;
}
#endif  // CLIENTSHELL


// ----------------------------------------------------------------------- //
//	SaveWorldList, SaveGameInfo   [0x100d08f0 to 0x100d09d0]
// ----------------------------------------------------------------------- //

#ifdef CLIENTSHELL
CSaveWorldItem* SaveWorldList::Find(SaveWorld *pWorld)
{
	char name[256];
	_splitpath(pWorld->m_World, 0, 0, name, 0);

	for(CSaveWorldItem *pItem = m_pFirst; pItem; pItem = pItem->m_pNext)
	{
		char itemName[256];
		_splitpath(pItem->m_World, 0, 0, itemName, 0);
		if(stricmp(name, itemName) == 0)
			return pItem;
	}

	return 0;
}
#endif  // CLIENTSHELL


CSaveWorldItem* SaveWorldList::Find(char *pWorld)
{
	if(!pWorld)
		return 0;

	char name[256];
	_splitpath(pWorld, 0, 0, name, 0);

	for(CSaveWorldItem *pItem = m_pFirst; pItem; pItem = pItem->m_pNext)
	{
		char itemName[256];
		_splitpath(pItem->m_World, 0, 0, itemName, 0);
		if(stricmp(name, itemName) == 0)
			return pItem;
	}

	return 0;
}


bool SaveGameInfo::Read(HANDLE hFile)
{
	if(!g_SaveIO.ReadRaw(hFile, m_LastWorld, MAX_WORLDNAME))
	{
		ConsolePrintf("Failed to read game info last world.");
		return false;
	}

	return true;
}


bool SaveGameInfo::Write(HANDLE hFile)
{
	if(!g_SaveIO.WriteRaw(hFile, m_LastWorld, MAX_WORLDNAME))
	{
		ConsolePrintf("Failed to write game info last world.");
		return false;
	}

	return true;
}


#ifdef CLIENTSHELL
void SaveGameInfo::SetLastWorld(char *pWorld)
{
	CopyPathName(m_LastWorld, pWorld);
}
#endif  // CLIENTSHELL


// ----------------------------------------------------------------------- //
//	ROUTINE:	SaveFile::Save   [0x100d0c00]
// ----------------------------------------------------------------------- //

SaveFile::SaveFile()
{
}


SaveFile::~SaveFile()
{
	Free();
}


void SaveFile::Free()
{
	m_Directory.Clear();
	m_Worlds.Clear();
}


bool SaveFile::Save(char *pSaveName, char *pPlayer, char *pWorld, int nUnused)
{
	SaveFolder folder(pPlayer);

	if(folder.Prepare(pSaveName))
	{
		ConsolePrintf("Save Game Error: error creating save directory!");
		return false;
	}

	char dir[SAVEPATH_LEN];
	char path[SAVEPATH_LEN];
	folder.GetFolder(pSaveName, dir, SAVEPATH_LEN-1);
	_snprintf(path, SAVEPATH_LEN-1, "%s\\gameinfo.nmc", dir);

	if(_access(path, 0) == 0 && !DeleteFile(path))
	{
		ConsolePrintf("Save Game Error: could not remove gameinfo.nmc!");
		return false;
	}

	CopyPathName(m_Info.m_LastWorld, pWorld);
	WriteFile(path);
	CopyToLastSave(pSaveName, pPlayer);
	return true;
}


bool SaveFile::Load(char *pSaveName, char *pPlayer, int nUnused1, int nUnused2)
{
	SaveFolder folder(pPlayer);

	char dir[SAVEPATH_LEN];
	char path[SAVEPATH_LEN];
	folder.GetFolder(pSaveName, dir, SAVEPATH_LEN-1);
	_snprintf(path, SAVEPATH_LEN-1, "%s\\gameinfo.nmc", dir);

	if(!ReadFile(path))
		return false;

	if(!m_Worlds.m_pFirst)
	{
		ConsolePrintf("No save world objects in save file.");
		return false;
	}

	return true;
}


DBYTE SaveFile::CopyToLastSave(char *pSaveName, char *pPlayer)
{
	SaveFolder folder(pPlayer);

	char lastDir[SAVEPATH_LEN];
	char dir[SAVEPATH_LEN];
	char path[SAVEPATH_LEN];
	char lastPath[SAVEPATH_LEN];
	folder.GetFolder(pSaveName, dir, SAVEPATH_LEN-1);
	_snprintf(path, SAVEPATH_LEN-1, "%s\\gameinfo.nmc", dir);

	folder.GetFolder("__LastSave", lastDir, SAVEPATH_LEN-1);
	if(_access(lastDir, 0) == -1 && _mkdir(lastDir) == -1)
	{
		ConsolePrintf("Could not create %s directory.", "__LastSave");
		return false;
	}

	_snprintf(lastPath, SAVEPATH_LEN-1, "%s\\gameinfo.nmc", lastDir);
	return (DBYTE)CopyFile(path, lastPath, FALSE);
}


bool SaveFile::ReadFile(char *pPath)
{
	HANDLE hFile = CreateFile(pPath, GENERIC_READ, 0, 0, OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, 0);
	if(hFile == INVALID_HANDLE_VALUE)
	{
		ConsolePrintf("Failed to open save file %s.", pPath);
		return false;
	}

	if(!m_Header.Read(hFile))
	{
		CloseHandle(hFile);
		return false;
	}

	bool bResult;
	if(m_Header.m_nVersion != 0)
	{
		ConsolePrintf("Tried to read unknown save version!");
		bResult = false;
	}
	else
		bResult = Read(hFile);

	CloseHandle(hFile);
	return bResult;
}


bool SaveFile::WriteFile(char *pPath)
{
	HANDLE hFile = CreateFile(pPath, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
	if(hFile == INVALID_HANDLE_VALUE)
	{
		ConsolePrintf("Error opening file %s for writing. No game was saved!", pPath);
		return false;
	}

	bool bResult = Write(hFile);
	CloseHandle(hFile);
	return bResult;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	SaveFile::Read   [0x100d1100]
// ----------------------------------------------------------------------- //

bool SaveFile::Read(HANDLE hFile)
{
	SetFilePointer(hFile, m_Header.m_nDirOffset, 0, FILE_BEGIN);
	if(!m_Directory.Read(hFile))
		return false;

	m_Worlds.Clear();

	SaveDirEntry *pEntry = m_Directory.m_pFirst;
	SetFilePointer(hFile, pEntry->m_nOffset, 0, FILE_BEGIN);
	bool bInfo = false;

	while(pEntry)
	{
		switch(pEntry->m_nType)
		{
			case SAVEENTRY_GAMEINFO:
			{
				if(!m_Info.Read(hFile))
					return false;
				bInfo = true;
				break;
			}

			case SAVEENTRY_WORLD:
			{
				CSaveWorldItem *pItem = new CSaveWorldItem;
				if(!pItem)
				{
					ConsolePrintf("Could not allocate memory for new CSaveWorldItem.");
					return false;
				}
				if(!pItem->ReadFile(hFile))
				{
					delete pItem;
					return false;
				}
				m_Worlds.AddFirst(pItem);
				break;
			}

			default:
			{
				ConsolePrintf("Unknown directory entry type.");
				return false;
			}
		}
		pEntry = pEntry->m_pNext;
	}

	if(!bInfo)
	{
		ConsolePrintf("No game info in save file.");
		return false;
	}

	return true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	SaveFile::Write   [0x100d1450]
//
//	NOTE:		The name of an entry has room for 32 characters only.
// ----------------------------------------------------------------------- //

bool SaveFile::Write(HANDLE hFile)
{
	m_Header.Init();
	SetFilePointer(hFile, 0, 0, FILE_BEGIN);
	if(!m_Header.Write(hFile))
		return false;

	m_Directory.Clear();
	DDWORD nOffset = SetFilePointer(hFile, 0, 0, FILE_CURRENT);

	SaveDirEntry *pEntry = new SaveDirEntry;
	if(!pEntry)
	{
		ConsolePrintf("Could not allocate game info directory entry.");
		return false;
	}

	pEntry->m_nType = SAVEENTRY_GAMEINFO;
	pEntry->m_nSize = MAX_WORLDNAME;
	pEntry->m_nOffset = nOffset;
	nOffset += MAX_WORLDNAME;
	m_Directory.AddLast(pEntry);
	if(!m_Info.Write(hFile))
		return false;

	for(CSaveWorldItem *pItem = m_Worlds.m_pFirst; pItem; pItem = pItem->m_pNext)
	{
		pEntry = new SaveDirEntry;
		if(!pEntry)
		{
			ConsolePrintf("Could not allocate save world object directory entry.");
			return false;
		}

		pEntry->m_nType = SAVEENTRY_WORLD;
		pEntry->m_nSize = pItem->GetSize();
		pEntry->m_nOffset = nOffset;
		_splitpath(pItem->m_World, 0, 0, pEntry->m_Name, 0);
		m_Directory.AddLast(pEntry);
		nOffset += pEntry->m_nSize;
		if(!pItem->WriteFile(hFile))
			return false;
	}

	m_Header.m_nDirOffset = nOffset;
	SetFilePointer(hFile, 0, 0, FILE_CURRENT);
	SetFilePointer(hFile, 0, 0, FILE_BEGIN);
	if(!m_Header.Write(hFile))
		return false;

	SetFilePointer(hFile, nOffset, 0, FILE_BEGIN);
	if(!m_Directory.Write(hFile))
		return false;

	SetEndOfFile(hFile);
	return true;
}


#ifndef CLIENTSHELL
void SaveItemList::Write(HMESSAGEWRITE hWrite)
{
	g_pGameDE->WriteToMessageDWord(hWrite, m_nItems);

	SaveItem *pItem = m_pFirst;
	for(int i=0; i < m_nItems; i++)
	{
		g_pGameDE->WriteToMessageByte(hWrite, pItem->m_nID);
		g_pGameDE->WriteToMessageDWord(hWrite, pItem->m_nCount);
		pItem = pItem->m_pNext;
	}
}


void SaveItemList::Read(HMESSAGEREAD hRead)
{
	DDWORD nItems = g_pGameDE->ReadFromMessageDWord(hRead);
	if(!nItems)
		return;

	for(DDWORD i=0; i < nItems; i++)
	{
		DBYTE nID = g_pGameDE->ReadFromMessageByte(hRead);
		int nCount = g_pGameDE->ReadFromMessageDWord(hRead);
		Add(nID, nCount);
	}
}
#endif  // CLIENTSHELL


#ifdef CLIENTSHELL
// The start values of a saved game of the player.
bool ReadSaveInfo(char *pName, int *pRealm, int *pCharacter, int *pDifficulty)
{
	SaveFile file;

	if(!file.Load(pName, g_pSettings->m_Group0444[1].m_Text, 0, 4))
		return false;

	SaveWorldList *pWorlds = &file.m_Worlds;
	if(!pWorlds)
		return false;

	CSaveWorldItem *pItem = pWorlds->Find(file.m_Info.m_LastWorld);
	if(!pItem)
		return false;

	*pCharacter = pItem->m_Stats0.m_nCharacter;
	*pRealm = pItem->m_Stats0.m_nRealm;
	*pDifficulty = pItem->m_Stats0.m_nDifficulty;
	return true;
}
#endif  // CLIENTSHELL
