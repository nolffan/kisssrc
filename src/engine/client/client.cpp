//------------------------------------------------------------------
//
//	FILE	  : client.cpp
//
//	PURPOSE	  : The client program: WinMain, the command line, the
//              main window and its message loop.
//
//	CREATED	  : Client.exe 0x4030e0..0x403e91 (the survey gives
//              0x403190: the first function, GetParameter at 0x4030e0,
//              is in the survey's range of classmgr.cpp).
//
//	NOTE	  : The names are from the LithTech 3.x engine
//              (kernel/src/sys/win/client.cpp) where 3.x has the same
//              function. Other names are ours.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include <mmsystem.h>
#include "clientglob.h"
#include "clientmgr.h"
#include "console.h"
#include "soundmgr.h"
#include "input.h"
#include "../cdaudio/musicmgr.h"
#include "engine_vars.h"
#include "render.h"
#ifdef KISSSRC_DEBUG
#include "../../kisssrc/kisssrc_crash.h"
#endif
#ifdef KISSSRC_MODERN
#include "m28_dpi.h"
#endif


// Defined in other files (to headers at integration)

	// dsys_interface.cpp (names ours; the 3.x dsi_Init and dsi_Term).
	// dsi_InitResources gives 1 when it cannot load de_msg.dll.
	int			dsi_InitResources();						// Client 0x4203f0
	void		dsi_TermResources();						// Client 0x420460
	DRESULT		dsi_SetupMessage(char *pMsg, int maxMsgLen, DRESULT dResult, va_list marker);	// Client 0x4202f0
	void		dsi_OnClientShutdown(char *pMsg);			// Client 0x4211f0
	void		dsi_PrintToConsole(char *pMsg, ...);		// Client 0x421240
	void		dsi_MessageBox(char *pMessage, char *pTitle);	// Client 0x4212e0
	BOOL		dsi_IsConsoleUp();							// Client 0x4211c0
	BOOL		dsi_IsConsoleEnabled();						// KISS client 0x1cc87a0

	// debugging.cpp: DebugOut (bdefs.h).

	// render.cpp (the 3.x names).
	extern RMode		g_RMode;							// Client 0x48bf30
	extern RenderStruct	g_RenderStruct;						// Client 0x48c0d8

	// clientmgr.cpp: the sound and the music driver of g_pClientMgr.
	CSoundMgr*	GetSoundMgr();								// Client 0x40d960
	SMusicMgr*	GetMusicMgr();								// Client 0x40d970

	// The console variables (consolecommands.cpp, console.cpp).
	extern int	g_CV_ShowRunningTime;						// Client 0x48b218 "ShowRunningTime"
	extern int	g_CV_NullRender;							// Client 0x48b21c "NullRender"
	extern int	g_CV_HighPriority;							// Client 0x48b220 "HighPriority"
	extern int	g_CV_NumConsoleLines;						// Client 0x482780 "NumConsoleLines"
	extern char	g_SSFile[];									// Client 0x482784 "Screenshot"


	// InputMgr: input.h.

	// A function that WinMain calls with the instance handle (name
	// ours). The linker shares its code with other functions: Client
	// 0x402940 (`return 1`). 1.0 has one more (0x446920, `ret`); KISS
	// does not call it.
	int			cl_InitInstance(HINSTANCE hInstance);


// ------------------------------------------------------------------ //
// Definitions.
// ------------------------------------------------------------------ //

// The engine version (DebugOut at start-up).
#define LT_BUILD_STRING		"25.1NMC"

// The most resource trees of the command line.
#define MAX_RESTREES		20

// The command line that launch.dll can give.
#define MAX_ARGS			150
#ifdef KISSSRC_MODERN
// Retail cuts a path that is longer.
#define MAX_ARG_LEN			520
#else
#define MAX_ARG_LEN			200
#endif

// The tilde key, the console key.
#define VK_TILDE			0xC0

// The most console lines (NumConsoleLines).
#define MAX_CONSOLE_LINES	90


// The arguments of the command line (WinMain makes it). All the strings
// are in one block.
struct CommandLineArgs
{
	char		**m_Argv;		// +0x00
	int			m_Argc;			// +0x04
	char		*m_pArgBuffer;	// +0x08
};

// The function of launch.dll.
typedef int (*GetLithTechCommandLineFn)(int argc, char **argv, int *pnArgs,
	char **pArgs, int nMaxArgs, int nMaxArgLen);


// ------------------------------------------------------------------ //
// Globals.
// ------------------------------------------------------------------ //

ClientGlob	g_ClientGlob;			// Client 0x489d20
DDWORD		g_EngineStartMS;		// Client 0x48a644

// KISS: the mouse buttons go to the client shell as key messages (names
// ours). The time of the last release of each button, and TRUE when the
// button is up.
DDWORD		g_LastLButtonUp = timeGetTime();	// KISS client 0x1d49e88
DDWORD		g_LastMButtonUp = timeGetTime();	// KISS client 0x1d4aa0c
DDWORD		g_LastRButtonUp = timeGetTime();	// KISS client 0x1d4aa18
static BOOL	g_bLButtonIsUp = TRUE;				// KISS client 0x1d3f3a8
static BOOL	g_bRButtonIsUp = TRUE;				// KISS client 0x1d3f3ac
static BOOL	g_bMButtonIsUp = TRUE;				// KISS client 0x1d3f3b0

// The key codes of the mouse messages (names ours). A button that goes
// down gives VK_LBUTTON, VK_RBUTTON or VK_MBUTTON.
#define KEY_LBUTTONDBLCLK	0xB0
#define KEY_RBUTTONDBLCLK	0xB1
#define KEY_MBUTTONDBLCLK	0xB2
#define KEY_LBUTTONHELD		0xB3
#define KEY_RBUTTONHELD		0xB4
#define KEY_MBUTTONHELD		0xB5


// ------------------------------------------------------------------ //
// Functions.
// ------------------------------------------------------------------ //

// Client 0x4030e0. Finds "name" or "-name" (no case) in the arguments
// and gives the argument after it ("" if it is the last one). NULL if
// the argument is not there.
static char* GetParameter(char *pName, int argc, char **argv)
{
	char dashName[256];
	int i;

	sprintf(dashName, "%s%s", "-", pName);

	for (i=0; i < argc; i++)
	{
		if (CHelpers::UpperStrcmp(argv[i], pName) || CHelpers::UpperStrcmp(argv[i], dashName))
		{
			if (i < argc-1)
				return argv[i+1];
			else
				return g_EmptyString;
		}
	}

	return DNULL;
}


// Client 0x403190. GetParameter with the command line of the C library.
static char* GetCommandLineParameter(char *pName)
{
	return GetParameter(pName, __argc, __argv);
}


// KISS client 0x1ca6610 (name ours). Adds a key message. It does not
// examine the size of the buffer.
static void AddKeyDown(DDWORD key, DDWORD rep)
{
#ifdef KISSSRC_MODERN
	// Retail writes past the end of the buffer (a button that stays down
	// adds a message for each window message).
	if (g_ClientGlob.m_nKeyDowns >= MAX_KEYBUFFER)
		return;

#endif
	g_ClientGlob.m_KeyDowns[g_ClientGlob.m_nKeyDowns] = key;
	g_ClientGlob.m_KeyDownReps[g_ClientGlob.m_nKeyDowns] = rep;
	++g_ClientGlob.m_nKeyDowns;
}


static BOOL StartClient(ClientGlob *pGlob, CommandLineArgs *pArgs);
static LRESULT WINAPI MainWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);


// Client 0x4031b0.
static int RunClientApp(HINSTANCE hInstance, CommandLineArgs *pArgs)
{
	WNDCLASS wndclass;
	MSG msg;
	RECT wndRect, screenRect;
	ClientGlob *pGlob;
	int nExitValue;
	BOOL bOutOfMemory;
	char *pArg;
	int status;
	CClientMgr *pClientMgr;

	pGlob = &g_ClientGlob;

	// Init the globals.
	memset(pGlob, 0, sizeof(*pGlob));
	nExitValue = 0;

	g_pLocalDir = GetParameter("exedir", pArgs->m_Argc, pArgs->m_Argv);
	pArg = GetParameter("DebugStructBanks", pArgs->m_Argc, pArgs->m_Argv);
	if (pArg)
		g_bDebugStructBanks = TRUE;

	// Set the jump-to position for memory errors...
	bOutOfMemory = FALSE;
	if (setjmp(pGlob->m_MemoryJmp) != 0)
	{
		bOutOfMemory = TRUE;
		goto END_MAINLOOP;
	}

#ifdef KISSSRC_MODERN
	// M-3 (docs/MODERN.md): the files that the engine and the game write
	// (autoexec.cfg, the saved games, the logs) have paths relative to the
	// current directory. Make it the directory of Client.exe, also when
	// it starts from another directory. "-workingdir" can change it after.
	{
		char exeDir[MAX_PATH];
		DWORD exeLen = GetModuleFileName(DNULL, exeDir, sizeof(exeDir));
		char *pSlash = (exeLen > 0 && exeLen < sizeof(exeDir)) ? strrchr(exeDir, '\\') : DNULL;
		if (pSlash)
		{
			pSlash[1] = 0;
			SetCurrentDirectory(exeDir);
		}
	}
#endif
	// Set the working directory.
	pArg = GetParameter("workingdir", pArgs->m_Argc, pArgs->m_Argv);
	if (pArg)
		SetCurrentDirectory(pArg);

	pGlob->m_bInputEnabled = TRUE;

	// Initialize the system-dependent modules.
	status = dsi_InitResources();
	if (status != 0)
	{
		if (status == 1)
			MessageBox(DNULL, "Unable to load de_msg.dll.", "Error", MB_OK);
		else
			MessageBox(DNULL, "Unknown error initializing engine.", "Error", MB_OK);

		dsi_TermResources();
		return -1;
	}

	// Initialize the client.
	pGlob->m_hInstance = hInstance;
	pGlob->m_WndClassName = "LithTech";
	pGlob->m_pClientMgr = CreateClientMgr();
	pGlob->m_bClientActive = TRUE;

	pGlob->m_WndCaption = GetParameter("windowtitle", pArgs->m_Argc, pArgs->m_Argv);
	if (!pGlob->m_WndCaption)
		pGlob->m_WndCaption = "Psycho Circus";

	pGlob->m_bBreakOnError = GetParameter("breakonerror", pArgs->m_Argc, pArgs->m_Argv) != DNULL;

	// Create the main window.
	wndclass.style			= CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
	wndclass.lpfnWndProc	= MainWndProc;
	wndclass.cbClsExtra		= 0;
	wndclass.cbWndExtra		= 0;
	wndclass.hInstance		= pGlob->m_hInstance;
	wndclass.hIcon			= LoadIcon(DNULL, IDI_APPLICATION);
	wndclass.hCursor		= LoadCursor(DNULL, IDC_ARROW);
	wndclass.hbrBackground	= (HBRUSH)GetStockObject(BLACK_BRUSH);
	wndclass.lpszMenuName	= DNULL;
	wndclass.lpszClassName	= pGlob->m_WndClassName;

	RegisterClass(&wndclass);

	GetWindowRect(GetDesktopWindow(), &screenRect);

	pGlob->m_hMainWnd = CreateWindow(pGlob->m_WndClassName,
		pGlob->m_WndCaption,
		WS_VISIBLE | WS_BORDER | WS_MAXIMIZEBOX,
		((screenRect.right - screenRect.left) - 320) / 2,
		((screenRect.bottom - screenRect.top) - 200) / 2,
		320,
		200,
		DNULL,
		DNULL,
		pGlob->m_hInstance,
		DNULL);

	if (StartClient(pGlob, pArgs))
	{
		pGlob->m_bProcessWindowMessages = TRUE;
		ShowWindow(pGlob->m_hMainWnd, SW_SHOWNORMAL);
		UpdateWindow(pGlob->m_hMainWnd);

		while (TRUE)
		{
			DRESULT dResult = pGlob->m_pClientMgr->Update();
			if (dResult != DE_OK)
				break;

			// Give our process high priority?
			if (g_CV_HighPriority)
			{
				dsi_PrintToConsole("Setting process to high priority");
				SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);
			}

			if (g_CV_ShowRunningTime)
			{
				dsi_PrintToConsole("Running for %.1f seconds", (float)(timeGetTime() - g_EngineStartMS) * 0.001f);
			}

			// Center the mouse in the window.
			if (g_CV_CursorCenter && !g_ClientGlob.m_bLostFocus)
			{
				GetWindowRect(pGlob->m_hMainWnd, &wndRect);
				SetCursorPos((wndRect.right - wndRect.left) / 2, (wndRect.bottom - wndRect.top) / 2);
			}

			while (PeekMessage(&msg, DNULL, 0, 0, PM_REMOVE))
			{
				if (msg.message == WM_QUIT)
				{
					nExitValue = msg.wParam;
					goto END_MAINLOOP;
				}

				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
	}

END_MAINLOOP:;

	if (pGlob)
	{
		// Check for an error message to show...
		if (pGlob->m_ExitMessage[0])
		{
			r_TermRender(pGlob->m_pClientMgr, 2);
			dsi_MessageBox(pGlob->m_ExitMessage, pGlob->m_WndCaption);
		}

		pGlob->m_bProcessWindowMessages = FALSE;

		pClientMgr = pGlob->m_pClientMgr;
		delete pClientMgr;
	}

	dsi_TermResources();

	if (bOutOfMemory)
	{
		ShowWindow(pGlob->m_hMainWnd, SW_HIDE);
		MessageBox(GetDesktopWindow(), "Out of memory", pGlob->m_WndCaption, MB_OK);
	}

	return nExitValue;
}


// Client 0x403530. Reads the game options of the command line and
// starts the client manager.
static BOOL StartClient(ClientGlob *pGlob, CommandLineArgs *pArgs)
{
	int i;
	char *pDir, *pConfigFile;
	DDWORD initStartTime;
	short control;

	// Single precision for the FPU.
	_asm
	{
		fstcw	control
		and		control, 0xfcff
		fldcw	control
	}

	pGlob->m_bHost = GetParameter("host", pArgs->m_Argc, pArgs->m_Argv) != DNULL;
	pGlob->m_pWorldName = GetParameter("world", pArgs->m_Argc, pArgs->m_Argv);

	// Find all the resource trees. cc_RunConfigFile2 uses the list too.
	g_nResourceDirs = 0;
	for (i=0; i < pArgs->m_Argc-1; i++)
	{
		if (stricmp(pArgs->m_Argv[i], "-rez") == 0)
		{
			g_ResourceDirs[g_nResourceDirs] = pArgs->m_Argv[i+1];
			g_nResourceDirs++;
			if (g_nResourceDirs >= MAX_RESTREES)
				break;
		}
	}

	if (GetParameter("noinput", pArgs->m_Argc, pArgs->m_Argv))
		pGlob->m_bInputEnabled = FALSE;

	pDir = GetParameter("workingdir", pArgs->m_Argc, pArgs->m_Argv);
	if (pDir)
		SetCurrentDirectory(pDir);

	pConfigFile = GetParameter("config", pArgs->m_Argc, pArgs->m_Argv);
	if (!pConfigFile)
		pConfigFile = "autoexec.cfg";

	initStartTime = timeGetTime();
	if (pGlob->m_pClientMgr->Init(g_ResourceDirs, g_nResourceDirs, pConfigFile) != DE_OK)
		return FALSE;

	DebugOut("LithTech build %s initialized in %.2f seconds.\n",
		LT_BUILD_STRING, (float)(timeGetTime() - initStartTime) * 0.001f);

	return TRUE;
}


// Client 0x4036a0.
static LRESULT WINAPI MainWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	char messageString[256], fileName[200];
	int i;
	FILE *fp;
	PAINTSTRUCT ps;
	WPARAM wSysParam;
	LTCommandVar *pVar;
	DDWORD button, time, doubleClickTime;

	if (g_ClientGlob.m_bProcessWindowMessages)
	{
		switch (message)
		{
			case WM_ACTIVATEAPP:
			{
				// If a dialog is up, dsi_PreDialog and dsi_PostDialog do it.
				if (!g_CV_NullRender && !g_ClientGlob.m_bDialogUp)
				{
					if (wParam)
					{
						if (g_ClientGlob.m_bLostFocus)
						{
							if (!g_ClientGlob.m_bRendererShutdown)
							{
								// Restore the video mode.
								OutputDebugString("Regained focus.. initializing renderer.\n");

								if (r_InitRender(g_ClientGlob.m_pClientMgr, &g_RMode) != DE_OK)
								{
									dsi_SetupMessage(messageString, sizeof(messageString)-1, DE_UNABLETORESTOREVIDEO, DNULL);
									dsi_OnClientShutdown(messageString);
								}
							}

							if ((&g_ClientGlob.m_pClientMgr->m_SoundMgr)->m_bValid)
								(&g_ClientGlob.m_pClientMgr->m_SoundMgr)->ReacquireDigitalHandle();
						}

						g_ClientGlob.m_pClientMgr->ClearInput();
						g_ClientGlob.m_bLostFocus = FALSE;
						g_ClientGlob.m_bClientActive = TRUE;
					}
					else
					{
						OutputDebugString("Losing focus.. shutting down renderer.\n");
						r_TermRender(g_ClientGlob.m_pClientMgr, 1);

						g_ClientGlob.m_pClientMgr->ClearInput();
						g_ClientGlob.m_bLostFocus = TRUE;
						g_ClientGlob.m_bClientActive = FALSE;

						if (!g_ClientGlob.m_bAppClosing && (&g_ClientGlob.m_pClientMgr->m_SoundMgr)->m_bValid)
							(&g_ClientGlob.m_pClientMgr->m_SoundMgr)->ReleaseDigitalHandle();
					}
				}

				return 0;
			}

			case WM_PAINT:
			{
				BeginPaint(hwnd, &ps);
				EndPaint(hwnd, &ps);
				return 0;
			}

			case WM_DESTROY:
			{
				dsi_OnClientShutdown(DNULL);
				return 0;
			}

			case WM_KEYDOWN:
			{
				if (wParam == VK_TILDE)
				{
					// KISS: only if the console is enabled (or to close it).
					if (dsi_IsConsoleEnabled() == TRUE ||
						(dsi_IsConsoleEnabled() == FALSE && g_ClientGlob.m_bIsConsoleUp == TRUE))
					{
						if ((GetAsyncKeyState(VK_SHIFT) & 0x8000) && (GetAsyncKeyState(VK_CONTROL) & 0x8000))
						{
							g_CV_NumConsoleLines = 0;
						}
						else if (GetAsyncKeyState(VK_SHIFT) & 0x8000)
						{
							++g_CV_NumConsoleLines;
						}
						else if (GetAsyncKeyState(VK_CONTROL) & 0x8000)
						{
							--g_CV_NumConsoleLines;
						}
						else
						{
							g_ClientGlob.m_bIsConsoleUp = !g_ClientGlob.m_bIsConsoleUp;
							if (!g_ClientGlob.m_bIsConsoleUp)
							{
								if (g_ClientGlob.m_pClientMgr && g_ClientGlob.m_pClientMgr->m_InputMgr)
									g_ClientGlob.m_pClientMgr->m_InputMgr->FlushInputBuffers(g_ClientGlob.m_pClientMgr->m_InputMgr);
							}
						}

						if (g_CV_NumConsoleLines < 0)
							g_CV_NumConsoleLines = 0;
						else if (g_CV_NumConsoleLines > MAX_CONSOLE_LINES)
							g_CV_NumConsoleLines = MAX_CONSOLE_LINES;
					}
				}
				else if (dsi_IsConsoleUp() && wParam == VK_UP)
				{
					con_CycleCommandsBack();
				}
				else if (dsi_IsConsoleUp() && wParam == VK_DOWN)
				{
					con_CycleCommandsForward();
				}
				else if (!dsi_IsConsoleUp())
				{
					if (g_ClientGlob.m_nKeyDowns < MAX_KEYBUFFER)
					{
						g_ClientGlob.m_KeyDowns[g_ClientGlob.m_nKeyDowns] = wParam;
						g_ClientGlob.m_KeyDownReps[g_ClientGlob.m_nKeyDowns] = lParam & 0x7FFF;
						++g_ClientGlob.m_nKeyDowns;
					}
				}

				return 0;
			}

			// KISS: Alt and the tilde key open the console when the
			// console variable "developer" is set.
			case WM_SYSKEYDOWN:
			{
				if (wParam == VK_TILDE && (lParam & 0x20000000) && !g_ClientGlob.m_bIsConsoleUp)
				{
					pVar = cc_FindConsoleVar(&g_ClientConsoleState, "developer");
					if (pVar && pVar->floatVal != 0.0f)
					{
						g_ClientGlob.m_bIsConsoleUp = !g_ClientGlob.m_bIsConsoleUp;
						if (!g_ClientGlob.m_bIsConsoleUp)
						{
							if (g_ClientGlob.m_pClientMgr && g_ClientGlob.m_pClientMgr->m_InputMgr)
								g_ClientGlob.m_pClientMgr->m_InputMgr->FlushInputBuffers(g_ClientGlob.m_pClientMgr->m_InputMgr);
						}
					}
				}
			}
			break;

			case WM_LBUTTONDOWN:
			case WM_RBUTTONDOWN:
			case WM_MBUTTONDOWN:
			{
				if (message == WM_LBUTTONDOWN)
				{
					button = VK_LBUTTON;
					g_bLButtonIsUp = FALSE;
				}
				else if (message == WM_RBUTTONDOWN)
				{
					button = VK_RBUTTON;
					g_bRButtonIsUp = FALSE;
				}
				else if (message == WM_MBUTTONDOWN)
				{
					button = VK_MBUTTON;
					g_bMButtonIsUp = FALSE;
				}

				if (!dsi_IsConsoleUp() && g_ClientGlob.m_nKeyDowns < MAX_KEYBUFFER)
					AddKeyDown(button, 0);
			}
			break;

			case WM_LBUTTONUP:
			case WM_RBUTTONUP:
			case WM_MBUTTONUP:
			{
				if (message == WM_LBUTTONUP)
					g_bLButtonIsUp = TRUE;
				else if (message == WM_RBUTTONUP)
					g_bRButtonIsUp = TRUE;
				else if (message == WM_MBUTTONUP)
					g_bMButtonIsUp = TRUE;

				if (!dsi_IsConsoleUp() && g_ClientGlob.m_nKeyDowns < MAX_KEYBUFFER)
				{
					time = timeGetTime();
					doubleClickTime = GetDoubleClickTime();

					// RETAIL BUG: one click also adds a key message, with
					// the key code -1 (the variable is unsigned).
					button = (DDWORD)-1;
					if (message == WM_LBUTTONUP)
					{
						if ((int)(time - g_LastLButtonUp) < (int)doubleClickTime)
							button = KEY_LBUTTONDBLCLK;

						g_LastLButtonUp = time;
					}
					else if (message == WM_RBUTTONUP)
					{
						if ((int)(time - g_LastRButtonUp) < (int)doubleClickTime)
							button = KEY_RBUTTONDBLCLK;

						g_LastRButtonUp = time;
					}
					else if (message == WM_MBUTTONUP)
					{
						if ((int)(time - g_LastMButtonUp) < (int)doubleClickTime)
							button = KEY_MBUTTONDBLCLK;

						g_LastMButtonUp = time;
					}

#ifdef KISSSRC_MODERN
					if (button != (DDWORD)-1)
						AddKeyDown(button, 0);
#else
					if (button > 0)
						AddKeyDown(button, 0);
#endif
				}
			}
			break;

			case WM_SYSCOMMAND:
			{
				wSysParam = wParam & 0xFFF0;

				// No menu with the Alt key.
				if (wSysParam == SC_KEYMENU)
					return 1;

				// No screen saver.
				if (wSysParam == SC_SCREENSAVE || wSysParam == SC_MONITORPOWER)
				{
					if (!IsIconic(hwnd))
						return 1;
				}

				if (wSysParam == SC_CLOSE)
				{
					g_ClientGlob.m_bAppClosing = TRUE;

					if (GetSoundMgr()->m_bValid)
						GetSoundMgr()->StopAllSounds();

					if (GetMusicMgr() && GetMusicMgr()->m_bValid)
						GetMusicMgr()->Stop(0);
				}
			}
			break;

			case WM_CHAR:
			{
				if (dsi_IsConsoleUp() && wParam != '`')
				{
					if (g_ClientGlob.m_nKeyDowns < MAX_KEYBUFFER)
					{
						g_ClientGlob.m_KeyDowns[g_ClientGlob.m_nKeyDowns] = wParam & 0x7F;
						g_ClientGlob.m_KeyDownReps[g_ClientGlob.m_nKeyDowns] = ((DWORD)lParam >> 14) & 1;
						++g_ClientGlob.m_nKeyDowns;
					}
				}

				return 0;
			}

			case WM_KEYUP:
			{
				if (wParam == VK_F8)
				{
					if (&g_RenderStruct)
					{
						// Get a free file name.
						for (i=0; i < 3000; i++)
						{
							sprintf(fileName, "%s%d.bmp", g_SSFile, i);
							fp = fopen(fileName, "rb");
							if (fp)
							{
								fclose(fp);
							}
							else
							{
								g_RenderStruct.MakeScreenShot(fileName);
								return 0;
							}
						}
					}
				}
				else if (!dsi_IsConsoleUp())
				{
					if (g_ClientGlob.m_nKeyUps < MAX_KEYBUFFER)
						g_ClientGlob.m_KeyUps[g_ClientGlob.m_nKeyUps++] = wParam;
				}

				return 0;
			}
		}
	}

	// A button that stays down gives a key message for each window message.
	// RETAIL BUG: the number of the messages in the buffer is not examined
	// here, thus they can go past its end.
	if (!g_bLButtonIsUp && message != WM_LBUTTONDOWN)
		AddKeyDown(KEY_LBUTTONHELD, 0);

	if (!g_bRButtonIsUp && message != WM_RBUTTONDOWN)
		AddKeyDown(KEY_RBUTTONHELD, 0);

	if (!g_bMButtonIsUp && message != WM_MBUTTONDOWN)
		AddKeyDown(KEY_MBUTTONHELD, 0);

	return DefWindowProc(hwnd, message, wParam, lParam);
}


// Client 0x403bf0. Makes the command line (launch.dll can make it with
// the "launch" argument).
static BOOL BuildCommandLine(CommandLineArgs *pArgs)
{
	int nArgs;
	char *pArgPtrs[MAX_ARGS];
	char args[MAX_ARGS][MAX_ARG_LEN];
	HINSTANCE hLaunch;
	GetLithTechCommandLineFn pGetCommandLine;
	BOOL bGotArgs;
	int i;
	DDWORD totalLen;
	char *pDest;

	for (i=0; i < MAX_ARGS; i++)
	{
		pArgPtrs[i] = args[i];
		args[i][0] = 0;
	}

	if (GetCommandLineParameter("launch"))
	{
		bGotArgs = FALSE;

		hLaunch = LoadLibrary("launch.dll");
		if (hLaunch)
		{
			pGetCommandLine = (GetLithTechCommandLineFn)GetProcAddress(hLaunch, "GetLithTechCommandLine");
			if (pGetCommandLine)
				bGotArgs = pGetCommandLine(__argc, __argv, &nArgs, pArgPtrs, MAX_ARGS, MAX_ARG_LEN);

			FreeLibrary(hLaunch);
		}

		if (!bGotArgs)
		{
			MessageBox(DNULL, "Unable to load launch.dll.", "LithTech", MB_OK);
			return FALSE;
		}
	}
	else
	{
#ifdef KISSSRC_MODERN
		// M-B23 (docs/MODERN.md): retail does not test the number of
		// arguments. More than MAX_ARGS write past the arrays.
		nArgs = MIN(__argc, MAX_ARGS);
		for (i=0; i < nArgs; i++)
		{
			strncpy(args[i], __argv[i], MAX_ARG_LEN);
			args[i][MAX_ARG_LEN-1] = 0;
		}
#else
		for (i=0; i < __argc; i++)
		{
			strncpy(args[i], __argv[i], MAX_ARG_LEN);
			args[i][MAX_ARG_LEN-1] = 0;
		}

		nArgs = __argc;
#endif
	}

	// Put all the strings in one block.
	totalLen = 0;
	for (i=0; i < nArgs; i++)
		totalLen += strlen(pArgPtrs[i]) + 1;

	pArgs->m_pArgBuffer = (char*)malloc(totalLen);
	pArgs->m_Argv = (char**)malloc(nArgs * sizeof(char*));

	if (pArgs->m_pArgBuffer && pArgs->m_Argv)
	{
		pDest = pArgs->m_pArgBuffer;
		for (i=0; i < nArgs; i++)
		{
			strcpy(pDest, pArgPtrs[i]);
			pArgs->m_Argv[i] = pDest;
			pDest += strlen(pArgPtrs[i]) + 1;
		}

		pArgs->m_Argc = nArgs;
		return TRUE;
	}

	return FALSE;
}


// Client 0x403db0.
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	CommandLineArgs args;
	int ret;

#ifdef KISSSRC_DEBUG
	KISSSRC_INSTALL_CRASH_HANDLER();
	KISSSRC_LOG(("client.exe starts: %s", lpCmdLine));
#endif
	args.m_Argv = DNULL;
	args.m_Argc = 0;
	args.m_pArgBuffer = DNULL;

	g_EngineStartMS = timeGetTime();
#ifdef KISSSRC_MODERN
	M28_SetDpiAware();
#endif

	if (!cl_InitInstance(hInstance))
	{
		if (args.m_Argv)
			free(args.m_Argv);

		if (args.m_pArgBuffer)
			free(args.m_pArgBuffer);

		return 0;
	}

	if (!BuildCommandLine(&args))
	{
		if (args.m_Argv)
			free(args.m_Argv);

		if (args.m_pArgBuffer)
			free(args.m_pArgBuffer);

		return -1;
	}

	ret = RunClientApp(hInstance, &args);

	if (args.m_Argv)
		free(args.m_Argv);

	if (args.m_pArgBuffer)
		free(args.m_pArgBuffer);

	return ret;
}
