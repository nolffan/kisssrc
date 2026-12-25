// Settings.h -- the settings of the client: a table of console variables.
//
// cshell.dll 0x200dafb0 to 0x200dc4e0. The names are ours.

#ifndef __SETTINGS_H__
#define __SETTINGS_H__

#include "ClientGlobals.h"

#define MAX_SETTING_TEXT	32

// The size is 0x54.
struct Setting
{
					Setting();						// 0x200db150

	float			GetValue()
	{
		// A setting can take the value of a console variable.
		if(m_bLinked == true && m_pVar && m_pVar->m_pValue)
			return *m_pVar->m_pValue;
		return m_fValue;
	}

	bool			IsSet()			{return m_fValue != 0.0f;}

	// What the setting has at +0x50. Only the pointer to the value is known.
	struct Var
	{
		DBYTE		m_Unknown00[0x48];
		float		*m_pValue;				// +0x48
	};

	bool			m_bIsText;				// +0x00
	char			m_Command[MAX_SETTING_TEXT];	// +0x01: 0x20 bytes are known
	int				m_Unknown24;
	float			m_fValue;				// +0x28
	char			m_Text[MAX_SETTING_TEXT];	// +0x2c
	bool			m_bLinked;				// +0x4c
	Var				*m_pVar;				// +0x50
};

// The groups of settings. The number is the first argument of Set.
// The offset is that of the first setting of the group in ClientSettings.
//		13 settings at 0x0000, 18 at 0x0444, 8 at 0x0a2c, 2 at 0x0ccc,
//		9 at 0x0d74, 2 at 0x1068, 7 at 0x1110, 3 at 0x135c, 23 at 0x1458,
//		19 at 0x1be4, 12 at 0x2220
// Find (0x200db190) has the table: group 0 is the first one, group 1 is 0x0d74.
// The size is 0x2610.
class ClientSettings
{
	public:

						ClientSettings();		// 0x200dafb0
						~ClientSettings();		// 0x200db180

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
		void			Apply();											// 0x200dbc90

		bool			IsOn(Setting *pSetting)								// 0x20007c70
		{
			return pSetting->GetValue() != 0.0f;
		}

		Setting			m_Group0[13];			// +0x0000: c_MouseLook ...
		Setting			m_Group0444[18];
		Setting			m_Group0a2c[8];
		Setting			m_Group0ccc[2];
		Setting			m_Group0d74[9];			// c_DisableSound ...
		Setting			m_Group1068[2];
		Setting			m_Group1110[7];
		Setting			m_Group135c[3];
		Setting			m_Group1458[23];
		Setting			m_Group1be4[19];
		Setting			m_Group2220[12];
};

#endif  // __SETTINGS_H__
