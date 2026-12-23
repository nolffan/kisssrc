// ----------------------------------------------------------------------- //
//
// MODULE  : CREGKEY.H
//
// PURPOSE : A registry key
//
// NOTES   : ATL's class (atlbase.h of VC6), copied into the launcher: retail
//           has the methods as functions of one object, in ATL's order.
//
// ----------------------------------------------------------------------- //

#ifndef __CREGKEY_H__
#define __CREGKEY_H__

class CRegKey
{
public:
	CRegKey()	{ m_hKey = NULL; }
	~CRegKey()	{ Close(); }

public:
	operator HKEY() const	{ return m_hKey; }
	HKEY m_hKey;

public:
	LONG SetValue(DWORD dwValue, LPCTSTR lpszValueName);
	LONG QueryValue(DWORD& dwValue, LPCTSTR lpszValueName);
	LONG QueryValue(LPTSTR szValue, LPCTSTR lpszValueName, DWORD* pdwCount);
	LONG SetValue(LPCTSTR lpszValue, LPCTSTR lpszValueName = NULL);

	LONG SetKeyValue(LPCTSTR lpszKeyName, LPCTSTR lpszValue, LPCTSTR lpszValueName = NULL);
	static LONG WINAPI SetValue(HKEY hKeyParent, LPCTSTR lpszKeyName,
		LPCTSTR lpszValue, LPCTSTR lpszValueName = NULL);

	LONG Create(HKEY hKeyParent, LPCTSTR lpszKeyName,
		LPTSTR lpszClass = REG_NONE, DWORD dwOptions = REG_OPTION_NON_VOLATILE,
		REGSAM samDesired = KEY_ALL_ACCESS,
		LPSECURITY_ATTRIBUTES lpSecAttr = NULL,
		LPDWORD lpdwDisposition = NULL);
	LONG Open(HKEY hKeyParent, LPCTSTR lpszKeyName,
		REGSAM samDesired = KEY_ALL_ACCESS);
	LONG Close();
	HKEY Detach()
	{
		HKEY hKey = m_hKey;
		m_hKey = NULL;
		return hKey;
	}
	void Attach(HKEY hKey)	{ m_hKey = hKey; }
	LONG DeleteSubKey(LPCTSTR lpszSubKey)	{ return RegDeleteKey(m_hKey, lpszSubKey); }
	LONG RecurseDeleteKey(LPCTSTR lpszKey);
	LONG DeleteValue(LPCTSTR lpszValue)	{ return RegDeleteValue(m_hKey, (LPTSTR)lpszValue); }
};

#endif  // __CREGKEY_H__
