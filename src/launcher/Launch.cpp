// ----------------------------------------------------------------------- //
//
// MODULE  : LAUNCH.CPP
//
// PURPOSE : Starts the engine (Launch.h)
//
// NOTES   : Retail range 0x004039b0..0x0040422e.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "Psycho.h"
#include "Launch.h"
#include "CRegKey.h"
#include "CDCheck.h"
#include "DisplayMgr.h"
#include "Settings.h"
#include "StringMgr.h"
#include "Resource.h"
#ifdef KISSSRC_MODERN
#include "../modern/launcher/m1_launch.h"
#endif

#define LAUNCHER_KEY	"Software\\Third Law Interactive\\Psycho Circus Launcher\\1.0"

BOOL IsRezInstalled()
{
	CRegKey key;
	DWORD dwValue;

	LONG lRes = key.Open(HKEY_CURRENT_USER, LAUNCHER_KEY);
	if (lRes == ERROR_SUCCESS)
	{
		lRes = key.QueryValue(dwValue, "RezInstalled");
		if (lRes == ERROR_SUCCESS)
			return TRUE;
	}
	return FALSE;
}

BOOL IsMusicInstalled()
{
	CRegKey key;
	DWORD dwValue;

	LONG lRes = key.Open(HKEY_CURRENT_USER, LAUNCHER_KEY);
	if (lRes == ERROR_SUCCESS)
	{
		lRes = key.QueryValue(dwValue, "MusicInstalled");
		if (lRes == ERROR_SUCCESS)
			return TRUE;
	}
	return FALSE;
}

BOOL IsMoviesInstalled()
{
	CRegKey key;
	DWORD dwValue;

	LONG lRes = key.Open(HKEY_CURRENT_USER, LAUNCHER_KEY);
	if (lRes == ERROR_SUCCESS)
	{
		lRes = key.QueryValue(dwValue, "MoviesInstalled");
		if (lRes == ERROR_SUCCESS)
			return TRUE;
	}
	return FALSE;
}

BOOL GetInstallPath(char *szPath, DWORD dwSize)
{
	CRegKey key;

	LONG lRes = key.Open(HKEY_CURRENT_USER, LAUNCHER_KEY);
	if (lRes == ERROR_SUCCESS)
	{
		lRes = key.QueryValue(szPath, "InstallPath", &dwSize);
		if (lRes == ERROR_SUCCESS)
			return TRUE;
	}
	return FALSE;
}

BOOL LaunchGame(HWND hWnd)
{
	CCDCheck cd;
	CString sCmdLine;
	CRegKey key;
	char szPath[MAX_PATH];
	char szPatchRez[MAX_PATH];
#ifdef KISSSRC_MODERN
	char szCmdLine[4096];
#else
	char szCmdLine[1024];
#endif

#ifdef KISSSRC_MODERN
	// M-2, M-3 (docs/MODERN.md): all the files are beside the program. There
	// is no disc, and nothing comes from the registry.
	BOOL bMovies = TRUE;
	BOOL bMusic = TRUE;
	BOOL bRez = TRUE;
	char cDrive = 0;
#else
	BOOL bMovies = IsMoviesInstalled();
	BOOL bMusic = IsMusicInstalled();
	BOOL bRez = IsRezInstalled();
	char cDrive = 0;
#endif

	if (!bMovies || !bMusic || !bRez)
	{
		cDrive = cd.GetDrive();
		if (!cDrive)
		{
			::MessageBox(hWnd, GetResString(IDS_INSERT_CD), GetResString(IDS_APP_TITLE), MB_OK);
			return FALSE;
		}
	}

#ifndef KISSSRC_MODERN
	if (g_Globals.m_bCheckCD == TRUE)
	{
		if (!cd.Check(hWnd))
			return FALSE;
	}
#endif

#ifdef KISSSRC_MODERN
	BOOL bInstalled = M1ProgramDir(szPath, MAX_PATH);
#else
	BOOL bInstalled = GetInstallPath(szPath, MAX_PATH);
#endif
	if (!bInstalled)
	{
		if (!GetCurrentDirectory(MAX_PATH, szPath))
		{
			::MessageBox(hWnd, GetResString(IDS_NO_CURRENT_DIR), GetResString(IDS_APP_TITLE), MB_OK);
			return FALSE;
		}
	}

	sCmdLine = szPath;
	if (szPath[strlen(szPath) - 1] != '\\' && szPath[strlen(szPath) - 1] != '/')
		sCmdLine += "\\";
	sCmdLine += "CLIENT.EXE -windowtitle \"The Nightmare Child\"";

	BOOL bRoot = FALSE;
	if (strlen(szPath) == 3)
		bRoot = TRUE;

#ifdef KISSSRC_MODERN
	// Retail clears szPatchRez only when its key opens (docs/RETAIL_BUGS.md).
	// The name is that of the retail patches.
	strcpy(szPatchRez, "KPCPatch.rez");
	if (GetFileAttributes(M1ProgramFile(szPatchRez)) == 0xFFFFFFFF)
		szPatchRez[0] = 0;
#else
	LONG lRes = key.Open(HKEY_CURRENT_USER, LAUNCHER_KEY);
	if (lRes == ERROR_SUCCESS)
	{
		memset(szPatchRez, 0, sizeof(szPatchRez));
		DWORD dwSize = MAX_PATH;
		key.QueryValue(szPatchRez, "PatchRez", &dwSize);
	}
#endif

	sCmdLine += " -exedir \"";
	sCmdLine += szPath;
	sCmdLine += "\"";

	if (!bMovies || !bMusic)
	{
		sCmdLine += " -rez \"";
		sCmdLine += cDrive;
		sCmdLine += ":\\Psycho";
		sCmdLine += "\"";
	}
	if (!bRez)
	{
		sCmdLine += " -rez \"";
		sCmdLine += cDrive;
		sCmdLine += ":\\Psycho\\psycho.rez";
		sCmdLine += "\"";
	}

	sCmdLine += " -rez \"";
	sCmdLine += szPath;
	if (!bRoot)
		sCmdLine += "\\";
	sCmdLine += "psycho.rez\"";

	sCmdLine += " -rez \"";
	sCmdLine += szPath;
	sCmdLine += "\"";

	if (szPatchRez[0])
	{
		sCmdLine += " -rez \"";
		sCmdLine += szPath;
		sCmdLine += "\\";
		sCmdLine += szPatchRez;
		sCmdLine += "\" ";
	}

	if (g_Globals.m_bUseDisplay == TRUE && g_Globals.m_pDisplayMgr)
	{
		CString sDisplay = g_Globals.m_pDisplayMgr->GetCmdLine();
		if (!sDisplay.IsEmpty())
		{
			sCmdLine += " ";
			sCmdLine += sDisplay;
		}
	}

	g_Settings.GetCmdLine(sCmdLine);

	if (g_Globals.m_bConnect == TRUE)
	{
		for (int i = 0; i < g_Globals.m_Args.GetCount(); i++)
		{
			for (int j = 0; j < NUM_LAUNCH_ARGS; j++)
			{
				if (stricmp(g_LaunchArgs[j].m_szName, g_Globals.m_Args.GetArg(i)) == 0)
				{
					if (g_LaunchArgs[j].m_bHasValue == TRUE)
					{
						sCmdLine += " ";
						sCmdLine += g_Globals.m_Args.GetArg(i);
						if (i + 1 < g_Globals.m_Args.GetCount())
						{
							i++;
							sCmdLine += " ";
							sCmdLine += g_Globals.m_Args.GetArg(i);
						}
					}
				}
			}
		}
	}

#ifdef KISSSRC_MODERN
	// psycho.exe gives its own arguments to the game (Steam's launch options)
	if (g_bM1Direct && g_Globals.m_bConnect != TRUE && theApp.m_lpCmdLine[0])
	{
		sCmdLine += " ";
		sCmdLine += theApp.m_lpCmdLine;
	}
	if (sCmdLine.GetLength() >= sizeof(szCmdLine))
	{
		::MessageBox(hWnd, "The command line of the game is too long.", GetResString(IDS_APP_TITLE), MB_OK);
		return FALSE;
	}

#endif
	// Shift: show the command line, and let the player stop
	if (GetAsyncKeyState(VK_SHIFT) & 0x80000000)
	{
		if (::MessageBox(hWnd, sCmdLine, "Command Line String", MB_OKCANCEL) == IDCANCEL)
			return FALSE;
	}

	STARTUPINFO si;
	PROCESS_INFORMATION pi;
	GetStartupInfo(&si);
	strcpy(szCmdLine, sCmdLine);
	if (!CreateProcess(NULL, szCmdLine, NULL, NULL, FALSE,
		CREATE_DEFAULT_ERROR_MODE | CREATE_NEW_PROCESS_GROUP, NULL, szPath, &si, &pi))
	{
		::MessageBox(NULL, GetResString(IDS_NO_CLIENT_EXE), GetResString(IDS_APP_TITLE), MB_OK);
		return FALSE;
	}
#ifdef KISSSRC_MODERN
	// M-1: stay until the game stops
	if (hWnd)
		ShowWindow(hWnd, SW_HIDE);
	M1WaitForGame(&pi);
#endif
	return TRUE;
}
