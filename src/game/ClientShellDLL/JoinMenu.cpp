// JoinMenu.cpp -- the menu to select the type of the network. No other code uses it.
//
// cshell.dll 0x20016e20 to 0x20017580. The names are ours.

#include "JoinMenu.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "StringTable.h"


JoinMenu::JoinMenu()
{
	m_nButton = 0;
	m_nItems = NUM_JOINMENU_ITEMS;
	m_Keys[JOINMENU_TCPIP] = 'T';
	m_Keys[JOINMENU_IPX] = 'I';
	m_Keys[JOINMENU_MODEM] = 'M';
	m_Keys[JOINMENU_SERIAL] = 'S';
}


JoinMenu::~JoinMenu()
{
	JoinMenu::Term();
}


void JoinMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pParent = pParent;
	m_pCursor = m_pMenuMgr->m_pCursor;

	for(int i=0; i < NUM_JOINMENU_ITEMS; i++)
		m_Items[i].Init(pClientDE, pMenuMgr, pDisplay);

	m_TcpMenu.Init(m_pClientDE, pMenuMgr, pDisplay, this);
}


void JoinMenu::Load()
{
	Menu::Load();

	m_Items[JOINMENU_TCPIP].Load("menu/join_tc_n.pcx", "menu/join_tc_mo.pcx", 0);
	m_Items[JOINMENU_TCPIP].SetLeft(323);
	m_Items[JOINMENU_TCPIP].SetTop(181);
	m_Items[JOINMENU_TCPIP].SetToolTip(GetTableString(181));

	m_Items[JOINMENU_IPX].Load("menu/join_ip_n.pcx", "menu/join_ip_mo.pcx", 0);
	m_Items[JOINMENU_IPX].SetLeft(323);
	m_Items[JOINMENU_IPX].SetTop(221);
	m_Items[JOINMENU_IPX].SetToolTip(GetTableString(182));

	m_Items[JOINMENU_MODEM].Load("menu/join_mo_n.pcx", "menu/join_mo_mo.pcx", 0);
	m_Items[JOINMENU_MODEM].SetLeft(323);
	m_Items[JOINMENU_MODEM].SetTop(261);
	m_Items[JOINMENU_MODEM].SetToolTip(GetTableString(183));

	m_Items[JOINMENU_SERIAL].Load("menu/join_se_n.pcx", "menu/join_se_mo.pcx", 0);
	m_Items[JOINMENU_SERIAL].SetLeft(323);
	m_Items[JOINMENU_SERIAL].SetTop(301);
	m_Items[JOINMENU_SERIAL].SetToolTip(GetTableString(184));

	m_Items[JOINMENU_BACK].Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_Items[JOINMENU_BACK].SetLeft(543);
	m_Items[JOINMENU_BACK].SetTop(431);
	m_Items[JOINMENU_BACK].SetToolTip(GetTableString(38));

	// The buttons are in the middle of the window. "Back" is not.
	m_nButton = 0;
	for(int i=0; i < m_nItems-1; i++)
		m_Items[i].m_nX = (452 - m_Items[i].m_nWidth) / 2 + 188;
}


void JoinMenu::Term()
{
	Menu::Term();

	for(int i=0; i < NUM_JOINMENU_ITEMS; i++)
		m_Items[i].Term();

	m_TcpMenu.Term();
}


void JoinMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < NUM_JOINMENU_ITEMS; i++)
		m_Items[i].Draw(hDest);
}


void JoinMenu::Update()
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


bool JoinMenu::IsMouseOverItem()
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


bool JoinMenu::OnKey(int nKey, bool bFirst)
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
				m_nButton = NUM_JOINMENU_ITEMS-1;
			m_Items[m_nButton].SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_DOWN)
		{
			m_Items[m_nButton].SetHighlight(false, false);
			m_nButton++;
			if(m_nButton >= NUM_JOINMENU_ITEMS)
				m_nButton = 0;
			m_Items[m_nButton].SetHighlight(true, true);
			return true;
		}
		else if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()))
		{
Select:
			m_Items[m_nButton].OnClick(true);
			if(m_nButton == JOINMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				return true;
			}
			else if(m_nButton == JOINMENU_TCPIP)
			{
				m_TcpMenu.Load();
				m_pMenuMgr->SetMenu(&m_TcpMenu);
			}
			else if(m_nButton == JOINMENU_IPX || m_nButton == JOINMENU_MODEM || m_nButton == JOINMENU_SERIAL)
			{
				m_pMenuMgr->ShowMessage(GetTableString(514));
				return true;
			}
			m_pMenuMgr->m_pCurrent->Start();
		}
	}
	return true;
}


void JoinMenu::Start()
{
	if(!m_bActive)
		return;

	m_nButton = 0;
	for(int i=0; i < NUM_JOINMENU_ITEMS; i++)
		m_Items[i].Reset();
}
