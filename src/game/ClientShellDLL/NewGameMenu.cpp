// NewGameMenu.cpp -- the menu to start a new game: the difficulty.
//
// cshell.dll 0x2000fd50 to 0x200106d0. The names are ours.

#include <windows.h>
#include "NewGameMenu.h"
#include "LevelStats.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "Settings.h"
#include "StringTable.h"


NewGameMenu::NewGameMenu()
{
	m_nButton = 0;
	m_nItems = NUM_NEWGAMEMENU_ITEMS;
	m_Keys[NEWGAMEMENU_LULLABY] = 'L';
	m_Keys[NEWGAMEMENU_DAYDREAM] = 'D';
	m_Keys[NEWGAMEMENU_SLEEP] = 'S';
	m_Keys[NEWGAMEMENU_COLD] = 'C';
	m_Keys[NEWGAMEMENU_NIGHTMARE] = 'N';
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
}


NewGameMenu::~NewGameMenu()
{
	NewGameMenu::Term();
}


void NewGameMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
	m_CharacterMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
}


void NewGameMenu::Load()
{
	int i;

	Term();
	Menu::Load();

	m_pItems[NEWGAMEMENU_LULLABY] = new MenuControl;
	m_pItems[NEWGAMEMENU_DAYDREAM] = new MenuControl;
	m_pItems[NEWGAMEMENU_SLEEP] = new MenuControl;
	m_pItems[NEWGAMEMENU_COLD] = new MenuControl;
	m_pItems[NEWGAMEMENU_NIGHTMARE] = new MenuControl;
	m_pItems[NEWGAMEMENU_BACK] = new MenuControl;

	for(i=0; i < NUM_NEWGAMEMENU_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	m_pItems[NEWGAMEMENU_LULLABY]->Load("menu/ng_lul_n.pcx", "menu/ng_lul_mo.pcx", 0);
	m_pItems[NEWGAMEMENU_LULLABY]->SetLeft(323);
	m_pItems[NEWGAMEMENU_LULLABY]->SetTop(181);
	m_pItems[NEWGAMEMENU_LULLABY]->SetToolTip(GetTableString(77));

	m_pItems[NEWGAMEMENU_DAYDREAM]->Load("menu/ng_day_n.pcx", "menu/ng_day_mo.pcx", 0);
	m_pItems[NEWGAMEMENU_DAYDREAM]->SetLeft(323);
	m_pItems[NEWGAMEMENU_DAYDREAM]->SetTop(221);
	m_pItems[NEWGAMEMENU_DAYDREAM]->SetToolTip(GetTableString(78));

	m_pItems[NEWGAMEMENU_SLEEP]->Load("menu/ng_slp_n.pcx", "menu/ng_slp_mo.pcx", 0);
	m_pItems[NEWGAMEMENU_SLEEP]->SetLeft(323);
	m_pItems[NEWGAMEMENU_SLEEP]->SetTop(261);
	m_pItems[NEWGAMEMENU_SLEEP]->SetToolTip(GetTableString(79));

	m_pItems[NEWGAMEMENU_COLD]->Load("menu/ng_col_n.pcx", "menu/ng_col_mo.pcx", 0);
	m_pItems[NEWGAMEMENU_COLD]->SetLeft(323);
	m_pItems[NEWGAMEMENU_COLD]->SetTop(301);
	m_pItems[NEWGAMEMENU_COLD]->SetToolTip(GetTableString(80));

	m_pItems[NEWGAMEMENU_NIGHTMARE]->Load("menu/ng_nmr_n.pcx", "menu/ng_nmr_mo.pcx", 0);
	m_pItems[NEWGAMEMENU_NIGHTMARE]->SetLeft(323);
	m_pItems[NEWGAMEMENU_NIGHTMARE]->SetTop(341);
	m_pItems[NEWGAMEMENU_NIGHTMARE]->SetToolTip(GetTableString(81));

	m_pItems[NEWGAMEMENU_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", "menu/back_s.pcx");
	m_pItems[NEWGAMEMENU_BACK]->SetLeft(543);
	m_pItems[NEWGAMEMENU_BACK]->SetTop(431);
	m_pItems[NEWGAMEMENU_BACK]->SetToolTip(GetTableString(38));

	// The buttons are in the middle of the window. "Back" is not.
	for(i=0; i < m_nItems-1; i++)
		m_pItems[i]->SetLeft((452 - m_pItems[i]->m_nWidth) / 2 + 188);
	m_nButton = 0;
}


void NewGameMenu::Term()
{
	Menu::Term();

	for(int i=0; i < NUM_NEWGAMEMENU_ITEMS; i++)
	{
		if(m_pItems[i])
		{
			delete m_pItems[i];
			m_pItems[i] = 0;
		}
	}
	m_CharacterMenu.Term();
}


void NewGameMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < NUM_NEWGAMEMENU_ITEMS; i++)
		m_pItems[i]->Draw(hDest);
}


void NewGameMenu::Update()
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


bool NewGameMenu::IsMouseOverItem()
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


bool NewGameMenu::OnKey(int nKey, bool bFirst)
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
		{
			Term();
			m_pMenuMgr->SetMenu(m_pParent);
		}
		if(nKey == VK_UP)
		{
			m_pItems[m_nButton]->SetHighlight(false, false);
			m_nButton--;
			if(m_nButton < 0)
				m_nButton = NUM_NEWGAMEMENU_ITEMS-1;
			m_pItems[m_nButton]->SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_DOWN)
		{
			m_pItems[m_nButton]->SetHighlight(false, false);
			m_nButton++;
			if(m_nButton >= NUM_NEWGAMEMENU_ITEMS)
				m_nButton = 0;
			m_pItems[m_nButton]->SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()))
		{
Select:
			m_pItems[m_nButton]->OnClick(true);
			if(m_nButton == NEWGAMEMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				return true;
			}
			else if(m_nButton == NEWGAMEMENU_LULLABY)
			{
				g_LevelStats.m_nRealm = 0;
				SetLullaby();
				m_CharacterMenu.Load();
				m_pMenuMgr->SetMenu(&m_CharacterMenu);
			}
			else if(m_nButton == NEWGAMEMENU_DAYDREAM)
			{
				g_LevelStats.m_nRealm = 0;
				SetDaydream();
				m_CharacterMenu.Load();
				m_pMenuMgr->SetMenu(&m_CharacterMenu);
			}
			else if(m_nButton == NEWGAMEMENU_SLEEP)
			{
				g_LevelStats.m_nRealm = 0;
				SetSleep();
				m_CharacterMenu.Load();
				m_pMenuMgr->SetMenu(&m_CharacterMenu);
			}
			else if(m_nButton == NEWGAMEMENU_COLD)
			{
				g_LevelStats.m_nRealm = 0;
				SetCold();
				m_CharacterMenu.Load();
				m_pMenuMgr->SetMenu(&m_CharacterMenu);
			}
			else if(m_nButton == NEWGAMEMENU_NIGHTMARE)
			{
				g_LevelStats.m_nRealm = 0;
				SetNightmare();
				m_CharacterMenu.Load();
				m_pMenuMgr->SetMenu(&m_CharacterMenu);
			}
			m_pMenuMgr->m_pCurrent->Start();
		}
	}
	return true;
}


void NewGameMenu::Start()
{
	if(m_bActive)
	{
		m_nButton = 0;
		for(int i=0; i < NUM_NEWGAMEMENU_ITEMS; i++)
			m_pItems[i]->Reset();
	}
}


bool NewGameMenu::SetLullaby()
{
	g_pSettings->SetFloat(SETTINGS_GAME, 15, 0.0f);
	return true;
}


bool NewGameMenu::SetDaydream()
{
	g_pSettings->SetFloat(SETTINGS_GAME, 15, 1.0f);
	return true;
}


bool NewGameMenu::SetSleep()
{
	g_pSettings->SetFloat(SETTINGS_GAME, 15, 2.0f);
	return true;
}


bool NewGameMenu::SetCold()
{
	g_pSettings->SetFloat(SETTINGS_GAME, 15, 3.0f);
	return true;
}


bool NewGameMenu::SetNightmare()
{
	g_pSettings->SetFloat(SETTINGS_GAME, 15, 4.0f);
	return true;
}
