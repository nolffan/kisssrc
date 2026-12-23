// ----------------------------------------------------------------------- //
//
// MODULE  : CDCHECK.CPP
//
// PURPOSE : Finds the game's disc (CDCheck.h)
//
// NOTES   : Retail range 0x00401780..0x0040198c.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "CDCheck.h"
#include "StringMgr.h"
#include "Resource.h"

// Asks for the disc until it is in a drive, or until the player cancels.
BOOL CCDCheck::Check(HWND hWnd)
{
	{
		CWaitCursor wait;
		if (IsDiscIn())
			return TRUE;
	}

	while (1)
	{
		char *szText = GetResString(IDS_INSERT_CD);
		if (::MessageBox(hWnd, szText, "KISS Psycho Circus", MB_OKCANCEL | MB_ICONEXCLAMATION) != IDOK)
			break;

		CWaitCursor wait;
		if (IsDiscIn())
			return TRUE;

		Sleep(1000);
		if (IsDiscIn())
			return TRUE;
	}
	return FALSE;
}

BOOL CCDCheck::IsDiscIn()
{
	return GetDrive() != 0;
}

BOOL CCDCheck::FileExists(char *szFile)
{
	OFSTRUCT of;

	if (!szFile)
		return FALSE;
	if (!*szFile)
		return FALSE;
	return OpenFile(szFile, &of, OF_EXIST) != HFILE_ERROR;
}

// Nothing calls this one, and the linker removes it. The body is a guess, from
// two marks in the retail image: the string "%c:\\" is before GetDrive's other
// string, and the import of GetCurrentDirectory is before those of CRegKey.cpp.
BOOL CCDCheck::IsCurrentDriveCDRom()
{
	char szDir[MAX_PATH];
	char szRoot[256];

	GetCurrentDirectory(MAX_PATH, szDir);
	sprintf(szRoot, "%c:\\", szDir[0]);
	return GetDriveType(szRoot) == DRIVE_CDROM;
}

// The letter of the CD-ROM drive that holds \Psycho\PSYCHO.EXE, or 0.
char CCDCheck::GetDrive()
{
	char szRoot[256];
	char szFile[256];

	if (!m_cDrive)
	{
		for (char c = 'A'; c <= 'Z'; c++)
		{
			sprintf(szRoot, "%c:\\", c);
			if (GetDriveType(szRoot) == DRIVE_CDROM)
			{
				sprintf(szFile, "%c:\\Psycho\\PSYCHO.EXE", c);
				if (FileExists(szFile))
				{
					m_cDrive = c;
					return c;
				}
			}
		}
		return 0;
	}
	return m_cDrive;
}
