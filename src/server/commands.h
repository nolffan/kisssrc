//------------------------------------------------------------------
//
//	FILE	  : commands.h
//
//	PURPOSE	  : The functions of the console commands. The names are ours:
//              retail has no symbols.
//
//------------------------------------------------------------------

#ifndef __COMMANDS_H__
#define __COMMANDS_H__

#include "cmdline.h"

void	Cmd_Quit(CCmdLine *pCmdLine, int nParam1, int nParam2);
void	Cmd_Start(CCmdLine *pCmdLine, int nParam1, int nParam2);
void	Cmd_Stop(CCmdLine *pCmdLine, int nParam1, int nParam2);
void	Cmd_Exec(CCmdLine *pCmdLine, int nParam1, int nParam2);
void	Cmd_Kick(CCmdLine *pCmdLine, int nParam1, int nParam2);
void	Cmd_KickId(CCmdLine *pCmdLine, int nParam1, int nParam2);
void	Cmd_ListIds(CCmdLine *pCmdLine, int nParam1, int nParam2);
void	Cmd_NextLevel(CCmdLine *pCmdLine, int nParam1, int nParam2);
void	Cmd_Say(CCmdLine *pCmdLine, int nParam1, int nParam2);
void	Cmd_Msg(CCmdLine *pCmdLine, int nParam1, int nParam2);

#endif  // __COMMANDS_H__
