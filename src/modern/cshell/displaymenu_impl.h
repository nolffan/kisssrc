// displaymenu_impl.h -- see displaymenu.h. DisplayMenu.cpp includes this file.
//
// Modern build only (KISSSRC_MODERN).

#include "displaymenu.h"

#define MODERNDISPLAY_ROWS		5

// A value of a console variable, and its text in the list.
struct ModernOption
{
	char		*m_pText;
	float		m_fValue;
};

struct ModernList
{
	char			*m_pLabel;
	char			*m_pToolTip;
	char			*m_pVar;			// NULL: the menu has its own code for the list
	ModernOption	m_Options[12];		// a NULL text ends the options
	float			m_fDefault;
};

static ModernList s_ModernLists[NUM_MODERNDISPLAY_LISTS] =
{
	{"Resolution", "The size of the picture. Click Apply to use it.", 0, {{0, 0}}, 0},
	{"Window", "Full screen or a window. Click Apply to use it.", 0,
		{{"Full screen", 0}, {"Window", 1}, {"Borderless window", 2}, {0, 0}}, 0},
	{"Antialiasing", "Smooth edges. Click Apply to use it.", 0,
		{{"Off", 0}, {"2x", 2}, {"4x", 4}, {"8x", 8}, {0, 0}}, 0},
	{"Anisotropic filter", "Sharp textures at a flat angle.", "Anisotropic",
		{{"Off", 0}, {"2x", 2}, {"4x", 4}, {"8x", 8}, {"16x", 16}, {0, 0}}, 16},
	{"Frame rate limit", "The largest number of frames in a second.", "FramerateLimit",
		{{"60", 60}, {"120", 120}, {"144", 144}, {"240", 240}, {"Unlimited", 0}, {0, 0}}, 240},
	{"Vertical sync", "Wait for the display: no tears in the picture.", "VSync",
		{{"Off", 0}, {"On", 1}, {0, 0}}, 0},
	{"Field of view", "The width of the view, as on a 4:3 screen. A wide screen shows more.", 0,
		{{"75", 75}, {"80", 80}, {"85", 85}, {"90", 90}, {"95", 95}, {"100", 100}, {"105", 105},
		{"110", 110}, {"115", 115}, {"120", 120}, {0, 0}}, 90},
	{"HUD size", "The size of the health, the ammunition and the messages.", "HUDScale",
		{{"Automatic", 0}, {"1x", 1}, {"1.5x", 1.5f}, {"2x", 2}, {"2.5x", 2.5f}, {"3x", 3}, {"4x", 4}, {0, 0}}, 0},
	{"Cinematics", "The shape of the picture in a cinematic.", "RestrictCinematicsTo4x3",
		{{"Full width", 0}, {"4:3", 1}, {0, 0}}, 0}
};

static bool		s_bModernOld;			// the values are those from before the last change
static float	s_fModernOldWindowed;
static float	s_fModernOldWindow;
static float	s_fModernOldAntialias;


static float ModernGetVar(char *pName, float fDefault)
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(pName);
	return hVar ? g_pCommonLT->GetVarValueFloat(hVar) : fDefault;
}


// The sign "+" makes the engine save the variable.
static void ModernSetVar(char *pName, float fValue)
{
	char sCommand[0x80];
	_snprintf(sCommand, sizeof(sCommand)-1, "+%s %g", pName, fValue);
	sCommand[sizeof(sCommand)-1] = 0;
	g_pCommonLT->RunConsoleString(sCommand);
}


void ModernRestoreWindow()
{
	if(!s_bModernOld)
		return;
	s_bModernOld = false;
	ModernSetVar("Windowed", s_fModernOldWindowed);
	ModernSetVar("WindowMode", s_fModernOldWindow);
	ModernSetVar("Antialiasing", s_fModernOldAntialias);
}


static void SetNearestOption(MenuOptionList *pItem, ModernOption *pOptions, float fValue)
{
	int nBest = 0;
	float fBest = 1.0e10f;
	for(int i=0; pOptions[i].m_pText; i++)
	{
		float fDist = pOptions[i].m_fValue - fValue;
		if(fDist < 0.0f)
			fDist = -fDist;
		if(fDist < fBest)
		{
			fBest = fDist;
			nBest = i;
		}
	}
	pItem->SetValue(nBest);
}


static MenuControl **s_ppModernItems;	// of the menu that is open

// A list that has a variable, or the field of view: it changes at once.
static void OnModernList(MenuOptionList *pList)
{
	for(int i=0; i < NUM_MODERNDISPLAY_LISTS; i++)
	{
		if(s_ppModernItems[i] != pList)
			continue;
		if(i == MODERNDISPLAY_FOV)
			g_pSettings->SetFloat(SETTINGS_HUD, 10, s_ModernLists[i].m_Options[pList->m_nValue].m_fValue);
		else if(s_ModernLists[i].m_pVar)
			ModernSetVar(s_ModernLists[i].m_pVar, s_ModernLists[i].m_Options[pList->m_nValue].m_fValue);
	}
}


ModernDisplayMenu::ModernDisplayMenu()
{
	m_nButton = 0;
	m_nItems = NUM_MODERNDISPLAY_ITEMS;
	m_nModes = 0;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
}


ModernDisplayMenu::~ModernDisplayMenu()
{
	ModernDisplayMenu::Term();
}


void ModernDisplayMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
}


// The modes of 32 bits, each size one time, from small to large.
void ModernDisplayMenu::ReadModes()
{
	m_nModes = 0;
	RMode *pModes = g_pClientDE->GetRenderModes();
	if(!pModes)
		return;

	for(RMode *pMode=pModes; pMode && m_nModes < MAX_MODERN_MODES; pMode=pMode->m_pNext)
	{
		if(pMode->m_Width < 640 || pMode->m_Height < 480 || pMode->m_BitDepth != 32)
			continue;

		int i = 0;
		while(i < m_nModes && (m_Modes[i].m_nWidth < pMode->m_Width ||
			(m_Modes[i].m_nWidth == pMode->m_Width && m_Modes[i].m_nHeight < pMode->m_Height)))
			i++;
		if(i < m_nModes && m_Modes[i].m_nWidth == pMode->m_Width && m_Modes[i].m_nHeight == pMode->m_Height)
			continue;
		for(int j=m_nModes; j > i; j--)
			m_Modes[j] = m_Modes[j-1];
		m_Modes[i].m_nWidth = pMode->m_Width;
		m_Modes[i].m_nHeight = pMode->m_Height;
		m_nModes++;
	}
	g_pClientDE->RelinquishRenderModes(pModes);
}


void ModernDisplayMenu::Load()
{
	int i;

	Term();
	Menu::Load();
	s_ppModernItems = m_pItems;
	m_pCursor->SetPicture(0);
	ReadModes();

	for(i=0; i < NUM_MODERNDISPLAY_LISTS; i++)
		m_pItems[i] = new MenuOptionList;
	m_pItems[MODERNDISPLAY_GAMMA] = new MenuSlider;
	m_pItems[MODERNDISPLAY_TEST] = new MenuControl;
	m_pItems[MODERNDISPLAY_APPLY] = new MenuControl;
	m_pItems[MODERNDISPLAY_BACK] = new MenuControl;
	for(i=0; i < NUM_MODERNDISPLAY_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	for(i=0; i < NUM_MODERNDISPLAY_LISTS; i++)
	{
		ModernList *pInfo = &s_ModernLists[i];
		MenuOptionList *pItem = List(i);

		pItem->LoadList(pInfo->m_pLabel, "menu/optscroll_left", "menu/optscroll_right", 206, 18);
		// Two columns: the label is above its list.
		pItem->m_nX = 188 + i / MODERNDISPLAY_ROWS * 224;
		pItem->m_nY = 130 + i % MODERNDISPLAY_ROWS * 46;
		pItem->SetToolTip(pInfo->m_pToolTip);

		if(i == MODERNDISPLAY_MODE)
		{
			RMode mode;
			int nMode = 0;
			memset(&mode, 0, sizeof(mode));
			g_pClientDE->GetRenderMode(&mode);
			for(int j=0; j < m_nModes; j++)
			{
				char sText[32];
				sprintf(sText, "%u x %u", m_Modes[j].m_nWidth, m_Modes[j].m_nHeight);
				pItem->AddOption(sText);
				if(m_Modes[j].m_nWidth == mode.m_Width && m_Modes[j].m_nHeight == mode.m_Height)
					nMode = j;
			}
			if(!m_nModes)
				pItem->AddOption(GetTableString(321));
			pItem->SetValue(nMode);
			continue;
		}

		for(int j=0; pInfo->m_Options[j].m_pText; j++)
			pItem->AddOption(pInfo->m_Options[j].m_pText);

		float fValue;
		if(i == MODERNDISPLAY_WINDOW)
		{
			fValue = 0.0f;
			if(ModernGetVar("Windowed", 0.0f) != 0.0f)
				fValue = ModernGetVar("WindowMode", 0.0f) == 2.0f ? 2.0f : 1.0f;
		}
		else if(i == MODERNDISPLAY_ANTIALIAS)
			fValue = ModernGetVar("Antialiasing", 0.0f);
		else if(i == MODERNDISPLAY_FOV)
			fValue = g_pSettings->m_Group2220[10].GetFloat();
		else
			fValue = ModernGetVar(pInfo->m_pVar, pInfo->m_fDefault);
		SetNearestOption(pItem, pInfo->m_Options, fValue);
		pItem->SetCallback(OnModernList);
	}

	{
		MenuSlider *pItem = (MenuSlider*)m_pItems[MODERNDISPLAY_GAMMA];
		pItem->LoadPictures("menu/mouse_sliderbar.pcx", "menu/mouse_slider.pcx");
		pItem->m_nX = 188 + MODERNDISPLAY_GAMMA / MODERNDISPLAY_ROWS * 224;
		pItem->SetY(130 + MODERNDISPLAY_GAMMA % MODERNDISPLAY_ROWS * 46);
		pItem->SetText(GetTableString(587));
		pItem->SetValue(100.0f - ModernGetVar("Gamma", 1.0f) * 50.0f);
		pItem->SetToolTip(GetTableString(588));
		pItem->SetCallback(OnGamma);
	}

	m_pItems[MODERNDISPLAY_TEST]->Load("menu/video_te_n.pcx", "menu/video_te_mo.pcx", 0);
	m_pItems[MODERNDISPLAY_TEST]->SetPos(188, 384);
	m_pItems[MODERNDISPLAY_TEST]->SetToolTip(GetTableString(319));
	m_pItems[MODERNDISPLAY_APPLY]->Load("menu/video_ap_n.pcx", "menu/video_ap_mo.pcx", 0);
	m_pItems[MODERNDISPLAY_APPLY]->SetPos(188, 420);
	m_pItems[MODERNDISPLAY_APPLY]->SetToolTip(GetTableString(320));
	m_pItems[MODERNDISPLAY_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_pItems[MODERNDISPLAY_BACK]->SetPos(543, 431);
	m_pItems[MODERNDISPLAY_BACK]->SetToolTip(GetTableString(38));
	m_nButton = 0;
}


void ModernDisplayMenu::Term()
{
	Menu::Term();
	for(int i=0; i < NUM_MODERNDISPLAY_ITEMS; i++)
	{
		if(m_pItems[i])
		{
			delete m_pItems[i];
			m_pItems[i] = 0;
		}
	}
}


void ModernDisplayMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;
	for(int i=0; i < NUM_MODERNDISPLAY_ITEMS; i++)
	{
		if(m_pItems[i])
			m_pItems[i]->Draw(hDest);
	}
}


void ModernDisplayMenu::Update()
{
	if(!m_bActive || !m_pItems[0])
		return;

	int nOld = m_nButton;
	for(int i=0; i < NUM_MODERNDISPLAY_ITEMS; i++)
	{
		m_pItems[i]->OnMouseMove((int)m_pCursor->m_fX, (int)m_pCursor->m_fY);
		if(m_pItems[i]->m_bHighlight == true && i != m_nButton)
		{
			m_pItems[m_nButton]->SetHighlight(false, false);
			m_nButton = i;
		}
	}
	m_pItems[m_nButton]->SetHighlight(true, nOld != m_nButton);
}


bool ModernDisplayMenu::IsMouseOverItem()
{
	if(!m_bActive || !m_pItems[0])
		return false;
	for(int i=0; i < NUM_MODERNDISPLAY_ITEMS; i++)
	{
		if(m_pItems[i]->IsInside((int)m_pCursor->m_fX, (int)m_pCursor->m_fY) == true)
			return true;
	}
	return false;
}


void ModernDisplayMenu::Select(int nButton)
{
	m_pItems[m_nButton]->SetHighlight(false, false);
	m_nButton = (nButton + NUM_MODERNDISPLAY_ITEMS) % NUM_MODERNDISPLAY_ITEMS;
	m_pItems[m_nButton]->SetHighlight(true, true);
}


bool ModernDisplayMenu::OnKey(int nKey, bool bFirst)
{
	if(!m_bActive || !m_pItems[0])
		return true;

	if(m_nButton <= MODERNDISPLAY_GAMMA)
		m_pItems[m_nButton]->OnKey(nKey, bFirst);

	bool bBack = nKey == VK_ESCAPE || nKey == VK_RBUTTON;
	if(nKey == VK_UP)
		Select(m_nButton - 1);
	else if(nKey == VK_DOWN)
		Select(m_nButton + 1);
	else if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()))
	{
		m_pItems[m_nButton]->OnClick(true);
		if(m_nButton == MODERNDISPLAY_TEST)
			SetNewMode(true);
		else if(m_nButton == MODERNDISPLAY_APPLY)
			SetNewMode(false);
		else if(m_nButton == MODERNDISPLAY_BACK)
			bBack = true;
	}

	if(bBack)
	{
		m_pMenuMgr->SetMenu(m_pParent);
		Term();
	}
	return true;
}


void ModernDisplayMenu::Start()
{
	if(m_bActive)
		m_nButton = 0;
}


// With bTest, the player must confirm the mode.
void ModernDisplayMenu::SetNewMode(bool bTest)
{
	RMode mode;
	int nMode = List(MODERNDISPLAY_MODE)->m_nValue;

	memset(&mode, 0, sizeof(mode));
	if(nMode >= m_nModes || g_pClientDE->GetRenderMode(&mode) != LT_OK)
		return;

	s_fModernOldWindowed = ModernGetVar("Windowed", 0.0f);
	s_fModernOldWindow = ModernGetVar("WindowMode", 0.0f);
	s_fModernOldAntialias = ModernGetVar("Antialiasing", 0.0f);
	s_bModernOld = bTest;

	int nWindow = List(MODERNDISPLAY_WINDOW)->m_nValue;
	g_pSettings->SetFloat(SETTINGS_DISPLAY, 5, nWindow ? 1.0f : 0.0f);
	ModernSetVar("WindowMode", nWindow == 2 ? 2.0f : 0.0f);
	ModernSetVar("Antialiasing",
		s_ModernLists[MODERNDISPLAY_ANTIALIAS].m_Options[List(MODERNDISPLAY_ANTIALIAS)->m_nValue].m_fValue);

	mode.m_Width = m_Modes[nMode].m_nWidth;
	mode.m_Height = m_Modes[nMode].m_nHeight;
	mode.m_BitDepth = 32;
	m_pCursor->SetPicture(1);
	m_pDisplay->SetNewMode(&mode, bTest ? 1 : 0);
}
