// ----------------------------------------------------------------------- //
//
// MODULE  : LAUNCH.H
//
// PURPOSE : Starts the engine
//
// ----------------------------------------------------------------------- //

#ifndef __LAUNCH_H__
#define __LAUNCH_H__

BOOL	IsRezInstalled();
BOOL	IsMusicInstalled();
BOOL	IsMoviesInstalled();
BOOL	GetInstallPath(char *szPath, DWORD dwSize);
BOOL	LaunchGame(HWND hWnd);

#endif  // __LAUNCH_H__
