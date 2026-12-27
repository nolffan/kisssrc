// SaveFile.h -- the file "gameinfo.nmc" of a saved game, and the folder of the saved games.
//
// object.lto 0x100cf510 to 0x100d1770. CSaveWorldItem is in a string of the
// retail binary. The other names are ours.

#ifndef __SAVEFILE_H__
#define __SAVEFILE_H__

#include <windows.h>
#include "LevelStats.h"
#include "StrCopy.h"

#define SAVEPATH_LEN		260

// Reads and writes values. Each function gives false if it fails.
class SaveIO
{
	public:

		// object.lto has one copy of the functions with the same code.
		bool		WriteFloat(HANDLE hFile, float fVal);				// 0x100cf610, 0x200ada10
		bool		ReadFloat(HANDLE hFile, float *pVal);				// 0x100cf510, 0x200ada40
		bool		WriteByte(HANDLE hFile, DBYTE nVal);				// 0x100cf560, 0x200ada90
		bool		ReadByte(HANDLE hFile, DBYTE *pVal);				// 0x100cf590, 0x200adac0
		bool		WriteInt(HANDLE hFile, int nVal);					// 0x100cf610, 0x200adb00
		bool		ReadInt(HANDLE hFile, int *pVal);					// 0x100cf5d0, 0x200adb30
		bool		WriteWord(HANDLE hFile, D_WORD nVal);				// 0x200adb70: no function calls it
		bool		ReadWord(HANDLE hFile, D_WORD *pVal);				// 0x200adba0: no function calls it
		bool		WriteLong(HANDLE hFile, long nVal);					// 0x100cf610, 0x200adbf0
		bool		ReadLong(HANDLE hFile, long *pVal);					// 0x100cf5d0, 0x200adc20
		bool		WriteDWord(HANDLE hFile, DDWORD nVal);				// 0x100cf610, 0x200adc60
		bool		ReadDWord(HANDLE hFile, DDWORD *pVal);				// 0x100cf5d0, 0x200adc90
		bool		WriteRaw(HANDLE hFile, void *pData, DDWORD nLen);	// 0x100cf640, 0x200adcd0
		bool		ReadRaw(HANDLE hFile, void *pData, DDWORD nLen);	// 0x100cf680, 0x200add10
};

extern SaveIO	g_SaveIO;			// 0x1015b4e4


// A list of nodes. The new node becomes the first node.
template<class T>
class SaveList
{
	public:

				SaveList()			{m_pFirst = 0; m_nItems = 0;}
				~SaveList()			{Clear();}

		void Clear()
		{
			T *pItem = m_pFirst;
			while(pItem)
			{
				T *pNext = pItem->m_pNext;
				delete pItem;
				m_nItems--;
				pItem = pNext;
			}
			m_pFirst = 0;
		}

		void AddFirst(T *pItem)
		{
			if(!m_pFirst)
			{
				m_pFirst = pItem;
				m_nItems = 1;
			}
			else
			{
				pItem->m_pNext = m_pFirst;
				m_pFirst = pItem;
				m_nItems++;
			}
		}

		T		*m_pFirst;			// +0x00
		int		m_nItems;			// +0x04
};


// The first 0x100 bytes of the file.
class SaveHeader
{
	public:

					SaveHeader()		{Init();}

		void		Init()
		{
			strcpy(m_Tag, "NMC");
			m_nVersion = 0;
			m_nDirOffset = 0x100;
		}

		bool		Write(HANDLE hFile);			// 0x100cf6c0, 0x200add50
		bool		Read(HANDLE hFile);				// 0x100cf770, 0x200ade00

		char		m_Tag[4];			// +0x00: "NMC"
		DDWORD		m_nVersion;			// +0x04
		DDWORD		m_nDirOffset;		// +0x08
		DBYTE		m_Padding[0xf4];	// +0x0c
};


enum SaveEntryType
{
	SAVEENTRY_GAMEINFO,
	SAVEENTRY_WORLD,
	SAVEENTRY_NONE
};

// The size is 0x30.
class SaveDirEntry
{
	public:

					SaveDirEntry()
					{
						m_nOffset = 0;
						m_nSize = 0;
						m_nType = SAVEENTRY_NONE;
						m_pNext = 0;
					}

		bool		Write(HANDLE hFile);			// 0x100cf850, 0x200adee0
		bool		Read(HANDLE hFile);				// 0x100cf900, 0x200adf90

		char		m_Name[32];			// +0x00
		DDWORD		m_nOffset;			// +0x20
		DDWORD		m_nSize;			// +0x24
		int			m_nType;			// +0x28: SAVEENTRY_
		SaveDirEntry	*m_pNext;		// +0x2c
};


class SaveDirectory
{
	public:

					SaveDirectory()		{m_pFirst = 0; m_nEntries = 0;}
					~SaveDirectory()	{Clear();}

		void Clear()
		{
			SaveDirEntry *pEntry = m_pFirst;
			while(pEntry)
			{
				SaveDirEntry *pNext = pEntry->m_pNext;
				delete pEntry;
				pEntry = pNext;
			}
			m_nEntries = 0;
			m_pFirst = 0;
		}

		void AddLast(SaveDirEntry *pEntry)
		{
			if(!m_pFirst)
			{
				pEntry->m_pNext = m_pFirst;
				m_pFirst = pEntry;
			}
			else
			{
				SaveDirEntry *pLast = m_pFirst;
				while(pLast->m_pNext)
					pLast = pLast->m_pNext;
				pLast->m_pNext = pEntry;
				pEntry->m_pNext = 0;
			}
			m_nEntries++;
		}

		bool		Write(HANDLE hFile);			// 0x100cf9c0, 0x200ae050
		bool		Read(HANDLE hFile);				// 0x100cfa40

		SaveDirEntry	*m_pFirst;		// +0x00
		DDWORD		m_nEntries;			// +0x04
};


// The size is 0x88.
struct SaveFolderNode
{
					SaveFolderNode()	{m_pNext = 0; m_nType = 1;}

	char			m_Name[0x7f];
	int				m_nType;			// +0x80
	SaveFolderNode	*m_pNext;			// +0x84
};

// The results of the functions of SaveFolder.
enum
{
	SAVEFOLDER_OK				= 0,
	SAVEFOLDER_NONAME			= 1,
	SAVEFOLDER_NOGAME			= 4,
	SAVEFOLDER_EXISTS			= 6,
	SAVEFOLDER_NOGAMEFOLDER		= 7,
	SAVEFOLDER_NOSAVEFOLDER		= 8,
	SAVEFOLDER_NOPLAYERFOLDER	= 9,
	SAVEFOLDER_NOGAMESAVEFOLDER	= 10,
	SAVEFOLDER_CANNOTDELETE		= 11,
	SAVEFOLDER_CANNOTDELETEFOLDER	= 12,
	SAVEFOLDER_CANNOTLOAD		= 13,
	SAVEFOLDER_NOWORLD			= 14
};

// The folder of the saved games of one player, and the names of these games.
// The size is 0x210.
class SaveFolder
{
	public:

					SaveFolder(char *pPlayer);						// 0x100cfb60, 0x200ae2f0
					~SaveFolder();									// 0x100cfbf0, 0x200ae340

		int			SetPlayer(char *pPlayer);						// 0x100cfc70, 0x200ae3c0
		SaveFolderNode*	Add(int nType, char *pName);				// 0x100cfd30, 0x20020f40
		int			GetGamePath(char *pDrive, char *pDir);			// 0x100cfdc0, 0x200ae480
		int			CreatePlayerFolder(char *pPlayer);				// 0x100cfe20, 0x200ae4e0
		int			Prepare(char *pSaveName);						// 0x100cffa0, 0x200ae6c0
		void		GetFolder(char *pSaveName, char *pBuf, int nLen);	// 0x100d0040

		// These are only in cshell.dll.
		bool		HasGame(char *pSaveName);						// 0x200ae660
		int			SaveGame(char *pSaveName, bool bReplace, int nUnknown);	// 0x200ae760
		int			DeleteGame(char *pPlayer, char *pSaveName);		// 0x200ae840
		int			StartLevel(char *pSaveName, char *pWorld, int nMode, int nUnused);	// 0x200ae970
		void		GetRelativeFolder(char *pSaveName, char *pBuf, int nLen);	// 0x200aeb00

		SaveList<SaveFolderNode>	m_List;		// +0x00
		char		m_Player[SAVEPATH_LEN];			// +0x08
		char		m_Unknown10c[SAVEPATH_LEN];		// +0x10c
};


// The type and the number of an item. The size is 0xc.
struct SaveItem
{
				SaveItem()		{m_pNext = 0;}

	int			m_nID;				// +0x00
	int			m_nCount;			// +0x04
	SaveItem	*m_pNext;			// +0x08
};

class SaveItemList
{
	public:

					SaveItemList()		{m_pFirst = 0; m_nItems = 0;}
					~SaveItemList()		{Clear();}				// 0x200af620

		void Clear()
		{
			SaveItem *pItem = m_pFirst;
			while(pItem)
			{
				SaveItem *pNext = pItem->m_pNext;
				delete pItem;
				m_nItems--;
				pItem = pNext;
			}
			m_pFirst = 0;
		}

		void AddFirst(SaveItem *pItem)
		{
			if(!m_pFirst)
			{
				m_pFirst = pItem;
				m_nItems = 1;
			}
			else
			{
				pItem->m_pNext = m_pFirst;
				m_pFirst = pItem;
				m_nItems++;
			}
		}

		SaveItem*	Add(int nID, int nCount);		// 0x100d0150, 0x200aec70
		void		Write(HMESSAGEWRITE hWrite);	// 0x100d16b0
		void		Read(HMESSAGEREAD hRead);		// 0x100d1710

		SaveItem	*m_pFirst;			// +0x00
		int			m_nItems;			// +0x04
};


// The statistics of a level, and the state of the player. The size is 0x200.
class PlayerStats : public LevelStats
{
	public:

						PlayerStats()		{Init();}				// 0x100d13f0, 0x200b0060
						~PlayerStats()		{}						// 0x100d0a30, 0x200af650

		virtual void	Init();										// 0x100d00a0, 0x200aebc0
		virtual int		GetSize();									// 0x100d04a0, 0x200aefc0
#ifndef CLIENTSHELL
		virtual void	Write(HMESSAGEWRITE hWrite);				// 0x100d04c0
		virtual void	Read(HMESSAGEREAD hRead);					// 0x100d0520
#endif
		virtual void	CopyPlayer(PlayerStats *pOther);			// 0x100d00c0, 0x200aebe0
		virtual void	ClearItems();								// 0x100d01b0, 0x200aecd0

		bool			WriteFile(HANDLE hFile);					// 0x100d0200, 0x200aed20
		bool			ReadFile(HANDLE hFile);						// 0x100d0310, 0x200aee30

		DDWORD			m_nPlayerArmor;		// +0x1ec
		float			m_fHealth;			// +0x1f0
		int				m_nWeapon;			// +0x1f4
		SaveItemList	m_Items;			// +0x1f8
};


// The data of one level. The size is 0x684.
class SaveWorld
{
	public:

						SaveWorld()			{Init();}
						~SaveWorld()		{}						// 0x100d0a80, 0x200af6f0

		virtual void	Init();										// 0x100d0580, 0x200aefe0
		virtual void	Copy(SaveWorld *pOther);					// 0x100d05c0
		virtual void	ClearItems();								// 0x100d0660
		virtual int		GetSize();									// 0x100d0800, 0x200af260
#ifndef CLIENTSHELL
		virtual void	Write(HMESSAGEWRITE hWrite);				// 0x100d0840
		virtual void	Read(HMESSAGEREAD hRead);					// 0x100d0890
#endif

		bool			WriteFile(HANDLE hFile);					// 0x100d06a0, 0x200af100
		bool			ReadFile(HANDLE hFile);						// 0x100d0750, 0x200af1b0

		char			m_World[MAX_WORLDNAME];	// +0x04
		PlayerStats		m_Stats0;				// +0x84
		PlayerStats		m_Stats1;				// +0x284
		PlayerStats		m_Stats2;				// +0x484
};

class CSaveWorldItem : public SaveWorld
{
	public:

						CSaveWorldItem()	{m_pNext = 0;}

		CSaveWorldItem	*m_pNext;			// +0x684
};


class SaveWorldList
{
	public:

					SaveWorldList()			{m_pFirst = 0; m_nItems = 0;}
					~SaveWorldList()		{Clear();}

		void Clear()
		{
			CSaveWorldItem *pItem = m_pFirst;
			while(pItem)
			{
				CSaveWorldItem *pNext = pItem->m_pNext;
				delete pItem;
				pItem = pNext;
			}
			m_nItems = 0;
			m_pFirst = 0;
		}

		void AddFirst(CSaveWorldItem *pItem)
		{
			pItem->m_pNext = m_pFirst;
			m_pFirst = pItem;
			m_nItems++;
		}

		CSaveWorldItem*	Find(char *pWorld);			// 0x100d08f0, 0x200af320
		CSaveWorldItem*	Find(SaveWorld *pWorld);	// 0x200af2a0: only cshell.dll has it

		CSaveWorldItem	*m_pFirst;			// +0x00
		int			m_nItems;				// +0x04
};


class SaveGameInfo
{
	public:

					SaveGameInfo()			{m_LastWorld[0] = 0;}

		void		Init()										// 0x100f1b30
		{
			m_fTime = g_pGameDE->GetTime();
			m_Unknown80 = 0;
			m_LastWorld[0] = 0;
		}

		bool		Read(HANDLE hFile);				// 0x100d0970, 0x200af3a0
		bool		Write(HANDLE hFile);			// 0x100d09a0, 0x200af3d0
		void		SetLastWorld(char *pWorld);		// 0x200af400: only cshell.dll has it

		char		m_LastWorld[MAX_WORLDNAME];
		int			m_Unknown80;
		float		m_fTime;				// +0x84
};


// The size is 0x198.
class SaveFile
{
	public:

					SaveFile();						// 0x100d09d0, 0x200af450
					~SaveFile();					// 0x200af4b0

		void		Free();							// 0x100d0b80, 0x200af7f0

		void Clear()
		{
			m_Worlds.Clear();
			m_Info.Init();
			m_Directory.Clear();
			m_Header.Init();
		}

		// The data of a level. Makes it if there is none.
		CSaveWorldItem* AddWorld(char *pWorld)					// 0x100f1b50
		{
			CSaveWorldItem *pItem = m_Worlds.Find(pWorld);
			if(!pItem)
			{
				pItem = new CSaveWorldItem;
				if(!pItem)
					return 0;
				CopyPathName(pItem->m_World, pWorld);
				m_Worlds.AddFirst(pItem);
			}
			return pItem;
		}

		bool		Save(char *pSaveName, char *pPlayer, char *pWorld, int nUnused);	// 0x100d0c00, 0x200af870
		bool		Load(char *pSaveName, char *pPlayer, int nUnused1, int nUnused2);	// 0x100d0d80, 0x200af9f0
		DBYTE		CopyToLastSave(char *pSaveName, char *pPlayer);		// 0x100d0e90, 0x200afb00
		bool		ReadFile(char *pPath);			// 0x100d1000, 0x200afc70
		bool		WriteFile(char *pPath);			// 0x100d10a0, 0x200afd10
		bool		Read(HANDLE hFile);				// 0x100d1100, 0x200afd70
		bool		Write(HANDLE hFile);			// 0x100d1450, 0x200b00c0

		SaveHeader		m_Header;		// +0x00
		SaveDirectory	m_Directory;	// +0x100
		SaveGameInfo	m_Info;			// +0x108
		SaveWorldList	m_Worlds;		// +0x190
};

// These are only in cshell.dll.
void	SendSaveGame(char *pPlayer, char *pSaveName, int nUnknown);				// 0x200ae1f0
void	SendLoadGame(char *pPlayer, char *pSaveName, char *pWorld, int nMode);	// 0x200ae260
bool	ReadSaveInfo(char *pName, int *pRealm, int *pCharacter, int *pDifficulty);	// 0x200b0320

#endif  // __SAVEFILE_H__
