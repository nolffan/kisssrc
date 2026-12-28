// ----------------------------------------------------------------------- //
//
// MODULE  : CREGKEY.CPP
//
// PURPOSE : A registry key (CRegKey.h)
//
// NOTES   : Retail range 0x00401990..0x00401b19.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "CRegKey.h"
#ifdef KISSSRC_MODERN
#include "../modern/launcher/m1_launch.h"
#endif

LONG CRegKey::Close()
{
	LONG lRes = ERROR_SUCCESS;
	if (m_hKey != NULL)
	{
		lRes = RegCloseKey(m_hKey);
		m_hKey = NULL;
	}
	return lRes;
}

LONG CRegKey::Create(HKEY hKeyParent, LPCTSTR lpszKeyName,
	LPTSTR lpszClass, DWORD dwOptions, REGSAM samDesired,
	LPSECURITY_ATTRIBUTES lpSecAttr, LPDWORD lpdwDisposition)
{
#ifdef KISSSRC_MODERN
	// M-3 (docs/MODERN.md): no registry. All the keys are the one section
	// of launcher.ini.
	return ERROR_SUCCESS;
#else
	DWORD dw;
	HKEY hKey = NULL;
	LONG lRes = RegCreateKeyEx(hKeyParent, lpszKeyName, 0,
		lpszClass, dwOptions, samDesired, lpSecAttr, &hKey, &dw);
	if (lpdwDisposition != NULL)
		*lpdwDisposition = dw;
	if (lRes == ERROR_SUCCESS)
	{
		lRes = Close();
		m_hKey = hKey;
	}
	return lRes;
#endif
}

LONG CRegKey::Open(HKEY hKeyParent, LPCTSTR lpszKeyName, REGSAM samDesired)
{
#ifdef KISSSRC_MODERN
	return ERROR_SUCCESS;
#else
	HKEY hKey = NULL;
	LONG lRes = RegOpenKeyEx(hKeyParent, lpszKeyName, 0, samDesired, &hKey);
	if (lRes == ERROR_SUCCESS)
	{
		lRes = Close();
		m_hKey = hKey;
	}
	return lRes;
#endif
}

LONG CRegKey::QueryValue(DWORD& dwValue, LPCTSTR lpszValueName)
{
#ifdef KISSSRC_MODERN
	char szText[32];
	DWORD dwCount = sizeof(szText);
	LONG lRes = QueryValue(szText, lpszValueName, &dwCount);
	if (lRes == ERROR_SUCCESS)
		dwValue = strtoul(szText, NULL, 10);
	return lRes;
#else
	DWORD dwType = NULL;
	DWORD dwCount = sizeof(DWORD);
	LONG lRes = RegQueryValueEx(m_hKey, (LPTSTR)lpszValueName, NULL, &dwType,
		(LPBYTE)&dwValue, &dwCount);
	return lRes;
#endif
}

LONG CRegKey::QueryValue(LPTSTR szValue, LPCTSTR lpszValueName, DWORD* pdwCount)
{
#ifdef KISSSRC_MODERN
	// A text that no value has, to know a value that is not there
	GetPrivateProfileString(M3_INI_SECTION, lpszValueName, "\x01", szValue, *pdwCount, M1ProgramFile(M3_INI_FILE));
	if (szValue[0] == 1)
	{
		szValue[0] = 0;
		return ERROR_FILE_NOT_FOUND;
	}
	*pdwCount = strlen(szValue) + 1;
	return ERROR_SUCCESS;
#else
	DWORD dwType = NULL;
	LONG lRes = RegQueryValueEx(m_hKey, (LPTSTR)lpszValueName, NULL, &dwType,
		(LPBYTE)szValue, pdwCount);
	return lRes;
#endif
}

// Nothing calls the next two, and the linker removes them. The destructor
// (0x00401ac0), which the first one is the first to need, stays at this place.
LONG WINAPI CRegKey::SetValue(HKEY hKeyParent, LPCTSTR lpszKeyName, LPCTSTR lpszValue, LPCTSTR lpszValueName)
{
	CRegKey key;
	LONG lRes = key.Create(hKeyParent, lpszKeyName);
	if (lRes == ERROR_SUCCESS)
		lRes = key.SetValue(lpszValue, lpszValueName);
	return lRes;
}

LONG CRegKey::SetKeyValue(LPCTSTR lpszKeyName, LPCTSTR lpszValue, LPCTSTR lpszValueName)
{
	CRegKey key;
	LONG lRes = key.Create(m_hKey, lpszKeyName);
	if (lRes == ERROR_SUCCESS)
		lRes = key.SetValue(lpszValue, lpszValueName);
	return lRes;
}

LONG CRegKey::SetValue(DWORD dwValue, LPCTSTR lpszValueName)
{
#ifdef KISSSRC_MODERN
	char szText[32];
	sprintf(szText, "%u", dwValue);
	return SetValue(szText, lpszValueName);
#else
	return RegSetValueEx(m_hKey, lpszValueName, NULL, REG_DWORD,
		(BYTE * const)&dwValue, sizeof(DWORD));
#endif
}

LONG CRegKey::SetValue(LPCTSTR lpszValue, LPCTSTR lpszValueName)
{
#ifdef KISSSRC_MODERN
	// The quotes keep the spaces and the quotes of the value
	CString sValue = CString("\"") + lpszValue + "\"";
	if (!WritePrivateProfileString(M3_INI_SECTION, lpszValueName, sValue, M1ProgramFile(M3_INI_FILE)))
		return ERROR_WRITE_FAULT;
	return ERROR_SUCCESS;
#else
	return RegSetValueEx(m_hKey, lpszValueName, NULL, REG_SZ,
		(BYTE * const)lpszValue, (lstrlen(lpszValue)+1)*sizeof(TCHAR));
#endif
}

// Nothing calls this one: the linker removes it, too.
LONG CRegKey::RecurseDeleteKey(LPCTSTR lpszKey)
{
	CRegKey key;
	LONG lRes = key.Open(m_hKey, lpszKey, KEY_READ | KEY_WRITE);
	if (lRes != ERROR_SUCCESS)
		return lRes;
	FILETIME time;
	DWORD dwSize = 256;
	TCHAR szBuffer[256];
	while (RegEnumKeyEx(key.m_hKey, 0, szBuffer, &dwSize, NULL, NULL, NULL,
		&time)==ERROR_SUCCESS)
	{
		lRes = key.RecurseDeleteKey(szBuffer);
		if (lRes != ERROR_SUCCESS)
			return lRes;
		dwSize = 256;
	}
	key.Close();
	return DeleteSubKey(lpszKey);
}
