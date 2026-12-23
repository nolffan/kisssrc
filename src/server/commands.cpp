//------------------------------------------------------------------
//
//	FILE	  : commands.cpp
//
//	PURPOSE	  : The functions of the console commands.
//
//	CREATED	  : dedicated.exe 0x401000..0x401546
//
//------------------------------------------------------------------

// Includes....
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "commands.h"
#include "dedserver.h"


void Cmd_Quit(CCmdLine *pCmdLine, int nParam1, int nParam2)
{
	exit(0);
}


void Cmd_Start(CCmdLine *pCmdLine, int nParam1, int nParam2)
{
	if (!g_Server.IsLoaded())
	{
		printf("Server not loaded.\n");
		return;
	}

	if (pCmdLine->GetNumArgs() > 1)
		g_Server.Start(pCmdLine->GetArg(1));
	else
		g_Server.Start(NULL);
}


void Cmd_Stop(CCmdLine *pCmdLine, int nParam1, int nParam2)
{
	if (!g_Server.IsLoaded())
	{
		printf("Server not loaded.\n");
		return;
	}

	if (g_Server.IsRunning() != TRUE)
	{
		printf("No game running.\n");
		return;
	}

	g_Server.Stop();
}


void Cmd_Exec(CCmdLine *pCmdLine, int nParam1, int nParam2)
{
	if (!g_Server.IsLoaded())
	{
		printf("Server not loaded.\n");
		return;
	}

	if (pCmdLine)
	{
		if (pCmdLine->GetNumArgs() == 1)
		{
			printf("USAGE: exec [config file name]\n");
			return;
		}

		g_Server.ExecFile(pCmdLine->GetArg(1));
	}
}


static int FindClient(char *sName)
{
	char sClient[65];
	ClientInfo info;
	int nClients = g_Server.m_pServer->GetNumClients();

	for (int i = 0; i < nClients; i++)
	{
		if (g_Server.m_pServer->GetClientName(i, sClient, sizeof(sClient)) == TRUE)
		{
			if (g_Server.m_pServer->GetClientInfo(i, &info) == TRUE)
			{
				if (stricmp(info.m_sName, sName) == 0)
					return info.m_ClientID;
			}
		}
	}

	return -1;
}


void Cmd_Kick(CCmdLine *pCmdLine, int nParam1, int nParam2)
{
	if (!g_Server.IsLoaded())
	{
		printf("Server not loaded.\n");
		return;
	}

	if (g_Server.IsRunning() != TRUE)
	{
		printf("No game running.\n");
		return;
	}

	if (pCmdLine)
	{
		if (pCmdLine->GetNumArgs() == 1)
		{
			printf("USAGE: kick [player name]\n");
			return;
		}

		int nID = FindClient(pCmdLine->GetArg(1));

		if (nID == -1)
		{
			printf("Client not found.\n");
			return;
		}

		if (g_Server.m_pServer->BootClient(nID) == TRUE)
			printf("Kicked client %s.\n", pCmdLine->GetArg(1));
		else
			printf("Could not kick client %s.\n", pCmdLine->GetArg(1));
	}
}


void Cmd_KickId(CCmdLine *pCmdLine, int nParam1, int nParam2)
{
	if (!g_Server.IsLoaded())
	{
		printf("Server not loaded.\n");
		return;
	}

	if (g_Server.IsRunning() != TRUE)
	{
		printf("No game running.\n");
		return;
	}

	if (pCmdLine)
	{
		if (pCmdLine->GetNumArgs() == 1)
		{
			printf("USAGE: kick_id [client id]\n");
			return;
		}

		int nID = atoi(pCmdLine->GetArg(1));

		if (g_Server.m_pServer->BootClient(nID) == TRUE)
			printf("Kicked client with id %d.\n", nID);
		else
			printf("Could not kick client with id %d.\n", nID);
	}
}


void Cmd_ListIds(CCmdLine *pCmdLine, int nParam1, int nParam2)
{
	char sClient[65];
	ClientInfo info;

	if (!g_Server.IsLoaded())
	{
		printf("Server not loaded.\n");
		return;
	}

	if (g_Server.IsRunning() != TRUE)
	{
		printf("No game running.\n");
		return;
	}

	if (pCmdLine)
	{
		int nClients = g_Server.m_pServer->GetNumClients();

		if (nClients == 0)
		{
			printf("No clients connected.\n");
			return;
		}

		for (int i = 0; i < nClients; i++)
		{
			if (g_Server.m_pServer->GetClientName(i, sClient, sizeof(sClient)) == TRUE)
			{
				if (g_Server.m_pServer->GetClientInfo(i, &info) == TRUE)
					printf("% 32s = %d\n", sClient, info.m_ClientID);
			}
		}
	}
}


void Cmd_NextLevel(CCmdLine *pCmdLine, int nParam1, int nParam2)
{
	if (!g_Server.IsLoaded())
	{
		printf("Server not loaded.\n");
		return;
	}

	if (g_Server.IsRunning() != TRUE)
	{
		printf("No game running.\n");
		return;
	}

	g_Server.m_pServer->SendToServerShell("NEXTLEVEL");
}


void Cmd_Say(CCmdLine *pCmdLine, int nParam1, int nParam2)
{
	char sMsg[256];

	if (!g_Server.IsLoaded())
	{
		printf("Server not loaded.\n");
		return;
	}

	if (g_Server.IsRunning() != TRUE)
	{
		printf("No game running.\n");
		return;
	}

	_snprintf(sMsg, sizeof(sMsg) - 1, "SAY:[Server] %s", pCmdLine->GetArg(1));
	g_Server.SendToServerShell(sMsg);
}


void Cmd_Msg(CCmdLine *pCmdLine, int nParam1, int nParam2)
{
	char sMsg[256];

	if (!g_Server.IsLoaded())
	{
		printf("Server not loaded.\n");
		return;
	}

	if (g_Server.IsRunning() != TRUE)
	{
		printf("No game running.\n");
		return;
	}

	_snprintf(sMsg, sizeof(sMsg) - 1, "MSG:[Server] %s", pCmdLine->GetArg(1));
	g_Server.SendToServerShell(sMsg);
}
