// GameMenu.cpp -- the menu to start, load and save a game.
//
// cshell.dll 0x20011c30 to 0x200129d0. The names are ours.

#include <direct.h>
#include <io.h>
#include <stdio.h>
#include "GameMenu.h"
#include "ClientShell.h"
#include "ClientUtil.h"
#include "MenuCursor.h"
#include "MenuDialog.h"
#include "MenuMgr.h"
#include "Settings.h"
#include "StringTable.h"
#include "WorldNames.h"


GameMenu::GameMenu()
{
	m_nButton = 0;
	m_nItems = NUM_GAMEMENU_ITEMS;
	m_Keys[GAMEMENU_NEW] = 'N';
	m_Keys[GAMEMENU_LOAD] = 'L';
	m_Keys[GAMEMENU_SAVE] = 'S';
	m_Keys[GAMEMENU_MULTIPLAYER] = 'M';
	m_Keys[GAMEMENU_TRAINING] = 'R';
	m_Keys[GAMEMENU_USERMAPS] = 'U';
}


GameMenu::~GameMenu()
{
	GameMenu::Term();
}


void GameMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pParent = pParent;
	m_pCursor = m_pMenuMgr->m_pCursor;

	for(int i=0; i < NUM_GAMEMENU_ITEMS; i++)
		m_Items[i].Init(pClientDE, pMenuMgr, pDisplay);

	m_NewGameMenu.Init(pClientDE, pMenuMgr, pDisplay, this);
	m_UserMapsMenu.Init(pClientDE, pMenuMgr, pDisplay, this);
	m_MultiplayerMenu.Init(pClientDE, pMenuMgr, pDisplay, this);
	m_SaveMenu.Init(pClientDE, pMenuMgr, pDisplay, this);
	m_LoadMenu.Init(pClientDE, pMenuMgr, pDisplay, this);
}


void GameMenu::Load()
{
	Menu::Load();

	m_Items[GAMEMENU_NEW].Load("menu/game_ng_n.pcx", "menu/game_ng_mo.pcx", 0);
	m_Items[GAMEMENU_NEW].SetLeft(323);
	m_Items[GAMEMENU_NEW].SetTop(181);
	m_Items[GAMEMENU_NEW].SetToolTip(GetTableString(82));

	m_Items[GAMEMENU_LOAD].Load("menu/game_lg_n.pcx", "menu/game_lg_mo.pcx", 0);
	m_Items[GAMEMENU_LOAD].SetLeft(323);
	m_Items[GAMEMENU_LOAD].SetTop(221);
	m_Items[GAMEMENU_LOAD].SetToolTip(GetTableString(83));

	m_Items[GAMEMENU_SAVE].Load("menu/game_sg_n.pcx", "menu/game_sg_mo.pcx", 0);
	m_Items[GAMEMENU_SAVE].SetLeft(323);
	m_Items[GAMEMENU_SAVE].SetTop(261);
	m_Items[GAMEMENU_SAVE].SetToolTip(GetTableString(84));

	m_Items[GAMEMENU_MULTIPLAYER].Load("menu/game_mu_n.pcx", "menu/game_mu_mo.pcx", 0);
	m_Items[GAMEMENU_MULTIPLAYER].SetLeft(323);
	m_Items[GAMEMENU_MULTIPLAYER].SetTop(301);
	m_Items[GAMEMENU_MULTIPLAYER].SetToolTip(GetTableString(85));

	m_Items[GAMEMENU_TRAINING].Load("menu/game_tu_n.pcx", "menu/game_tu_mo.pcx", 0);
	m_Items[GAMEMENU_TRAINING].SetLeft(323);
	m_Items[GAMEMENU_TRAINING].SetTop(341);
	m_Items[GAMEMENU_TRAINING].SetToolTip(GetTableString(86));

	m_Items[GAMEMENU_USERMAPS].Load("menu/game_um_n.pcx", "menu/game_um_mo.pcx", 0);
	m_Items[GAMEMENU_USERMAPS].SetLeft(323);
	m_Items[GAMEMENU_USERMAPS].SetTop(381);
	m_Items[GAMEMENU_USERMAPS].SetToolTip(GetTableString(87));

	m_Items[GAMEMENU_BACK].Load("menu/back_n.pcx", "menu/back_mo.pcx", "menu/back_s.pcx");
	m_Items[GAMEMENU_BACK].SetLeft(543);
	m_Items[GAMEMENU_BACK].SetTop(431);
	m_Items[GAMEMENU_BACK].SetToolTip(GetTableString(38));

	// The buttons are in the middle of the window. "Back" is not.
	for(int i=0; i < m_nItems-1; i++)
		m_Items[i].m_nX = (452 - m_Items[i].m_nWidth) / 2 + 188;

	m_nButton = 0;
	m_bStartTraining = 0;
	m_nFrames = 0;
}


void GameMenu::Term()
{
	Menu::Term();

	for(int i=0; i < NUM_GAMEMENU_ITEMS; i++)
		m_Items[i].Term();

	m_NewGameMenu.Term();
	m_UserMapsMenu.Term();
	m_MultiplayerMenu.Term();
	m_LoadMenu.Term();
	m_SaveMenu.Term();
}


void GameMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	if(m_bStartTraining == true && m_nFrames > m_pDisplay->m_nBuffers)
	{
		m_bStartTraining = false;
		StartTraining();
	}

	for(int i=0; i < NUM_GAMEMENU_ITEMS; i++)
		m_Items[i].Draw(hDest);
	m_nFrames++;
}


void GameMenu::Update()
{
	if(!m_bActive)
		return;

	int nOld = m_nButton;

	for(int i=0; i < m_nItems; i++)
	{
		if(m_Items[i].m_bCurrent != true)
		{
			m_Items[i].OnMouseMove((int)m_pCursor->m_fX, (int)m_pCursor->m_fY);
			if(m_Items[i].m_bHighlight == true)
			{
				m_Items[m_nButton].SetHighlight(false, false);
				m_nButton = i;
			}
		}
	}

	m_Items[m_nButton].SetHighlight(true, nOld != m_nButton);
}


bool GameMenu::IsMouseOverItem()
{
	if(m_bActive)
	{
		int x = (int)m_pCursor->m_fX;
		int y = (int)m_pCursor->m_fY;

		for(int i=0; i < m_nItems; i++)
		{
			if(m_Items[i].IsInside(x, y) == true)
				return true;
		}
	}
	return false;
}


void GameMenu::OpenUserMaps()
{
	char sFolder[256];
	char *pFolder = g_pSettings->m_Group0ccc[0].GetText();

	if(!pFolder)
		pFolder = "worlds\\";

	if(pFolder[strlen(pFolder)-1] != '\\' && pFolder[strlen(pFolder)-1] != '/')
		sprintf(sFolder, "%s\\", pFolder);
	else
		sprintf(sFolder, "%s", pFolder);

	m_UserMapsMenu.SetFolder(sFolder);
	m_pMenuMgr->SetMenu(&m_UserMapsMenu);
}


bool GameMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive)
	{
		if(nKey >= 0)
		{
			for(int i=0; i < m_nItems; i++)
			{
				if(nKey == m_Keys[i])
				{
					m_nButton = i;
					goto Select;
				}
			}
		}

		if(nKey == VK_ESCAPE || nKey == VK_RBUTTON)
			m_pMenuMgr->SetMenu(m_pParent);
		if(nKey == VK_UP)
		{
			m_Items[m_nButton].SetHighlight(false, false);
			m_nButton--;
			if(m_nButton < 0)
				m_nButton = NUM_GAMEMENU_ITEMS-1;
			m_Items[m_nButton].SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_DOWN)
		{
			m_Items[m_nButton].SetHighlight(false, false);
			m_nButton++;
			if(m_nButton >= NUM_GAMEMENU_ITEMS)
				m_nButton = 0;
			m_Items[m_nButton].SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()))
		{
Select:
			m_Items[m_nButton].OnClick(true);
			if(m_nButton == GAMEMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				return true;
			}
			else if(m_nButton == GAMEMENU_NEW)
			{
				m_NewGameMenu.Load();
				m_pMenuMgr->SetMenu(&m_NewGameMenu);
			}
			else if(m_nButton == GAMEMENU_LOAD)
			{
				m_LoadMenu.Load();
				m_pMenuMgr->SetMenu(&m_LoadMenu);
			}
			else if(m_nButton == GAMEMENU_SAVE)
			{
				if(!g_pClientShell->IsInWorld())
					m_pMenuMgr->ShowMessage(GetTableString(510));
				else if(IsBossWorld(g_pClientShell->m_WorldName) == true)
					m_pMenuMgr->ShowMessage(GetTableString(591));
				else if(IsEntryWorld(g_pClientShell->m_WorldName) == true)
					m_pMenuMgr->ShowMessage(GetTableString(593));
				else if(g_pClientShell->m_nPlayerState != 1)
					m_pMenuMgr->ShowMessage(GetTableString(619));
				else
				{
					m_SaveMenu.Load();
					m_pMenuMgr->SetMenu(&m_SaveMenu);
				}
			}
			else if(m_nButton == GAMEMENU_TRAINING)
			{
				LoadTraining();
			}
			else if(m_nButton == GAMEMENU_USERMAPS)
			{
				OpenUserMaps();
			}
			else if(m_nButton == GAMEMENU_MULTIPLAYER)
			{
				m_MultiplayerMenu.Load();
				m_pMenuMgr->SetMenu(&m_MultiplayerMenu);
			}
			m_pMenuMgr->m_pCurrent->Start();
		}
	}
	return true;
}


void GameMenu::Start()
{
	if(!m_bActive)
		return;

	m_nButton = 0;
	for(int i=0; i < NUM_GAMEMENU_ITEMS; i++)
		m_Items[i].Reset();
}


bool GameMenu::NewGame()
{
	char sFolder[_MAX_PATH];
	char sDrive[_MAX_DRIVE];
	char sDir[_MAX_DIR];
	bool bExists = true;

	if(GetGameFolder(sFolder, _MAX_PATH) != 0)
	{
		m_pMenuMgr->ShowMessage(GetTableString(505));
		return false;
	}

	_splitpath(sFolder, sDrive, sDir, NULL, NULL);
	sprintf(sFolder, "%s%ssave", sDrive, sDir);
	if(_access(sFolder, 0) == -1)
	{
		if(_mkdir(sFolder) == -1)
		{
			m_pMenuMgr->ShowMessage(GetTableString(511));
			return false;
		}
		bExists = false;
	}

	sprintf(sFolder, "%s%ssave\\%s", sDrive, sDir, g_pSettings->m_Group0444[1].m_Text);
	if(_access(sFolder, 0) == -1)
	{
		if(_mkdir(sFolder) == -1)
		{
			m_pMenuMgr->ShowMessage(GetTableString(512));
			return false;
		}
	}
	else if(bExists == true)
	{
		sprintf(sFolder, "%s%ssave\\%s\\%s", sDrive, sDir, g_pSettings->m_Group0444[1].m_Text, "AutoSave.nmc");
		if(_access(sFolder, 0) != -1)
		{
			m_pMenuMgr->ShowDialog(MENUDIALOG_NEWGAME);
			return bExists;
		}
	}

	return StartNewGame();
}


bool GameMenu::StartNewGame()
{
	if(!g_pClientShell->StartGame("worlds\\realm1\\r1m1a_roadhouse", NULL, 2, NULL, NULL, 1))
	{
		m_pMenuMgr->ShowMessage(GetTableString(513));
		return false;
	}
	return true;
}


void GameMenu::LoadTraining()
{
	m_pMenuMgr->ShowDialog(MENUDIALOG_LOADING);
	m_pCursor->SetPicture(1);
	m_nFrames = 0;
	m_bStartTraining = true;
}


void GameMenu::OnDialog(int nDialog, int nAnswer)
{
	switch(nDialog)
	{
		case MENUDIALOG_NEWGAME:
			if(nAnswer == ANSWER_YES)
				StartNewGame();
			break;
	}
}


void GameMenu::OpenSave()
{
	m_SaveMenu.Load();
	m_pMenuMgr->SetMenu(&m_SaveMenu);
}


void GameMenu::OpenLoad()
{
	m_LoadMenu.Load();
	m_pMenuMgr->SetMenu(&m_LoadMenu);
}


void GameMenu::StartTraining()
{
	if(!g_pClientShell->StartGame("worlds\\realm0\\tutorial", NULL, 1, NULL, NULL, 1))
		m_pMenuMgr->ShowMessage(GetTableString(513));
}
