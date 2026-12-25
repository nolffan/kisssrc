// InterfaceMenu.cpp -- the settings of the display in the game.
//
// cshell.dll 0x20016200 to 0x20016e20. The names are ours.

#include <stdio.h>
#include <stdlib.h>
#include "InterfaceMenu.h"
#include "ClientShell.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuEditBox.h"
#include "MenuMgr.h"
#include "MenuOptionList.h"
#include "Settings.h"
#include "StringTable.h"

// The menu that is open: the functions of the controls use it. 0x20128170
static InterfaceMenu	*g_pInterfaceMenu = 0;

static int	g_nLists[] = {INTERFACE_INVENTORY, INTERFACE_CROSSHAIR, INTERFACE_DAMAGEBARS};
static int	g_nEditBoxes[] = {INTERFACE_FOV};


// 0x20016200
static void OnInventory(MenuOptionList *pList)
{
	g_pSettings->SetFloat(SETTINGS_HUD, 0, (float)pList->m_nValue);
}


// 0x20016220
static void OnFOV(MenuEditBox *pBox)
{
	g_pInterfaceMenu->SetFOV(pBox->m_Text);
}


// 0x20016240
static void OnCrosshair(MenuOptionList *pList)
{
	g_pSettings->SetFloat(SETTINGS_GAME, 2, (float)pList->m_nValue);
}


// 0x20016260
static void OnDamageBars(MenuOptionList *pList)
{
	g_pSettings->SetFloat(SETTINGS_HUD, 11, (float)pList->m_nValue);
}


InterfaceMenu::InterfaceMenu()
{
	m_nButton = 0;
	m_nItems = NUM_INTERFACE_ITEMS;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
}


InterfaceMenu::~InterfaceMenu()
{
	InterfaceMenu::Term();
}


void InterfaceMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
}


void InterfaceMenu::Load()
{
	char sText[64];

	g_pInterfaceMenu = this;
	Term();
	Menu::Load();

	m_pItems[INTERFACE_INVENTORY] = new MenuOptionList;
	m_pItems[INTERFACE_FOV] = new MenuEditBox;
	m_pItems[INTERFACE_CROSSHAIR] = new MenuOptionList;
	m_pItems[INTERFACE_DAMAGEBARS] = new MenuOptionList;
	m_pItems[INTERFACE_BACK] = new MenuControl;

	for(int i=0; i < NUM_INTERFACE_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[INTERFACE_INVENTORY];
		pItem->LoadList(GetTableString(152), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(153));
		pItem->AddOption(GetTableString(154));
		pItem->SetValue((int)g_pSettings->m_Group2220[0].GetFloat());
		pItem->m_nX = 188;
		pItem->m_nY = 136;
		pItem->SetToolTip(GetTableString(156));
		pItem->m_pfnChange = OnInventory;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[INTERFACE_CROSSHAIR];
		pItem->LoadList(GetTableString(157), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(158));
		pItem->AddOption(GetTableString(159));
		pItem->SetValue((int)g_pSettings->m_Group0444[2].GetFloat());
		pItem->m_nX = 188;
		pItem->m_nY = 176;
		pItem->SetToolTip(GetTableString(160));
		pItem->m_pfnChange = OnCrosshair;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[INTERFACE_DAMAGEBARS];
		pItem->LoadList(GetTableString(596), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(597));
		pItem->AddOption(GetTableString(598));
		pItem->AddOption(GetTableString(599));
		pItem->AddOption(GetTableString(600));
		pItem->SetValue((int)g_pSettings->m_Group2220[11].GetFloat());
		pItem->m_nX = 188;
		pItem->m_nY = 216;
		pItem->SetToolTip(GetTableString(601));
		pItem->m_pfnChange = OnDamageBars;
	}

	{
		sprintf(sText, "%.0f", g_pSettings->m_Group2220[10].GetFloat());
		MenuEditBox *pItem = (MenuEditBox*)m_pItems[INTERFACE_FOV];
		pItem->LoadBox(GetTableString(177), sText, m_pMenuMgr, 214, EDITBOX_NUMBER, true);
		pItem->m_nX = 188;
		pItem->m_nY = 256;
		pItem->SetToolTip(GetTableString(178));
		pItem->m_pfnChange = OnFOV;
	}

	m_pItems[INTERFACE_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_pItems[INTERFACE_BACK]->SetLeft(543);
	m_pItems[INTERFACE_BACK]->SetTop(431);
	m_pItems[INTERFACE_BACK]->SetToolTip(GetTableString(38));

	m_nButton = 0;
}


void InterfaceMenu::Term()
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
}


void InterfaceMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Draw(hDest);
}


void InterfaceMenu::Update()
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


bool InterfaceMenu::IsMouseOverItem()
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


bool InterfaceMenu::OnKey(int nKey, bool bFirst)
{
	if(!m_bActive)
		return true;

	if(OnEditBoxKey(nKey, bFirst) == true)
		return true;
	OnListKey(nKey, bFirst);
	OnCheckBoxKey(nKey, bFirst);

	if(nKey == VK_ESCAPE || nKey == VK_RBUTTON)
	{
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
		if(m_nButton == INTERFACE_FOV)
		{
			m_pCursor->m_bHidden = true;
			((MenuEditBox*)m_pItems[g_nEditBoxes[0]])->StopEdit();
			((MenuEditBox*)m_pItems[m_nButton])->StartEdit();
		}
		m_pItems[m_nButton]->OnClick(true);
		if(m_nButton == INTERFACE_BACK)
		{
			m_pMenuMgr->SetMenu(m_pParent);
			Term();
		}
	}
	return true;
}


void InterfaceMenu::Start()
{
	if(m_bActive)
		m_nButton = 0;
}


bool InterfaceMenu::OnListKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nLists) / sizeof(g_nLists[0])); i++)
	{
		if(g_nLists[i] == m_nButton && !m_pItems[g_nLists[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


// This menu has no check boxes.
bool InterfaceMenu::OnCheckBoxKey(int nKey, bool bFirst)
{
	return false;
}


// A box that the player edits gets each key.
bool InterfaceMenu::OnEditBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nEditBoxes) / sizeof(g_nEditBoxes[0])); i++)
	{
		MenuEditBox *pBox = (MenuEditBox*)m_pItems[g_nEditBoxes[i]];
		if(pBox->m_bEditing == true && !pBox->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


void InterfaceMenu::SetFOV(char *pText)
{
	int nFOV = atoi(pText);

	if(!nFOV || nFOV < 10 || nFOV > 170)
	{
		m_pMenuMgr->ShowMessage(GetTableString(517));
		((MenuEditBox*)m_pItems[INTERFACE_FOV])->SetText("90");
		nFOV = 90;
	}

	g_pSettings->SetFloat(SETTINGS_HUD, 10, (float)nFOV);
	g_pClientShell->SetFOV(g_pSettings->m_Group2220[10].GetFloat());
}
