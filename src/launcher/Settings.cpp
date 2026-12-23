// ----------------------------------------------------------------------- //
//
// MODULE  : SETTINGS.CPP
//
// PURPOSE : The settings of the launcher (Settings.h)
//
// NOTES   : Retail range 0x00405f80..0x00406e48.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "Settings.h"

CSettings g_Settings;

char* CSetting::GetValueText()
{
	switch (m_nType)
	{
		case SETTING_FLOAT:
			sprintf(m_szText, "%f", m_fValue);
			break;

		case SETTING_INT:
			sprintf(m_szText, "%i", m_bInvert == TRUE ? !m_nValue : m_nValue);
			break;

		case SETTING_STRING:
			sprintf(m_szText, "%s", m_szValue);
			break;
	}
	return m_szText;
}

BOOL CSetting::Save(CRegKey &key)
{
	LONG lRes;

	if (m_nType == SETTING_STRING || m_nType == SETTING_FLOAT)
		lRes = key.SetValue(m_szValue, m_szName);
	else
		lRes = key.SetValue((DWORD)m_nValue, m_szName);
	return lRes == ERROR_SUCCESS;
}

BOOL CSetting::Load(CRegKey &key)
{
	LONG lRes;
	DWORD dwSize = 255;

	if (m_nType == SETTING_STRING)
	{
		lRes = key.QueryValue(m_szValue, m_szName, &dwSize);
		if (lRes != ERROR_SUCCESS)
			m_szValue[0] = 0;
	}
	else if (m_nType == SETTING_FLOAT)
	{
		lRes = key.QueryValue(m_szText, m_szName, &dwSize);
		if (lRes == ERROR_SUCCESS)
			m_fValue = (float)atof(m_szText);
		else
			m_fValue = 0.0f;
	}
	else
	{
		DWORD dwValue;
		lRes = key.QueryValue(dwValue, m_szName);
		if (lRes == ERROR_SUCCESS)
			m_nValue = dwValue;
		else
			m_nValue = 0;
	}
	return lRes == ERROR_SUCCESS;
}

BOOL CSetting::IsDefault()
{
	switch (m_nType)
	{
		case SETTING_FLOAT:
			if (m_fValue == m_fDefault)
				return TRUE;
			break;

		case SETTING_INT:
			return m_nValue == m_nDefault;

		case SETTING_STRING:
			return strcmp(m_szValue, m_szDefault) == 0;
	}
	return FALSE;
}

void CSetting::AddToCmdLine(CString &sCmdLine)
{
	char szArg[1024];

	if (!IsDefault())
	{
		sprintf(szArg, " +%s %s", m_szName, GetValueText());
		sCmdLine += szArg;
	}
}

CSettings::CSettings()
{
	SetDefaults();
}

CSettings::~CSettings()
{
}

void CSettings::SetDefaults()
{
	m_DisableSound.SetInt(FALSE, TRUE);
	m_DisableSound.SetName("DisableSound");

	m_DisableMusic.SetInt(FALSE, TRUE);
	m_DisableMusic.SetName("DisableMusic");

	m_DisableMovies.SetInt(FALSE, TRUE);
	m_DisableMovies.SetName("DisableMovies");

	m_EnableLightMap.SetInt(FALSE, TRUE);
	m_EnableLightMap.SetName("EnableLightMap");
	m_EnableLightMap.m_bInvert = TRUE;

	m_EnableFog.SetInt(FALSE, TRUE);
	m_EnableFog.SetName("EnableFog");
	m_EnableFog.m_bInvert = TRUE;

	m_EnableLines.SetInt(FALSE, TRUE);
	m_EnableLines.SetName("EnableLines");
	m_EnableLines.m_bInvert = TRUE;

	m_EnableModelFB.SetInt(FALSE, TRUE);
	m_EnableModelFB.SetName("EnableModelFB");
	m_EnableModelFB.m_bInvert = TRUE;

	m_DisableJoystick.SetInt(FALSE, TRUE);
	m_DisableJoystick.SetName("DisableJoystick");

	m_EnableOptSurf.SetInt(FALSE, TRUE);
	m_EnableOptSurf.SetName("EnableOptSurf");
	m_EnableOptSurf.m_bInvert = TRUE;

	m_EnableTJuncs.SetInt(FALSE, TRUE);
	m_EnableTJuncs.SetName("EnableTJuncs");
	m_EnableTJuncs.m_bInvert = TRUE;

	m_EnableTripBuff.SetInt(FALSE, TRUE);
	m_EnableTripBuff.SetName("EnableTripBuff");
	m_EnableTripBuff.m_bInvert = TRUE;

	m_EnableMultiTex.SetInt(FALSE, TRUE);
	m_EnableMultiTex.SetName("EnableMultiTex");
	m_EnableMultiTex.m_bInvert = TRUE;

	m_EnableEnvMap.SetInt(FALSE, TRUE);
	m_EnableEnvMap.SetName("EnableEnvMap");
	m_EnableEnvMap.m_bInvert = TRUE;

	m_EnableDX7Cmds.SetInt(FALSE, TRUE);
	m_EnableDX7Cmds.SetName("EnableDX7Cmds");
	m_EnableDX7Cmds.m_bInvert = TRUE;

	m_UseCommandLine.SetInt(FALSE, TRUE);
	m_UseCommandLine.SetName("UseCommandLine");

	m_CommandLine.SetString("", TRUE);
	m_CommandLine.SetName("CommandLine");

	m_DisplayWarned.SetInt(FALSE, TRUE);
	m_DisplayWarned.SetName("DisplayWarned");
}

void CSettings::Load()
{
	CRegKey keyCompany;
	CRegKey key;

	LONG lRes = key.Open(HKEY_CURRENT_USER, "Software\\Third Law Interactive");
	if (lRes == ERROR_SUCCESS)
	{
		lRes = key.Open(key, "Psycho Circus Launcher");
		if (lRes == ERROR_SUCCESS)
			lRes = key.Open(key, "1.0");
		if (lRes == ERROR_SUCCESS)
		{
			m_DisableSound.Load(key);
			m_DisableMusic.Load(key);
			m_DisableMovies.Load(key);
			m_EnableLightMap.Load(key);
			m_EnableFog.Load(key);
			m_EnableLines.Load(key);
			m_EnableModelFB.Load(key);
			m_DisableJoystick.Load(key);
			m_EnableOptSurf.Load(key);
			m_EnableTJuncs.Load(key);
			m_EnableTripBuff.Load(key);
			m_EnableMultiTex.Load(key);
			m_EnableEnvMap.Load(key);
			m_EnableDX7Cmds.Load(key);
			m_UseCommandLine.Load(key);
			m_CommandLine.Load(key);
			m_DisplayWarned.Load(key);
		}
		key.Close();
	}
}

void CSettings::Save()
{
	CRegKey keyCompany;
	CRegKey key;

	key.Create(HKEY_CURRENT_USER, "Software\\Third Law Interactive");
	key.Create(key, "Psycho Circus Launcher");
	key.Create(key, "1.0");
	m_DisableSound.Save(key);
	m_DisableMusic.Save(key);
	m_DisableMovies.Save(key);
	m_EnableLightMap.Save(key);
	m_EnableFog.Save(key);
	m_EnableLines.Save(key);
	m_EnableModelFB.Save(key);
	m_DisableJoystick.Save(key);
	m_EnableOptSurf.Save(key);
	m_EnableTJuncs.Save(key);
	m_EnableTripBuff.Save(key);
	m_EnableMultiTex.Save(key);
	m_EnableEnvMap.Save(key);
	m_EnableDX7Cmds.Save(key);
	m_UseCommandLine.Save(key);
	m_CommandLine.Save(key);
	m_DisplayWarned.Save(key);
	key.Close();
}

// Adds to the engine's command line: the player's own command line, then
// `+<name> <value>` for each setting that is not the default.
void CSettings::GetCmdLine(CString &sCmdLine)
{
	if (!m_CommandLine.IsDefault() && g_Settings.m_UseCommandLine.m_nValue)
	{
		sCmdLine += " ";
		sCmdLine += m_CommandLine.GetValueText();
	}
	m_DisableSound.AddToCmdLine(sCmdLine);
	m_DisableMusic.AddToCmdLine(sCmdLine);
	m_DisableMovies.AddToCmdLine(sCmdLine);
	m_EnableLightMap.AddToCmdLine(sCmdLine);
	m_EnableFog.AddToCmdLine(sCmdLine);
	m_EnableLines.AddToCmdLine(sCmdLine);
	m_EnableModelFB.AddToCmdLine(sCmdLine);
	m_DisableJoystick.AddToCmdLine(sCmdLine);
	m_EnableOptSurf.AddToCmdLine(sCmdLine);
	m_EnableTJuncs.AddToCmdLine(sCmdLine);
	m_EnableTripBuff.AddToCmdLine(sCmdLine);
	m_EnableMultiTex.AddToCmdLine(sCmdLine);
	m_EnableEnvMap.AddToCmdLine(sCmdLine);
	m_EnableDX7Cmds.AddToCmdLine(sCmdLine);
}
