// SetupMenu.cpp -- the menu of the settings.
//
// cshell.dll 0x2002e610 to 0x2002f000. The names are ours.

#include "SetupMenu.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "StringTable.h"


SetupMenu::SetupMenu()
{
	m_nButton = 0;
	m_nItems = NUM_SETUPMENU_ITEMS;
	m_Keys[SETUPMENU_KEYS] = 'K';
	m_Keys[SETUPMENU_MOUSE] = 'M';
	m_Keys[SETUPMENU_JOYSTICK] = 'J';
	m_Keys[SETUPMENU_PREFERENCES] = 'P';
	m_Keys[SETUPMENU_DISPLAY] = 'V';
	m_Keys[SETUPMENU_SOUND] = 'A';
}


SetupMenu::~SetupMenu()
{
	SetupMenu::Term();
}


void SetupMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pParent = pParent;
	m_pCursor = m_pMenuMgr->m_pCursor;

	for(int i=0; i < NUM_SETUPMENU_ITEMS; i++)
		m_Items[i].Init(pClientDE, pMenuMgr, pDisplay);

	m_KeysMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
	m_MouseMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
	m_JoystickMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
	m_DisplayMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
	m_SoundMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
	m_PreferencesMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
}


void SetupMenu::Load()
{
	Menu::Load();

	m_Items[SETUPMENU_KEYS].Load("menu/setup_k_n.pcx", "menu/setup_k_mo.pcx", 0);
	m_Items[SETUPMENU_KEYS].SetLeft(323);
	m_Items[SETUPMENU_KEYS].SetTop(181);
	m_Items[SETUPMENU_KEYS].SetToolTip(GetTableString(288));

	m_Items[SETUPMENU_MOUSE].Load("menu/setup_m_n.pcx", "menu/setup_m_mo.pcx", 0);
	m_Items[SETUPMENU_MOUSE].SetLeft(323);
	m_Items[SETUPMENU_MOUSE].SetTop(221);
	m_Items[SETUPMENU_MOUSE].SetToolTip(GetTableString(289));

	m_Items[SETUPMENU_JOYSTICK].Load("menu/setup_j_n.pcx", "menu/setup_j_mo.pcx", 0);
	m_Items[SETUPMENU_JOYSTICK].SetLeft(323);
	m_Items[SETUPMENU_JOYSTICK].SetTop(261);
	m_Items[SETUPMENU_JOYSTICK].SetToolTip(GetTableString(290));

	m_Items[SETUPMENU_PREFERENCES].Load("menu/setup_pr_n.pcx", "menu/setup_pr_mo.pcx", 0);
	m_Items[SETUPMENU_PREFERENCES].SetLeft(323);
	m_Items[SETUPMENU_PREFERENCES].SetTop(301);
	m_Items[SETUPMENU_PREFERENCES].SetToolTip(GetTableString(291));

	m_Items[SETUPMENU_DISPLAY].Load("menu/setup_vi_n.pcx", "menu/setup_vi_mo.pcx", 0);
	m_Items[SETUPMENU_DISPLAY].SetLeft(323);
	m_Items[SETUPMENU_DISPLAY].SetTop(341);
	m_Items[SETUPMENU_DISPLAY].SetToolTip(GetTableString(292));

	m_Items[SETUPMENU_SOUND].Load("menu/setup_au_n.pcx", "menu/setup_au_mo.pcx", 0);
	m_Items[SETUPMENU_SOUND].SetLeft(323);
	m_Items[SETUPMENU_SOUND].SetTop(381);
	m_Items[SETUPMENU_SOUND].SetToolTip(GetTableString(293));

	m_Items[SETUPMENU_BACK].Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_Items[SETUPMENU_BACK].SetLeft(543);
	m_Items[SETUPMENU_BACK].SetTop(431);
	m_Items[SETUPMENU_BACK].SetToolTip(GetTableString(38));

	// The buttons are in the middle of the window. "Back" is not.
	m_nButton = 0;
	for(int i=0; i < m_nItems-1; i++)
		m_Items[i].m_nX = (452 - m_Items[i].m_nWidth) / 2 + 188;
}


void SetupMenu::Term()
{
	Menu::Term();

	for(int i=0; i < NUM_SETUPMENU_ITEMS; i++)
		m_Items[i].Term();

	m_KeysMenu.Term();
	m_MouseMenu.Term();
	m_JoystickMenu.Term();
	m_DisplayMenu.Term();
	m_SoundMenu.Term();
}


void SetupMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < NUM_SETUPMENU_ITEMS; i++)
		m_Items[i].Draw(hDest);
}


void SetupMenu::Update()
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


bool SetupMenu::IsMouseOverItem()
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


bool SetupMenu::OnKey(int nKey, bool bFirst)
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
				m_nButton = NUM_SETUPMENU_ITEMS-1;
			m_Items[m_nButton].SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_DOWN)
		{
			m_Items[m_nButton].SetHighlight(false, false);
			m_nButton++;
			if(m_nButton >= NUM_SETUPMENU_ITEMS)
				m_nButton = 0;
			m_Items[m_nButton].SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()))
		{
Select:
			m_Items[m_nButton].OnClick(true);
			if(m_nButton == SETUPMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				return true;
			}
			else if(m_nButton == SETUPMENU_KEYS)
			{
				m_KeysMenu.Load();
				m_pMenuMgr->SetMenu(&m_KeysMenu);
			}
			else if(m_nButton == SETUPMENU_MOUSE)
			{
				m_MouseMenu.Load();
				m_pMenuMgr->SetMenu(&m_MouseMenu);
			}
			else if(m_nButton == SETUPMENU_JOYSTICK)
			{
				m_JoystickMenu.Load();
				m_pMenuMgr->SetMenu(&m_JoystickMenu);
			}
			else if(m_nButton == SETUPMENU_DISPLAY)
			{
				m_pCursor->SetPicture(1);
				m_DisplayMenu.Load();
				m_pMenuMgr->SetMenu(&m_DisplayMenu);
			}
			else if(m_nButton == SETUPMENU_SOUND)
			{
				m_SoundMenu.Load();
				m_pMenuMgr->SetMenu(&m_SoundMenu);
			}
			else if(m_nButton == SETUPMENU_PREFERENCES)
			{
				m_PreferencesMenu.Load();
				m_pMenuMgr->SetMenu(&m_PreferencesMenu);
			}
			m_pMenuMgr->m_pCurrent->Start();
		}
	}
	return true;
}


void SetupMenu::Start()
{
	if(!m_bActive)
		return;

	m_nButton = 0;
	for(int i=0; i < NUM_SETUPMENU_ITEMS; i++)
		m_Items[i].Reset();
}


void SetupMenu::OpenDisplay()
{
	m_DisplayMenu.Load();
	m_pMenuMgr->SetMenu(&m_DisplayMenu);
}
