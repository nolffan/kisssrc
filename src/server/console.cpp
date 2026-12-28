//------------------------------------------------------------------
//
//	FILE	  : console.cpp
//
//	PURPOSE	  : The start of the console: the commands, the variables and
//              the command line of dedicated.exe.
//
//	CREATED	  : dedicated.exe 0x401750..0x401b71
//
//------------------------------------------------------------------

// Includes....
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "console.h"
#include "concmd.h"
#include "commands.h"
#include "dedserver.h"
#include "gamespy.h"


#define DEFAULT_GAMESPY_PORT	42973.0f

typedef struct ConVarDef_t
{
	char	*m_pName;
	char	*m_pDefault;

}	ConVarDef;


DGUID g_AppGuid = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 };		// 0x40f428

static ConVarDef s_VarDefs[] =		// 0x40f438
{
	{ "gibdetail", "2" },
	{ "hostname", "KPC Dedicated" },
	{ "maxclients", "16" },
	{ "fraglimit", "0" },
	{ "timelimit", "0" },
	{ "motd", "Welcome to Psycho Circus" },
	{ "gametype", "1" },
	{ "spawntype", "0" },
	{ "friendlykill", "2.0" },
	{ "suicide", "1.0" },
	{ "maplist", "maplists\\default_map_list.txt" },
#ifdef KISSSRC_MODERN
	{ "MasterServer", "master.333networks.com" },	// docs/MODERN.md, M-18
#endif
	{ "port", "42972" },
	{ "keepitems", "0" },
	{ "startgauntlets", "1" },
	{ "startbelt", "1" },
	{ "startboots", "0" },
	{ "startshoulderplates", "0" },
	{ "startbreastplate", "0" },
	{ "startmask", "0" },
	{ "startscourge", "0" },
	{ "startzero", "0" },
	{ "startmagma", "0" },
	{ "startwindblade", "0" },
	{ "startultimate", "0" },
	{ "fovchange", "1" },
	{ "teamplay", "0" },
	{ "location", "Earth" },
	{ "hostip", "0.0.0.0" },
	{ "gamemode", "openplaying" },
	{ "mapname", "none" },
	{ "gametype_name", "deathmatch" },
	{ "autorespawn", "0" },
	{ "hand2hand", "0" },
};

#define NUM_VARDEFS		((int)(sizeof(s_VarDefs) / sizeof(s_VarDefs[0])))


void Console_Init()
{
	g_ConCmdMgr.AddCommand("quit", Cmd_Quit);
	g_ConCmdMgr.AddCommand("start", Cmd_Start);
	g_ConCmdMgr.AddCommand("stop", Cmd_Stop);
	g_ConCmdMgr.AddCommand("end", Cmd_Stop);
	g_ConCmdMgr.AddCommand("exec", Cmd_Exec);
	g_ConCmdMgr.AddCommand("kick", Cmd_Kick);
	g_ConCmdMgr.AddCommand("kick_id", Cmd_KickId);
	g_ConCmdMgr.AddCommand("list_ids", Cmd_ListIds);
	g_ConCmdMgr.AddCommand("nextlevel", Cmd_NextLevel);
	g_ConCmdMgr.AddCommand("say", Cmd_Say);
	g_ConCmdMgr.AddCommand("msg", Cmd_Msg);

	for (int i = 0; i < NUM_VARDEFS; i++)
		g_Server.SetDefaultVar(s_VarDefs[i].m_pName, s_VarDefs[i].m_pDefault);

	g_Server.SetDefaultVar("gamespy_port", DEFAULT_GAMESPY_PORT);
}


void Console_ParseSwitches(int argc, char *argv[])
{
	for (int i = 0; i < argc; i++)
	{
		if (stricmp(argv[i], "-rez") == 0)
		{
			i++;

			if (i >= argc)
				printf("Error parsing \"rez\" switch.\n");
			else
				g_Server.AddRezFile(argv[i]);
		}
		else if (stricmp(argv[i], "-nogamespy") == 0)
		{
			GameSpy_Disable();
		}
	}
}


void Console_ParseCommandLine(int argc, char *argv[])
{
	char sSwitch[256];

	for (int i = 0; i < argc; i++)
	{
		if (stricmp(argv[i], "-exec") == 0)
		{
			i++;

			if (i >= argc)
				printf("Error parsing \"exec\" command on command line.\n");
			else
				g_Server.ExecFile(argv[i]);
		}
		else if (stricmp(argv[i], "+gamespy_port") == 0)
		{
			i++;

			if (i >= argc)
				printf("Error parsing \"gamespy_port\" var on command line.\n");
			else
				g_Server.SetVar("gamespy_port", argv[i]);
		}
		else
		{
			// Retail makes the name of each variable, but it does not
			// compare the argument with it.
#ifdef KISSSRC_MODERN
			for (int j = 0; j < NUM_VARDEFS; j++)
			{
				sSwitch[sizeof(sSwitch) - 1] = 0;
				_snprintf(sSwitch, sizeof(sSwitch) - 1, "+%s", s_VarDefs[j].m_pName);
				if (stricmp(argv[i], sSwitch) != 0)
					continue;

				i++;
				if (i >= argc)
					printf("Error parsing \"%s\" var on command line.\n", s_VarDefs[j].m_pName);
				else
					g_Server.SetVar(s_VarDefs[j].m_pName, argv[i]);
				break;
			}
#else
			for (int j = 0; j < NUM_VARDEFS; j++)
				_snprintf(sSwitch, sizeof(sSwitch) - 1, "+%s", s_VarDefs[j].m_pName);
#endif
		}
	}
}


BOOL ExecCommand(CCmdLine *pCmdLine)
{
	CConCmd *pCmd = g_ConCmdMgr.Find(pCmdLine->GetArg(0));
	if (!pCmd)
		return FALSE;

	pCmd->Exec(pCmdLine);

	return TRUE;
}


void Console_ProcessLine(char *sLine)
{
	CCmdLine cmdLine;

	if (!cmdLine.Parse(sLine))
		return;

	if (!ExecCommand(&cmdLine))
		g_Server.RunCommand(sLine);
}
