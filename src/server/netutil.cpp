//------------------------------------------------------------------
//
//	FILE	  : netutil.cpp
//
//	PURPOSE	  : The name of the net session: tokens and values, for example
//              "[NAME:KPC Dedicated][HOST:Dedicated]". The game reads them
//              from the list of sessions. The Shogo release has the token
//              names in ShogoServ/NetDefs.h.
//
//	CREATED	  : dedicated.exe 0x403f70..0x404121
//
//------------------------------------------------------------------

// Includes....
#include <windows.h>
#include <stdio.h>
#include "netutil.h"


#define NST_GAMENAME		"NAME"			// NST: net string token
#define NST_GAMEHOST		"HOST"
#define NST_GAMELEVEL		"LEVL"
#define NST_GAMETYPE		"TYPE"
#define NST_PLRCOUNT		"PLRS"
#define NST_MAXCLIENTS		"MAXC"


BOOL NetUtil_AddToken(char *sBuf, char *sToken, char *sValue)
{
	if (!sValue)
		return FALSE;

	strcat(sBuf, "[");
	strcat(sBuf, sToken);
	strcat(sBuf, ":");
	strcat(sBuf, sValue);
	strcat(sBuf, "]");

	return TRUE;
}


void NetUtil_AddToken(char *sBuf, char *sToken, int nValue)
{
	char sValue[256];

	sprintf(sValue, "%i", nValue);
	NetUtil_AddToken(sBuf, sToken, sValue);
}


void NetUtil_MakeSessionName(char *sBuf, int nBufLen, char *sName, char *sHost, char *sLevel, int nType, int nPlayers, int nMaxPlayers)
{
	memset(sBuf, 0, nBufLen);

	NetUtil_AddToken(sBuf, NST_GAMENAME, sName);
	NetUtil_AddToken(sBuf, NST_GAMEHOST, sHost);
	NetUtil_AddToken(sBuf, NST_GAMELEVEL, sLevel);
	NetUtil_AddToken(sBuf, NST_GAMETYPE, nType);
	NetUtil_AddToken(sBuf, NST_PLRCOUNT, nPlayers);
	NetUtil_AddToken(sBuf, NST_MAXCLIENTS, nMaxPlayers);
}
