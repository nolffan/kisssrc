//------------------------------------------------------------------
//
//	FILE	  : gamedefs.h
//
//	PURPOSE	  : The game tables that the game DLLs share. The names are
//              ours: retail has no symbols.
//
//------------------------------------------------------------------

#ifndef __GAMEDEFS_H__
#define __GAMEDEFS_H__

#define NUM_GAME_TYPES		5
#define NUM_TEAMS			4
#define NUM_CLANS			4
#define NUM_PLAYER_NAMES	4
#define NUM_CHARACTERS		4

extern char *g_pGameTypeNames[NUM_GAME_TYPES];
extern char *g_pTeamNames[NUM_TEAMS];

#endif  // __GAMEDEFS_H__
