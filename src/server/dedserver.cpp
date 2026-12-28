//------------------------------------------------------------------
//
//	FILE	  : dedserver.cpp
//
//	PURPOSE	  : CDedServer, which loads server.dll and runs the game.
//
//	CREATED	  : dedicated.exe 0x402a10..0x403f64
//
//------------------------------------------------------------------

// Includes....
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <direct.h>
#include <io.h>
#include "dedserver.h"
#include "netgame.h"
#include "netutil.h"
#include "gamespy.h"


extern DGUID g_AppGuid;

void InitNetGame(NetGame *pGame);


CDedServer g_Server;		// 0x4152a8
NetGame g_NetGame;			// 0x413990


// ----------------------------------------------------------------------- //
// CMapList
// ----------------------------------------------------------------------- //

BOOL HasDrive(char *sFile)
{
	if (sFile[1] == ':')
	{
		if (sFile[0] >= 'A' && sFile[0] <= 'Z')
			return TRUE;

		if (sFile[0] >= 'a' && sFile[0] <= 'z')
			return TRUE;
	}

	return FALSE;
}


BOOL IsFromRoot(char *sFile)
{
	return (sFile[0] == '\\' || sFile[0] == '/');
}


void CMapList::ReadLine(FILE *fp, char *sBuf, int nMaxLen)
{
	char c;

	do
	{
		c = getc(fp);

		if (feof(fp) || c == '\n')
			break;

#ifdef KISSSRC_MODERN
		// (the end of a line that is too long is not used)
		if (c != '\r' && nMaxLen > 1)
		{
			*sBuf++ = c;
			nMaxLen--;
		}
	}
	while (1);
#else
		if (c != '\r')
			*sBuf++ = c;
	}
	while (nMaxLen > 0);
#endif

	*sBuf = 0;
}


void CMapList::Load(char *sFile)
{
	char sLine[MAX_MAP_NAME];
	FILE *fp;

	if (HasDrive(sFile) == TRUE || IsFromRoot(sFile) == TRUE)
		fp = fopen(sFile, "rb");
	else
		fp = g_Server.OpenFile(sFile);

	if (!fp)
		return;

	while (!feof(fp))
	{
		ReadLine(fp, sLine, sizeof(sLine) - 1);
		AddTail(sLine);
	}

	fclose(fp);
}


// ----------------------------------------------------------------------- //
// CDedServer
// ----------------------------------------------------------------------- //

static inline BOOL FileExists(char *sFile)
{
	return _access(sFile, 0) != -1;
}


void CDedServer::AddResources()
{
	char sDrive[_MAX_DRIVE];
	char sPath[MAX_REZ_NAME];
	char *pResources[32];
	char sDir[_MAX_DIR];
	char sPatch[MAX_REZ_NAME];

	_getcwd(sPath, sizeof(sPath) - 1);

	int nLast = strlen(sPath) - 1;
	if (sPath[nLast] != '\\' && sPath[nLast] != '/')
		strcat(sPath, "/");

	_splitpath(sPath, sDrive, sDir, NULL, NULL);
	_snprintf(sPath, sizeof(sPath) - 1, "%s%spsycho.rez", sDrive, sDir);

	BOOL bExists = FileExists(sPath);

	if (!bExists && m_nRezFiles == 0)
	{
		printf("ERROR: You must run the dedicated server from a full install and from the same\ndirectory as psycho.rez!\n");
		return;
	}

	if (bExists == TRUE)
	{
		_snprintf(sPatch, sizeof(sPatch) - 1, "%s%sKPCPatch.rez", sDrive, sDir);
		InsertRezFile(sPatch);
		InsertRezFile(sPath);
	}

	_getcwd(sPath, sizeof(sPath) - 1);
	AddRezFile(sPath);

	for (int i = 0; i < m_nRezFiles; i++)
		pResources[i] = m_sRezFiles[i];

	m_pServer->AddResources(pResources, m_nRezFiles);
}


int CDedServer::Load(char *sDLLName)
{
	if (m_pServer && m_hServerDLL)
		return LOADSERVER_OK;

	m_hServerDLL = LoadLibrary(sDLLName);
	if (!m_hServerDLL)
		return LOADSERVER_NODLL;

	m_pCreateServerFn = (CreateServerFn)GetProcAddress(m_hServerDLL, "CreateServer");
	m_pDeleteServerFn = (DeleteServerFn)GetProcAddress(m_hServerDLL, "DeleteServer");

	if (!m_pCreateServerFn)
	{
		FreeLibrary(m_hServerDLL);
		return LOADSERVER_NOCREATEFN;
	}

	if (!m_pDeleteServerFn)
	{
		FreeLibrary(m_hServerDLL);
		return LOADSERVER_NODELETEFN;
	}

	m_pServer = NULL;
	m_pCreateServerFn(SI_VERSION, g_AppGuid, &m_pServer);

	m_pServer->SetAppHandler(&m_Handler);

	AddResources();

	if (!m_pServer->InitNetworking(NULL, 0))
	{
		printf("Failed to initialize network driver.\n");
		return LOADSERVER_NONETWORK;
	}

	NetService *pServices = NULL;

	if (!m_pServer->GetServiceList(pServices))
	{
		printf("Failed to list networking services.\n");
		return LOADSERVER_NOSERVICES;
	}

	HNETSERVICE hService = NULL;

	for (NetService *pService = pServices; pService; pService = pService->m_pNext)
	{
		if (pService->m_dwFlags & NETSERVICE_TCPIP)
		{
			hService = pService->m_handle;
			break;
		}
	}

	if (!hService)
	{
		printf("No TCP/IP driver found.\n");
		return LOADSERVER_NOTCPIP;
	}

	m_pServer->SelectService(hService);

	return LOADSERVER_OK;
}


void CDedServer::Unload()
{
	if (m_hServerDLL && m_pDeleteServerFn)
	{
		m_pDeleteServerFn();
		FreeLibrary(m_hServerDLL);
	}

	m_hServerDLL = NULL;
	m_pCreateServerFn = NULL;
	m_pDeleteServerFn = NULL;
	m_pServer = NULL;
}


void CDedServer::GetStartItems()
{
	if (GetVarFloat("startbelt") != 0.0f)
		g_NetGame.m_dwStartItems |= NGI_BELT;
	else
		g_NetGame.m_dwStartItems &= ~NGI_BELT;

	if (GetVarFloat("startgauntlets") == 1.0f)
		g_NetGame.m_dwStartItems |= NGI_GAUNTLETS;
	else
		g_NetGame.m_dwStartItems &= ~NGI_GAUNTLETS;

	if (GetVarFloat("startboots") == 1.0f)
		g_NetGame.m_dwStartItems |= NGI_BOOTS;
	else
		g_NetGame.m_dwStartItems &= ~NGI_BOOTS;

	if (GetVarFloat("startshoulderplates") == 1.0f)
		g_NetGame.m_dwStartItems |= NGI_SHOULDERPLATES;
	else
		g_NetGame.m_dwStartItems &= ~NGI_SHOULDERPLATES;

	if (GetVarFloat("startbreastplate") == 1.0f)
		g_NetGame.m_dwStartItems |= NGI_BREASTPLATE;
	else
		g_NetGame.m_dwStartItems &= ~NGI_BREASTPLATE;

	if (GetVarFloat("startmask") == 1.0f)
		g_NetGame.m_dwStartItems |= NGI_MASK;
	else
		g_NetGame.m_dwStartItems &= ~NGI_MASK;

	if (GetVarFloat("startscourge") == 1.0f)
		g_NetGame.m_dwStartItems |= NGI_SCOURGE;
	else
		g_NetGame.m_dwStartItems &= ~NGI_SCOURGE;

	if (GetVarFloat("startzero") == 1.0f)
		g_NetGame.m_dwStartItems |= NGI_ZERO;
	else
		g_NetGame.m_dwStartItems &= ~NGI_ZERO;

	if (GetVarFloat("startmagma") == 1.0f)
		g_NetGame.m_dwStartItems |= NGI_MAGMA;
	else
		g_NetGame.m_dwStartItems &= ~NGI_MAGMA;

	if (GetVarFloat("startwindblade") == 1.0f)
		g_NetGame.m_dwStartItems |= NGI_WINDBLADE;
	else
		g_NetGame.m_dwStartItems &= ~NGI_WINDBLADE;

	if (GetVarFloat("startultimate") == 1.0f)
		g_NetGame.m_dwStartItems |= NGI_ULTIMATE;
	else
		g_NetGame.m_dwStartItems &= ~NGI_ULTIMATE;
}


void CDedServer::CheckVars()
{
	int nValue;

	nValue = (int)GetVarFloat("gametype");
	if (nValue != 1 && nValue != 2)
		SetVar("gametype", 1.0f);

	nValue = (int)GetVarFloat("maxclients");
	if (nValue < 0 || nValue > MAX_PLAYERS)
		SetVar("maxclients", (float)MAX_PLAYERS);

	nValue = (int)GetVarFloat("spawntype");
	if (nValue < 0 || nValue > 5)
		SetVar("spawntype", 5.0f);
}


BOOL CDedServer::Start(char *sWorld)
{
	NetHost host;
	char sMapName[256];
	char sIP[128];
	unsigned short nPort;

	if (!m_pServer)
		return FALSE;

	if (m_bRunning == TRUE)
		Stop();

	m_pServer->RunConsoleString("debuglevel 0");

	InitNetGame(&g_NetGame);

	// The list of maps, with the given world first
	m_MapList.Term();

	char *sMapList = GetVar("maplist");
	if (sMapList)
		m_MapList.Load(sMapList);

	if ((!sMapList || m_MapList.GetNumMaps() == 0) && !sWorld)
	{
		printf("Could not start server.  \"maplist\" is not set and no world was specified.\n");
		return FALSE;
	}

	if (sWorld)
		m_MapList.AddHead(sWorld);

	// The settings of the game
	CheckVars();

	g_NetGame.m_nGameType = (int)GetVarFloat("gametype");
	g_NetGame.m_nMaxClients = (int)GetVarFloat("maxclients");

	int nValue = (int)GetVarFloat("fraglimit");
	if (nValue < 0)
		nValue = 0;
	g_NetGame.m_nFragLimit = nValue;

	nValue = (int)GetVarFloat("teamplay");
	if (nValue < 0 || nValue > 3)
		nValue = 0;
	g_NetGame.m_nTeamPlay = nValue;

	float fValue = GetVarFloat("timelimit");
	if (fValue < 0.0f)
		fValue = 0.0f;
	g_NetGame.m_fTimeLimit = fValue;

	g_NetGame.m_fFriendlyKill = GetVarFloat("friendlykill");
	g_NetGame.m_fSuicide = GetVarFloat("suicide");

	nValue = (int)GetVarFloat("spawntype");
	if (nValue < 0 || nValue > 5)
		nValue = 0;
	g_NetGame.m_nSpawnType = nValue;

	GetStartItems();

	g_NetGame.m_nKeepItems = (int)GetVarFloat("keepitems");
	g_NetGame.m_bFovChange = (BYTE)(int)GetVarFloat("fovchange");
	g_NetGame.m_nAutoRespawn = (int)GetVarFloat("autorespawn");
	g_NetGame.m_nHand2Hand = (int)GetVarFloat("hand2hand");

	for (CMapEntry *pMap = m_MapList.m_pHead; pMap; pMap = pMap->m_pNext)
		g_NetGame.AddLevel(pMap->m_sName);

	// Host the game.
	memset(&host, 0, sizeof(host));
	host.m_dwMaxPlayers = (int)GetVarFloat("maxclients");
	host.m_Port = (int)GetVarFloat("port");

	if (GetVar("password"))
		_snprintf(host.m_sPassword, sizeof(host.m_sPassword) - 1, "%s", GetVar("password"));

	CMapEntry *pFirstMap = m_MapList.m_pHead;

	NetUtil_MakeSessionName(host.m_sName, sizeof(host.m_sName), GetVar("hostname"), "Dedicated", pFirstMap->m_sName, (int)GetVarFloat("gametype"), 0, (int)GetVarFloat("maxclients"));

	if (m_pServer->HostGame(&host) != TRUE)
	{
		printf("Failed to host game.\n");
		Stop();
		return FALSE;
	}

	// Start the world.
	StartGameRequest request;
	memset(&request, 0, sizeof(request));
	request.m_Type = STARTGAME_HOST;
	request.m_pGameInfo = &g_NetGame;
	request.m_GameInfoLen = sizeof(g_NetGame);
	strcpy(request.m_WorldName, g_NetGame.GetLevel(0));

	if (m_pServer->StartWorld(&request) != TRUE)
	{
		printf("Could not start world %s.\n", m_MapList.GetFirst());
		Stop();
		return FALSE;
	}

	m_pServer->GetTcpIpAddress(sIP, sizeof(sIP), nPort);
	SetVar("hostip", sIP);

	_splitpath(g_NetGame.GetLevel(0), NULL, NULL, sMapName, NULL);
	SetVar("mapname", sMapName);

	printf("Server started on %s, port %d.\n", sIP, nPort);

	m_pServer->SendToServerShell("GAMEINIT");
	m_pServer->SendToServerShell("SERVHOST");

	GameSpy_Init(sIP, (int)GetVarFloat("gamespy_port"));

	m_bRunning = TRUE;
	return TRUE;
}


void InitNetGame(NetGame *pGame)
{
	pGame->m_nGameType = 0;
	pGame->m_nFragLimit = 0;
	pGame->m_fTimeLimit = 0.0f;
	pGame->m_fSuicide = 1.0f;
	pGame->m_fFriendlyKill = 2.0f;
	pGame->m_bFovChange = 0;
	pGame->m_nMaxClients = 4;
	pGame->m_nAutoRespawn = 0;
	pGame->m_nTeamPlay = 0;
	pGame->m_nUnknown24 = 0;
	pGame->m_nSpawnType = 0;
	pGame->m_nUnknown2c = 0;
	pGame->m_nUnknown30 = 0;
	pGame->m_nKeepItems = 0;
	pGame->m_dwStartItems = NGI_GAUNTLETS | NGI_BELT;

	for (int i = 0; i < MAX_GAME_LEVELS; i++)
		pGame->m_sLevels[i][0] = 0;

	pGame->m_nNumLevels = 0;
}


BOOL CDedServer::Stop()
{
	SetVar("gamemode", "exiting");
	GameSpy_StateChanged();

	if (m_bRunning == TRUE)
	{
		ClientInfo info;
		int nClients = m_pServer->GetNumClients();

		for (int i = 0; i < nClients; i++)
		{
			if (m_pServer->GetClientInfo(i, &info) == TRUE)
				m_pServer->BootClient(info.m_ClientID);
		}

		m_pServer->EndWorld();
		printf("Game stopped.\n");
	}

	m_bRunning = FALSE;
	GameSpy_Term();

	return TRUE;
}


void CDedServer::Update()
{
	if (m_bRunning)
	{
		m_pServer->Update(0);
		GameSpy_Update();
	}
}


void CDedServer::RunCommand(char *sFormat, ...)
{
	static char s_sCommand[2048];

	if (m_pServer)
	{
		va_list args;

		va_start(args, sFormat);
		_vsnprintf(s_sCommand, sizeof(s_sCommand) - 1, sFormat, args);
		va_end(args);

		m_pServer->RunConsoleString(s_sCommand);
	}
}


void CDedServer::ExecFile(char *sFile)
{
	if (m_pServer)
	{
		if (m_pServer->LoadConfigFile(sFile) == LT_OK)
			printf("Executed %s...\n", sFile);
		else
			printf("Error executing %s.\n", sFile);
	}
}


void CDedServer::GetVar(char *sName, char *sBuf, int nBufLen)
{
	sBuf[0] = 0;

	if (m_pServer)
	{
		HCONSOLEVAR hVar = NULL;

		if (m_pServer->GetConsoleVar(sName, &hVar, NULL) == LT_OK)
			m_pServer->GetVarValueString(hVar, sBuf, nBufLen);
	}
}


char* CDedServer::GetVar(char *sName)
{
	static char s_sValue[256];

	if (!m_pServer)
		return NULL;

	HCONSOLEVAR hVar = NULL;

	if (m_pServer->GetConsoleVar(sName, &hVar, NULL) != LT_OK)
		return NULL;

	if (m_pServer->GetVarValueString(hVar, s_sValue, sizeof(s_sValue) - 1) != LT_OK)
		return NULL;

	return s_sValue;
}


float CDedServer::GetVarFloat(char *sName)
{
	if (!m_pServer)
		return 0.0f;

	HCONSOLEVAR hVar = NULL;
	float fValue;

	if (m_pServer->GetConsoleVar(sName, &hVar, NULL) != LT_OK)
		return 0.0f;

	if (m_pServer->GetVarValueFloat(hVar, &fValue) != LT_OK)
		return 0.0f;

	return fValue;
}


void CDedServer::SetVar(char *sName, char *sValue)
{
	char sCommand[256];

	if (m_pServer)
	{
		_snprintf(sCommand, sizeof(sCommand) - 1, "%s %s", sName, sValue);
		m_pServer->RunConsoleString(sCommand);
	}
}


void CDedServer::SetVar(char *sName, float fValue)
{
	char sCommand[256];

	if (m_pServer)
	{
		_snprintf(sCommand, sizeof(sCommand) - 1, "%s %.4f", sName, fValue);
		m_pServer->RunConsoleString(sCommand);
	}
}


void CDedServer::SetDefaultVar(char *sName, char *sValue)
{
	HCONSOLEVAR hVar;

	if (m_pServer)
		m_pServer->GetConsoleVar(sName, &hVar, sValue);
}


void CDedServer::SetDefaultVar(char *sName, float fValue)
{
	HCONSOLEVAR hVar;
	char sValue[256];

	if (m_pServer)
	{
		_snprintf(sValue, sizeof(sValue) - 1, "%.4f", fValue);
		m_pServer->GetConsoleVar(sName, &hVar, sValue);
	}
}


FILE* CDedServer::OpenFile(char *sFile)
{
	char sPath[MAX_REZ_NAME];

	for (int i = m_nRezFiles - 1; i >= 0; i--)
	{
		_snprintf(sPath, sizeof(sPath) - 1, "%s/%s", m_sRezFiles[i], sFile);

		FILE *fp = fopen(sPath, "rb");
		if (fp)
			return fp;
	}

	return NULL;
}


int CDedServer::GetNumClients()
{
	if (!m_pServer)
		return 0;

	return m_pServer->GetNumClients();
}


BOOL CDedServer::GetClient(int nClient, ClientInfo *pInfo, ShellClientInfo *pShellInfo)
{
	if (!m_pServer || !pInfo)
		return FALSE;

	if (nClient >= GetNumClients())
		return FALSE;

	if (!m_pServer->GetClientInfo(nClient, pInfo))
		return FALSE;

	if (!pShellInfo)
		return TRUE;

	return m_pServer->GetShellClientInfo(pInfo->m_ClientID, pShellInfo) != DFALSE;
}


void CDedServer::SendToServerShell(char *sMsg)
{
	if (m_pServer && sMsg)
		m_pServer->SendToServerShell(sMsg);
}


DRESULT CServerHandler::ConsoleOutputFn(char *pMsg)
{
	printf("\r%s\n", pMsg);
	g_ConInput.Redraw();

	return LT_OK;
}


DRESULT CServerHandler::OutOfMemory()
{
	return LT_OK;
}


DRESULT CServerHandler::ProcessPacket(char *pData, DDWORD dataLen, DBYTE senderAddr[4], D_WORD senderPort)
{
	return LT_OK;
}


DRESULT CServerHandler::ShellMessageFn(char *pInfo)
{
	return LT_OK;
}
