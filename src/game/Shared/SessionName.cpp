// SessionName.cpp -- the values in the name of a network session.
//
// object.lto 0x10100dd0 to 0x10101060.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SessionName.h"


int GetSessionValue(char *pValue, char *pSession, char *pKey)
{
	char szKey[256];

	sprintf(szKey, "[%s:", pKey);

	char *pStart = strstr(pSession, szKey);
	if(!pStart)
		return 0;

	pStart += strlen(szKey);
	if(strlen(pStart) < 2)
		return 0;

	char *pEnd = strstr(pStart, "]");
	if(!pEnd)
		return 0;

	if(pEnd <= pStart)
		return 0;

	int i = 0;
	while(pStart != pEnd)
	{
		pValue[i] = *pStart;
		i++;
		pStart++;
	}
	pValue[i] = 0;

	return 1;
}


#ifdef CLIENTSHELL
int GetSessionInt(int *pValue, char *pSession, char *pKey)
{
	char szValue[256];

	if(GetSessionValue(szValue, pSession, pKey) == 1)
	{
		*pValue = atoi(szValue);
		return 1;
	}
	*pValue = 0;
	return 0;
}
#endif


int AddSessionValue(char *pSession, char *pKey, char *pValue)
{
	if(!pValue)
		return 0;

	strcat(pSession, "[");
	strcat(pSession, pKey);
	strcat(pSession, ":");
	strcat(pSession, pValue);
	strcat(pSession, "]");
	return 1;
}


int AddSessionInt(char *pSession, char *pKey, int nValue)
{
	char szValue[256];

	sprintf(szValue, "%i", nValue);
	return AddSessionValue(pSession, pKey, szValue);
}


void MakeSessionName(char *pSession, int nLen, char *pName, char *pHost, char *pLevel, int nType, int nPlayers, int nMaxPlayers)
{
	memset(pSession, 0, nLen);

	AddSessionValue(pSession, "NAME", pName);
	AddSessionValue(pSession, "HOST", pHost);
	AddSessionValue(pSession, "LEVL", pLevel);
	AddSessionInt(pSession, "TYPE", nType);
	AddSessionInt(pSession, "PLRS", nPlayers);
	AddSessionInt(pSession, "MAXC", nMaxPlayers);
}
