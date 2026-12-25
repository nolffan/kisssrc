//------------------------------------------------------------------
//
//	FILE	  : savelog.cpp
//
//	PURPOSE	  : The log of the saved games (savegame.log). The console
//              variable "SaveLog" sets it on.
//
//	NOTE	  : KISS client 0x1ca2dd0..0x1ca2e78. The names are ours.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "engine_vars.h"
#include "savelog.h"


static char g_SaveLogText[1024];	// KISS client 0x1d49a74
static FILE *g_pSaveLogFile = NULL;	// KISS client 0x1d49e74


// KISS client 0x1ca2dd0.
void sl_Printf(char *pMsg, ...)
{
	va_list marker;

	va_start(marker, pMsg);
	_vsnprintf(g_SaveLogText, sizeof(g_SaveLogText)-1, pMsg, marker);
	va_end(marker);

	if (g_CV_SaveLog && g_pSaveLogFile)
	{
		fprintf(g_pSaveLogFile, "SaveGame: - %s\n", g_SaveLogText);
		fflush(g_pSaveLogFile);
	}
}


// KISS client 0x1ca2e20.
void sl_Open()
{
	if (g_CV_SaveLog)
		g_pSaveLogFile = fopen("savegame.log", "wtc");
}


// KISS client 0x1ca2e50.
void sl_Close()
{
	if (g_pSaveLogFile)
	{
		fflush(g_pSaveLogFile);
		fclose(g_pSaveLogFile);
		g_pSaveLogFile = NULL;
	}
}
