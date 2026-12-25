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
void		SendCommandWord(int nCommand, short nVal, bool bTell);		// 0x200c3790
void		SendCommandString(int nCommand, char *pVal, bool bTell);	// 0x200c37f0


int			FindInputCommand(char *pName);	// 0x200c3640

void		SendNoClip();				// 0x200c3900
void		SendSpectator();			// 0x200c39d0
void		CmdNoTarget();				// 0x200c39f0: empty
void		CmdInvulnerable();			// 0x200c3a00: empty
void		CmdChaseCam();				// 0x200c40e0
void		CmdNextArmor();				// 0x200c4120
void		CmdPrevArmor();				// 0x200c4140
void		CmdNextPlayerClass();		// 0x200c4cb0
void		CmdGimme();					// 0x200c4c90
void		RegisterConsoleCommands(ClientDE *pClientDE);	// 0x200c50f0
void		ReadConfirmCommand(HMESSAGEREAD hRead);			// 0x200c5640

#endif  // __CONSOLECOMMANDS_H__
