//------------------------------------------------------------------
//
//	FILE	  : main.cpp
//
//	PURPOSE	  : dedicated.exe, the dedicated server for the console.
//
//	CREATED	  : dedicated.exe 0x401b80..0x401c95
//
//------------------------------------------------------------------

// Includes....
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include "console.h"
#include "dedserver.h"
#ifdef KISSSRC_DEBUG
#include "../kisssrc/kisssrc_crash.h"
#endif


#define UPDATE_TIME		8		// The time between two updates, in milliseconds

// Retail has the date of its own source file here (__TIMESTAMP__).
#define BUILD_DATE		"Thu Aug 24 16:18:18 2000"


int main(int argc, char *argv[])
{
#ifdef KISSSRC_DEBUG
	KISSSRC_INSTALL_CRASH_HANDLER();
	KISSSRC_LOG(("dedicated.exe starts"));
#endif
	printf("KISS Psycho Circus: The Nightmare Child Dedicated Server\n");
	printf("--------------------------------------------------------\n\n");
	printf("Server Version: %i\n", SI_VERSION);
	printf("Build Date: %s\n\n", BUILD_DATE);

	Console_ParseSwitches(argc, argv);

	int nResult = g_Server.Load("server.dll");

	if (nResult == LOADSERVER_NODLL)
	{
		MessageBox(NULL, "Could not find server.dll", "Error Starting Server", MB_OK);
		return 1;
	}

	if (nResult == LOADSERVER_NOCREATEFN)
	{
		MessageBox(NULL, "Server.dll missing CreateServer function.", "Error Starting Server", MB_OK);
		return 1;
	}

	if (nResult == LOADSERVER_NODELETEFN)
	{
		MessageBox(NULL, "Server.dll missing DeleteServer function.", "Error Starting Server", MB_OK);
		return 1;
	}

	Console_Init();
	Console_ParseCommandLine(argc, argv);

	printf("Ready.\n");

	DWORD dwLastTime = timeGetTime();

	while (1)
	{
		if (g_ConInput.Update() == TRUE)
		{
			if (g_ConInput.GetLine())
				Console_ProcessLine(g_ConInput.GetLine());
		}

		DWORD dwTime = timeGetTime();

		if (dwTime - dwLastTime >= UPDATE_TIME)
		{
			g_Server.Update();
			dwLastTime = dwTime;
		}
	}

	return 0;
}
