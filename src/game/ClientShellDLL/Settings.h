// Settings.h -- the settings of the client: a table of console variables.
//
// cshell.dll 0x200dafb0 to 0x200dc2f0. The names are ours.

#ifndef __SETTINGS_H__
#define __SETTINGS_H__

#include "ClientGlobals.h"

#define MAX_SETTING_TEXT	32

// The groups of settings: the first argument of SetFloat, SetText and Find.
enum SettingGroup
{
	SETTINGS_INPUT,			// m_Group0
	SETTINGS_SOUND,			// m_Group0d74
	SETTINGS_GAME,			// m_Group0444
	SETTINGS_DETAIL,		// m_Group0a2c
	SETTINGS_BLOOD,			// m_Group1068
	SETTINGS_FILE,			// m_Group0ccc
	SETTINGS_PLAYER,		// m_Group1110
	SETTINGS_MUSIC,			// m_Group135c
	SETTINGS_SERVER,		// m_Group1458
	SETTINGS_DISPLAY,		// m_Group1be4
	SETTINGS_HUD			// m_Group2220
};

// How the server gets the value.
enum SettingType
{
	SETTINGTYPE_BOOL,
	SETTINGTYPE_INT,
	SETTINGTYPE_WORD,
	SETTINGTYPE_LONG,
	SETTINGTYPE_FLOAT,
	SETTINGTYPE_TEXT
};

// The constant data of a setting. The size is 0x58.
struct SettingInfo
{
	char			m_Name[0x20];			// +0x00: of the console variable
	char			m_Default[0x20];		// +0x20
	int				m_nCommand;				// +0x40: for SendCommand, or -1
	int				m_nType;				// +0x44: SETTINGTYPE_
	float			*m_pValue;				// +0x48: another place for the value
	char			*m_pText;				// +0x4c: the same for a text
	DDWORD			m_nOwner;				// +0x50: for SetConVar2
	int				m_bKeep;				// +0x54: 1 = the console writes it to the configuration
};

// The size is 0x54.
struct Setting
{
					Setting()							// 0x200db150
	{
		m_bIsText = false;
		memset(m_Command, 0, sizeof(m_Command));
		m_hVar = 0;
		m_fValue = 0.0f;
		memset(m_Text, 0, sizeof(m_Text));
	}

	float			GetValue()
	{
		// A setting can take the value of a console variable.
		if(m_bLinked == true && m_pInfo && m_pInfo->m_pValue)
			return *m_pInfo->m_pValue;
		return m_fValue;
	}

	bool			IsOn()
	{
		if(m_bLinked == true && m_pInfo && m_pInfo->m_pValue)
			return *m_pInfo->m_pValue == 0.0f ? false : true;
		return m_fValue == 0.0f ? false : true;
	}

	bool			IsOff()
	{
		if(m_bLinked == true && m_pInfo && m_pInfo->m_pValue)
			return *m_pInfo->m_pValue == 0.0f;
		return m_fValue == 0.0f;
	}

	float			GetFloat()		{return m_fValue;}
	bool			IsSet()			{return m_fValue != 0.0f;}
	char*			GetText()
	{
		if(m_bLinked == true && m_pInfo && m_pInfo->m_pText)
			return m_pInfo->m_pText;
		return m_Text;
	}

	bool			m_bIsText;				// +0x00
	char			m_Command[MAX_SETTING_TEXT];	// +0x01: the name of the console variable
	HCONSOLEVAR		m_hVar;					// +0x24
	float			m_fValue;				// +0x28
	char			m_Text[MAX_SETTING_TEXT];	// +0x2c
	bool			m_bLinked;				// +0x4c: see LinkVars
	SettingInfo		*m_pInfo;				// +0x50
};

// The settings of each group. The comments give the numbers of the settings.
// The size is 0x2610.
class ClientSettings
{
	public:

						ClientSettings();		// 0x200dafb0
						~ClientSettings();		// 0x200db180

		bool			Find(int nGroup, int nItem, Setting **ppSetting, SettingInfo **ppInfo);		// 0x200db190
		void			Link(int nGroup, int nItem, bool bLinked, float fVal, char *pText);			// 0x200db450
		void			InitItem(int nGroup, int nItem);					// 0x200db4e0
		bool			Init();												// 0x200db6c0

		// These set a setting, and the console variable of it.
		void			SetFloat(int nGroup, int nItem, float fVal);		// 0x200db800
		void			SetOn(int nGroup, int nItem, bool bOn)
		{
			if(bOn == true)
				SetFloat(nGroup, nItem, 1.0f);
			else
				SetFloat(nGroup, nItem, 0.0f);
		}
		void			SetText(int nGroup, int nItem, char *pText);		// 0x200db980

		// These read the console variables: after a configuration file.
		void			ReadItem(int nGroup, int nItem);					// 0x200dbb00
		bool			ReadAll();											// 0x200dc060

		void			Apply();											// 0x200dbc90

		void			SetBool(int nGroup, int nItem, DBOOL bVal)
		{
			if(bVal == true)
				SetFloat(nGroup, nItem, 1.0f);
			else
				SetFloat(nGroup, nItem, 0.0f);
		}

		void			SetAndApply(int nGroup, int nItem, float fVal)
		{
			SetFloat(nGroup, nItem, fVal);
			Apply();
		}

		bool			HasVar(char *pName);								// 0x200dbf40
		float			GetVar(char *pName);								// 0x200dbf60
		void			LinkVars();											// 0x200dbf90

		// The settings of the input and of the detail, for a demo.
		void			SaveItem(DStream *pStream, int nGroup, int nItem);	// 0x200dc1a0
		void			LoadItem(DStream *pStream, int nGroup, int nItem);	// 0x200dc1f0
		void			Save(DStream *pStream);								// 0x200dc250
		void			Load(DStream *pStream);								// 0x200dc2a0

		bool			IsOn(Setting *pSetting)								// 0x20007c70
		{
			return pSetting->IsOn();
		}

		// +0x0000: 0 c_MouseLook, 1 c_MouseInvert, 2 c_MouseSensitivity,
		// 3 InputRate, 4 c_JoyLook, 5 c_JoyInvert, 6 c_LookSpring,
		// 7 c_AlwaysWalk, 8 c_NormalTurnRate, 9 c_FastTurnRate,
		// 10 c_DisableJoystick, 11 c_JoyDeadZone, 12 c_JoySensitivity
		Setting			m_Group0[13];
		// 0 c_DisableMovies, 1 c_ProfileName, 2 c_Crosshair, 3 c_HintBoxTime,
		// 4 c_SpeechEnabled, 5 c_Subtitles, 6 to 11 the priorities of the
		// weapons, 12 c_AutoSwitch, 13 c_LastSaveName, 14 c_AutoAim,
		// 15 c_Skill, 16 Developer, 17 CheatScripts
		Setting			m_Group0444[18];
		// 0 c_GlobalDetail, 1 c_DetailPolyGrids, 2 c_DetailSpecialFX,
		// 3 c_DetailHeadBob, 4 c_DetailFirstPersonWeaponFX,
		// 5 c_DetailParticles, 6 c_DetailFlashblend, 7 MaxTextureSize
		Setting			m_Group0a2c[8];
		// 0 c_UserMapDir, 1 c_ShowMapErrors
		Setting			m_Group0ccc[2];
		// 0 c_DisableSound, 1 c_SoundVolume, 2 c_Sound16Bit,
		// 3 3DSoundProvider, 4 3DSoundProviderName, 5 Max3DVoices,
		// 6 MaxSWVoices, 7 MinStreamTime, 8 ReverbLevel
		Setting			m_Group0d74[9];
		// 0 c_AllowBlood, 1 GibDetail
		Setting			m_Group1068[2];
		// 0 c_PlayerName, 1 c_PlayerTitle, 2 c_PlayerColor,
		// 3 c_PlayerBrightness, 4 c_PlayerTeam, 5 c_PlayerClass, 6 c_Prediction
		Setting			m_Group1110[7];
		// 0 c_DisableMusic, 1 c_MusicVol, 2 c_MusicType
		Setting			m_Group135c[3];
		// 0 c_AutoRespawn, 1 c_TimeLimit, 2 c_FragLimit, 3 c_Teamplay, 4 c_H2H,
		// 5 c_GameType, 6 c_RespawnMode, 7 c_RespawnType, 8 c_SuicidePenalty,
		// 9 c_FriendlyKillPenalty, 10 c_AllowFOVChange, 11 c_CharacterSelection,
		// 12 c_CharacterChange, 13 c_ServerName, 14 c_MaxPlayers,
		// 15 c_NetServiceName, 16 c_NetPort, 17 c_KeepItems, 18 c_StartMap,
		// 19 c_MapListFile, 20 c_StartWithGauntlets, 21 c_StartWithBelt,
		// 22 UpdateRate
		Setting			m_Group1458[23];
		// 0 RenderDLL, 1 CardDesc, 2 ScreenWidth, 3 ScreenHeight, 4 ScreenDepth,
		// 5 Windowed, 6 c_EnableOptSurf, 7 c_EnableLightmap, 8 c_EnableTripBuf,
		// 9 c_EnableTJuncs, 10 c_EnableDx6Cmds, 11 c_EnableFog, 12 c_EnableLines,
		// 13 c_EnableModelFB, 14 c_EnablePixDub, 15 c_EnableMultiTex,
		// 16 c_EnableEnvMap, 17 c_DrawPortals, 18 c_EnableDx7Cmds
		Setting			m_Group1be4[19];
		// 0 c_InventoryMode, 1 c_HudWeapons, 2 c_HudArmor, 3 c_HudPlayerState,
		// 4 c_HudClues, 5 c_HudScore, 6 c_HudTime, 7 c_HudHealth, 8 c_HudAmmo,
		// 9 c_HudStats, 10 c_FOV, 11 DamageBars
		Setting			m_Group2220[12];
};

#endif  // __SETTINGS_H__
