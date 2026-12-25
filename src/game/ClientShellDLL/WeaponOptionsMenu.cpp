// WeaponOptionsMenu.cpp -- the settings of the weapons: the priority of each group.
//
// cshell.dll 0x200351a0 to 0x20036a80. The names are ours.

#include "WeaponOptionsMenu.h"
#include "MenuCheckBox.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "MenuOptionList.h"
#include "Settings.h"
#include "StringTable.h"

// The menu that is open: the functions of the controls use it. 0x201286dc
static WeaponOptionsMenu	*g_pWeaponOptionsMenu = 0;

static int	g_nLists[] = {WEAPONOPT_PRIORITY0, WEAPONOPT_PRIORITY1, WEAPONOPT_PRIORITY2, WEAPONOPT_PRIORITY3, WEAPONOPT_PRIORITY4, WEAPONOPT_PRIORITY5};
static int	g_nCheckBoxes[] = {WEAPONOPT_AUTOSWITCH, WEAPONOPT_AUTOAIM};


// 0x200351a0
static void OnPriority0(MenuOptionList *pList)
{
	int nOld = pList->m_nOldValue;
	g_pSettings->SetFloat(SETTINGS_GAME, 6, (float)pList->m_nValue);
	g_pWeaponOptionsMenu->FixPriorities(0, nOld);
}


// 0x200351e0
static void OnPriority1(MenuOptionList *pList)
{
	int nOld = pList->m_nOldValue;
	g_pSettings->SetFloat(SETTINGS_GAME, 7, (float)pList->m_nValue);
	g_pWeaponOptionsMenu->FixPriorities(1, nOld);
}


// 0x20035220
static void OnPriority2(MenuOptionList *pList)
{
	int nOld = pList->m_nOldValue;
	g_pSettings->SetFloat(SETTINGS_GAME, 8, (float)pList->m_nValue);
	g_pWeaponOptionsMenu->FixPriorities(2, nOld);
}


// 0x20035260
static void OnPriority3(MenuOptionList *pList)
{
	int nOld = pList->m_nOldValue;
	g_pSettings->SetFloat(SETTINGS_GAME, 9, (float)pList->m_nValue);
	g_pWeaponOptionsMenu->FixPriorities(3, nOld);
}


// 0x200352a0
static void OnPriority4(MenuOptionList *pList)
{
	int nOld = pList->m_nOldValue;
	g_pSettings->SetFloat(SETTINGS_GAME, 10, (float)pList->m_nValue);
	g_pWeaponOptionsMenu->FixPriorities(4, nOld);
}


// 0x200352e0
static void OnPriority5(MenuOptionList *pList)
{
	int nOld = pList->m_nOldValue;
	g_pSettings->SetFloat(SETTINGS_GAME, 11, (float)pList->m_nValue);
	g_pWeaponOptionsMenu->FixPriorities(5, nOld);
}


// 0x20035320
static void OnAutoSwitch(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_GAME, 12, pCheckBox->m_bChecked);
}


// 0x20035350
static void OnAutoAim(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_GAME, 14, pCheckBox->m_bChecked);
}


WeaponOptionsMenu::WeaponOptionsMenu()
{
	m_nButton = 0;
	m_nItems = NUM_WEAPONOPT_ITEMS;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
}


WeaponOptionsMenu::~WeaponOptionsMenu()
{
	WeaponOptionsMenu::Term();
}


void WeaponOptionsMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
}


void WeaponOptionsMenu::Load()
{
	g_pWeaponOptionsMenu = this;
	Term();
	Menu::Load();

	m_pItems[WEAPONOPT_PRIORITY0] = new MenuOptionList;
	m_pItems[WEAPONOPT_PRIORITY1] = new MenuOptionList;
	m_pItems[WEAPONOPT_PRIORITY2] = new MenuOptionList;
	m_pItems[WEAPONOPT_PRIORITY3] = new MenuOptionList;
	m_pItems[WEAPONOPT_PRIORITY4] = new MenuOptionList;
	m_pItems[WEAPONOPT_PRIORITY5] = new MenuOptionList;
	m_pItems[WEAPONOPT_AUTOSWITCH] = new MenuCheckBox;
	m_pItems[WEAPONOPT_AUTOAIM] = new MenuCheckBox;
	m_pItems[WEAPONOPT_BACK] = new MenuControl;

	for(int i=0; i < NUM_WEAPONOPT_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[WEAPONOPT_PRIORITY0];
		pItem->LoadList(GetTableString(333), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(345));
		pItem->AddOption(GetTableString(346));
		pItem->AddOption(GetTableString(347));
		pItem->AddOption(GetTableString(348));
		pItem->AddOption(GetTableString(349));
		pItem->AddOption(GetTableString(350));
		pItem->SetValue((int)g_pSettings->m_Group0444[6].GetFloat());
		pItem->m_nX = 188;
		pItem->m_nY = 136;
		pItem->SetToolTip(GetTableString(334));
		pItem->m_pfnChange = OnPriority0;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[WEAPONOPT_PRIORITY1];
		pItem->LoadList(GetTableString(335), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(345));
		pItem->AddOption(GetTableString(346));
		pItem->AddOption(GetTableString(347));
		pItem->AddOption(GetTableString(348));
		pItem->AddOption(GetTableString(349));
		pItem->AddOption(GetTableString(350));
		pItem->SetValue((int)g_pSettings->m_Group0444[7].GetFloat());
		pItem->m_nX = 188;
		pItem->m_nY = 176;
		pItem->SetToolTip(GetTableString(336));
		pItem->m_pfnChange = OnPriority1;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[WEAPONOPT_PRIORITY2];
		pItem->LoadList(GetTableString(337), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(345));
		pItem->AddOption(GetTableString(346));
		pItem->AddOption(GetTableString(347));
		pItem->AddOption(GetTableString(348));
		pItem->AddOption(GetTableString(349));
		pItem->AddOption(GetTableString(350));
		pItem->SetValue((int)g_pSettings->m_Group0444[8].GetFloat());
		pItem->m_nX = 188;
		pItem->m_nY = 216;
		pItem->SetToolTip(GetTableString(338));
		pItem->m_pfnChange = OnPriority2;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[WEAPONOPT_PRIORITY3];
		pItem->LoadList(GetTableString(339), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(345));
		pItem->AddOption(GetTableString(346));
		pItem->AddOption(GetTableString(347));
		pItem->AddOption(GetTableString(348));
		pItem->AddOption(GetTableString(349));
		pItem->AddOption(GetTableString(350));
		pItem->SetValue((int)g_pSettings->m_Group0444[9].GetFloat());
		pItem->m_nX = 188;
		pItem->m_nY = 256;
		pItem->SetToolTip(GetTableString(340));
		pItem->m_pfnChange = OnPriority3;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[WEAPONOPT_PRIORITY4];
		pItem->LoadList(GetTableString(341), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(345));
		pItem->AddOption(GetTableString(346));
		pItem->AddOption(GetTableString(347));
		pItem->AddOption(GetTableString(348));
		pItem->AddOption(GetTableString(349));
		pItem->AddOption(GetTableString(350));
		pItem->SetValue((int)g_pSettings->m_Group0444[10].GetFloat());
		pItem->m_nX = 188;
		pItem->m_nY = 296;
		pItem->SetToolTip(GetTableString(342));
		pItem->m_pfnChange = OnPriority4;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[WEAPONOPT_PRIORITY5];
		pItem->LoadList(GetTableString(343), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(345));
		pItem->AddOption(GetTableString(346));
		pItem->AddOption(GetTableString(347));
		pItem->AddOption(GetTableString(348));
		pItem->AddOption(GetTableString(349));
		pItem->AddOption(GetTableString(350));
		pItem->SetValue((int)g_pSettings->m_Group0444[11].GetFloat());
		pItem->m_nX = 188;
		pItem->m_nY = 336;
		pItem->SetToolTip(GetTableString(344));
		pItem->m_pfnChange = OnPriority5;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[WEAPONOPT_AUTOSWITCH];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = (DBOOL)g_pSettings->m_Group0444[12].GetFloat();
		pItem->SetX(188);
		pItem->m_nY = 394;
		pItem->SetText(GetTableString(367));
		pItem->SetToolTip(GetTableString(368));
		pItem->m_pfnChange = OnAutoSwitch;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[WEAPONOPT_AUTOAIM];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = (DBOOL)g_pSettings->m_Group0444[14].GetFloat();
		pItem->SetX(188);
		pItem->m_nY = 414;
		pItem->SetText(GetTableString(351));
		pItem->SetToolTip(GetTableString(352));
		pItem->m_pfnChange = OnAutoAim;
	}

	m_pItems[WEAPONOPT_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_pItems[WEAPONOPT_BACK]->SetLeft(543);
	m_pItems[WEAPONOPT_BACK]->SetTop(431);
	m_pItems[WEAPONOPT_BACK]->SetToolTip(GetTableString(38));

	m_nButton = 0;
}


void WeaponOptionsMenu::Term()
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


void WeaponOptionsMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	m_pMenuMgr->DrawFrame(hDest, 410, 136, 214, 280);
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 140, 206, GetTableString(353));
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 158, 206, GetTableString(354));
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 176, 206, GetTableString(355));
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 204, 206, GetTableString(356));
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 222, 206, GetTableString(357));
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 240, 206, GetTableString(358));
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 258, 206, GetTableString(359));
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 276, 206, GetTableString(360));
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 294, 206, GetTableString(361));
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 322, 206, GetTableString(362));
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 340, 206, GetTableString(363));
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 358, 206, GetTableString(364));
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 376, 206, GetTableString(365));
	m_pMenuMgr->GetBoldFont()->DrawWrapped(hDest, 414, 394, 206, GetTableString(366));

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Draw(hDest);
}


void WeaponOptionsMenu::Update()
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


bool WeaponOptionsMenu::IsMouseOverItem()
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


bool WeaponOptionsMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive)
	{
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
			m_pItems[m_nButton]->OnClick(true);
			if(m_nButton == WEAPONOPT_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				Term();
			}
		}
	}
	return true;
}


void WeaponOptionsMenu::Start()
{
	if(m_bActive)
		m_nButton = 0;
}


bool WeaponOptionsMenu::OnListKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nLists) / sizeof(g_nLists[0])); i++)
	{
		if(g_nLists[i] == m_nButton && !m_pItems[g_nLists[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


bool WeaponOptionsMenu::OnCheckBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nCheckBoxes) / sizeof(g_nCheckBoxes[0])); i++)
	{
		if(g_nCheckBoxes[i] == m_nButton && !m_pItems[g_nCheckBoxes[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


void WeaponOptionsMenu::FixPriorities(int nItem, int nOld)
{
	int nValue = ((MenuOptionList*)m_pItems[nItem])->m_nValue;

	for(int i=0; i < (int)(sizeof(g_nLists) / sizeof(g_nLists[0])); i++)
	{
		if(g_nLists[i] != nItem)
		{
			MenuOptionList *pList = (MenuOptionList*)m_pItems[i];
			if(pList->m_nValue == nValue)
			{
				pList->SetValue(nOld);
				pList->m_pfnChange(pList);
			}
		}
	}
}
