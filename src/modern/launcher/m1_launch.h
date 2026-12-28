// M-1 and M-3 (docs/MODERN.md): what the modern launcher has and the
// retail launcher does not. From shogosrc's m1_launch.h. src/launcher/
// includes it in KISSSRC_MODERN blocks, after stdafx.h.

#ifndef __M1_LAUNCH_H__
#define __M1_LAUNCH_H__

// 1 in psycho.exe, 0 in PsychoLauncher.exe (m1_direct.cpp).
extern "C" int g_bM1Direct;

// The settings of the launcher, in the directory of the program. Retail
// has them in the registry.
#define M3_INI_FILE		"launcher.ini"
#define M3_INI_SECTION	"Launcher"

// The directory of the program, without a backslash at its end, but
// "C:\" for a root. FALSE if the path is too long.
static inline BOOL M1ProgramDir(char *szDir, DWORD dwSize)
{
	DWORD nLen = GetModuleFileName(NULL, szDir, dwSize);
	if (nLen == 0 || nLen >= dwSize)
		return FALSE;

	char *pSlash = strrchr(szDir, '\\');
	if (!pSlash)
		return FALSE;

	if (pSlash == szDir + 2)
		pSlash++;
	*pSlash = 0;
	return TRUE;
}

// The full path of a file in that directory.
static inline CString M1ProgramFile(const char *szName)
{
	char szDir[MAX_PATH];
	CString sPath;

	if (M1ProgramDir(szDir, sizeof(szDir)))
	{
		sPath = szDir;
		if (szDir[strlen(szDir) - 1] != '\\')
			sPath += "\\";
	}
	sPath += szName;
	return sPath;
}

// Waits until the game stops, and handles the messages of this thread
// meanwhile. Steam (its overlay, Remote Play and its play time) looks at
// the program that it started: that program must not stop before the game.
static inline void M1WaitForGame(PROCESS_INFORMATION *pPi)
{
	CloseHandle(pPi->hThread);

	for (;;)
	{
		DWORD nWait = MsgWaitForMultipleObjects(1, &pPi->hProcess, FALSE, INFINITE, QS_ALLINPUT);
		if (nWait != WAIT_OBJECT_0 + 1)
			break;		// the game stopped, or the wait failed

		MSG msg;
		BOOL bQuit = FALSE;
		while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
			{
				PostQuitMessage((int)msg.wParam);
				bQuit = TRUE;
				break;
			}
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		if (bQuit)
			break;
	}

	CloseHandle(pPi->hProcess);
}

#endif  // __M1_LAUNCH_H__
