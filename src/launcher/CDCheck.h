// ----------------------------------------------------------------------- //
//
// MODULE  : CDCHECK.H
//
// PURPOSE : Finds the game's disc
//
// ----------------------------------------------------------------------- //

#ifndef __CDCHECK_H__
#define __CDCHECK_H__

class CCDCheck
{
public:
	CCDCheck()	{ m_cDrive = 0; }

	BOOL	Check(HWND hWnd);
	BOOL	IsDiscIn();
	BOOL	FileExists(char *szFile);
	BOOL	IsCurrentDriveCDRom();
	char	GetDrive();

protected:
	char	m_cDrive;		// +0x00: the letter of the drive, 0 if not found yet
};

#endif  // __CDCHECK_H__
