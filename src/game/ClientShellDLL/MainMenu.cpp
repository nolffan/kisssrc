// MainMenu.cpp -- the main menu: the buttons at the left of the other menus.
//
// cshell.dll 0x200210f0 to 0x200221d0. The names are ours.

#include "MainMenu.h"
#include "ClientShell.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "StringTable.h"

// The button "continue" is only there if the player can go back to a game.
#define CAN_CONTINUE()	((m_pMenuMgr->m_nOpenMode == 1 && g_pClientShell->IsInWorld() == true) || m_pMenuMgr->m_nOpenMode == 2)


MainMenu::MainMenu()
{
	m_nButton = 0;
	m_nItems = NUM_MAINMENU_ITEMS;
	m_hBracketOn = 0;
	m_hBracketOff = 0;
	m_bBracketOn = false;
	m_Keys[MAINMENU_GAME] = 'G';
	m_Keys[MAINMENU_SETUP] = 'S';
	m_Keys[MAINMENU_VIEW] = 'V';
	m_Keys[MAINMENU_CONTINUE] = 'C';
	m_Keys[MAINMENU_QUIT] = 'Q';
}


MainMenu::~MainMenu()
{
	MainMenu::Term();
}


void MainMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pParent = pParent;
	m_pCursor = m_pMenuMgr->m_pCursor;

	for(int i=0; i < NUM_MAINMENU_ITEMS; i++)
		m_Buttons[i].Init(pClientDE, pMenuMgr, pDisplay);

	m_GameMenu.Init(pClientDE, pMenuMgr, pDisplay, this);
	m_SetupMenu.Init(pClientDE, pMenuMgr, pDisplay, this);
	m_ViewMenu.Init(pClientDE, pMenuMgr, pDisplay, this);
}


void MainMenu::Load()
{
	Menu::Load();

	m_hBracketOn = g_pClientDE->CreateSurfaceFromBitmap("menu/bracket_on.pcx");
	m_hBracketOff = g_pClientDE->CreateSurfaceFromBitmap("menu/bracket_off.pcx");
	if(m_hBracketOn)
		m_pClientDE->GetSurfaceDims(m_hBracketOn, &m_nBracketWidth, &m_nBracketHeight);
	// Retail looks at the size of the wrong picture.
#ifdef KISSSRC_MODERN
	if(m_hBracketOff)
		m_pClientDE->GetSurfaceDims(m_hBracketOff, &m_nBracketWidth, &m_nBracketHeight);
#else
	if(m_hBracketOff)
		m_pClientDE->GetSurfaceDims(m_hBracketOn, &m_nBracketWidth, &m_nBracketHeight);
#endif
	m_bBracketOn = false;

	m_Buttons[MAINMENU_GAME].LoadGlow("menu/main_g_n.pcx", "menu/main_g_mo.pcx", "menu/main_g_s.pcx", "menu/main_g_glow.pcx");
	m_Buttons[MAINMENU_GAME].SetLeft(54);
	m_Buttons[MAINMENU_GAME].SetTop(120);
	m_Buttons[MAINMENU_GAME].SetToolTip(GetTableString(229));
	m_Buttons[MAINMENU_GAME].SetHighlightSound("sounds/menu/mouseover2.wav");
	m_Buttons[MAINMENU_GAME].SetHitRect(54, 120, 90, 48);
	m_Buttons[MAINMENU_GAME].m_bUseHitRect = true;
	m_Buttons[MAINMENU_GAME].SetGlowPos(54, 120);

	m_Buttons[MAINMENU_SETUP].LoadGlow("menu/main_s_n.pcx", "menu/main_s_mo.pcx", "menu/main_s_s.pcx", "menu/main_s_glow.pcx");
	m_Buttons[MAINMENU_SETUP].SetLeft(54);
	m_Buttons[MAINMENU_SETUP].SetTop(184);
	m_Buttons[MAINMENU_SETUP].SetToolTip(GetTableString(230));
	m_Buttons[MAINMENU_SETUP].SetHighlightSound("sounds/menu/mouseover2.wav");
	m_Buttons[MAINMENU_SETUP].SetHitRect(54, 184, 90, 48);
	m_Buttons[MAINMENU_SETUP].m_bUseHitRect = true;
	m_Buttons[MAINMENU_SETUP].SetGlowPos(54, 184);

	m_Buttons[MAINMENU_VIEW].LoadGlow("menu/main_v_n.pcx", "menu/main_v_mo.pcx", "menu/main_v_s.pcx", "menu/main_v_glow.pcx");
	m_Buttons[MAINMENU_VIEW].SetLeft(54);
	m_Buttons[MAINMENU_VIEW].SetTop(248);
	m_Buttons[MAINMENU_VIEW].SetToolTip(GetTableString(231));
	m_Buttons[MAINMENU_VIEW].SetHighlightSound("sounds/menu/mouseover2.wav");
	m_Buttons[MAINMENU_VIEW].SetHitRect(54, 248, 90, 48);
	m_Buttons[MAINMENU_VIEW].m_bUseHitRect = true;
	m_Buttons[MAINMENU_VIEW].SetGlowPos(54, 248);

	m_Buttons[MAINMENU_CONTINUE].LoadGlow("menu/main_c_n.pcx", "menu/main_c_mo.pcx", "menu/main_c_s.pcx", "menu/main_c_glow.pcx");
	m_Buttons[MAINMENU_CONTINUE].SetLeft(8);
	m_Buttons[MAINMENU_CONTINUE].SetTop(344);
	m_Buttons[MAINMENU_CONTINUE].SetToolTip(GetTableString(232));
	m_Buttons[MAINMENU_CONTINUE].SetHighlightSound("sounds/menu/mouseover2.wav");
	m_Buttons[MAINMENU_CONTINUE].SetHitRect(8, 344, 136, 48);
	m_Buttons[MAINMENU_CONTINUE].m_bUseHitRect = true;
	m_Buttons[MAINMENU_CONTINUE].SetGlowPos(8, 344);

	m_Buttons[MAINMENU_QUIT].LoadGlow("menu/main_q_n.pcx", "menu/main_q_mo.pcx", "menu/main_q_s.pcx", "menu/main_q_glow.pcx");
	m_Buttons[MAINMENU_QUIT].SetLeft(8);
	m_Buttons[MAINMENU_QUIT].SetTop(408);
	m_Buttons[MAINMENU_QUIT].SetToolTip(GetTableString(233));
	m_Buttons[MAINMENU_QUIT].SetHighlightSound("sounds/menu/mouseover2.wav");
	m_Buttons[MAINMENU_QUIT].SetHitRect(54, 408, 90, 48);
	m_Buttons[MAINMENU_QUIT].m_bUseHitRect = true;
	m_Buttons[MAINMENU_QUIT].SetGlowPos(8, 408);

	m_nButton = 0;
	m_GameMenu.Load();
	m_SetupMenu.Load();
	m_ViewMenu.Load();
}


void MainMenu::Term()
{
	Menu::Term();

	for(int i=0; i < NUM_MAINMENU_ITEMS; i++)
		m_Buttons[i].Term();

	if(m_hBracketOn)
	{
		g_pClientDE->DeleteSurface(m_hBracketOn);
		m_hBracketOn = 0;
	}
	if(m_hBracketOff)
	{
		g_pClientDE->DeleteSurface(m_hBracketOff);
		m_hBracketOff = 0;
	}

	m_GameMenu.Term();
	m_SetupMenu.Term();
	m_ViewMenu.Term();
}


void MainMenu::DrawBracket(HSURFACE hDest)
{
	DRect rect;
	int nWidth, nHeight;
	float fScaleX = m_pDisplay->GetScaleX();
	int x = (int)(fScaleX * 144.0f);
	float fScaleY = m_pDisplay->GetScaleY();
	int y = (int)(fScaleY * 120.0f);
	m_pMenuMgr->ScalePos(m_nBracketWidth, m_nBracketHeight, &nWidth, &nHeight);

	rect.top = y;
	rect.left = x;
	rect.bottom = y + nHeight;
	rect.right = x + nWidth;

	if(m_bBracketOn == true)
		g_pClientDE->ScaleSurfaceToSurface(hDest, m_hBracketOn, &rect, 0);
	else
		g_pClientDE->ScaleSurfaceToSurface(hDest, m_hBracketOff, &rect, 0);
}


void MainMenu::Draw(HSURFACE hDest)
{
	int i;

	if(!m_bActive)
		return;

	for(i=0; i < m_nItems; i++)
	{
		if(!m_Buttons[i].m_bCurrent)
		{
			if(i == MAINMENU_CONTINUE)
			{
				if(CAN_CONTINUE())
					m_Buttons[MAINMENU_CONTINUE].DrawGlow(hDest, 0.0f);
			}
			else
				m_Buttons[i].DrawGlow(hDest, 0.0f);
		}
	}

	DrawBracket(hDest);

	for(i=0; i < m_nItems; i++)
	{
		if(m_Buttons[i].m_bCurrent == true)
		{
			if(i == MAINMENU_CONTINUE)
			{
				if(CAN_CONTINUE())
					m_Buttons[MAINMENU_CONTINUE].DrawGlow(hDest, 0.0f);
			}
			else
				m_Buttons[i].DrawGlow(hDest, 0.0f);
		}
	}
}


void MainMenu::Update()
{
	if(!m_bActive)
		return;

	int nOld = m_nButton;
	int nCurrent = -1;
	bool bFound = false;

	for(int i=0; i < m_nItems; i++)
	{
		m_Buttons[i].SetHighlight(false, false);
		if(m_Buttons[i].m_bCurrent == true)
			nCurrent = i;

		if(i != MAINMENU_CONTINUE || CAN_CONTINUE())
		{
			m_Buttons[i].OnMouseMove((int)m_pCursor->m_fX, (int)m_pCursor->m_fY);
			if(m_Buttons[i].m_bHighlight == true)
			{
				m_Buttons[m_nButton].SetHighlight(false, false);
				m_nButton = i;
				bFound = true;
			}
		}
	}

	if(!bFound && nCurrent != -1)
		m_nButton = nCurrent;
	if(m_Buttons[m_nButton].m_bCurrent != true)
		m_Buttons[m_nButton].SetHighlight(true, nOld != m_nButton);
}


bool MainMenu::IsMouseOverItem()
{
	if(m_bActive)
	{
		int x = (int)m_pCursor->m_fX;
		int y = (int)m_pCursor->m_fY;

		for(int i=0; i < m_nItems; i++)
		{
			if(m_Buttons[i].IsInside(x, y) == true)
				return true;
		}
	}
	return false;
}


bool MainMenu::OnKey(int nKey, bool bFirst)
{
	if(!m_bActive)
		return true;

	// While another menu is open, only the mouse buttons are for this menu.
	if(bFirst && nKey != VK_LBUTTON && nKey != VK_RBUTTON && nKey != VK_MBUTTON)
		return true;

	if(nKey == 'C' && g_pClientShell->IsInWorld() != true)
		return true;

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

	if(nKey == VK_ESCAPE)
	{
		if(m_pMenuMgr->Close(false) == true)
			return false;
	}
	else if(nKey == VK_UP)
	{
		m_Buttons[m_nButton].SetHighlight(false, false);
		m_nButton--;
		if(m_nButton == MAINMENU_CONTINUE && !CAN_CONTINUE())
			m_nButton--;
		if(m_nButton < 0)
			m_nButton = MAINMENU_QUIT;
		m_Buttons[m_nButton].SetHighlight(true, true);
		return true;
	}
	else if(nKey == VK_DOWN)
	{
		m_Buttons[m_nButton].SetHighlight(false, false);
		m_nButton++;
		if(m_nButton == MAINMENU_CONTINUE && !CAN_CONTINUE())
			m_nButton++;
		if(m_nButton >= NUM_MAINMENU_ITEMS)
			m_nButton = 0;
		m_Buttons[m_nButton].SetHighlight(true, true);
		return true;
	}
	else if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()))
	{
Select:
		m_Buttons[m_nButton].OnClick(true);
		if(m_nButton == MAINMENU_QUIT)
		{
			m_pMenuMgr->ShowDialog(MENUDIALOG_QUIT);
			return true;
		}
		else if(m_nButton == MAINMENU_CONTINUE)
		{
			switch(m_pMenuMgr->m_nOpenMode)
			{
				case 1:
					if(g_pClientShell->IsInWorld() == true)
					{
						if(m_pMenuMgr->Close(false) == true)
							return false;
					}
					break;
				case 2:
					m_pMenuMgr->ChangeType(MENUTYPE_INTERMISSION);
					return true;
			}
		}
		else
		{
			if(m_pMenuMgr->m_pCurrent != this && m_pMenuMgr->m_pCurrent)
				m_pMenuMgr->m_pCurrent->Apply();
			Unknown20();
			m_Buttons[m_nButton].SetCurrent(true);
			m_bBracketOn = true;
			if(m_nButton == MAINMENU_GAME)
				m_pMenuMgr->SetMenu(&m_GameMenu);
			else if(m_nButton == MAINMENU_SETUP)
				m_pMenuMgr->SetMenu(&m_SetupMenu);
			else if(m_nButton == MAINMENU_VIEW)
				m_pMenuMgr->SetMenu(&m_ViewMenu);
			m_pMenuMgr->m_pCurrent->Start();
		}
	}
	return true;
}


void MainMenu::Start()
{
	if(!m_bActive)
		return;

	m_nButton = 0;
	for(int i=0; i < NUM_MAINMENU_ITEMS; i++)
		m_Buttons[i].Reset();
}


void MainMenu::Unknown20()
{
	if(!m_bActive)
		return;

	for(int i=0; i < m_nItems; i++)
		m_Buttons[i].SetCurrent(false);
}


void MainMenu::Apply()
{
}


void MainMenu::OpenDisplayMenu()
{
	m_Buttons[m_nButton].SetHighlight(false, false);
	m_nButton = MAINMENU_SETUP;
	m_Buttons[m_nButton].SetHighlight(true, false);
	Unknown20();
	m_Buttons[m_nButton].SetCurrent(true);
	m_bBracketOn = true;
	m_SetupMenu.OpenDisplay();
}


void MainMenu::OpenSaveMenu()
{
	m_Buttons[m_nButton].SetHighlight(false, false);
	m_nButton = MAINMENU_GAME;
	m_Buttons[m_nButton].SetHighlight(true, false);
	Unknown20();
	m_Buttons[m_nButton].SetCurrent(true);
	m_bBracketOn = true;
	m_GameMenu.OpenSave();
}


void MainMenu::OpenLoadMenu()
{
	m_Buttons[m_nButton].SetHighlight(false, false);
	m_nButton = MAINMENU_GAME;
	m_Buttons[m_nButton].SetHighlight(true, false);
	Unknown20();
	m_Buttons[m_nButton].SetCurrent(true);
	m_bBracketOn = true;
	m_GameMenu.OpenLoad();
}


void MainMenu::OpenGameMenu()
{
	m_Buttons[m_nButton].SetHighlight(false, false);
	m_nButton = MAINMENU_GAME;
	m_Buttons[m_nButton].SetHighlight(true, false);
	Unknown20();
	m_Buttons[m_nButton].SetCurrent(true);
	m_bBracketOn = true;
	m_pMenuMgr->SetMenu(&m_GameMenu);
}


void MainMenu::OpenViewMenu()
{
	m_Buttons[m_nButton].SetHighlight(false, false);
	m_nButton = MAINMENU_VIEW;
	m_Buttons[m_nButton].SetHighlight(true, false);
	Unknown20();
	m_Buttons[m_nButton].SetCurrent(true);
	m_bBracketOn = true;
	m_ViewMenu.OpenCredits();
}
