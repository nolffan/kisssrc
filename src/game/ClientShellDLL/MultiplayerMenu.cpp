// MultiplayerMenu.cpp -- the menu for network games.
//
// cshell.dll 0x2000d680 to 0x2000de10. The names are ours.

#include "MultiplayerMenu.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "StringTable.h"


MultiplayerMenu::MultiplayerMenu()
{
	m_nButton = 0;
	m_nItems = NUM_MULTIMENU_ITEMS;
	m_Keys[MULTIMENU_HOST] = 'H';
	m_Keys[MULTIMENU_JOIN] = 'J';
	m_Keys[MULTIMENU_PLAYER] = 'P';
}


MultiplayerMenu::~MultiplayerMenu()
{
	MultiplayerMenu::Term();
}


void MultiplayerMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pParent = pParent;
	m_pCursor = m_pMenuMgr->m_pCursor;

	for(int i=0; i < NUM_MULTIMENU_ITEMS; i++)
		m_Items[i].Init(pClientDE, pMenuMgr, pDisplay);

	m_HostMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
	m_JoinMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
	m_PlayerMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
}


void MultiplayerMenu::Load()
{
	Menu::Load();

	m_Items[MULTIMENU_HOST].Load("menu/multi_hg_n.pcx", "menu/multi_hg_mo.pcx", 0);
	m_Items[MULTIMENU_HOST].SetLeft(323);
	m_Items[MULTIMENU_HOST].SetTop(181);
	m_Items[MULTIMENU_HOST].SetToolTip(GetTableString(46));

	m_Items[MULTIMENU_JOIN].Load("menu/multi_jg_n.pcx", "menu/multi_jg_mo.pcx", 0);
	m_Items[MULTIMENU_JOIN].SetLeft(323);
	m_Items[MULTIMENU_JOIN].SetTop(221);
	m_Items[MULTIMENU_JOIN].SetToolTip(GetTableString(47));

	m_Items[MULTIMENU_PLAYER].Load("menu/multi_ps_n.pcx", "menu/multi_ps_mo.pcx", 0);
	m_Items[MULTIMENU_PLAYER].SetLeft(323);
	m_Items[MULTIMENU_PLAYER].SetTop(261);
	m_Items[MULTIMENU_PLAYER].SetToolTip(GetTableString(48));

	m_Items[MULTIMENU_BACK].Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_Items[MULTIMENU_BACK].SetLeft(543);
	m_Items[MULTIMENU_BACK].SetTop(431);
	m_Items[MULTIMENU_BACK].SetToolTip(GetTableString(38));

	// The buttons are in the middle of the window. "Back" is not.
	m_nButton = 0;
	for(int i=0; i < m_nItems-1; i++)
		m_Items[i].m_nX = (452 - m_Items[i].m_nWidth) / 2 + 188;
}


void MultiplayerMenu::Term()
{
	Menu::Term();

	for(int i=0; i < NUM_MULTIMENU_ITEMS; i++)
		m_Items[i].Term();

	m_HostMenu.Term();
	m_JoinMenu.Term();
	m_PlayerMenu.Term();
}


void MultiplayerMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < NUM_MULTIMENU_ITEMS; i++)
		m_Items[i].Draw(hDest);
}


void MultiplayerMenu::Update()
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


bool MultiplayerMenu::IsMouseOverItem()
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


bool MultiplayerMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive)
	{
		if(nKey == VK_ESCAPE || nKey == VK_RBUTTON)
		{
			m_pMenuMgr->SetMenu(m_pParent);
			Term();
		}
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

		if(nKey == VK_UP)
		{
			m_Items[m_nButton].SetHighlight(false, false);
			m_nButton--;
			if(m_nButton < 0)
				m_nButton = NUM_MULTIMENU_ITEMS-1;
			m_Items[m_nButton].SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_DOWN)
		{
			m_Items[m_nButton].SetHighlight(false, false);
			m_nButton++;
			if(m_nButton >= NUM_MULTIMENU_ITEMS)
				m_nButton = 0;
			m_Items[m_nButton].SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()))
		{
Select:
			m_Items[m_nButton].OnClick(true);
			if(m_nButton == MULTIMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				Term();
				return true;
			}
			else if(m_nButton == MULTIMENU_HOST)
			{
				m_HostMenu.Load();
				m_pMenuMgr->SetMenu(&m_HostMenu);
			}
			else if(m_nButton == MULTIMENU_JOIN)
			{
				m_JoinMenu.Load();
				m_pMenuMgr->SetMenu(&m_JoinMenu);
			}
			else if(m_nButton == MULTIMENU_PLAYER)
			{
				m_PlayerMenu.Load();
				m_pMenuMgr->SetMenu(&m_PlayerMenu);
			}
			m_pMenuMgr->m_pCurrent->Start();
		}
	}
	return true;
}


void MultiplayerMenu::Start()
{
	if(!m_bActive)
		return;

	m_nButton = 0;
	for(int i=0; i < NUM_MULTIMENU_ITEMS; i++)
		m_Items[i].Reset();
}
