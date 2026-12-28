// Settings.cpp -- the settings of the client: a table of console variables.
//
// cshell.dll 0x200dafb0 to 0x200dc2f0. The names are ours.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Settings.h"
#include "ClientShell.h"
#include "ConVar.h"
#include "ConsoleCommands.h"
#include "FogMgr.h"

typedef char CheckInfo[sizeof(SettingInfo) == 0x58 ? 1 : -1];
typedef char CheckSetting[sizeof(Setting) == 0x54 ? 1 : -1];


static float	g_fDisableSound;			// 0x201d30e0
static float	g_fDisableMusic;			// 0x201d30dc
static float	g_fDisableMovies;		// 0x201d30d8
static float	g_fEnableOptSurf;		// 0x201d30d4
static float	g_fEnableLightMap;		// 0x201d30d0
static float	g_fEnableTripBuff;		// 0x201d30cc
static float	g_fEnableTJuncs;			// 0x201d30c8
static float	g_fEnableDx6Cmds;		// 0x201d30c4
static float	g_fEnableDx7Cmds;		// 0x201d30c0
static float	g_fEnableFog;			// 0x201d30bc
static float	g_fEnableLines;			// 0x201d30b8
static float	g_fEnableModelFB;		// 0x201d30b4
static float	g_fEnablePixDub;			// 0x201d30b0
static float	g_fEnableMultiTex;		// 0x201d30ac
static float	g_fEnableEnvMap;			// 0x201d30a8
static float	g_fDisableJoystick;		// 0x201d30a4
static float	g_fDisableMirrors;		// 0x201d30a0
static char	g_MapDir[0x104];			// 0x201d2f9c

SettingInfo g_InputSettings[] =			// 0x2011f428
{
	{"c_MouseLook", "1.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_MouseInvert", "0.0", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_MouseSensitivity", "2.5", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"InputRate", "0.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_JoyLook", "0.0", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_JoyInvert", "0.0", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_LookSpring", "0.0", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_AlwaysWalk", "0.0", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_NormalTurnRate", "1.5", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_FastTurnRate", "2.3", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_DisableJoystick", "0", -1, SETTINGTYPE_FLOAT, &g_fDisableJoystick, 0, 0, 1},
	{"c_JoyDeadZone", "0.01", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_JoySensitivity", "1.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
};

SettingInfo g_SoundSettings[] =			// 0x2011f8a0
{
	{"c_DisableSound", "0", -1, SETTINGTYPE_BOOL, &g_fDisableSound, 0, 0, 1},
	{"c_SoundVolume", "80", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_Sound16Bit", "1", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"3DSoundProvider", "0", -1, SETTINGTYPE_WORD, 0, 0, 0, 1},
	{"3DSoundProviderName", "None", -1, SETTINGTYPE_TEXT, 0, 0, 0, 1},
	{"Max3DVoices", "16", -1, SETTINGTYPE_INT, 0, 0, 0, 1},
	{"MaxSWVoices", "32", -1, SETTINGTYPE_INT, 0, 0, 0, 1},
	{"MinStreamTime", "1.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"ReverbLevel", "1.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
};

SettingInfo g_GameSettings[] =			// 0x2011fbb8
{
	{"c_DisableMovies", "0", -1, SETTINGTYPE_BOOL, &g_fDisableMovies, 0, 0, 1},
	{"c_ProfileName", "*", -1, SETTINGTYPE_TEXT, 0, 0, 0, 1},
	{"c_Crosshair", "1", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_HintBoxTime", "3.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_SpeechEnabled", "1", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_Subtitles", "1", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_UltimatePriority", "0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_WindbladePriority", "1", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_MagmaCannonPriority", "2", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_ZeroCannonPriority", "3", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_ScourgePriority", "4", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_MeleePriority", "5", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_AutoSwitch", "1", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_LastSaveName", "Start", -1, SETTINGTYPE_TEXT, 0, 0, 0, 1},
	{"c_AutoAim", "0", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_Skill", "2", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"Developer", "0", -1, SETTINGTYPE_WORD, 0, 0, 3, 1},
	{"CheatScripts", "0", -1, SETTINGTYPE_WORD, 0, 0, 3, 1},
};

SettingInfo g_HudSettings[] =			// 0x201201e8
{
	{"c_InventoryMode", "1", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_HudWeapons", "1", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_HudArmor", "1", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_HudPlayerState", "1", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_HudClues", "1", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_HudScore", "1", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_HudTime", "1", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_HudHealth", "1", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_HudAmmo", "1", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_HudStats", "1", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_FOV", "90", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"DamageBars", "0", 55, SETTINGTYPE_LONG, 0, 0, 3, 1},
};

SettingInfo g_DetailSettings[] =			// 0x20120608
{
	{"c_GlobalDetail", "2.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_DetailPolyGrids", "1.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_DetailSpecialFX", "1.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_DetailHeadBob", "1.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_DetailFirstPersonWeaponFX", "1.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_DetailParticles", "1.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_DetailFlashblend", "1.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"MaxTextureSize", "16384.0", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
};

SettingInfo g_BloodSettings[] =			// 0x201208c8
{
	{"c_AllowBlood", "1.0", -1, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"GibDetail", "5.0", -1, SETTINGTYPE_BOOL, 0, 0, 3, 1},
};

SettingInfo g_FileSettings[] =			// 0x20120978
{
	{"c_UserMapDir", "worlds\\", -1, SETTINGTYPE_TEXT, 0, g_MapDir, 0, 1},
	{"c_ShowMapErrors", "0", -1, SETTINGTYPE_TEXT, 0, 0, 0, 0},
};

SettingInfo g_PlayerSettings[] =			// 0x20120a28
{
	{"c_PlayerName", "Player", 31, SETTINGTYPE_TEXT, 0, 0, 0, 1},
	{"c_PlayerTitle", "No Title", 32, SETTINGTYPE_TEXT, 0, 0, 0, 1},
	{"c_PlayerColor", "0.0", 29, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_PlayerBrightness", "1.0", 30, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_PlayerTeam", "0", 33, SETTINGTYPE_INT, 0, 0, 0, 1},
	{"c_PlayerClass", "0", 34, SETTINGTYPE_INT, 0, 0, 0, 1},
	{"c_Prediction", "1.0", 35, SETTINGTYPE_INT, 0, 0, 0, 1},
};

SettingInfo g_MusicSettings[] =			// 0x20120c90
{
	{"c_DisableMusic", "0", -1, SETTINGTYPE_BOOL, &g_fDisableMusic, 0, 0, 1},
	{"c_MusicVol", "50", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_MusicType", "DirectMusic", -1, SETTINGTYPE_TEXT, 0, 0, 0, 1},
};

SettingInfo g_ServerSettings[] =			// 0x20120d98
{
	{"c_AutoRespawn", "0.0", 14, SETTINGTYPE_BOOL, 0, 0, 3, 1},
	{"c_TimeLimit", "0.0", 15, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_FragLimit", "0.0", 16, SETTINGTYPE_WORD, 0, 0, 0, 1},
	{"c_Teamplay", "0.0", 17, SETTINGTYPE_INT, 0, 0, 0, 1},
	{"c_H2H", "0.0", 18, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_GameType", "0.0", 19, SETTINGTYPE_INT, 0, 0, 0, 1},
	{"c_RespawnMode", "0.0", 20, SETTINGTYPE_INT, 0, 0, 0, 1},
	{"c_RespawnType", "0.0", 21, SETTINGTYPE_INT, 0, 0, 0, 1},
	{"c_SuicidePenalty", "1.0", 22, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_FriendlyKillPenalty", "2.0", 23, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
	{"c_AllowFOVChange", "1.0", 24, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_CharacterSelection", "0.0", 25, SETTINGTYPE_INT, 0, 0, 0, 1},
	{"c_CharacterChange", "0.0", 26, SETTINGTYPE_INT, 0, 0, 0, 1},
	{"c_ServerName", "Gubs", 27, SETTINGTYPE_TEXT, 0, 0, 0, 1},
	{"c_MaxPlayers", "8", 28, SETTINGTYPE_INT, 0, 0, 0, 1},
	{"c_NetServiceName", "", -1, SETTINGTYPE_TEXT, 0, 0, 0, 1},
	{"c_NetPort", "42972", -1, SETTINGTYPE_LONG, 0, 0, 0, 1},
	{"c_KeepItems", "0", 38, SETTINGTYPE_LONG, 0, 0, 0, 1},
	{"c_StartMap", "worlds/deathmatch/test", -1, SETTINGTYPE_TEXT, 0, 0, 0, 1},
	{"c_MapListFile", "default_map_list.txt", -1, SETTINGTYPE_TEXT, 0, 0, 0, 1},
	{"c_StartWithGauntlets", "1.0", 39, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"c_StartWithBelt", "1.0", 39, SETTINGTYPE_BOOL, 0, 0, 0, 1},
	{"UpdateRate", "6", -1, SETTINGTYPE_FLOAT, 0, 0, 0, 1},
};

SettingInfo g_DisplaySettings[] =			// 0x20121580
{
	{"RenderDLL", "d3d.ren", -1, SETTINGTYPE_TEXT, 0, 0, 0, 1},
	{"CardDesc", "display", -1, SETTINGTYPE_TEXT, 0, 0, 0, 1},
	{"ScreenWidth", "640", -1, SETTINGTYPE_LONG, 0, 0, 0, 1},
	{"ScreenHeight", "480", -1, SETTINGTYPE_LONG, 0, 0, 0, 1},
#ifdef KISSSRC_MODERN
	{"ScreenDepth", "32", -1, SETTINGTYPE_LONG, 0, 0, 0, 1},
#else
	{"ScreenDepth", "16", -1, SETTINGTYPE_LONG, 0, 0, 0, 1},
#endif
	{"Windowed", "0", -1, SETTINGTYPE_LONG, 0, 0, 0, 1},
	{"c_EnableOptSurf", "1", -1, SETTINGTYPE_BOOL, &g_fEnableOptSurf, 0, 0, 1},
	{"c_EnableLightmap", "1", -1, SETTINGTYPE_BOOL, &g_fEnableLightMap, 0, 0, 1},
	{"c_EnableTripBuf", "1", -1, SETTINGTYPE_BOOL, &g_fEnableTripBuff, 0, 0, 1},
	{"c_EnableTJuncs", "1", -1, SETTINGTYPE_BOOL, &g_fEnableTJuncs, 0, 0, 1},
	{"c_EnableDx6Cmds", "1", -1, SETTINGTYPE_BOOL, &g_fEnableDx6Cmds, 0, 0, 1},
	{"c_EnableFog", "1", -1, SETTINGTYPE_BOOL, &g_fEnableFog, 0, 0, 1},
	{"c_EnableLines", "1", -1, SETTINGTYPE_BOOL, &g_fEnableLines, 0, 0, 1},
	{"c_EnableModelFB", "1", -1, SETTINGTYPE_BOOL, &g_fEnableModelFB, 0, 0, 1},
	{"c_EnablePixDub", "1", -1, SETTINGTYPE_BOOL, &g_fEnablePixDub, 0, 0, 1},
	{"c_EnableMultiTex", "1", -1, SETTINGTYPE_BOOL, &g_fEnableMultiTex, 0, 0, 1},
	{"c_EnableEnvMap", "1", -1, SETTINGTYPE_BOOL, &g_fEnableEnvMap, 0, 0, 1},
	{"c_DrawPortals", "1", -1, SETTINGTYPE_BOOL, &g_fDisableMirrors, 0, 0, 1},
	{"c_EnableDx7Cmds", "1", -1, SETTINGTYPE_BOOL, &g_fEnableDx7Cmds, 0, 0, 1},
};

// The console variables for a program that starts the game: they replace a
// setting, but the setting keeps its value. The size is 0x14.
struct SettingLink
{
	char		*m_pName;
	int			m_nGroup;
	int			m_nItem;
	int			m_nType;
	int			m_Unknown10;
};

SettingLink g_SettingLinks[] =				// 0x20121c08
{
	{"DisableMusic", SETTINGS_MUSIC, 0, SETTINGTYPE_BOOL, 0},
	{"DisableSound", SETTINGS_SOUND, 0, SETTINGTYPE_BOOL, 0},
	{"DisableMovies", SETTINGS_GAME, 0, SETTINGTYPE_BOOL, 0},
	{"EnableOptSurf", SETTINGS_DISPLAY, 6, SETTINGTYPE_BOOL, 0},
	{"EnableLightMap", SETTINGS_DISPLAY, 7, SETTINGTYPE_BOOL, 0},
	{"EnableTripBuff", SETTINGS_DISPLAY, 8, SETTINGTYPE_BOOL, 0},
	{"EnableDx6Cmds", SETTINGS_DISPLAY, 9, SETTINGTYPE_BOOL, 0},
	{"EnableTJuncs", SETTINGS_DISPLAY, 10, SETTINGTYPE_BOOL, 0},
	{"EnableFog", SETTINGS_DISPLAY, 11, SETTINGTYPE_BOOL, 0},
	{"EnableLines", SETTINGS_DISPLAY, 12, SETTINGTYPE_BOOL, 0},
	{"EnableModelFB", SETTINGS_DISPLAY, 13, SETTINGTYPE_BOOL, 0},
	{"EnablePixDub", SETTINGS_DISPLAY, 14, SETTINGTYPE_BOOL, 0},
	{"EnableMultiTex", SETTINGS_DISPLAY, 15, SETTINGTYPE_BOOL, 0},
	{"EnableEnvMap", SETTINGS_DISPLAY, 16, SETTINGTYPE_BOOL, 0},
	{"DisableJoystick", SETTINGS_INPUT, 10, SETTINGTYPE_BOOL, 0},
	{"MapDir", SETTINGS_FILE, 0, SETTINGTYPE_TEXT, 0},
	{"DisableMirrors", SETTINGS_DISPLAY, 17, SETTINGTYPE_BOOL, 0},
	{"EnableDx7Cmds", SETTINGS_DISPLAY, 18, SETTINGTYPE_BOOL, 0},
	{0, 11, 0, 4, 0}
};


ClientSettings::ClientSettings()
{
}


ClientSettings::~ClientSettings()
{
}


bool ClientSettings::Find(int nGroup, int nItem, Setting **ppSetting, SettingInfo **ppInfo)
{
	*ppInfo = 0;
	*ppSetting = 0;

	switch(nGroup)
	{
		case SETTINGS_INPUT:
			if(nItem < 13)
			{
				*ppSetting = &m_Group0[nItem];
				*ppInfo = &g_InputSettings[nItem];
				return true;
			}
			break;

		case SETTINGS_SOUND:
			if(nItem < 9)
			{
				*ppSetting = &m_Group0d74[nItem];
				*ppInfo = &g_SoundSettings[nItem];
				return true;
			}
			break;

		case SETTINGS_GAME:
			if(nItem < 18)
			{
				*ppSetting = &m_Group0444[nItem];
				*ppInfo = &g_GameSettings[nItem];
				return true;
			}
			break;

		case SETTINGS_DETAIL:
			if(nItem < 8)
			{
				*ppSetting = &m_Group0a2c[nItem];
				*ppInfo = &g_DetailSettings[nItem];
				return true;
			}
			break;

		case SETTINGS_BLOOD:
			if(nItem < 2)
			{
				*ppSetting = &m_Group1068[nItem];
				*ppInfo = &g_BloodSettings[nItem];
				return true;
			}
			break;

		case SETTINGS_FILE:
			if(nItem < 2)
			{
				*ppSetting = &m_Group0ccc[nItem];
				*ppInfo = &g_FileSettings[nItem];
				return true;
			}
			break;

		case SETTINGS_PLAYER:
			if(nItem < 7)
			{
				*ppSetting = &m_Group1110[nItem];
				*ppInfo = &g_PlayerSettings[nItem];
				return true;
			}
			break;

		case SETTINGS_MUSIC:
			if(nItem < 3)
			{
				*ppSetting = &m_Group135c[nItem];
				*ppInfo = &g_MusicSettings[nItem];
				return true;
			}
			break;

		case SETTINGS_SERVER:
			if(nItem < 23)
			{
				*ppSetting = &m_Group1458[nItem];
				*ppInfo = &g_ServerSettings[nItem];
				return true;
			}
			break;

		case SETTINGS_DISPLAY:
			if(nItem < 19)
			{
				*ppSetting = &m_Group1be4[nItem];
				*ppInfo = &g_DisplaySettings[nItem];
				return true;
			}
			break;

		case SETTINGS_HUD:
			if(nItem < 12)
			{
				*ppSetting = &m_Group2220[nItem];
				*ppInfo = &g_HudSettings[nItem];
				return true;
			}
			break;

	}

	return false;
}


void ClientSettings::Link(int nGroup, int nItem, bool bLinked, float fVal, char *pText)
{
	Setting *pSetting;
	SettingInfo *pInfo;

	Find(nGroup, nItem, &pSetting, &pInfo);
	pSetting->m_bLinked = bLinked;
	if(pInfo->m_pValue)
		*pInfo->m_pValue = fVal;
	if(pInfo->m_pText && pText)
	{
		int nLen = strlen(pText);
		if(nLen > (int)sizeof(g_MapDir)-1)
			nLen = sizeof(g_MapDir)-1;
		strncpy(pInfo->m_pText, pText, nLen);
		pInfo->m_pText[nLen] = 0;
	}
}


// Tells the server about the new value.
inline void SendSetting(int nCommand, int nType, Setting *pSetting, bool bTell)
{
	if(nCommand == -1)
		return;

	if(nType == SETTINGTYPE_BOOL || nType == SETTINGTYPE_INT)
		SendCommandByte(nCommand, (DBYTE)(int)pSetting->m_fValue, bTell);
	else if(nType == SETTINGTYPE_WORD)
		SendCommandWord(nCommand, (D_WORD)(int)pSetting->m_fValue, bTell);
	else if(nType == SETTINGTYPE_FLOAT || nType == SETTINGTYPE_LONG)
		SendCommandFloat(nCommand, pSetting->m_fValue, bTell);
	else if(nType == SETTINGTYPE_TEXT)
		SendCommandString(nCommand, pSetting->m_Text, bTell);
}


void ClientSettings::InitItem(int nGroup, int nItem)
{
	Setting *pSetting;
	SettingInfo *pInfo;
	char command[0x100];

	Find(nGroup, nItem, &pSetting, &pInfo);
	pSetting->m_pInfo = pInfo;

	char *pName = pInfo->m_Name;
	char *pDefault = pInfo->m_Default;
	int nCommand = pInfo->m_nCommand;
	int nType = pInfo->m_nType;
	DDWORD nOwner = pInfo->m_nOwner;

	if(!pName[0] || !pInfo)
		return;

	strncpy(pSetting->m_Command, pName, MAX_SETTING_TEXT-1);
	pSetting->m_Command[MAX_SETTING_TEXT-1] = 0;

	if(pInfo->m_bKeep == true)
		_snprintf(command, sizeof(command)-1, "+%s", pName);
	else
		_snprintf(command, sizeof(command)-1, "%s", pName);

	pSetting->m_hVar = g_pCommonLT->SetConVar2(command, pDefault, nOwner);
	pSetting->m_fValue = (float)atof(pDefault);
	_snprintf(pSetting->m_Text, MAX_SETTING_TEXT-1, "%s", pDefault);
	pSetting->m_bIsText = (nType == SETTINGTYPE_TEXT);

	bool bTell = true;
	if(g_pClientShell->m_nState != CLIENTSTATE_PLAY)
		bTell = false;
	SendSetting(nCommand, nType, pSetting, bTell);
}


inline void ReadGroup(ClientSettings *pSettings, SettingInfo *pTable, int nGroup, int nItems)
{
	if(pTable)
	{
		for(int i=0; i < nItems; i++)
			pSettings->ReadItem(nGroup, i);
	}
}


inline void InitGroup(ClientSettings *pSettings, SettingInfo *pTable, int nGroup, int nItems)
{
	if(pTable)
	{
		for(int i=0; i < nItems; i++)
			pSettings->InitItem(nGroup, i);
	}
}


bool ClientSettings::Init()
{
	InitGroup(this, g_InputSettings, SETTINGS_INPUT, 13);
	InitGroup(this, g_SoundSettings, SETTINGS_SOUND, 9);
	InitGroup(this, g_GameSettings, SETTINGS_GAME, 18);
	InitGroup(this, g_DetailSettings, SETTINGS_DETAIL, 8);
	InitGroup(this, g_BloodSettings, SETTINGS_BLOOD, 2);
	InitGroup(this, g_FileSettings, SETTINGS_FILE, 2);
	InitGroup(this, g_PlayerSettings, SETTINGS_PLAYER, 7);
	InitGroup(this, g_MusicSettings, SETTINGS_MUSIC, 3);
	InitGroup(this, g_ServerSettings, SETTINGS_SERVER, 23);
	InitGroup(this, g_DisplaySettings, SETTINGS_DISPLAY, 19);
	InitGroup(this, g_HudSettings, SETTINGS_HUD, 12);

	LinkVars();
	Apply();
	return true;
}


void ClientSettings::SetFloat(int nGroup, int nItem, float fVal)
{
	Setting *pSetting;
	SettingInfo *pInfo;
	char command[0x80];

	Find(nGroup, nItem, &pSetting, &pInfo);
	int nCommand = pInfo->m_nCommand;
	int nType = pInfo->m_nType;
	if(!pInfo)
		return;

	_snprintf(command, sizeof(command)-1, "%s %f", pInfo->m_Name, fVal);
	g_pCommonLT->RunConsoleString(command);

	pSetting->m_fValue = fVal;
	pSetting->m_bIsText = false;
	_snprintf(pSetting->m_Text, MAX_SETTING_TEXT-1, "%f", fVal);

	bool bTell = true;
	if(g_pClientShell->m_nState != CLIENTSTATE_PLAY)
		bTell = false;
	SendSetting(nCommand, nType, pSetting, bTell);
}


void ClientSettings::SetText(int nGroup, int nItem, char *pText)
{
	Setting *pSetting;
	SettingInfo *pInfo;
	char command[0x80];

	Find(nGroup, nItem, &pSetting, &pInfo);
	int nCommand = pInfo->m_nCommand;
	int nType = pInfo->m_nType;
	if(!pInfo)
		return;

	_snprintf(command, sizeof(command)-1, "%s \"%s\"", pInfo->m_Name, pText);
	g_pCommonLT->RunConsoleString(command);

	pSetting->m_fValue = (float)atoi(pText);
	pSetting->m_bIsText = true;
	_snprintf(pSetting->m_Text, MAX_SETTING_TEXT-1, "%s", pText);
	pSetting->m_bIsText = (nType == SETTINGTYPE_TEXT);

	bool bTell = true;
	if(g_pClientShell->m_nState != CLIENTSTATE_PLAY)
		bTell = false;
	SendSetting(nCommand, nType, pSetting, bTell);
}


void ClientSettings::ReadItem(int nGroup, int nItem)
{
	Setting *pSetting;
	SettingInfo *pInfo;

	Find(nGroup, nItem, &pSetting, &pInfo);
	int nCommand = pInfo->m_nCommand;
	int nType = pInfo->m_nType;
	if(!pInfo)
		return;

	if(pSetting->m_bIsText == true)
	{
		char *pText = GetVarString(pInfo->m_Name);
		pSetting->m_fValue = (float)atof(pText);
		if(!pText)
			pSetting->m_Text[0] = 0;
		else
			_snprintf(pSetting->m_Text, MAX_SETTING_TEXT-1, "%s", pText);
	}
	else
	{
		float fVal = GetVarFloat(pInfo->m_Name);
		pSetting->m_fValue = fVal;
		_snprintf(pSetting->m_Text, MAX_SETTING_TEXT-1, "%.f", fVal);
	}

	bool bTell = true;
	if(g_pClientShell->m_nState != CLIENTSTATE_PLAY)
		bTell = false;
	SendSetting(nCommand, nType, pSetting, bTell);
}


void ClientSettings::Apply()
{
	if((char)m_Group1be4[6].m_fValue)
		g_pCommonLT->RunConsoleString("OptimizeSurfaces 1");
	else
		g_pCommonLT->RunConsoleString("OptimizeSurfaces 0");

	if(IsOn(&m_Group1be4[7]))
		g_pCommonLT->RunConsoleString("LightMap 1");
	else
		g_pCommonLT->RunConsoleString("LightMap 0");

	if(IsOn(&m_Group1be4[8]))
		g_pCommonLT->RunConsoleString("TripleBuffer 1");
	else
		g_pCommonLT->RunConsoleString("TripleBuffer 0");

	// The two settings changed places: 9 is c_EnableTJuncs.
	if(IsOn(&m_Group1be4[10]))
		g_pCommonLT->RunConsoleString("FixTJunc 1");
	else
		g_pCommonLT->RunConsoleString("FixTJunc 0");

	if(IsOn(&m_Group1be4[9]))
		g_pCommonLT->RunConsoleString("UseDX6Commands 1");
	else
		g_pCommonLT->RunConsoleString("UseDX6Commands 0");

	if(IsOn(&m_Group1be4[18]))
		g_pCommonLT->RunConsoleString("UseDX7Commands 1");
	else
		g_pCommonLT->RunConsoleString("UseDX7Commands 0");

	g_FogMgr.ReadVars();

	if(IsOn(&m_Group1be4[12]))
		g_pCommonLT->RunConsoleString("DrawLineSystems 1");
	else
		g_pCommonLT->RunConsoleString("DrawLineSystems 0");

	if(IsOn(&m_Group1be4[13]))
		g_pCommonLT->RunConsoleString("ModelFullBright 1");
	else
		g_pCommonLT->RunConsoleString("ModelFullBright 0");

	if(IsOn(&m_Group1be4[14]))
		g_pCommonLT->RunConsoleString("PixelDouble 1");
	else
		g_pCommonLT->RunConsoleString("PixelDouble 0");

	if(IsOn(&m_Group1be4[15]))
		g_pCommonLT->RunConsoleString("Force1Pass 1");
	else
		g_pCommonLT->RunConsoleString("Force1Pass 0");

	if(IsOn(&m_Group1be4[16]))
		g_pCommonLT->RunConsoleString("EnvMapEnable 1");
	else
		g_pCommonLT->RunConsoleString("EnvMapEnable 0");

	if(m_Group1be4[17].GetValue() != 0.0f)
		g_pCommonLT->RunConsoleString("DrawPortals 1");
	else
		g_pCommonLT->RunConsoleString("DrawPortals 0");

	if((char)m_Group0[10].m_fValue)
		g_pCommonLT->RunConsoleString("JoystickDisable 1");
	else
		g_pCommonLT->RunConsoleString("JoystickDisable 0");

	g_pCommonLT->RunConsoleString("LightSaturate 1.0");
}


bool ClientSettings::HasVar(char *pName)
{
	return g_pCommonLT->GetConVar(pName) ? true : false;
}


float ClientSettings::GetVar(char *pName)
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(pName);
	if(hVar)
		return g_pCommonLT->GetVarValueFloat(hVar);
	return 0.0f;
}


void ClientSettings::LinkVars()
{
	for(int i=0; g_SettingLinks[i].m_pName; i++)
	{
		char *pName = g_SettingLinks[i].m_pName;
		int nGroup = g_SettingLinks[i].m_nGroup;
		int nItem = g_SettingLinks[i].m_nItem;

		if(HasVar(pName))
		{
			if(g_SettingLinks[i].m_nType == SETTINGTYPE_BOOL ||
				g_SettingLinks[i].m_nType == SETTINGTYPE_INT ||
				g_SettingLinks[i].m_nType == SETTINGTYPE_FLOAT ||
				g_SettingLinks[i].m_nType == SETTINGTYPE_LONG ||
				g_SettingLinks[i].m_nType == SETTINGTYPE_WORD)
			{
				float fVal = GetVar(pName);
				Link(nGroup, nItem, true, fVal, 0);
			}
			else if(g_SettingLinks[i].m_nType == SETTINGTYPE_TEXT)
				Link(nGroup, nItem, true, 0.0f, GetVarString(pName));
		}
		else
			Link(nGroup, nItem, false, 0.0f, 0);
	}
}


bool ClientSettings::ReadAll()
{
	ReadGroup(this, g_InputSettings, SETTINGS_INPUT, 13);
	ReadGroup(this, g_SoundSettings, SETTINGS_SOUND, 9);
	ReadGroup(this, g_GameSettings, SETTINGS_GAME, 18);
	ReadGroup(this, g_DetailSettings, SETTINGS_DETAIL, 8);
	ReadGroup(this, g_BloodSettings, SETTINGS_BLOOD, 2);
	ReadGroup(this, g_FileSettings, SETTINGS_FILE, 2);
	ReadGroup(this, g_PlayerSettings, SETTINGS_PLAYER, 7);
	ReadGroup(this, g_MusicSettings, SETTINGS_MUSIC, 3);
	ReadGroup(this, g_ServerSettings, SETTINGS_SERVER, 23);
	ReadGroup(this, g_DisplaySettings, SETTINGS_DISPLAY, 19);
	ReadGroup(this, g_HudSettings, SETTINGS_HUD, 12);

	LinkVars();
	return true;
}


void ClientSettings::SaveItem(DStream *pStream, int nGroup, int nItem)
{
	Setting *pSetting;
	SettingInfo *pInfo;

	Find(nGroup, nItem, &pSetting, &pInfo);
	if(pInfo && pInfo->m_nType != SETTINGTYPE_TEXT)
	{
		float fVal = pSetting->m_fValue;
		pStream->Write(&fVal, sizeof(fVal));
	}
}


void ClientSettings::LoadItem(DStream *pStream, int nGroup, int nItem)
{
	Setting *pSetting;
	SettingInfo *pInfo;
	float fVal;

	if(!pStream)
		return;

	Find(nGroup, nItem, &pSetting, &pInfo);
	if(pInfo && pInfo->m_nType != SETTINGTYPE_TEXT)
	{
		pStream->Read(&fVal, sizeof(fVal));
		SetFloat(nGroup, nItem, fVal);
	}
}


inline void SaveGroup(ClientSettings *pSettings, DStream *pStream, SettingInfo *pTable, int nGroup, int nItems)
{
	if(pTable)
	{
		for(int i=0; i < nItems; i++)
			pSettings->SaveItem(pStream, nGroup, i);
	}
}


inline void LoadGroup(ClientSettings *pSettings, DStream *pStream, SettingInfo *pTable, int nGroup, int nItems)
{
	if(pTable)
	{
		for(int i=0; i < nItems; i++)
			pSettings->LoadItem(pStream, nGroup, i);
	}
}


void ClientSettings::Save(DStream *pStream)
{
	SaveGroup(this, pStream, g_InputSettings, SETTINGS_INPUT, 13);
	SaveGroup(this, pStream, g_DetailSettings, SETTINGS_DETAIL, 8);
}


void ClientSettings::Load(DStream *pStream)
{
	LoadGroup(this, pStream, g_InputSettings, SETTINGS_INPUT, 13);
	LoadGroup(this, pStream, g_DetailSettings, SETTINGS_DETAIL, 8);
}
