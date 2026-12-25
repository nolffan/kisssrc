// TitleMenu.cpp -- the first menu: the player selects a profile.
//
// cshell.dll 0x20030580 to 0x20031310. The names are ours.

#include <windows.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include "TitleMenu.h"
#include "ClientShell.h"
#include "ClientUtil.h"
#include "MenuCursor.h"
#include "MenuEditBox.h"
#include "MenuMgr.h"
#include "MenuOptionList.h"
#include "Settings.h"
#include "StringTable.h"

// The menu that is open: the functions of the controls use it. 0x201286cc
static TitleMenu	*g_pTitleMenu = 0;

static int	g_nLists[] = {TITLEMENU_PROFILE};
static int	g_nEditBoxes[] = {TITLEMENU_NAME};


// 0x20030580
static void OnName(MenuEditBox *pEditBox)
{
	g_pTitleMenu->CreateProfile();
}


// 0x20030590: this is the function of the type of a network game in the host
// menu. The list of the profiles must not have it. (Retail.)
static void OnProfile(MenuOptionList *pList)
{
	int nValue = pList->m_nValue + 1;
	if(nValue < 0 || nValue >= 5)
		nValue = 0;
	g_pSettings->SetFloat(SETTINGS_SERVER, 5, (float)(DBYTE)nValue);
}


TitleMenu::TitleMenu()
{
	m_nButton = 0;
	m_nItems = NUM_TITLEMENU_ITEMS;
	m_bIgnoreKeys = false;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
	g_pTitleMenu = this;
}


TitleMenu::~TitleMenu()
{
	TitleMenu::Term();
}


void TitleMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
	g_pTitleMenu = this;
}


void TitleMenu::Load()
{
	g_pTitleMenu = this;
	Term();
	Menu::Load();

	m_pItems[TITLEMENU_PROFILE] = new MenuOptionList;
	m_pItems[TITLEMENU_NAME] = new MenuEditBox;
	m_pItems[TITLEMENU_OKAY] = new MenuControl;

	for(int i=0; i < NUM_TITLEMENU_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[TITLEMENU_PROFILE];
		pItem->m_bTransparent = true;
		pItem->LoadList(GetTableString(305), "menu/optscroll_left", "menu/optscroll_right", 192, 18);
		FillProfiles();
		pItem->m_nX = 2;
		pItem->m_nY = 14;
		pItem->SetToolTip(GetTableString(306));
		pItem->m_pfnChange = OnProfile;
	}

	{
		MenuEditBox *pItem = (MenuEditBox*)m_pItems[TITLEMENU_NAME];
		pItem->LoadBox(0, GetTableString(307), m_pMenuMgr, 155, EDITBOX_ALL, false);
		pItem->SetCharacters("-0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ");
		pItem->m_nX = 20;
		pItem->m_nY = 32;
		pItem->SetToolTip(GetTableString(308));
		pItem->m_pfnChange = OnName;
	}

	m_pItems[TITLEMENU_OKAY]->Load("menu/title_ok_n.pcx", "menu/title_ok_mo.pcx", 0);
	m_pItems[TITLEMENU_OKAY]->SetLeft(214);
	m_pItems[TITLEMENU_OKAY]->SetTop(14);
	m_pItems[TITLEMENU_OKAY]->SetToolTip(GetTableString(309));
	m_pItems[TITLEMENU_OKAY]->m_pHighlightSound = "sounds/menu/mouseover2.wav";
	m_pItems[TITLEMENU_OKAY]->SetHitRect(54, 120, 90, 48);

	m_nButton = 0;
	g_pClientDE->ClearInput();
	m_pMenuMgr->SetIgnoreKeys(true);
	m_bIgnoreKeys = true;
	m_fEscapeTime = g_pClientDE->GetTime() + 0.5f;
}


void TitleMenu::Term()
{
	Menu::Term();

	for(int i=0; i < m_nItems; i++)
	{
		if(m_pItems[i])
		{
			delete m_pItems[i];
			m_pItems[i] = 0;
		}
	}
}


void TitleMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	if(m_bIgnoreKeys == true)
	{
		m_pMenuMgr->SetIgnoreKeys(false);
		m_bIgnoreKeys = false;
		m_fEscapeTime = g_pClientDE->GetTime() + 0.5f;
	}

	if(!((MenuEditBox*)m_pItems[TITLEMENU_NAME])->m_bEditing)
	{
		m_pItems[TITLEMENU_PROFILE]->Draw(hDest);
		m_pItems[TITLEMENU_OKAY]->Draw(hDest);
	}
	else
	{
		m_pItems[TITLEMENU_NAME]->Draw(hDest);
		m_pItems[TITLEMENU_OKAY]->Draw(hDest);
	}
}


void TitleMenu::Update()
{
	if(!m_bActive)
		return;

	int nOld = m_nButton;

	for(int i=0; i < m_nItems; i++)
	{
		if(m_pItems[i]->m_bCurrent != true)
		{
			m_pItems[i]->OnMouseMove((int)m_pCursor->m_fX, (int)m_pCursor->m_fY);
			if(m_pItems[i]->m_bHighlight == true)
			{
				m_pItems[m_nButton]->SetHighlight(false, false);
				m_nButton = i;
			}
		}
	}

	// The mouse cannot select the name.
	if(m_nButton == TITLEMENU_NAME)
		m_nButton = nOld;

	m_pItems[m_nButton]->SetHighlight(true, nOld != m_nButton);
}


bool TitleMenu::IsMouseOverItem()
{
	if(m_bActive)
	{
		int x = (int)m_pCursor->m_fX;
		int y = (int)m_pCursor->m_fY;

		for(int i=0; i < m_nItems; i++)
		{
			if(m_pItems[i]->IsInside(x, y) == true)
				return true;
		}
	}
	return false;
}


bool TitleMenu::OnKey(int nKey, bool bFirst)
{
	if(!m_bActive)
		return true;

	if(OnEditBoxKey(nKey, bFirst) == true)
		return true;
	if(OnListKey(nKey, bFirst) == true)
		return true;

	if(nKey == VK_ESCAPE)
	{
		if(g_pClientDE->GetTime() > m_fEscapeTime)
		{
			m_pMenuMgr->ShowCursor();
			m_pMenuMgr->ShowDialog(MENUDIALOG_QUIT);
		}
		return true;
	}

	if(nKey == VK_UP || nKey == VK_DOWN)
	{
		m_pItems[m_nButton]->SetHighlight(false, false);
		if(m_nButton)
			m_nButton = TITLEMENU_PROFILE;
		else
			m_nButton = TITLEMENU_OKAY;
		m_pItems[m_nButton]->SetHighlight(true, false);
	}

	if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()))
	{
		m_pItems[m_nButton]->OnClick(true);

		int nProfile = ((MenuOptionList*)m_pItems[TITLEMENU_PROFILE])->m_nValue;
		if(m_nButton == TITLEMENU_PROFILE)
		{
			if(!nProfile || nKey == VK_RETURN)
				OpenProfile();
		}
		else if(m_nButton == TITLEMENU_OKAY)
		{
			if(!nProfile && ((MenuEditBox*)m_pItems[TITLEMENU_NAME])->m_bEditing == true)
				CreateProfile();
			else
				OpenProfile();
		}
	}
	return true;
}


void TitleMenu::Start()
{
	if(m_bActive)
		m_nButton = 0;
}


// A box that the player edits gets each key.
bool TitleMenu::OnEditBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nEditBoxes) / sizeof(g_nEditBoxes[0])); i++)
	{
		MenuEditBox *pBox = (MenuEditBox*)m_pItems[g_nEditBoxes[i]];
		if(pBox && pBox->m_bEditing == true && !pBox->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


bool TitleMenu::OnListKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nLists) / sizeof(g_nLists[0])); i++)
	{
		if(g_nLists[i] == m_nButton && !m_pItems[g_nLists[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


// The function does not close the search. (Retail.)
void TitleMenu::FillProfiles()
{
	char sPath[260];
	_finddata_t data;
	char sName[256];
	char sPattern[260];

	MenuOptionList *pList = (MenuOptionList*)m_pItems[TITLEMENU_PROFILE];
	pList->AddOption("New Profile");

	if(g_pClientDE->GetExeDir(sPath, sizeof(sPath)) != DE_OK)
	{
		if(GetGameFolder(sPath, sizeof(sPath)) != 0)
		{
			ConsolePrintf("Error: Could not find path to \"default.cfg\" while looking for \"Profiles\" directory.");
			return;
		}
	}
	else
		strcat(sPath, "\\");

	_snprintf(sPattern, sizeof(sPattern)-1, "%sprofiles\\*.cfg", sPath);

	int nCurrent = 0;
	int nOption = 1;
	long hFind = _findfirst(sPattern, &data);
	if(hFind >= 0)
	{
		do
		{
			if(!(data.attrib & (_A_RDONLY | _A_SYSTEM | _A_SUBDIR)))
			{
				_splitpath(data.name, NULL, NULL, sName, NULL);
				pList->AddOption(sName);
				if(stricmp(sName, g_pSettings->m_Group0444[1].m_Text) == 0)
					nCurrent = nOption;
				nOption++;
			}
		} while(_findnext(hFind, &data) == 0);
	}
	pList->SetValue(nCurrent);
}


void TitleMenu::OpenProfile()
{
	char sDriver[64];
	char sCard[64];
	MenuOptionList *pList = (MenuOptionList*)m_pItems[TITLEMENU_PROFILE];

	if(!pList->m_nValue)
	{
		((MenuEditBox*)m_pItems[TITLEMENU_NAME])->StartEdit();
		return;
	}

	// The profile can have another mode of the screen.
	int nWidth = (int)g_pSettings->m_Group1be4[2].GetFloat();
	int nHeight = (int)g_pSettings->m_Group1be4[3].GetFloat();
	int nDepth = (int)g_pSettings->m_Group1be4[4].GetFloat();
	DBYTE nHardware = (DBYTE)g_pSettings->m_Group1be4[5].GetFloat();
	strncpy(sCard, g_pSettings->m_Group1be4[1].m_Text, sizeof(sCard)-1);
	sCard[sizeof(sCard)-1] = 0;
	strncpy(sDriver, g_pSettings->m_Group1be4[0].m_Text, sizeof(sDriver)-1);
	sDriver[sizeof(sDriver)-1] = 0;

	g_pSettings->SetText(SETTINGS_GAME, 1, pList->GetText());
	g_pClientShell->LoadProfile();
	g_pSettings->SetText(SETTINGS_GAME, 1, pList->GetText());

	if(nWidth == (int)g_pSettings->m_Group1be4[2].GetFloat() &&
		nHeight == (int)g_pSettings->m_Group1be4[3].GetFloat() &&
		nDepth == (int)g_pSettings->m_Group1be4[4].GetFloat() &&
		nHardware == (DBYTE)g_pSettings->m_Group1be4[5].GetFloat() &&
		stricmp(sCard, g_pSettings->m_Group1be4[1].m_Text) == 0 &&
		stricmp(sDriver, g_pSettings->m_Group1be4[0].m_Text) == 0)
		m_pMenuMgr->ChangeType(MENUTYPE_MAIN);
	else
		m_pDisplay->SetModeFromSettings(2);
}


void TitleMenu::CreateProfile()
{
	MenuOptionList *pList = (MenuOptionList*)m_pItems[TITLEMENU_PROFILE];
	MenuEditBox *pName = (MenuEditBox*)m_pItems[TITLEMENU_NAME];
	bool bExists = false;

	for(int i=0; i < pList->m_nOptions; i++)
	{
		if(stricmp(pList->m_Options.GetText(i), pName->m_Text) == 0)
			bExists = true;
	}

	if(bExists == true)
	{
		m_pMenuMgr->ShowMessage(GetTableString(538));
		return;
	}

	g_pSettings->SetText(SETTINGS_GAME, 1, pName->m_Text);
	g_pClientShell->SaveProfile();
	m_pMenuMgr->ChangeType(MENUTYPE_MAIN);
}
