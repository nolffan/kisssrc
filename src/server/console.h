//------------------------------------------------------------------
//
//	FILE	  : console.h
//
//	PURPOSE	  : The start of the console: the commands, the variables and
//              the command line of dedicated.exe. The names are ours: retail
//              has no symbols.
//
//------------------------------------------------------------------

#ifndef __CONSOLE_H__
#define __CONSOLE_H__

void	Console_Init();
void	Console_ParseSwitches(int argc, char *argv[]);
void	Console_ParseCommandLine(int argc, char *argv[]);
void	Console_ProcessLine(char *sLine);

#endif  // __CONSOLE_H__
