// ViolenceMenu.cpp -- the settings of the blood.
//
// cshell.dll 0x200348c0 to 0x200351a0. The names are ours.

#include "ViolenceMenu.h"
#include "MenuCheckBox.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "MenuOptionList.h"
#include "Settings.h"
#include "StringTable.h"

// The menu that is open: the functions of the controls use it. 0x201286d4
static ViolenceMenu	*g_pViolenceMenu = 0;

static int	g_nCheckBoxes[] = {VIOLENCE_BLOOD};
static int	g_nLists[] = {VIOLENCE_GIBS};


// 0x200348c0
static void OnBlood(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_BLOOD, 0, pCheckBox->m_bChecked);
}


// 0x200348f0
static void OnGibs(MenuOptionList *pList)
{
	if(pList->m_nValue == 0)
		g_pSettings->SetFloat(SETTINGS_BLOOD, 1, 0.0f);
	else if(pList->m_nValue == 1)
		g_pSettings->SetFloat(SETTINGS_BLOOD, 1, 2.0f);
	else if(pList->m_nValue == 2)
		g_pSettings->SetFloat(SETTINGS_BLOOD, 1, 5.0f);
	else
		g_pSettings->SetFloat(SETTINGS_BLOOD, 1, 10.0f);
}


ViolenceMenu::ViolenceMenu()
{
	m_nButton = 0;
	m_nItems = NUM_VIOLENCE_ITEMS;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
}


ViolenceMenu::~ViolenceMenu()
{
	ViolenceMenu::Term();
}


void ViolenceMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
}


void ViolenceMenu::Load()
{
	g_pViolenceMenu = this;
	Term();
	Menu::Load();

	m_pItems[VIOLENCE_BLOOD] = new MenuCheckBox;
	m_pItems[VIOLENCE_GIBS] = new MenuOptionList;
	m_pItems[VIOLENCE_BACK] = new MenuControl;

	for(int i=0; i < NUM_VIOLENCE_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[VIOLENCE_BLOOD];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = (DBOOL)g_pSettings->m_Group1068[0].GetFloat();
		pItem->SetX(188);
		pItem->m_nY = 136;
		pItem->SetText(GetTableString(329));
		pItem->SetToolTip(GetTableString(330));
		pItem->m_pfnChange = OnBlood;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[VIOLENCE_GIBS];
		pItem->LoadList(GetTableString(331), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(321));
		pItem->AddOption(GetTableString(50));
		pItem->AddOption(GetTableString(51));
		pItem->AddOption(GetTableString(52));
		if(g_pSettings->m_Group1068[1].GetFloat() == 0.0f)
			pItem->SetValue(0);
		else if(g_pSettings->m_Group1068[1].GetFloat() <= 2.0f)
			pItem->SetValue(1);
		else if(g_pSettings->m_Group1068[1].GetFloat() <= 5.0f)
			pItem->SetValue(2);
		else
			pItem->SetValue(3);
		pItem->m_nX = 188;
		pItem->m_nY = 156;
		pItem->SetToolTip(GetTableString(332));
		pItem->m_pfnChange = OnGibs;
	}

	m_pItems[VIOLENCE_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_pItems[VIOLENCE_BACK]->SetLeft(543);
	m_pItems[VIOLENCE_BACK]->SetTop(431);
	m_pItems[VIOLENCE_BACK]->SetToolTip(GetTableString(38));

	m_nButton = 0;
}


void ViolenceMenu::Term()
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


void ViolenceMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Draw(hDest);
}


void ViolenceMenu::Update()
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


bool ViolenceMenu::IsMouseOverItem()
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


bool ViolenceMenu::OnKey(int nKey, bool bFirst)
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
			if(m_nButton == VIOLENCE_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				Term();
			}
		}
	}
	return true;
}


void ViolenceMenu::Start()
{
	if(m_bActive)
		m_nButton = 0;
}


bool ViolenceMenu::OnCheckBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nCheckBoxes) / sizeof(g_nCheckBoxes[0])); i++)
	{
		if(g_nCheckBoxes[i] == m_nButton && !m_pItems[g_nCheckBoxes[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


bool ViolenceMenu::OnListKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nLists) / sizeof(g_nLists[0])); i++)
	{
		if(g_nLists[i] == m_nButton && !m_pItems[g_nLists[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}
