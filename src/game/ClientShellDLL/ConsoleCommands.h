// ConsoleCommands.h -- the commands of the console, and the commands to the server.
//
// cshell.dll 0x200c3570 to 0x200c56e0. The names are ours.

#ifndef __CONSOLECOMMANDS_H__
#define __CONSOLECOMMANDS_H__

#include "ClientGlobals.h"

// The files of a character of the player. Character 0 to 3.
void		GetCharacterFiles(int nCharacter, char **ppModel, char **ppSkin, bool bMask);	// 0x200c3570

// These send the message 0x3b: a command to the server, with a value. If
// bTell is true, the server tells the players about it.
void		SendCommand(int nCommand, bool bTell);						// 0x200c3680
void		SendCommandFloat(int nCommand, float fVal, bool bTell);		// 0x200c36d0
void		SendCommandByte(int nCommand, DBYTE nVal, bool bTell);		// 0x200c3730
void		SendCommandWord(int nCommand, D_WORD nVal, bool bTell);		// 0x200c3790
void		SendCommandString(int nCommand, char *pVal, bool bTell);	// 0x200c37f0

#endif  // __CONSOLECOMMANDS_H__
