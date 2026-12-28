// JoinTcpMenu.cpp -- the menu to find a server and to join its game.
//
// cshell.dll 0x20017580 to 0x20019440. The names are ours.

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "JoinTcpMenu.h"
#include "ClientShell.h"
#include "MenuCursor.h"
#include "MenuEditBox.h"
#include "MenuMgr.h"
#include "OtherParts.h"
#include "SessionName.h"
#include "Settings.h"
#include "StringTable.h"

#define MAX_QUERY			0x2c3
#define MAX_ADDRESS			32

static int	s_nEditBoxes[] = {JOINTCPMENU_PORT, JOINTCPMENU_ADDRESS};

static char	s_Address[MAX_ADDRESS] = "0.0.0.0";
#ifdef KISSSRC_MODERN

#include "../../modern/gamespy/masterlist.h"

void ModernStopMasterList()
{
	M18_StopMasterList();
}

static const char* MasterSetting()
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar("MasterServer");
	return hVar ? g_pCommonLT->GetVarValueString(hVar) : "";
}
#endif


// 0x20017580
static void OnPort(MenuEditBox *pEditBox)
{
	g_pSettings->SetFloat(SETTINGS_SERVER, 16, (float)(DDWORD)atoi(pEditBox->m_Text));
}


// 0x200175c0
static void OnAddress(MenuEditBox *pEditBox)
{
	strncpy(s_Address, pEditBox->m_Text, MAX_ADDRESS-1);
	s_Address[MAX_ADDRESS-1] = 0;
}


JoinTcpMenu::JoinTcpMenu()
{
	m_nButton = 0;
	m_nItems = NUM_JOINTCPMENU_ITEMS;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
	m_pServers = 0;
	m_pAddresses = 0;
	m_bListKeys = false;
	m_bService = false;
}


JoinTcpMenu::~JoinTcpMenu()
{
	JoinTcpMenu::Term();
}


void JoinTcpMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
	m_fNextQuery = 0.0f;
	m_bFirstDraw = true;
	m_bQuery = true;
	m_List.Init(pClientDE, pMenuMgr, pDisplay, 188, 172, 8, 28, true, true);
}


void JoinTcpMenu::Load()
{
	char sPort[64];

	Term();
	Menu::Load();

	if(!g_NetClient.Init())
		m_pMenuMgr->ShowMessage(GetTableString(515));
	else
	{
		NetService *pService = g_NetClient.FindService("TCP/IP");
		if(!pService)
			m_pMenuMgr->ShowMessage(GetTableString(518));
		else
		{
			g_pClientDE->SelectService(pService->m_handle);
			m_bService = true;
#ifdef KISSSRC_MODERN
			M18_StartMasterList(MasterSetting());
#endif
		}
	}

	m_fNextQuery = 0.0f;
	m_bFirstDraw = true;

	m_pItems[JOINTCPMENU_ADD] = new MenuControl;
	m_pItems[JOINTCPMENU_REMOVE] = new MenuControl;
	m_pItems[JOINTCPMENU_PORT] = new MenuEditBox;
	m_pItems[JOINTCPMENU_ADDRESS] = new MenuEditBox;
	m_pItems[JOINTCPMENU_START] = new MenuControl;
	m_pItems[JOINTCPMENU_BACK] = new MenuControl;

	for(int i=0; i < NUM_JOINTCPMENU_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	{
		MenuEditBox *pItem = (MenuEditBox*)m_pItems[JOINTCPMENU_PORT];
		sprintf(sPort, "%u", (DDWORD)g_pSettings->m_Group1458[16].GetFloat());
		pItem->LoadBox(GetTableString(185), sPort, m_pMenuMgr, 214, EDITBOX_NUMBER, false);
		pItem->m_nX = 188;
		pItem->m_nY = 298;
		pItem->SetText(sPort);
		pItem->SetToolTip(GetTableString(186));
		pItem->m_pfnChange = OnPort;
	}

	{
		MenuEditBox *pItem = (MenuEditBox*)m_pItems[JOINTCPMENU_ADDRESS];
		pItem->LoadBox(GetTableString(187), s_Address, m_pMenuMgr, 214, EDITBOX_CUSTOM, false);
		pItem->SetCharacters("0123456789.:");
		pItem->m_nX = 188;
		pItem->m_nY = 318;
		pItem->SetToolTip(GetTableString(188));
		pItem->m_pfnChange = OnAddress;
	}

	m_pItems[JOINTCPMENU_ADD]->Load("menu/tcpip_ad_n.pcx", "menu/tcpip_ad_mo.pcx", 0);
	m_pItems[JOINTCPMENU_ADD]->SetLeft(500);
	m_pItems[JOINTCPMENU_ADD]->SetTop(296);
	m_pItems[JOINTCPMENU_ADD]->SetToolTip(GetTableString(189));

	m_pItems[JOINTCPMENU_REMOVE]->Load("menu/tcpip_re_n.pcx", "menu/tcpip_re_mo.pcx", 0);
	m_pItems[JOINTCPMENU_REMOVE]->SetLeft(500);
	m_pItems[JOINTCPMENU_REMOVE]->SetTop(316);
	m_pItems[JOINTCPMENU_REMOVE]->SetToolTip(GetTableString(190));

	m_pItems[JOINTCPMENU_START]->Load("menu/multi_st_n.pcx", "menu/multi_st_mo.pcx", 0);
	m_pItems[JOINTCPMENU_START]->SetLeft(188);
	m_pItems[JOINTCPMENU_START]->SetTop(434);
	m_pItems[JOINTCPMENU_START]->SetToolTip(GetTableString(191));

	m_pItems[JOINTCPMENU_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_pItems[JOINTCPMENU_BACK]->SetLeft(543);
	m_pItems[JOINTCPMENU_BACK]->SetTop(431);
	m_pItems[JOINTCPMENU_BACK]->SetToolTip(GetTableString(38));

	m_nButton = JOINTCPMENU_PORT;
	m_pServers = new ServerList;
	m_pAddresses = new ServerList;

	m_List.Load();
	m_List.SetColumns(212, 159, 53);
}


void JoinTcpMenu::Term()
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
	m_List.Term();

	if(m_pServers)
	{
		delete m_pServers;
		m_pServers = 0;
	}
	if(m_pAddresses)
	{
		delete m_pAddresses;
		m_pAddresses = 0;
	}

	if(!m_bFirstDraw && m_bService == true)
		g_pClientDE->EndQuery();
}


void JoinTcpMenu::Draw(HSURFACE hDest)
{
	char sPlayers[16];

	if(!m_bActive)
		return;

	MenuFont *pBoldFont = &m_pMenuMgr->m_BoldFont;
	MenuFont *pFont = &m_pMenuMgr->m_Font;

	pBoldFont->DrawScaled(hDest, 188, 136, GetTableString(192));
	pBoldFont->DrawScaled(hDest, 188, 154, GetTableString(193));
	pBoldFont->DrawScaled(hDest, 402, 154, GetTableString(194));
	pBoldFont->DrawScaled(hDest, 561, 154, GetTableString(195));
	pBoldFont->DrawScaled(hDest, 188, 342, GetTableString(196));
	m_pMenuMgr->DrawFrame(hDest, 188, 360, 440, 64);
	pBoldFont->DrawScaled(hDest, 192, 364, GetTableString(197));
	pBoldFont->DrawScaled(hDest, 192, 378, GetTableString(198));
	pBoldFont->DrawScaled(hDest, 192, 392, GetTableString(199));
	pBoldFont->DrawScaled(hDest, 192, 406, GetTableString(200));

	ServerEntry *pServer = m_pServers->Get(m_List.GetSelected());
	if(pServer)
	{
		pFont->DrawScaled2(hDest, 268, 364, pServer->m_Name, 260);
		pFont->DrawScaled2(hDest, 268, 378, pServer->m_Type, 260);
		sprintf(sPlayers, "%i of %i", pServer->m_nPlayers, pServer->m_nMaxPlayers);
		pFont->DrawScaled2(hDest, 268, 392, sPlayers, 130);
		pFont->DrawScaled2(hDest, 268, 406, pServer->m_Level, 260);
	}

	m_List.Draw(hDest);
	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Draw(hDest);

	if(m_bFirstDraw == true)
	{
		StartQuery();
		m_fLastQuery = g_pClientDE->GetTime();
		m_fNextQuery = g_pClientDE->GetTime() + 1.0f;
		m_bFirstDraw = false;
	}
	else
		UpdateQuery();
}


void JoinTcpMenu::Update()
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


bool JoinTcpMenu::IsMouseOverItem()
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


bool JoinTcpMenu::OnListKey(int nKey, bool bFirst)
{
	if(!m_bActive)
		return true;

	if(m_bListKeys == true)
	{
		if(nKey == VK_TAB)
		{
			m_bListKeys = false;
			return true;
		}
		if(nKey == VK_UP)
		{
			m_List.Up();
			return true;
		}
		if(nKey == VK_DOWN)
		{
			m_List.Down();
			return true;
		}
	}
	return false;
}


bool JoinTcpMenu::OnKey(int nKey, bool bFirst)
{
	if(!m_bActive)
		return true;

	if(OnListKey(nKey, bFirst))
		return true;

	m_List.OnKey(nKey);
	if(OnEditBoxKey(nKey, bFirst) == true)
		return true;

	if(nKey == VK_TAB)
	{
		m_bListKeys = true;
		return true;
	}

	if(nKey == VK_ESCAPE || nKey == VK_RBUTTON)
	{
		m_pMenuMgr->SetMenu(m_pParent);
		Term();
	}

	if(nKey == VK_LEFT)
	{
		m_List.Up();
		return true;
	}
	if(nKey == VK_RIGHT)
	{
		m_List.Down();
		return true;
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
	else if(nKey == VK_RETURN || nKey == VK_LBUTTON)
	{
#ifdef KISSSRC_MODERN
		// Return (and a controller) needs no mouse on the item.
		if(nKey == VK_LBUTTON && !IsMouseOverItem())
			return true;
#else
		if(!IsMouseOverItem())
			return true;
#endif

		m_pItems[m_nButton]->OnClick(true);

		if(m_nButton == JOINTCPMENU_PORT || m_nButton == JOINTCPMENU_ADDRESS)
		{
			for(int i=0; i < (int)(sizeof(s_nEditBoxes) / sizeof(s_nEditBoxes[0])); i++)
				((MenuEditBox*)m_pItems[s_nEditBoxes[i]])->StopEdit();
			((MenuEditBox*)m_pItems[m_nButton])->StartEdit();
		}

		if(m_nButton == JOINTCPMENU_ADD)
		{
			// This is the number of servers, and not the number of addresses. (Retail.)
#ifdef KISSSRC_MODERN
			if(m_pAddresses->m_nServers >= MAX_SERVERS)
#else
			if(m_pServers->m_nServers == MAX_SERVERS)
#endif
				m_pMenuMgr->ShowMessage(GetTableString(519));
			else
			{
				char *pAddress = ((MenuEditBox*)m_pItems[JOINTCPMENU_ADDRESS])->m_Text;
				if(m_pAddresses->Add("", pAddress, 0, 0, 0, "", "", false, 0))
					StartQuery();
				else if(m_pAddresses->Find(pAddress))
					m_pMenuMgr->ShowMessage(GetTableString(520));
			}
		}
		else if(m_nButton == JOINTCPMENU_REMOVE)
			RemoveServer();
		else if(m_nButton == JOINTCPMENU_START)
			Join();
		else if(m_nButton == JOINTCPMENU_BACK)
		{
			m_pMenuMgr->SetMenu(m_pParent);
			Term();
		}
	}

	if(nKey == KEY_MOUSE_FIRST && m_List.GetRowAtMouse() >= 0)
		Join();
	return true;
}


void JoinTcpMenu::Start()
{
	if(m_bActive)
		m_nButton = 0;
}


// A box that the player edits gets each key.
bool JoinTcpMenu::OnEditBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(s_nEditBoxes) / sizeof(s_nEditBoxes[0])); i++)
	{
		MenuEditBox *pEditBox = (MenuEditBox*)m_pItems[s_nEditBoxes[i]];
		if(pEditBox->m_bEditing == true && !pEditBox->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


// The memory of the text stays in use. (Retail.)
void JoinTcpMenu::StartQuery()
{
	if(!m_bService)
		return;

	g_pClientDE->EndQuery();

#ifdef KISSSRC_MODERN
	// The typed addresses, the servers of the masters, and the local network.
	static char pQuery[MAX_QUERY + M18_LIST_LEN];
	pQuery[0] = 0;
	if(m_pAddresses)
		m_pAddresses->GetAddresses(pQuery, MAX_QUERY);
	if(pQuery[0])
		strcat(pQuery, ";");
	strcat(pQuery, M18_GetMasterList());
	strcat(pQuery, "*");
#else
	char *pQuery = new char[MAX_QUERY];
	if(m_pAddresses)
		m_pAddresses->GetAddresses(pQuery, MAX_QUERY);
	if(strlen(pQuery) + 2 < MAX_QUERY)
		strcat(pQuery, ";*");
#endif
	g_pClientDE->StartQuery(pQuery);
	m_fNextQuery = g_pClientDE->GetTime() + 0.5f;
}


void JoinTcpMenu::UpdateQuery()
{
	int i;

	if(!m_bService || !m_bQuery)
		return;

#ifdef KISSSRC_MODERN
	const char *pList;
	int nServers;
	if(M18_TakeMasterList(&pList, &nServers) && nServers > 0)
		StartQuery();
#endif
	g_pClientDE->UpdateQuery();
	if(g_pClientDE->GetTime() < m_fNextQuery)
		return;
	m_fLastQuery = g_pClientDE->GetTime();

	if(g_NetClient.m_pSessions)
	{
		g_pClientDE->FreeSessionList(g_NetClient.m_pSessions);
		g_NetClient.m_pSessions = 0;
	}
	g_pClientDE->GetQueryResults(g_NetClient.m_pSessions);

	m_pServers->Clear();
	for(NetSession *pSession=g_NetClient.m_pSessions; pSession; pSession=pSession->m_pNext)
	{
		int nPing = pSession->m_Ping;
		if(nPing < 0)
			nPing = 0;
		bool bPassword = pSession->m_sPassword[0] != 0;

		char sName[128];
		char sLevel[32] = {0};
		int nPlayers, nMaxPlayers, nType;
		GetSessionValue(sName, pSession->m_sName, "NAME");
		GetSessionValue(sLevel, pSession->m_sName, "LEVL");
		GetSessionInt(&nPlayers, pSession->m_sName, "PLRS");
		GetSessionInt(&nMaxPlayers, pSession->m_sName, "MAXC");
		GetSessionInt(&nType, pSession->m_sName, "TYPE");

		int nText = 201;
		switch(nType)
		{
			case 1:
				nText = 97;
				break;

			case 2:
				nText = 100;
				break;
		}

		char *pType = GetTableString(nText);
		m_pServers->Add(sName, pSession->m_HostIP, nPing, nMaxPlayers, nPlayers, pType, sLevel, bPassword, pSession);
	}

	for(i=0; i < m_pAddresses->m_nServers; i++)
	{
		ServerEntry *pServer = m_pAddresses->Get(i);
		m_pServers->Add(pServer->m_Name, pServer->m_Address, -1, 0, 0, "", "", false, 0);
	}

	FillList();
	m_fNextQuery = g_pClientDE->GetTime() + 3.0f;
}


void JoinTcpMenu::FillList()
{
	char sPing[64];
	char sOld[32];
	char *pOld;

	// The player keeps the same address.
	ListItem *pItem = m_List.GetItem(m_List.GetSelected());
	if(!pItem)
		pOld = 0;
	else
		pOld = pItem->m_Text2;
	if(pOld)
	{
		strncpy(sOld, pOld, sizeof(sOld)-1);
		sOld[sizeof(sOld)-1] = 0;
	}
	else
		memset(sOld, 0, sizeof(sOld));

	m_List.Reset();
	for(int i=m_pServers->m_nServers-1; i >= 0; i--)
	{
		ServerEntry *pServer = m_pServers->Get(i);
		int nPing = pServer->m_nPing;
		if(nPing >= 0)
		{
			if(nPing > 9999)
				nPing = 9999;
			sprintf(sPing, "%i", nPing);
			m_List.AddItem(pServer->m_Name, pServer->m_Address, sPing, LISTITEM_NONE, false, true);
		}
		else
		{
			sprintf(sPing, "%i", nPing);
			m_List.AddItem(GetTableString(524), pServer->m_Address, "9999", LISTITEM_NONE, false, true);
		}
	}

	if(pOld)
	{
		for(int nItem=m_List.Find(1, sOld); nItem > 0; nItem--)
			m_List.Down();
	}
}


void JoinTcpMenu::RemoveServer()
{
	if(!m_pServers->m_nServers)
	{
		m_pMenuMgr->ShowMessage(GetTableString(521));
		return;
	}

	ServerEntry *pServer = m_pServers->Get(m_List.GetSelected());
	if(pServer)
	{
		ServerEntry *pAddress = m_pAddresses->Find(pServer->m_Address);
		if(!pAddress)
		{
			m_pMenuMgr->ShowMessage(GetTableString(522));
			return;
		}
		if(m_pAddresses->Remove(pAddress->m_Address))
		{
			UpdateQuery();
			return;
		}
	}
	m_pMenuMgr->ShowMessage(GetTableString(523));
}


void JoinTcpMenu::Join()
{
	m_bQuery = false;

	if(!m_bService)
	{
		m_pMenuMgr->ShowMessage(GetTableString(525));
		return;
	}
	if(!m_pServers->m_nServers)
	{
		m_pMenuMgr->ShowMessage(GetTableString(526));
		return;
	}

	memset(&g_NetClient.m_Host, 0, sizeof(g_NetClient.m_Host));
	memset(&g_NetClient.m_Game, 0, sizeof(g_NetClient.m_Game));
	g_NetClient.m_pJoin = 0;

	ServerEntry *pServer = m_pServers->Get(m_List.GetSelected());
	if(!pServer)
	{
		m_pMenuMgr->ShowMessage(GetTableString(527));
		return;
	}

	g_NetClient.m_pJoin = pServer->m_pSession;
	NetSession *pSession = g_NetClient.m_pJoin;
	if(!pSession)
	{
		m_pMenuMgr->ShowMessage(GetTableString(528));
		return;
	}
	pSession->m_sPassword[0] = 0;

	m_pMenuMgr->ShowDialog(MENUDIALOG_JOINING);
	m_pCursor->m_bHidden = true;
	g_pClientShell->StartLoading(0);
	g_NetClient.ReadGameSettings();

	StartGameRequest request;
	memset(&request, 0, sizeof(request));
	request.m_Type = STARTGAME_CLIENT;
	request.m_WorldName[0] = 0;
	request.m_pNetSession = pSession;
	request.m_HostInfo = g_NetClient.m_Host;
	request.m_pGameInfo = &g_NetClient.m_Game;
	request.m_GameInfoLen = sizeof(g_NetClient.m_Game);
	g_NetClient.m_Data.Read();
	request.m_pClientData = &g_NetClient.m_Data;
	request.m_ClientDataLen = sizeof(g_NetClient.m_Data);

	if(g_pClientDE->StartGame(&request) != DE_OK)
	{
		m_pCursor->m_bHidden = false;
		g_pClientShell->StopLoading(CLIENTSTATE_MENU);
		m_pMenuMgr->ShowMessage(GetTableString(529));
		m_bQuery = true;
		StartQuery();
	}
}


void JoinTcpMenu::SetScanText(char *pText)
{
	m_pScanText = pText;
}


void JoinTcpMenu::ScanText(char *pDest, int nLen)
{
	char *pText = m_pScanText;
	int nText;

	if(!*pText)
		return;

	char *pEnd = strchr(pText, ':');
	if(pEnd)
	{
		nText = pEnd - pText;
		m_pScanText += nText + 1;
	}
	else
	{
		nText = strlen(pText);
		m_pScanText += nText;
	}

	if(nText > nLen)
		nText = nLen-1;
	if(nText > 0)
	{
		strncpy(pDest, pText, nText);
		pDest[nText] = 0;
	}
}


int JoinTcpMenu::ScanInt()
{
	char sText[32];
	char *pText = m_pScanText;
	int nText;

	if(!*pText)
		return 0;

	char *pEnd = strchr(pText, ':');
	if(pEnd)
	{
		nText = pEnd - pText;
		m_pScanText += nText + 1;
	}
	else
	{
		nText = strlen(pText);
		m_pScanText += nText;
	}

	if(nText > (int)sizeof(sText))
		nText = sizeof(sText)-1;
	else if(nText <= 0)
		return 0;

	strncpy(sText, pText, nText);
	sText[nText] = 0;
	return atoi(sText);
}
