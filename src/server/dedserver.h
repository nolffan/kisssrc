//------------------------------------------------------------------
//
//	FILE	  : dedserver.h
//
//	PURPOSE	  : CDedServer, which loads server.dll and runs the game. The
//              names are ours: retail has no symbols.
//
//------------------------------------------------------------------

#ifndef __DEDSERVER_H__
#define __DEDSERVER_H__

#include "server_interface.h"
#include "coninput.h"

#define MAX_REZ_FILES		8
#define MAX_REZ_NAME		260
#define MAX_MAP_NAME		260

// The results of CDedServer::Load
#define LOADSERVER_OK				0
#define LOADSERVER_NODLL			1
#define LOADSERVER_NOCREATEFN		2
#define LOADSERVER_NODELETEFN		3
#define LOADSERVER_NONETWORK		4
#define LOADSERVER_NOSERVICES		5
#define LOADSERVER_NOTCPIP			6


// What ServerInterface::GetShellClientInfo gives. The server shell in
// object.lto fills it in. Only the fields that dedicated.exe reads are known.
typedef struct ShellClientInfo_t
{
	char	m_sName[33];			// 0x00
	char	m_sCharacter[67];		// 0x21
	int		m_nScore;				// 0x64
	int		m_nUnknown68;			// 0x68
	int		m_nUnknown6c;			// 0x6c
	int		m_nPing;				// 0x70
	int		m_nUnknown74;			// 0x74
	int		m_nUnknown78;			// 0x78
	int		m_nUnknown7c;			// 0x7c
	int		m_nTeam;				// 0x80

}	ShellClientInfo;


class CServerHandler : public ServerAppHandler
{
public:

	virtual DRESULT ConsoleOutputFn(char *pMsg);
	virtual DRESULT OutOfMemory();
	virtual DRESULT ProcessPacket(char *pData, DDWORD dataLen, DBYTE senderAddr[4], D_WORD senderPort);
	virtual DRESULT ShellMessageFn(char *pInfo);
};


class CMapEntry
{
public:

	char		m_sName[MAX_MAP_NAME];		// 0x000
	CMapEntry	*m_pNext;					// 0x104
};


class CMapList
{
public:

	CMapList()	{ m_pHead = NULL; }
	~CMapList()	{ Term(); }

	void	Term()
	{
		CMapEntry *pMap = m_pHead;

		while (pMap)
		{
			CMapEntry *pNext = pMap->m_pNext;
			delete pMap;
			pMap = pNext;
		}

		m_pHead = NULL;
	}

	void	Load(char *sFile);

	char*	GetFirst()	{ return m_pHead ? m_pHead->m_sName : NULL; }

	int		GetNumMaps()
	{
		int nMaps = 0;

		for (CMapEntry *pMap = m_pHead; pMap; pMap = pMap->m_pNext)
			nMaps++;

		return nMaps;
	}

	void	AddHead(char *sName)
	{
		if (!sName || !*sName)
			return;

		CMapEntry *pMap = new CMapEntry;
		if (!pMap)
			return;

		_snprintf(pMap->m_sName, sizeof(pMap->m_sName) - 1, "%s", sName);
		pMap->m_pNext = m_pHead;
		m_pHead = pMap;
	}

	void	AddTail(char *sName)
	{
		if (!sName || !*sName)
			return;

		CMapEntry *pMap = new CMapEntry;
		if (!pMap)
			return;

		_snprintf(pMap->m_sName, sizeof(pMap->m_sName) - 1, "%s", sName);

		CMapEntry *pLast = NULL;
		CMapEntry *pCur = m_pHead;

		while (pCur)
		{
			pLast = pCur;
			pCur = pCur->m_pNext;
		}

		if (!pLast)
		{
			pMap->m_pNext = m_pHead;
			m_pHead = pMap;
		}
		else
		{
			pMap->m_pNext = NULL;
			pLast->m_pNext = pMap;
		}
	}

protected:

	void	ReadLine(FILE *fp, char *sBuf, int nMaxLen);

public:

	CMapEntry	*m_pHead;
};


class CDedServer
{
public:

	CDedServer()
	{
		m_hServerDLL = NULL;
		m_pCreateServerFn = NULL;
		m_pDeleteServerFn = NULL;
		m_pServer = NULL;
		m_bRunning = FALSE;
		m_nRezFiles = 0;
		memset(m_sRezFiles, 0, sizeof(m_sRezFiles));
	}

	~CDedServer()	{ Unload(); }

	int			Load(char *sDLLName);
	void		Unload();

	BOOL		Start(char *sWorld);
	BOOL		Stop();
	void		Update();

	BOOL		IsLoaded()	{ return m_pServer != NULL; }
	BOOL		IsRunning()	{ return m_bRunning; }

	void		AddRezFile(char *sFile)
	{
		if (m_nRezFiles < MAX_REZ_FILES)
		{
			_snprintf(m_sRezFiles[m_nRezFiles], MAX_REZ_NAME, "%s", sFile);
			m_nRezFiles++;
		}
	}

	void		InsertRezFile(char *sFile)
	{
		if (m_nRezFiles < MAX_REZ_FILES)
		{
			for (int i = m_nRezFiles - 1; i >= 0; i--)
				strcpy(m_sRezFiles[i + 1], m_sRezFiles[i]);

			_snprintf(m_sRezFiles[0], MAX_REZ_NAME, "%s", sFile);
			m_nRezFiles++;
		}
	}

	// Opens a file in the resource directories.
	FILE*		OpenFile(char *sFile);

	void		RunCommand(char *sFormat, ...);
	void		ExecFile(char *sFile);

	// The console variables of the server
	void		GetVar(char *sName, char *sBuf, int nBufLen);
	char*		GetVar(char *sName);
	float		GetVarFloat(char *sName);
	void		SetVar(char *sName, char *sValue);
	void		SetVar(char *sName, float fValue);
	void		SetDefaultVar(char *sName, char *sValue);
	void		SetDefaultVar(char *sName, float fValue);

	int			GetNumClients();
	BOOL		GetClient(int nClient, ClientInfo *pInfo, ShellClientInfo *pShellInfo);

	void		SendToServerShell(char *sMsg);

protected:

	void		AddResources();
	void		GetStartItems();
	void		CheckVars();

public:

	char				m_sRezFiles[MAX_REZ_FILES][MAX_REZ_NAME];	// 0x000
	int					m_nRezFiles;			// 0x820
	HINSTANCE			m_hServerDLL;			// 0x824
	CreateServerFn		m_pCreateServerFn;		// 0x828
	DeleteServerFn		m_pDeleteServerFn;		// 0x82c
	ServerInterface		*m_pServer;				// 0x830
	CServerHandler		m_Handler;				// 0x834
	BOOL				m_bRunning;				// 0x838
	CMapList			m_MapList;				// 0x83c
};

extern CDedServer g_Server;

#endif  // __DEDSERVER_H__
