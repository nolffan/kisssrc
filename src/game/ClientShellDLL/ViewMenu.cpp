// ViewMenu.cpp -- the menu to look at things: only the credits.
//
// cshell.dll 0x200342a0 to 0x200348c0. The names are ours.

#include "ViewMenu.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "StringTable.h"


ViewMenu::ViewMenu()
{
	m_nButton = 0;
	m_nItems = NUM_VIEWMENU_ITEMS;
	m_Keys[VIEWMENU_CREDITS] = 'R';
}


ViewMenu::~ViewMenu()
{
	ViewMenu::Term();
}


void ViewMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pParent = pParent;
	m_pCursor = m_pMenuMgr->m_pCursor;

	for(int i=0; i < NUM_VIEWMENU_ITEMS; i++)
		m_Items[i].Init(pClientDE, pMenuMgr, pDisplay);

	m_CreditsMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
}


void ViewMenu::Load()
{
	Menu::Load();

	m_Items[VIEWMENU_CREDITS].Load("menu/view_cr_n.pcx", "menu/view_cr_mo.pcx", 0);
	m_Items[VIEWMENU_CREDITS].SetLeft(323);
	m_Items[VIEWMENU_CREDITS].SetTop(221);
	m_Items[VIEWMENU_CREDITS].SetToolTip(GetTableString(328));

	m_Items[VIEWMENU_BACK].Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_Items[VIEWMENU_BACK].SetLeft(543);
	m_Items[VIEWMENU_BACK].SetTop(431);
	m_Items[VIEWMENU_BACK].SetToolTip(GetTableString(38));

	// The buttons are in the middle of the window. "Back" is not.
	m_nButton = 0;
	for(int i=0; i < m_nItems-1; i++)
		m_Items[i].m_nX = (452 - m_Items[i].m_nWidth) / 2 + 188;
}


void ViewMenu::Term()
{
	Menu::Term();

	for(int i=0; i < NUM_VIEWMENU_ITEMS; i++)
		m_Items[i].Term();
}


void ViewMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < NUM_VIEWMENU_ITEMS; i++)
		m_Items[i].Draw(hDest);
}


void ViewMenu::Update()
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


bool ViewMenu::IsMouseOverItem()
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


bool ViewMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive)
	{
		if(nKey == VK_ESCAPE || nKey == VK_RBUTTON)
			m_pMenuMgr->SetMenu(m_pParent);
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
				m_nButton = NUM_VIEWMENU_ITEMS-1;
			m_Items[m_nButton].SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_DOWN)
		{
			m_Items[m_nButton].SetHighlight(false, false);
			m_nButton++;
			if(m_nButton >= NUM_VIEWMENU_ITEMS)
				m_nButton = 0;
			m_Items[m_nButton].SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()))
		{
Select:
			m_Items[m_nButton].OnClick(true);
			if(m_nButton == VIEWMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				return true;
			}
			else if(m_nButton == VIEWMENU_CREDITS)
			{
				m_CreditsMenu.Load();
				m_pMenuMgr->SetMenu(&m_CreditsMenu);
			}
			m_pMenuMgr->m_pCurrent->Start();
		}
	}
	return true;
}


void ViewMenu::Start()
{
	m_nButton = 0;
	for(int i=0; i < NUM_VIEWMENU_ITEMS; i++)
		m_Items[i].Reset();
}


void ViewMenu::OpenCredits()
{
	m_CreditsMenu.Load();
	m_pMenuMgr->SetMenu(&m_CreditsMenu);
}
