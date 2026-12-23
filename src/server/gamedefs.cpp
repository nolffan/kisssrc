//------------------------------------------------------------------
//
//	FILE	  : gamedefs.cpp
//
//	PURPOSE	  : The names of the game types, the teams and the characters,
//              and tables of numbers. cshell.dll (0x20118a1c) and
//              object.lto (0x1013fed8) have the same data; dedicated.exe
//              uses only g_pTeamNames. The names are ours, and the limits
//              of the number tables come from the references in the game
//              DLLs.
//
//	CREATED	  : dedicated.exe 0x40f050..0x40f1c8 (data)
//
//------------------------------------------------------------------

#include "gamedefs.h"


char *g_pGameTypeNames[NUM_GAME_TYPES] =
{
	"SinglePlayer", "Deathmatch", "Conquer", "Surgeon", "DeathTag"
};

char *g_pTeamNames[NUM_TEAMS] = { "Earth", "Wind", "Fire", "Water" };

char *g_pClanNames[NUM_CLANS] = { "Alpha", "Beta", "Gamma", "Epsilon" };

char *g_pPlayerNames1[NUM_PLAYER_NAMES] = { "Pablo", "Patrick", "Andy", "Gabe" };
char *g_pPlayerNames2[NUM_PLAYER_NAMES] = { "Ramirez", "Scott", "Chang", "Gordo" };

char *g_pCharacterNames[NUM_CHARACTERS] =
{
	"The Starbearer", "The Beast King", "The Celestial", "The Demon"
};

int g_nTable1[4] = { 0, 1, 2, 3 };
int g_nTable2[5] = { 0, 1, 2, 3, 0 };
int g_nTable3[4] = { 3, 0, 1, 2 };

float g_fTable4[6] = { 0.0f, 0.2f, 0.4f, 0.6f, 0.8f, 1.0f };

float g_fTable5[8] =
{
	0.0f, -300.0f, -600.0f, -1200.0f, -2400.0f, -3600.0f, -4800.0f, -6000.0f
};

float g_fTable6[8] = { 0.0f, 0.1f, 0.2f, 0.35f, 0.45f, 0.55f, 0.75f, 1.0f };

float g_fTable7[34] =
{
	0.8f, 0.8f, 0.8f, 0.2f, 0.65f, 0.65f, 0.45f, 0.25f, 0.25f, 0.55f,
	1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
	1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};
