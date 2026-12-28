// keys.h -- M-19 (docs/MODERN.md): W, A, S and D move.
//
// The retail keys come from default.cfg, a file of the 1.12 patch: E, S, D, F
// and the arrow keys. The modern build does not change that file. The shell
// changes the keys one time, and then sets the variable KeyLayout, which
// autoexec.cfg and the profiles keep:
//
//   no variable, or 2   the keys can be those of retail. If all the keys of
//                       the table are, change them. If the player changed one
//                       of them, all of them stay.
//   0                   set the keys of the table again (for the player)
//   1                   done
//
// cm_ClearDefaultKeys (clientmgr.cpp) keeps the cleared keys clear.
//
// A key is a DirectInput scan code: a position on the keyboard, not a letter.
//
// ClientShell.cpp includes this file. Modern build only.

#ifndef __MODERN_KEYS_H__
#define __MODERN_KEYS_H__

struct ModernKey
{
	char	*m_pKey;
	char	*m_pRetail;			// 0: no action
	char	*m_pModern;
};

static ModernKey s_ModernKeys[] =
{
	{"##17", "UseHawkEyes", "Forward"},			// W
	{"##31", "StrafeLeft", "Backward"},			// S
	{"##30", "LookUp", "StrafeLeft"},			// A
	{"##32", "Backward", "StrafeRight"},		// D
	{"##18", "Forward", "Use"},					// E
	{"##33", "StrafeRight", "UseHawkEyes"},		// F
	{"##45", "Use", 0},							// X
	{"##44", "LookDown", 0},					// Z
	{"##200", "Forward", 0},					// Up arrow
	{"##208", "Backward", 0},					// Down arrow
	{"##201", 0, "LookUp"},						// Page Up
	{"##209", 0, "LookDown"}					// Page Down
};

#define NUM_MODERN_KEYS		(sizeof(s_ModernKeys) / sizeof(s_ModernKeys[0]))


// The keys of the table are those of default.cfg.
static bool ModernKeysAreRetail()
{
	DeviceBinding *pBindings = g_pClientDE->GetDeviceBindings(DEVICETYPE_KEYBOARD);
	if(!pBindings)
		return false;

	bool bRetail = true;
	for(int i=0; i < NUM_MODERN_KEYS && bRetail; i++)
	{
		char *pAction = 0;
		for(DeviceBinding *pBinding=pBindings; pBinding; pBinding=pBinding->pNext)
		{
			if(stricmp(pBinding->strRealName, s_ModernKeys[i].m_pKey) == 0 ||
				stricmp(pBinding->strTriggerName, s_ModernKeys[i].m_pKey) == 0)
			{
				if(pBinding->pActionHead && pBinding->pActionHead->strActionName[0])
					pAction = pBinding->pActionHead->strActionName;
				break;
			}
		}
		char *pRetail = s_ModernKeys[i].m_pRetail;
		// (a retail profile does not clear these keys)
		if(pAction && !pRetail && stricmp(pAction, s_ModernKeys[i].m_pModern) == 0)
			continue;
		if(!pAction || !pRetail)
			bRetail = !pAction && !pRetail;
		else
			bRetail = stricmp(pAction, pRetail) == 0;
	}

	g_pClientDE->FreeDeviceBindings(pBindings);
	return bRetail;
}


// At the start, and after a profile.
static void ModernKeyLayout()
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar("KeyLayout");
	float fLayout = hVar ? g_pCommonLT->GetVarValueFloat(hVar) : 2.0f;
	if(fLayout == 1.0f)
		return;

	if(fLayout == 0.0f || ModernKeysAreRetail())
	{
		for(int i=0; i < NUM_MODERN_KEYS; i++)
		{
			char text[0x80];
			if(s_ModernKeys[i].m_pModern)
				sprintf(text, "rangebind \"##keyboard\" \"%s\" 0 0 \"%s\"", s_ModernKeys[i].m_pKey, s_ModernKeys[i].m_pModern);
			else
				sprintf(text, "rangebind \"##keyboard\" \"%s\"", s_ModernKeys[i].m_pKey);
			g_pCommonLT->RunConsoleString(text);
		}
	}
	g_pCommonLT->RunConsoleString("\"+KeyLayout\" \"1\"");
}

#endif  // __MODERN_KEYS_H__
