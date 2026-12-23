//------------------------------------------------------------------
//
//	FILE	  : netutil.h
//
//	PURPOSE	  : The strings of tokens in the name of a net session. The names are
//              ours: retail has no symbols.
//
//------------------------------------------------------------------

#ifndef __NETUTIL_H__
#define __NETUTIL_H__

BOOL	NetUtil_AddToken(char *sBuf, char *sToken, char *sValue);
void	NetUtil_AddToken(char *sBuf, char *sToken, int nValue);
void	NetUtil_MakeSessionName(char *sBuf, int nBufLen, char *sName, char *sHost, char *sLevel, int nType, int nPlayers, int nMaxPlayers);

#endif  // __NETUTIL_H__
