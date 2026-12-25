// SessionName.h -- the values in the name of a network session: "[NAME:x][HOST:y]...".
//
// object.lto 0x10100dd0 to 0x10101060. The names are ours.

#ifndef __SESSIONNAME_H__
#define __SESSIONNAME_H__

int		GetSessionValue(char *pValue, char *pSession, char *pKey);		// 0x10100dd0, 0x200dc8d0
int		GetSessionInt(int *pValue, char *pSession, char *pKey);		// 0x200dc9a0: only cshell.dll has it
int		AddSessionValue(char *pSession, char *pKey, char *pValue);		// 0x10100ea0
int		AddSessionInt(char *pSession, char *pKey, int nValue);			// 0x10100f90, 0x200dcaf0

void	MakeSessionName(char *pSession, int nLen, char *pName, char *pHost, char *pLevel, int nType, int nPlayers, int nMaxPlayers);	// 0x10100fd0, 0x200dcb30

#ifdef CLIENTSHELL
// 0 if the session does not have the key.
int		GetSessionInt(int *pValue, char *pSession, char *pKey);			// 0x200dc9a0
#endif

#endif  // __SESSIONNAME_H__
