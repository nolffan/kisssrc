//------------------------------------------------------------------
//
//	FILE	  : gamespy.h
//
//	PURPOSE	  : The answers of the server to GameSpy. The names are ours:
//              retail has no symbols.
//
//------------------------------------------------------------------

#ifndef __GAMESPY_H__
#define __GAMESPY_H__

void	GameSpy_Init(char *sIP, int nPort);
void	GameSpy_Term();
void	GameSpy_Update();
void	GameSpy_StateChanged();
void	GameSpy_Disable();

#endif  // __GAMESPY_H__
