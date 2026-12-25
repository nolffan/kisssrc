// PreferencesMenu.cpp -- the menu of the preferences.
//
// cshell.dll 0x20029b20 to 0x2002a3e0. The names are ours.

#include "PreferencesMenu.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "StringTable.h"


PreferencesMenu::PreferencesMenu()
{
	m_nButton = 0;
	m_nItems = NUM_PREFMENU_ITEMS;
	m_Keys[PREFMENU_DETAIL] = 'D';
	m_Keys[PREFMENU_GAME] = 'G';
	m_Keys[PREFMENU_INTERFACE] = 'I';
	m_Keys[PREFMENU_WEAPONS] = 'W';
	m_Keys[PREFMENU_VIOLENCE] = 'V';
}


PreferencesMenu::~PreferencesMenu()
{
	PreferencesMenu::Term();
}


void PreferencesMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pParent = pParent;
	m_pCursor = m_pMenuMgr->m_pCursor;

	for(int i=0; i < NUM_PREFMENU_ITEMS; i++)
		m_Items[i].Init(pClientDE, pMenuMgr, pDisplay);

	m_DetailMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
	m_GameMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
	m_InterfaceMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
	m_WeaponMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
	m_ViolenceMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
}


void PreferencesMenu::Load()
{
	Menu::Load();

	m_Items[PREFMENU_DETAIL].Load("menu/pref_de_n.pcx", "menu/pref_de_mo.pcx", 0);
	m_Items[PREFMENU_DETAIL].SetLeft(323);
	m_Items[PREFMENU_DETAIL].SetTop(181);
	m_Items[PREFMENU_DETAIL].SetToolTip(GetTableString(258));

	m_Items[PREFMENU_GAME].Load("menu/pref_ga_n.pcx", "menu/pref_ga_mo.pcx", 0);
	m_Items[PREFMENU_GAME].SetLeft(323);
	m_Items[PREFMENU_GAME].SetTop(221);
	m_Items[PREFMENU_GAME].SetToolTip(GetTableString(259));

	m_Items[PREFMENU_INTERFACE].Load("menu/pref_in_n.pcx", "menu/pref_in_mo.pcx", 0);
	m_Items[PREFMENU_INTERFACE].SetLeft(323);
	m_Items[PREFMENU_INTERFACE].SetTop(261);
	m_Items[PREFMENU_INTERFACE].SetToolTip(GetTableString(260));

	m_Items[PREFMENU_WEAPONS].Load("menu/pref_we_n.pcx", "menu/pref_we_mo.pcx", 0);
	m_Items[PREFMENU_WEAPONS].SetLeft(323);
	m_Items[PREFMENU_WEAPONS].SetTop(301);
	m_Items[PREFMENU_WEAPONS].SetToolTip(GetTableString(261));

	m_Items[PREFMENU_VIOLENCE].Load("menu/pref_vi_n.pcx", "menu/pref_vi_mo.pcx", 0);
	m_Items[PREFMENU_VIOLENCE].SetLeft(323);
	m_Items[PREFMENU_VIOLENCE].SetTop(341);
	m_Items[PREFMENU_VIOLENCE].SetToolTip(GetTableString(262));

	m_Items[PREFMENU_BACK].Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_Items[PREFMENU_BACK].SetLeft(543);
	m_Items[PREFMENU_BACK].SetTop(431);
	m_Items[PREFMENU_BACK].SetToolTip(GetTableString(38));

	// The buttons are in the middle of the window. "Back" is not.
	m_nButton = 0;
	for(int i=0; i < m_nItems-1; i++)
		m_Items[i].m_nX = (452 - m_Items[i].m_nWidth) / 2 + 188;
}


void PreferencesMenu::Term()
{
	Menu::Term();

	for(int i=0; i < NUM_PREFMENU_ITEMS; i++)
		m_Items[i].Term();
}


void PreferencesMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < NUM_PREFMENU_ITEMS; i++)
		m_Items[i].Draw(hDest);
}


void PreferencesMenu::Update()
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


bool PreferencesMenu::IsMouseOverItem()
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


bool PreferencesMenu::OnKey(int nKey, bool bFirst)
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
				m_nButton = NUM_PREFMENU_ITEMS-1;
			m_Items[m_nButton].SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_DOWN)
		{
			m_Items[m_nButton].SetHighlight(false, false);
			m_nButton++;
			if(m_nButton >= NUM_PREFMENU_ITEMS)
				m_nButton = 0;
			m_Items[m_nButton].SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()))
		{
Select:
			m_Items[m_nButton].OnClick(true);
			if(m_nButton == PREFMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				return true;
			}
			else if(m_nButton == PREFMENU_DETAIL)
			{
				m_DetailMenu.Load();
				m_pMenuMgr->SetMenu(&m_DetailMenu);
			}
			else if(m_nButton == PREFMENU_GAME)
			{
				m_GameMenu.Load();
				m_pMenuMgr->SetMenu(&m_GameMenu);
			}
			else if(m_nButton == PREFMENU_INTERFACE)
			{
				m_InterfaceMenu.Load();
				m_pMenuMgr->SetMenu(&m_InterfaceMenu);
			}
			else if(m_nButton == PREFMENU_WEAPONS)
			{
				m_WeaponMenu.Load();
				m_pMenuMgr->SetMenu(&m_WeaponMenu);
			}
			else if(m_nButton == PREFMENU_VIOLENCE)
			{
				m_ViolenceMenu.Load();
				m_pMenuMgr->SetMenu(&m_ViolenceMenu);
			}
			m_pMenuMgr->m_pCurrent->Start();
		}
	}
	return true;
}


void PreferencesMenu::Start()
{
	if(!m_bActive)
		return;

	m_nButton = 0;
	for(int i=0; i < NUM_PREFMENU_ITEMS; i++)
		m_Items[i].Reset();
}
