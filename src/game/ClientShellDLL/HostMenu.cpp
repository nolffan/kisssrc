// HostMenu.cpp -- the screen that starts a server.
//
// cshell.dll 0x20013970 to 0x20016200. The names are ours.

#include <stdio.h>
#include <stdlib.h>
#include "HostMenu.h"
#include "ClientShell.h"
#include "MenuCheckBox.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuEditBox.h"
#include "MenuMgr.h"
#include "MenuOptionList.h"
#include "OtherParts.h"
#include "SessionName.h"
#include "Settings.h"
#include "StringTable.h"
#include "dstream.h"

// The menu that is open: the functions of the controls use it. 0x2012816c
static HostMenu	*g_pHostMenu = 0;

static int	g_nLists[] = {HOSTMENU_TYPE, HOSTMENU_TEAMPLAY, HOSTMENU_RESPAWNTYPE, HOSTMENU_MAP, HOSTMENU_MAPLIST};
static int	g_nCheckBoxes[] = {HOSTMENU_FOVCHANGE, HOSTMENU_GAUNTLETS, HOSTMENU_BELT};
static int	g_nEditBoxes[] = {HOSTMENU_NAME, HOSTMENU_MAXPLAYERS, HOSTMENU_FRAGLIMIT, HOSTMENU_TIMELIMIT, HOSTMENU_SUICIDEPENALTY, HOSTMENU_FRIENDLYPENALTY, HOSTMENU_PORT};


// 0x20013970
static void OnName(MenuEditBox *pBox)
{
	g_pSettings->SetText(SETTINGS_SERVER, 13, pBox->m_Text);
}


// 0x20013990
static void OnMaxPlayers(MenuEditBox *pBox)
{
	DBYTE nPlayers = (DBYTE)atoi(pBox->m_Text);
	g_pSettings->SetFloat(SETTINGS_SERVER, 14, (float)nPlayers);
}


// 0x200139d0
static void OnFragLimit(MenuEditBox *pBox)
{
	float fValue = (float)atof(pBox->m_Text);
	g_pSettings->SetFloat(SETTINGS_SERVER, 2, fValue);
}


// 0x20013a00
static void OnTimeLimit(MenuEditBox *pBox)
{
	float fValue = (float)atof(pBox->m_Text);
	g_pSettings->SetFloat(SETTINGS_SERVER, 1, fValue);
}


// 0x20013a30
static void OnSuicidePenalty(MenuEditBox *pBox)
{
	float fValue = (float)atof(pBox->m_Text);
	g_pSettings->SetFloat(SETTINGS_SERVER, 8, fValue);
}


// 0x20013a60
static void OnFriendlyPenalty(MenuEditBox *pBox)
{
	float fValue = (float)atof(pBox->m_Text);
	g_pSettings->SetFloat(SETTINGS_SERVER, 9, fValue);
}


// 0x20013a90
static void OnPort(MenuEditBox *pBox)
{
	DDWORD nPort = (DDWORD)atoi(pBox->m_Text);
	g_pSettings->SetFloat(SETTINGS_SERVER, 16, (float)nPort);
}


// 0x20013ad0
static void OnType(MenuOptionList *pList)
{
	int nValue = pList->m_nValue + 1;
	if(nValue < 0 || nValue >= 5)
		nValue = 0;
	g_pSettings->SetFloat(SETTINGS_SERVER, 5, (float)(DBYTE)nValue);
}


// 0x20013b10
static void OnTeamplay(MenuOptionList *pList)
{
	int nValue = pList->m_nValue;
	if(nValue < 0 || nValue >= 3)
		nValue = 0;
	g_pSettings->SetFloat(SETTINGS_SERVER, 3, (float)(DBYTE)nValue);
}


// Nothing uses this function. 0x20013b50
void OnUnusedRespawnMode(MenuOptionList *pList)
{
	int nValue = pList->m_nValue;
	if(nValue < 0 || nValue >= 2)
		nValue = 0;
	g_pSettings->SetFloat(SETTINGS_SERVER, 6, (float)(DBYTE)nValue);
}


// 0x20013b90
static void OnRespawnType(MenuOptionList *pList)
{
	int nValue = pList->m_nValue;
	if(nValue < 0 || nValue >= 5)
		nValue = 0;
	g_pSettings->SetFloat(SETTINGS_SERVER, 7, (float)(DBYTE)nValue);
}


// Nothing uses this function. 0x20013bd0
void OnUnusedCharacterSelection(MenuOptionList *pList)
{
	int nValue = pList->m_nValue;
	if(nValue < 0 || nValue >= 3)
		nValue = 0;
	g_pSettings->SetFloat(SETTINGS_SERVER, 11, (float)(DBYTE)nValue);
}


// Nothing uses this function. 0x20013c10
void OnUnusedCharacterChange(MenuOptionList *pList)
{
	int nValue = pList->m_nValue;
	if(nValue < 0 || nValue >= 3)
		nValue = 0;
	g_pSettings->SetFloat(SETTINGS_SERVER, 12, (float)(DBYTE)nValue);
}


// 0x20013c50
static void OnMap(MenuOptionList *pList)
{
	int nName = pList->m_nValue;
	g_pSettings->SetText(SETTINGS_SERVER, 18, g_pHostMenu->m_Maps.GetName(nName));
}


// 0x20013ca0
static void OnMapList(MenuOptionList *pList)
{
	int nName = pList->m_nValue;
	g_pSettings->SetText(SETTINGS_SERVER, 19, g_pHostMenu->m_MapLists.GetName(nName));
}


// 0x20013cf0
static void OnFOVChange(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_SERVER, 10, pCheckBox->m_bChecked);
}


// 0x20013d20
static void OnGauntlets(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_SERVER, 20, pCheckBox->m_bChecked);
}


// 0x20013d50
static void OnBelt(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_SERVER, 21, pCheckBox->m_bChecked);
}


HostMenu::HostMenu()
{
	m_nButton = 0;
	m_nItems = NUM_HOSTMENU_ITEMS;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
}


HostMenu::~HostMenu()
{
	HostMenu::Term();
}


void HostMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
}


void HostMenu::Load()
{
	char sText[64];

	g_pHostMenu = this;
	Term();
	Menu::Load();

	if(!g_NetClient.Init())
		m_pMenuMgr->ShowMessage(GetTableString(515));

	m_pItems[HOSTMENU_NAME] = new MenuEditBox;
	m_pItems[HOSTMENU_TYPE] = new MenuOptionList;
	m_pItems[HOSTMENU_MAXPLAYERS] = new MenuEditBox;
	m_pItems[HOSTMENU_FRAGLIMIT] = new MenuEditBox;
	m_pItems[HOSTMENU_TIMELIMIT] = new MenuEditBox;
	m_pItems[HOSTMENU_TEAMPLAY] = new MenuOptionList;
	m_pItems[HOSTMENU_PORT] = new MenuEditBox;
	m_pItems[HOSTMENU_RESPAWNTYPE] = new MenuOptionList;
	m_pItems[HOSTMENU_SUICIDEPENALTY] = new MenuEditBox;
	m_pItems[HOSTMENU_FRIENDLYPENALTY] = new MenuEditBox;
	m_pItems[HOSTMENU_MAP] = new MenuOptionList;
	m_pItems[HOSTMENU_MAPLIST] = new MenuOptionList;
	m_pItems[HOSTMENU_FOVCHANGE] = new MenuCheckBox;
	m_pItems[HOSTMENU_GAUNTLETS] = new MenuCheckBox;
	m_pItems[HOSTMENU_BELT] = new MenuCheckBox;
	m_pItems[HOSTMENU_START] = new MenuControl;
	m_pItems[HOSTMENU_BACK] = new MenuControl;

	for(int i=0; i < NUM_HOSTMENU_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	{
		MenuEditBox *pItem = (MenuEditBox*)m_pItems[HOSTMENU_NAME];
		pItem->LoadBox(GetTableString(94), g_pSettings->m_Group1458[13].m_Text, m_pMenuMgr, 214, EDITBOX_ALL, true);
		pItem->m_nX = 188;
		pItem->m_nY = 136;
		pItem->SetToolTip(GetTableString(95));
		pItem->m_pfnChange = OnName;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[HOSTMENU_TYPE];
		pItem->LoadList(GetTableString(96), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(97));
		pItem->AddOption(GetTableString(100));
		int nType = (DBYTE)g_pSettings->m_Group1458[5].GetFloat();
		nType = nType ? nType-1 : 0;
		pItem->SetValue((DBYTE)nType);
		pItem->m_nX = 188;
		pItem->m_nY = 176;
		pItem->SetToolTip(GetTableString(102));
		pItem->m_pfnChange = OnType;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[HOSTMENU_TEAMPLAY];
		pItem->LoadList(GetTableString(103), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(104));
		pItem->AddOption(GetTableString(105));
		pItem->AddOption(GetTableString(106));
		pItem->SetValue((DBYTE)g_pSettings->m_Group1458[3].GetFloat());
		pItem->m_nX = 188;
		pItem->m_nY = 216;
		pItem->SetToolTip(GetTableString(107));
		pItem->m_pfnChange = OnTeamplay;
	}

	{
		sprintf(sText, "%i", (DBYTE)g_pSettings->m_Group1458[14].GetFloat());
		MenuEditBox *pItem = (MenuEditBox*)m_pItems[HOSTMENU_MAXPLAYERS];
		pItem->LoadBox(GetTableString(108), sText, m_pMenuMgr, 214, EDITBOX_NUMBER, false);
		pItem->m_nX = 188;
		pItem->m_nY = 256;
		pItem->SetToolTip(GetTableString(109));
		pItem->m_pfnChange = OnMaxPlayers;
	}

	{
		sprintf(sText, "%.0f", g_pSettings->m_Group1458[2].GetFloat());
		MenuEditBox *pItem = (MenuEditBox*)m_pItems[HOSTMENU_FRAGLIMIT];
		pItem->LoadBox(GetTableString(110), sText, m_pMenuMgr, 214, EDITBOX_NUMBER, false);
		pItem->m_nX = 188;
		pItem->m_nY = 276;
		pItem->SetToolTip(GetTableString(111));
		pItem->m_pfnChange = OnFragLimit;
	}

	{
		sprintf(sText, "%.1f", g_pSettings->m_Group1458[1].GetFloat());
		MenuEditBox *pItem = (MenuEditBox*)m_pItems[HOSTMENU_TIMELIMIT];
		pItem->LoadBox(GetTableString(112), sText, m_pMenuMgr, 214, EDITBOX_ADDRESS, false);
		pItem->m_nX = 188;
		pItem->m_nY = 296;
		pItem->SetToolTip(GetTableString(113));
		pItem->m_pfnChange = OnTimeLimit;
	}

	{
		sprintf(sText, "%.0f", g_pSettings->m_Group1458[8].GetFloat());
		MenuEditBox *pItem = (MenuEditBox*)m_pItems[HOSTMENU_SUICIDEPENALTY];
		pItem->LoadBox(GetTableString(114), sText, m_pMenuMgr, 214, EDITBOX_NUMBER, false);
		pItem->m_nX = 188;
		pItem->m_nY = 316;
		pItem->SetToolTip(GetTableString(115));
		pItem->m_pfnChange = OnSuicidePenalty;
	}

	{
		sprintf(sText, "%.0f", (float)(DBYTE)g_pSettings->m_Group1458[9].GetFloat());
		MenuEditBox *pItem = (MenuEditBox*)m_pItems[HOSTMENU_FRIENDLYPENALTY];
		pItem->LoadBox(GetTableString(116), sText, m_pMenuMgr, 214, EDITBOX_NUMBER, false);
		pItem->m_nX = 188;
		pItem->m_nY = 336;
		pItem->SetToolTip(GetTableString(117));
		pItem->m_pfnChange = OnFriendlyPenalty;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[HOSTMENU_MAP];
		pItem->LoadList(GetTableString(118), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillMaps(pItem);
		pItem->m_nX = 410;
		pItem->m_nY = 136;
		pItem->SetToolTip(GetTableString(118));
		pItem->m_pfnChange = OnMap;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[HOSTMENU_MAPLIST];
		pItem->LoadList(GetTableString(120), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		FillMapLists(pItem);
		pItem->m_nX = 410;
		pItem->m_nY = 176;
		pItem->SetToolTip(GetTableString(121));
		pItem->m_pfnChange = OnMapList;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[HOSTMENU_RESPAWNTYPE];
		pItem->LoadList(GetTableString(128), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(131));
		pItem->AddOption(GetTableString(132));
		pItem->AddOption(GetTableString(133));
		pItem->AddOption(GetTableString(134));
		pItem->AddOption(GetTableString(135));
		pItem->SetValue((DBYTE)g_pSettings->m_Group1458[7].GetFloat());
		pItem->m_nX = 410;
		pItem->m_nY = 216;
		pItem->SetToolTip(GetTableString(136));
		pItem->m_pfnChange = OnRespawnType;
	}

	{
		sprintf(sText, "%u", (DDWORD)g_pSettings->m_Group1458[16].GetFloat());
		MenuEditBox *pItem = (MenuEditBox*)m_pItems[HOSTMENU_PORT];
		pItem->LoadBox(GetTableString(185), sText, m_pMenuMgr, 214, EDITBOX_NUMBER, false);
		pItem->m_nX = 410;
		pItem->m_nY = 276;
		pItem->SetToolTip(GetTableString(186));
		pItem->m_pfnChange = OnPort;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[HOSTMENU_FOVCHANGE];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = (DBOOL)g_pSettings->m_Group1458[10].GetFloat();
		pItem->SetX(410);
		pItem->m_nY = 316;
		pItem->SetText(GetTableString(147));
		pItem->SetToolTip(GetTableString(148));
		pItem->m_pfnChange = OnFOVChange;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[HOSTMENU_GAUNTLETS];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = (DBOOL)g_pSettings->m_Group1458[20].GetFloat();
		pItem->SetX(410);
		pItem->m_nY = 336;
		pItem->SetText(GetTableString(149));
		pItem->SetToolTip(GetTableString(150));
		pItem->m_pfnChange = OnGauntlets;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[HOSTMENU_BELT];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = (DBOOL)g_pSettings->m_Group1458[21].GetFloat();
		pItem->SetX(410);
		pItem->m_nY = 356;
		pItem->SetText(GetTableString(623));
		pItem->SetToolTip(GetTableString(624));
		pItem->m_pfnChange = OnBelt;
	}

	m_pItems[HOSTMENU_START]->Load("menu/multi_st_n.pcx", "menu/multi_st_mo.pcx", 0);
	m_pItems[HOSTMENU_START]->SetLeft(188);
	m_pItems[HOSTMENU_START]->SetTop(444);
	m_pItems[HOSTMENU_START]->SetToolTip(GetTableString(151));

	m_pItems[HOSTMENU_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_pItems[HOSTMENU_BACK]->SetLeft(543);
	m_pItems[HOSTMENU_BACK]->SetTop(431);
	m_pItems[HOSTMENU_BACK]->SetToolTip(GetTableString(38));

	m_nButton = 0;
}


void HostMenu::Term()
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

	m_Maps.Clear();
	m_MapLists.Clear();
}


void HostMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Draw(hDest);
}


void HostMenu::Update()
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

	m_pItems[m_nButton]->SetHighlight(true, nOld != m_nButton);
}


bool HostMenu::IsMouseOverItem()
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


bool HostMenu::OnKey(int nKey, bool bFirst)
{
	if(!m_bActive)
		return true;

	if(OnEditBoxKey(nKey, bFirst) == true)
		return true;
	OnListKey(nKey, bFirst);
	OnCheckBoxKey(nKey, bFirst);

	if(nKey == VK_ESCAPE || nKey == VK_RBUTTON)
	{
		SaveSettings();
		m_pMenuMgr->SetMenu(m_pParent);
		Term();
	}

	if(nKey == VK_UP)
	{
		m_pItems[m_nButton]->SetHighlight(false, false);
		m_nButton--;
		if(m_nButton < 0)
			m_nButton = m_nItems-1;
		m_pItems[m_nButton]->SetHighlight(true, true);
		return true;
	}
	else if(nKey == VK_DOWN)
	{
		m_pItems[m_nButton]->SetHighlight(false, false);
		m_nButton++;
		if(m_nButton >= m_nItems)
			m_nButton = 0;
		m_pItems[m_nButton]->SetHighlight(true, true);
		return true;
	}
	else if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()))
	{
		m_pItems[m_nButton]->OnClick(true);

		if(m_nButton == HOSTMENU_NAME ||
			m_nButton == HOSTMENU_MAXPLAYERS ||
			m_nButton == HOSTMENU_FRAGLIMIT ||
			m_nButton == HOSTMENU_TIMELIMIT ||
			m_nButton == HOSTMENU_SUICIDEPENALTY ||
			m_nButton == HOSTMENU_FRIENDLYPENALTY ||
			m_nButton == HOSTMENU_PORT)
		{
			m_pCursor->m_bHidden = true;
			for(int i=0; i < (int)(sizeof(g_nEditBoxes) / sizeof(g_nEditBoxes[0])); i++)
				((MenuEditBox*)m_pItems[g_nEditBoxes[i]])->StopEdit();
			((MenuEditBox*)m_pItems[m_nButton])->StartEdit();
		}

		if(m_nButton == HOSTMENU_START)
		{
			SaveSettings();
			for(int i=0; i < (int)(sizeof(g_nEditBoxes) / sizeof(g_nEditBoxes[0])); i++)
				((MenuEditBox*)m_pItems[g_nEditBoxes[i]])->StopEdit();
			StartServer();
			return true;
		}

		if(m_nButton == HOSTMENU_BACK)
		{
			SaveSettings();
			m_pMenuMgr->SetMenu(m_pParent);
			Term();
		}
	}
	return true;
}


void HostMenu::Start()
{
	if(m_bActive)
		m_nButton = 0;
}


// A box that the player edits gets each key.
bool HostMenu::OnEditBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nEditBoxes) / sizeof(g_nEditBoxes[0])); i++)
	{
		MenuEditBox *pBox = (MenuEditBox*)m_pItems[g_nEditBoxes[i]];
		if(pBox->m_bEditing == true && !pBox->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


bool HostMenu::OnListKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nLists) / sizeof(g_nLists[0])); i++)
	{
		if(g_nLists[i] == m_nButton && !m_pItems[g_nLists[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


bool HostMenu::OnCheckBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nCheckBoxes) / sizeof(g_nCheckBoxes[0])); i++)
	{
		if(g_nCheckBoxes[i] == m_nButton && !m_pItems[g_nCheckBoxes[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


void HostMenu::SaveSettings()
{
	int nType = ((MenuOptionList*)m_pItems[HOSTMENU_TYPE])->m_nValue;
	g_pSettings->SetFloat(SETTINGS_SERVER, 5, (float)(DBYTE)(nType + 1));
	g_pSettings->SetText(SETTINGS_SERVER, 15, GetTableString(g_nServiceTexts[0]));
	SelectService();
}


void HostMenu::SelectService()
{
	NetService *pService = g_NetClient.m_pServices;
	while(pService)
	{
		char *pName = g_NetClient.GetServiceName(g_pSettings->m_Group1458[15].m_Text);
		if(pName && stricmp(pService->m_sName, pName) == 0)
		{
			g_pClientDE->SelectService(pService->m_handle);
			return;
		}
		pService = pService->m_pNext;
	}
}


void HostMenu::StartServer()
{
	memset(&g_NetClient.m_Host, 0, sizeof(g_NetClient.m_Host));
	memset(&g_NetClient.m_Game, 0, sizeof(g_NetClient.m_Game));
	g_NetClient.m_pJoin = 0;

	g_NetClient.m_Host.m_Port = (DDWORD)g_pSettings->m_Group1458[16].GetFloat();
	g_NetClient.m_Host.m_dwFlags = 0;
	g_NetClient.m_Host.m_dwMaxPlayers = (DBYTE)g_pSettings->m_Group1458[14].GetFloat();

	char *pMap = ((MenuOptionList*)m_pItems[HOSTMENU_MAP])->GetText();
	MakeSessionName(g_NetClient.m_Host.m_sName, sizeof(g_NetClient.m_Host.m_sName), g_pSettings->m_Group1458[13].m_Text, "ClientHost", pMap,
		(DBYTE)g_pSettings->m_Group1458[5].GetFloat(), 0, (DBYTE)g_pSettings->m_Group1458[14].GetFloat());
	g_NetClient.m_Host.m_sPassword[0] = 0;

	g_NetClient.ReadGameSettings();
	AddLevels();

	m_pMenuMgr->ShowDialog(MENUDIALOG_CONNECTING);
	m_pCursor->m_bHidden = true;
	g_pClientShell->StartLoading(0);

	StartGameRequest request;
	memset(&request, 0, sizeof(request));
	request.m_Type = STARTGAME_HOST;

	if(((MenuOptionList*)m_pItems[HOSTMENU_MAPLIST])->m_nValue && g_NetClient.m_Game.m_nLevels >= 1)
	{
		COPY_PATH(request.m_WorldName, g_NetClient.m_Game.GetLevel(0));
	}
	else
	{
		MenuOptionList *pList = (MenuOptionList*)m_pItems[HOSTMENU_MAP];
		int nMap = pList->m_nValue;
		if(nMap < 0 || pList->m_nOptions <= 0 || m_Maps.m_nNames <= 0)
		{
			g_pClientShell->StopLoading(CLIENTSTATE_MENU);
			g_NetClient.Init();
			m_pMenuMgr->ShowMessage(GetTableString(608));
			return;
		}
		COPY_PATH(request.m_WorldName, m_Maps.GetName(nMap));
	}

	request.m_HostInfo = g_NetClient.m_Host;
	request.m_pGameInfo = &g_NetClient.m_Game;
	request.m_GameInfoLen = sizeof(g_NetClient.m_Game);
	g_NetClient.m_Data.Read();
	request.m_pClientData = &g_NetClient.m_Data;
	request.m_ClientDataLen = sizeof(g_NetClient.m_Data);

	if(g_pClientDE->StartGame(&request) != DE_OK)
	{
		g_pClientShell->StopLoading(CLIENTSTATE_MENU);
		g_NetClient.Init();
		m_pMenuMgr->ShowMessage(GetTableString(516));
	}
}


void HostMenu::FillMaps(MenuOptionList *pList)
{
	char sDrive[4];
	char sDir[256];
	char sName[256];
	char sExt[256];
	char sPath[256];

	FileEntry *pFiles = m_pClientDE->GetFileList("worlds/deathmatch");
	if(pFiles)
	{
		for(FileEntry *pFile=pFiles; pFile; pFile=pFile->m_pNext)
		{
			_splitpath(pFile->m_pFullFilename, sDrive, sDir, sName, sExt);
			if(stricmp(sExt, ".DAT") == 0)
			{
				sprintf(sPath, "%s%s", sDir, sName);
				m_Maps.AddSorted(sPath, 1);
			}
		}

		for(int i=0; i < m_Maps.m_nNames; i++)
		{
			_splitpath(m_Maps.GetName(i), sDrive, sDir, sName, sExt);
			pList->AddOption(sName);
		}

		g_pClientDE->FreeFileList(pFiles);

		int nMap = m_Maps.Find(g_pSettings->m_Group1458[18].m_Text);
		if(nMap < 0)
			nMap = 0;
		pList->SetValue(nMap);
	}

	if(m_Maps.m_nNames <= 0)
	{
		pList->AddOption("!No Maps Found!");
		pList->SetValue(0);
	}
}


bool NameList::AddSorted(char *pText, int nUnknown)
{
	ListedName *pNew = new ListedName;
	if(!pNew)
		return false;

	memset(pNew->m_Name, 0, sizeof(pNew->m_Name));
	pNew->m_pNext = 0;
	COPY_PATH(pNew->m_Name, pText);

	if(m_pFirst)
	{
		ListedName *pPrev = m_pFirst;
		ListedName *pName = m_pFirst;
		while(pName)
		{
			if(stricmp(pNew->m_Name, pName->m_Name) < 0)
			{
				if(pName == m_pFirst)
				{
					m_pFirst = pNew;
					pNew->m_pNext = pName;
					m_nNames++;
					return true;
				}
				pPrev->m_pNext = pNew;
				pNew->m_pNext = pName;
				m_nNames++;
				return true;
			}
			if(!pName->m_pNext)
			{
				pName->m_pNext = pNew;
				m_nNames++;
				return true;
			}
			pPrev = pName;
			pName = pName->m_pNext;
		}
	}
	else
		m_pFirst = pNew;

	m_nNames++;
	return true;
}


void HostMenu::FillMapLists(MenuOptionList *pList)
{
	char sDrive[4];
	char sExt[256];
	char sName[256];
	char sPath[256];
	char sDir[256];

	pList->AddOption("None");
	pList->SetValue(0);
	m_MapLists.AddFirst("None");

	FileEntry *pFiles = m_pClientDE->GetFileList("maplists");
	if(pFiles)
	{
		for(FileEntry *pFile=pFiles; pFile; pFile=pFile->m_pNext)
		{
			_splitpath(pFile->m_pFullFilename, sDrive, sDir, sName, sExt);
			if(stricmp(sExt, ".TXT") == 0)
			{
				sprintf(sPath, "%s%s", sName, sExt);
				m_MapLists.Add(sPath);
				pList->AddOption(sName);
			}
		}

		g_pClientDE->FreeFileList(pFiles);

		int nList = m_MapLists.Find(g_pSettings->m_Group1458[19].m_Text);
		if(nList < 0)
			nList = 0;
		pList->SetValue(nList);
	}
}


bool NameList::AddFirst(char *pText)
{
	ListedName *pNew = new ListedName;
	if(!pNew)
		return false;

	memset(pNew->m_Name, 0, sizeof(pNew->m_Name));
	pNew->m_pNext = 0;
	COPY_PATH(pNew->m_Name, pText);

	if(m_pFirst)
		pNew->m_pNext = m_pFirst;
	m_pFirst = pNew;
	m_nNames++;
	return true;
}


bool NameList::Add(char *pText)
{
	ListedName *pNew = new ListedName;
	if(!pNew)
		return false;

	memset(pNew->m_Name, 0, sizeof(pNew->m_Name));
	pNew->m_pNext = 0;
	COPY_PATH(pNew->m_Name, pText);

	if(m_pFirst)
	{
		ListedName *pName = m_pFirst;
		while(pName)
		{
			if(!pName->m_pNext)
			{
				pName->m_pNext = pNew;
				m_nNames++;
				return true;
			}
			pName = pName->m_pNext;
		}
	}
	else
		m_pFirst = pNew;

	m_nNames++;
	return true;
}


void HostMenu::AddLevels()
{
	char sLine[128];
	char sPath[128];

	int nList = ((MenuOptionList*)m_pItems[HOSTMENU_MAPLIST])->m_nValue;
	if(nList <= 0)
	{
		int nMap = ((MenuOptionList*)m_pItems[HOSTMENU_MAP])->m_nValue;
		g_NetClient.m_Game.AddLevel(m_Maps.GetName(nMap));
		return;
	}

	char *pFile = m_MapLists.GetName(nList);
	if(!pFile)
		return;

	DStream *pStream;
	sprintf(sPath, "maplists/%s", pFile);
	if(g_pClientDE->OpenFile(sPath, &pStream) != DE_OK)
		return;

	while(pStream->ReadTextLine(sLine, sizeof(sLine)-1) == DE_OK)
	{
		if(sLine[0] && !g_NetClient.m_Game.AddLevel(sLine))
			break;
	}
	pStream->Release();
}
