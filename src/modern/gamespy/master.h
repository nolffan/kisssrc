// master.h -- the GameSpy master server of the modern build (docs/MODERN.md,
// M-18). The dedicated server (gamespymgr.cpp) and the server list of the
// client (masterlist.h) include it.
//
// From shogosrc's M-18 (m18_master.h).
//
// The protocol is GameSpy "version 1", as the GameSpy code of the retail
// dedicated.exe speaks it. Masters such as master.333networks.com serve it.
//
//   Server, UDP, from its query port (gamespy_port) to port 27900 of the master:
//     -> \heartbeat\<query port>\gamename\kiss
//     <- \secure\<challenge>
//     -> \validate\<M18_Validate(challenge, key)>...
//     <- \status\ and the other queries
//   Client, TCP, to port 28900 of the master:
//     <- \basic\\secure\<challenge>
//     -> \gamename\kiss\gamever\1\location\0\validate\<answer>\final\\queryid\1.1\
//     -> \list\cmp\gamename\kiss\final\
//     <- 6 bytes for each server (address, query port), then \final\
//   Client, UDP, to the query port of each server:
//     -> \info\
//     <- ...\hostport\<game port>...
//
// The name and the key of the game are those of the retail server
// (gamespymgr.cpp).
//
// Modern build only (KISSSRC_MODERN).

#ifndef __MODERN_MASTER_H__
#define __MODERN_MASTER_H__

#include <windows.h>
#include <winsock.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <string.h>

#pragma comment(lib, "wsock32.lib")

// The default master. OpenSpy (master.openspy.net) is gone: its names do not
// resolve since 2026.
#define M18_DEFAULT_MASTER		"master.333networks.com"
#define M18_DISABLED			"none"
#define M18_HEARTBEAT_PORT		27900
#define M18_LIST_PORT			28900
#define M18_GAMENAME			"kiss"
#define M18_GAMEKEY				"9tFAle"
#define M18_GAMEVER				"1"
#define M18_MAX_MASTERS			4
#define M18_MASTER_LEN			256


// M18_IsDisabled: TRUE if the setting turns the master server off.
static BOOL M18_IsDisabled(const char* sSetting)
{
	return(sSetting && stricmp(sSetting, M18_DISABLED) == 0);
}


// M18_GetMaster: the n-th host of a setting (a list of host or host:port,
// separated by spaces, commas or semicolons; empty = M18_DEFAULT_MASTER).
// FALSE when there is no n-th host, or the setting is "none".
static BOOL M18_GetMaster(const char* sSetting, int n, char* sOut, int nOutSize)
{
	const char* p;
	int         i;

	if (!sSetting || !sSetting[0]) sSetting = M18_DEFAULT_MASTER;
	if (M18_IsDisabled(sSetting)) return(FALSE);

	p = sSetting;
	for (i = 0; ; i++)
	{
		while (*p == ' ' || *p == ',' || *p == ';' || *p == '\t') p++;
		if (!*p) return(FALSE);

		const char* pEnd = p;
		while (*pEnd && *pEnd != ' ' && *pEnd != ',' && *pEnd != ';' && *pEnd != '\t') pEnd++;

		if (i == n)
		{
			int nLen = (int)(pEnd - p);
			if (nLen > nOutSize - 1) nLen = nOutSize - 1;
			memcpy(sOut, p, nLen);
			sOut[nLen] = '\0';
			return(TRUE);
		}
		p = pEnd;
	}
}


// M18_Resolve: "host" or "host:port" -> an IPv4 address (network order)
// and a port. Blocks while the name is looked up.
static BOOL M18_Resolve(const char* sHostPort, int nDefaultPort, unsigned long* pIP, int* pPort)
{
	char sHost[M18_MASTER_LEN];
	strncpy(sHost, sHostPort, sizeof(sHost) - 1);
	sHost[sizeof(sHost) - 1] = '\0';

	*pPort = nDefaultPort;
	char* pColon = strchr(sHost, ':');
	if (pColon)
	{
		*pColon = '\0';
		int nPort = atoi(pColon + 1);
		if (nPort > 0 && nPort < 65536) *pPort = nPort;
	}
	if (!sHost[0]) return(FALSE);

	unsigned long nIP = inet_addr(sHost);
	if (nIP == INADDR_NONE)
	{
		struct hostent* pHost = gethostbyname(sHost);
		if (!pHost || pHost->h_addrtype != AF_INET || !pHost->h_addr_list[0]) return(FALSE);
		memcpy(&nIP, pHost->h_addr_list[0], 4);
	}

	*pIP = nIP;
	return(TRUE);
}


// M18_Validate: the answer to a master's \secure\ challenge, as the retail
// library's gs_encrypt and gs_encode make it: an RC4 key schedule with the
// game key; then for each challenge byte, a keystream step that the byte
// itself moves on, XORed into the byte; then base64. sOut must have room
// for 89 characters (a challenge is cut at 64 characters).
static void M18_Validate(const char* sChallenge, const char* sKey, char* sOut)
{
	static const char s_aDigits[] =
		"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

	unsigned char aState[256];
	unsigned char aMixed[66];
	int           nKeyLen = (int)strlen(sKey);
	int           i, n;
	unsigned char a, b, x, y, t;

	for (i = 0; i < 256; i++) aState[i] = (unsigned char)i;
	if (nKeyLen > 0)
	{
		b = 0;
		for (i = 0; i < 256; i++)
		{
			b = (unsigned char)(b + aState[i] + (unsigned char)sKey[i % nKeyLen]);
			t = aState[i]; aState[i] = aState[b]; aState[b] = t;
		}
	}

	a = 0;
	b = 0;
	for (n = 0; sChallenge[n] && n < 64; n++)
	{
		unsigned char c = (unsigned char)sChallenge[n];
		a = (unsigned char)(a + c + 1);
		x = aState[a];
		b = (unsigned char)(b + x);
		y = aState[b];
		aState[a] = y;
		aState[b] = x;
		aMixed[n] = (unsigned char)(c ^ aState[(unsigned char)(x + y)]);
	}
	while (n % 3) aMixed[n++] = 0;

	char* p = sOut;
	for (i = 0; i < n; i += 3)
	{
		*p++ = s_aDigits[aMixed[i] >> 2];
		*p++ = s_aDigits[((aMixed[i] & 3) << 4) | (aMixed[i+1] >> 4)];
		*p++ = s_aDigits[((aMixed[i+1] & 15) << 2) | (aMixed[i+2] >> 6)];
		*p++ = s_aDigits[aMixed[i+2] & 63];
	}
	*p = '\0';
}


// M18_FindKey: the value of \key\ in a backslash-separated string, copied
// into sOut and cut to fit. FALSE if the key is not there.
static BOOL M18_FindKey(const char* sData, const char* sKey, char* sOut, int nOutSize)
{
	int         nKeyLen = (int)strlen(sKey);
	const char* p       = sData;

	sOut[0] = '\0';
	while (p && *p == '\\')
	{
		const char* pName = p + 1;
		const char* pNameEnd = strchr(pName, '\\');
		if (!pNameEnd) return(FALSE);

		const char* pVal = pNameEnd + 1;
		const char* pValEnd = strchr(pVal, '\\');
		int nLen = pValEnd ? (int)(pValEnd - pVal) : (int)strlen(pVal);

		if ((int)(pNameEnd - pName) == nKeyLen && strnicmp(pName, sKey, nKeyLen) == 0)
		{
			if (nLen > nOutSize - 1) nLen = nOutSize - 1;
			memcpy(sOut, pVal, nLen);
			sOut[nLen] = '\0';
			return(TRUE);
		}
		p = pValEnd;
	}

	return(FALSE);
}

#endif // __MODERN_MASTER_H__
