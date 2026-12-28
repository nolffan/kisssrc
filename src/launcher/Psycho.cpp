// ----------------------------------------------------------------------- //
//
// MODULE  : PSYCHO.CPP
//
// PURPOSE : The application (Psycho.h)
//
// NOTES   : Retail range 0x00404ae0..0x00405232.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "Psycho.h"
#include "PsychoDlg.h"
#include "DisplayMgr.h"
#include "CRegKey.h"
#include "CDCheck.h"
#include "Launch.h"
#include "Settings.h"
#include "StringMgr.h"
#ifdef KISSSRC_MODERN
#include "../modern/launcher/m1_launch.h"
#endif

BEGIN_MESSAGE_MAP(CPsychoApp, CWinApp)
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

CPsychoApp theApp;			// 0x00426e60
CGlobals g_Globals;

LaunchArg g_LaunchArgs[NUM_LAUNCH_ARGS] =
{
	{ "+connect", TRUE },
	{ "+name", TRUE },
	{ "+password", TRUE },
	{ "+ip", TRUE },
	{ "+team", TRUE },
	{ "+host", TRUE },
};

CPsychoApp::CPsychoApp()
{
}

void CPsychoApp::ParseCmdLine(char *szCmdLine)
{
	g_Globals.m_Args.Parse(szCmdLine);
	for (int i = 0; i < g_Globals.m_Args.GetCount(); i++)
	{
		if (stricmp(g_Globals.m_Args.GetArg(i), "-nocd") == 0)
			g_Globals.m_bCheckCD = FALSE;
		else if (stricmp(g_Globals.m_Args.GetArg(i), "+connect") == 0)
			g_Globals.m_bConnect = TRUE;
	}
}

BOOL CPsychoApp::InitInstance()
{
	g_Globals.m_hInstance = m_hInstance;

	Enable3dControlsStatic();

	if (!InitResStrings(m_hInstance))
		::MessageBox(NULL, "Could not initialize string manager!!", "Error", MB_OK);

	ParseCmdLine(m_lpCmdLine);
	g_Settings.Load();

#ifdef KISSSRC_MODERN
	// M-1, M-2 (docs/MODERN.md): the disc is not necessary, and all the
	// files are in the directory of the program. psycho.exe starts the game
	// directly; it makes no change to the settings.
	SetCurrentDirectory(M1ProgramFile(""));
	if (g_bM1Direct)
	{
		LaunchGame(NULL);
		return FALSE;
	}

	if (g_Globals.m_bConnect == TRUE)
#else
	// Started from the disc, and not installed: run the setup
	CCDCheck cd;
	char cDrive = cd.GetDrive();
	if (cDrive)
	{
		char szCurDir[MAX_PATH];
		szCurDir[0] = 0;
		GetCurrentDirectory(MAX_PATH, szCurDir);
		_strupr(szCurDir);
		if (szCurDir[0] == cDrive && !IsInstalled())
		{
			char szDrive[256];
			_splitpath(szCurDir, szDrive, NULL, NULL, NULL);
			RunSetup(szDrive);
			return FALSE;
		}
	}

	if (g_Globals.m_bConnect == TRUE)
#endif
	{
		LaunchGame(NULL);
	}
	else
	{
		CPsychoDlg dlg;
		m_pMainWnd = &dlg;
		dlg.DoModal();
	}

	g_Settings.Save();
	return FALSE;
}

BOOL PlayResSound(char *szName, BOOL bStopFirst)
{
	if (!szName)
		return FALSE;

	HMODULE hModule = GetModuleHandle(NULL);
	if (!hModule)
		return FALSE;

	if (bStopFirst == TRUE)
		PlaySound(NULL, hModule, SND_PURGE);
	return PlaySound(szName, hModule, SND_RESOURCE | SND_ASYNC | SND_NODEFAULT | SND_NOSTOP | SND_NOWAIT);
}

void StopResSound()
{
	HMODULE hModule = GetModuleHandle(NULL);
	if (hModule)
		PlaySound(NULL, hModule, SND_PURGE);
}

BOOL CPsychoApp::IsInstalled()
{
	CRegKey key;
	char szPath[256];

	LONG lRes = key.Open(HKEY_CURRENT_USER, "Software\\Third Law Interactive\\Psycho Circus Launcher\\1.0");
	if (lRes != ERROR_SUCCESS)
		return FALSE;

	DWORD dwSize = 256;
	lRes = key.QueryValue(szPath, "InstallPath", &dwSize);
	if (lRes != ERROR_SUCCESS)
		return FALSE;
	return TRUE;
}

void CPsychoApp::RunSetup(char *szDrive)
{
	char szCmdLine[MAX_PATH];
	STARTUPINFO si;
	PROCESS_INFORMATION pi;

	_snprintf(szCmdLine, MAX_PATH - 1, "%s\\setup.exe", szDrive);
	GetStartupInfo(&si);
	if (!CreateProcess(NULL, szCmdLine, NULL, NULL, FALSE,
		CREATE_DEFAULT_ERROR_MODE | CREATE_NEW_PROCESS_GROUP, NULL, NULL, &si, &pi))
	{
		::MessageBox(NULL, GetResString(IDS_NO_SETUP_EXE), GetResString(IDS_APP_TITLE), MB_OK);
	}
}

CGlobals::~CGlobals()
{
	if (m_pDisplayMgr)
	{
		delete m_pDisplayMgr;
		m_pDisplayMgr = NULL;
	}
	StopResSound();
}
