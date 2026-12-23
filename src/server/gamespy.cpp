//------------------------------------------------------------------
//
//	FILE	  : gamespy.cpp
//
//	PURPOSE	  : The answers of the server to the queries of GameSpy.
//
//	CREATED	  : dedicated.exe 0x401ca0..0x40231c
//
//------------------------------------------------------------------

// Includes....
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include "gamespymgr.h"
#include "gamespy.h"
#include "dedserver.h"
#include "gamedefs.h"


#define GAMESPY_GAME_NAME		"kiss"
#define GAMESPY_GAME_VERSION	1


static char s_sKeyValue[256];		// 0x410e58
static char s_sReply[8192];			// 0x410f58

CGameSpyMgr g_GameSpyMgr;			// 0x412f58


// The value of a console variable, as GameSpy reads it: "\\key\\value"

static char* FormatVar(char *sVar, char *sKey)
{
	char sValue[256];

	g_Server.GetVar(sVar, sValue, sizeof(sValue) - 1);
	_snprintf(s_sKeyValue, sizeof(s_sKeyValue) - 1, "\\%s\\%s", sKey, sValue);

	return s_sKeyValue;
}


static char* FormatLimit(char *sVar, char *sKey)
{
	char sValue[256];

	if (g_Server.GetVarFloat(sVar) == 0.0f)
	{
		_snprintf(s_sKeyValue, sizeof(s_sKeyValue) - 1, "\\%s\\None", sKey);
		return s_sKeyValue;
	}

	g_Server.GetVar(sVar, sValue, sizeof(sValue) - 1);
	_snprintf(s_sKeyValue, sizeof(s_sKeyValue) - 1, "\\%s\\%s", sKey, sValue);

	return s_sKeyValue;
}


static char* FormatVarInt(char *sVar, char *sKey)
{
	_snprintf(s_sKeyValue, sizeof(s_sKeyValue) - 1, "\\%s\\%i", sKey, (int)g_Server.GetVarFloat(sVar));

	return s_sKeyValue;
}


static char* Format(char *sFormat, ...)
{
	va_list args;

	va_start(args, sFormat);
	_vsnprintf(s_sKeyValue, sizeof(s_sKeyValue) - 1, sFormat, args);
	va_end(args);

	return s_sKeyValue;
}


static void OnBasicQuery(char *sOut, int nMaxLen, void *pUser)
{
	char sLocation[256];

	g_Server.GetVar("location", sLocation, sizeof(sLocation) - 1);
	_snprintf(sOut, nMaxLen, "\\gamename\\%s\\gamever\\%d\\location\\%s", GAMESPY_GAME_NAME, GAMESPY_GAME_VERSION, sLocation);
}


static void OnInfoQuery(char *sOut, int nMaxLen, void *pUser)
{
	char sPlayers[256];

	memset(s_sReply, 0, sizeof(s_sReply));

	strcat(s_sReply, FormatVar("hostname", "hostname"));
	strcat(s_sReply, FormatVar("port", "hostport"));
	strcat(s_sReply, FormatVar("hostip", "hostip"));
	strcat(s_sReply, FormatVar("gametype_name", "gametype"));
	strcat(s_sReply, FormatVar("mapname", "mapname"));

	_snprintf(sPlayers, sizeof(sPlayers) - 1, "\\numplayers\\%i", g_Server.GetNumClients());
	strcat(s_sReply, sPlayers);

	strcat(s_sReply, FormatVarInt("maxclients", "maxplayers"));
	strcat(s_sReply, FormatVar("gamemode", "gamemode"));

	_snprintf(sOut, nMaxLen, "%s", s_sReply);
}


static void OnRulesQuery(char *sOut, int nMaxLen, void *pUser)
{
	memset(s_sReply, 0, sizeof(s_sReply));

	strcat(s_sReply, FormatVar("teamplay", "teamplay"));
	strcat(s_sReply, FormatLimit("timelimit", "timelimit"));
	strcat(s_sReply, FormatLimit("fraglimit", "fraglimit"));
	strcat(s_sReply, "\\password\\0");

	_snprintf(sOut, nMaxLen, "%s", s_sReply);
}


static void OnPlayersQuery(char *sOut, int nMaxLen, void *pUser)
{
	ShellClientInfo shellInfo;
	ClientInfo info;

	memset(s_sReply, 0, sizeof(s_sReply));

	for (int i = 0; i < g_Server.GetNumClients(); i++)
	{
		if (g_Server.GetClient(i, &info, &shellInfo) == TRUE)
		{
			strcat(s_sReply, Format("\\player_%i\\%s, %s\\score_%i\\%i\\ping_%i\\%d\\team_%i\\%s",
				i, shellInfo.m_sName, shellInfo.m_sCharacter,
				i, shellInfo.m_nScore,
				i, shellInfo.m_nPing,
				i, g_pTeamNames[shellInfo.m_nTeam]));
		}
	}

	_snprintf(sOut, nMaxLen, "%s", s_sReply);
}


void GameSpy_Init(char *sIP, int nPort)
{
	g_GameSpyMgr.Init(sIP, nPort, OnBasicQuery, OnInfoQuery, OnRulesQuery, OnPlayersQuery);
}


void GameSpy_Term()
{
	g_GameSpyMgr.Term();
}


void GameSpy_Update()
{
	g_GameSpyMgr.Update();
}


void GameSpy_StateChanged()
{
	g_GameSpyMgr.StateChanged();
}


void GameSpy_Disable()
{
	g_GameSpyMgr.Enable(FALSE);
}
