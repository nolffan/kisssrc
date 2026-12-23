// ----------------------------------------------------------------------- //
//
// MODULE  : LAUNCH.H
//
// PURPOSE : Starts the engine
//
// ----------------------------------------------------------------------- //

#ifndef __LAUNCH_H__
#define __LAUNCH_H__

// An argument of the launcher that goes to the engine
struct LaunchArg
{
	char	*m_szName;
	BOOL	m_bHasValue;
};

#define NUM_LAUNCH_ARGS	6

extern LaunchArg g_LaunchArgs[NUM_LAUNCH_ARGS];		// 0x004253f0, in Psycho.cpp

BOOL	IsRezInstalled();
BOOL	IsMusicInstalled();
BOOL	IsMoviesInstalled();
BOOL	GetInstallPath(char *szPath, DWORD dwSize);
BOOL	LaunchGame(HWND hWnd);

#endif  // __LAUNCH_H__
