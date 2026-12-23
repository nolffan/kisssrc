// ----------------------------------------------------------------------- //
//
// MODULE  : SETTINGS.H
//
// PURPOSE : The settings of the launcher: the registry and the engine's variables
//
// ----------------------------------------------------------------------- //

#ifndef __SETTINGS_H__
#define __SETTINGS_H__

#include "CRegKey.h"

enum
{
	SETTING_FLOAT = 0,
	SETTING_INT = 1,
	SETTING_STRING = 2
};

// One setting. Its name is the name of its registry value, and of the
// console variable that the engine gets. 0x418 bytes.
class CSetting
{
public:
	CSetting()
	{
		m_fValue = 0.0f;
		m_nValue = 0;
		m_szValue[0] = 0;
		m_szName[0] = 0;
		m_bInvert = FALSE;
	}

	void SetInt(int nValue, BOOL bDefault)
	{
		m_nValue = nValue;
		if (bDefault == TRUE)
			m_nDefault = nValue;
		m_nType = SETTING_INT;
	}

	void SetString(char *szValue, BOOL bDefault)
	{
		if (szValue)
		{
			strcpy(m_szValue, szValue);
			if (bDefault == TRUE)
				strcpy(m_szDefault, szValue);
			m_nType = SETTING_STRING;
		}
	}

	void SetName(char *szName)
	{
		if (!szName)
			m_szName[0] = 0;
		else
			strcpy(m_szName, szName);
	}

	char*	GetValueText();
	BOOL	Save(CRegKey &key);
	BOOL	Load(CRegKey &key);
	BOOL	IsDefault();
	void	AddToCmdLine(CString &sCmdLine);

public:
	int		m_nType;			// +0x000: SETTING_
	float	m_fValue;			// +0x004
	float	m_fDefault;			// +0x008
	int		m_nValue;			// +0x00c
	int		m_nDefault;			// +0x010
	char	m_szValue[256];		// +0x014
	char	m_szDefault[256];	// +0x114
	char	m_szName[256];		// +0x214
	char	m_szText[256];		// +0x314: what GetValueText returns
	BOOL	m_bInvert;			// +0x414: the value is "disable", the variable "enable"
};

class CSettings
{
public:
	CSettings();
	~CSettings();

	void	SetDefaults();
	void	Load();
	void	Save();
	void	GetCmdLine(CString &sCmdLine);

public:
	CSetting	m_DisableSound;		// +0x0000
	CSetting	m_DisableMusic;		// +0x0418
	CSetting	m_DisableMovies;	// +0x0830
	CSetting	m_EnableLightMap;	// +0x0c48
	CSetting	m_EnableFog;		// +0x1060
	CSetting	m_EnableLines;		// +0x1478
	CSetting	m_EnableModelFB;	// +0x1890
	CSetting	m_DisableJoystick;	// +0x1ca8
	CSetting	m_EnableOptSurf;	// +0x20c0
	CSetting	m_EnableTJuncs;		// +0x24d8
	CSetting	m_EnableTripBuff;	// +0x28f0
	CSetting	m_EnableMultiTex;	// +0x2d08
	CSetting	m_EnableEnvMap;		// +0x3120
	CSetting	m_EnableDX7Cmds;	// +0x3538
	CSetting	m_UseCommandLine;	// +0x3950
	CSetting	m_CommandLine;		// +0x3d68
	CSetting	m_DisplayWarned;	// +0x4180
};

extern CSettings g_Settings;		// 0x00426f20

#endif  // __SETTINGS_H__
