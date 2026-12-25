// MouseMenu.cpp -- the settings of the mouse.
//
// cshell.dll 0x20024650 to 0x20025660. The names are ours.

#include "MouseMenu.h"
#include "ActionNames.h"
#include "JoystickMenu.h"
#include "MenuCheckBox.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "MenuOptionList.h"
#include "MenuSlider.h"
#include "Settings.h"
#include "StringTable.h"

static int	g_nSliders[] = {MOUSEMENU_SENSITIVITY, MOUSEMENU_INPUTRATE};
static int	g_nLists[] = {MOUSEMENU_WHEELUP, MOUSEMENU_WHEELDOWN};
static int	g_nCheckBoxes[] = {MOUSEMENU_INVERT, MOUSEMENU_LOOK};

static MenuOptionList	*g_pWheelUpList = 0;	// 0x20128578
static MenuOptionList	*g_pWheelDownList = 0;	// 0x2012857c


// 0x20024650
static void OnSensitivity(MenuSlider *pSlider)
{
	float fValue = (pSlider->m_fValue / 100.0f) * 20.0f;
	if(fValue < 0.1f)
		fValue = 0.1f;
	g_pSettings->SetFloat(SETTINGS_INPUT, 2, fValue);
}


// 0x200246a0
static void OnInputRate(MenuSlider *pSlider)
{
	float fValue = (pSlider->m_fValue / 100.0f) * 60.0f;
	if(fValue < 0.1f)
		fValue = 0.1f;
	g_pSettings->SetFloat(SETTINGS_INPUT, 3, fValue);
}


// 0x200246f0
static void OnInvert(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_INPUT, 1, pCheckBox->m_bChecked);
}


// 0x20024720
static void OnLook(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_INPUT, 0, pCheckBox->m_bChecked);
}


// 0x20024750
static void OnWheel(MenuOptionList *pList)
{
	if(!g_pWheelUpList || !g_pWheelDownList)
		return;

	RunCommand("rangebind \"##joystick\" \"Wheel\"");

	if(stricmp(pList->GetText(), "None") == 0)
		return;

	int nUp = FindAction(g_pWheelUpList->GetText());
	int nDown = FindAction(g_pWheelDownList->GetText());
	RunCommand("rangebind \"##mouse\" \"Wheel\" -120.0 -10.0 \"%s\" 10.0 120.0 \"%s\"", g_InputCommands[nUp], g_InputCommands[nDown]);
}


MouseMenu::MouseMenu()
{
	m_nButton = 0;
	m_nItems = NUM_MOUSEMENU_ITEMS;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
}


MouseMenu::~MouseMenu()
{
	MouseMenu::Term();
}


void MouseMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pParent = pParent;
	m_pFont = &pMenuMgr->m_Font;
	m_pBoldFont = &pMenuMgr->m_BoldFont;
	m_pCursor = pMenuMgr->m_pCursor;
	for(int i=0; i < sizeof(m_pItems) / sizeof(m_pItems[0]); i++)
		m_pItems[i] = 0;
}


void MouseMenu::Load()
{
	Term();
	Menu::Load();

	m_nButton = 0;

	m_pItems[MOUSEMENU_SENSITIVITY] = new MenuSlider;
	m_pItems[MOUSEMENU_INPUTRATE] = new MenuSlider;
	m_pItems[MOUSEMENU_INVERT] = new MenuCheckBox;
	m_pItems[MOUSEMENU_LOOK] = new MenuCheckBox;
	m_pItems[MOUSEMENU_WHEELUP] = new MenuOptionList;
	m_pItems[MOUSEMENU_WHEELDOWN] = new MenuOptionList;
	m_pItems[MOUSEMENU_BACK] = new MenuControl;

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	m_pItems[MOUSEMENU_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", "menu/back_s.pcx");
	m_pItems[MOUSEMENU_BACK]->SetLeft(543);
	m_pItems[MOUSEMENU_BACK]->SetTop(431);
	m_pItems[MOUSEMENU_BACK]->SetToolTip(GetTableString(38));

	{
		MenuSlider *pItem = (MenuSlider*)m_pItems[MOUSEMENU_SENSITIVITY];
		pItem->LoadPictures("menu/mouse_sliderbar.pcx", "menu/mouse_slider.pcx");
		pItem->m_nX = 188;
		pItem->SetY(180);
		pItem->SetText(GetTableString(234));
		pItem->SetValue(g_pSettings->m_Group0[2].GetFloat() * 5.0f);
		pItem->SetToolTip(GetTableString(235));
		pItem->m_pfnChange = OnSensitivity;
	}

	{
		MenuSlider *pItem = (MenuSlider*)m_pItems[MOUSEMENU_INPUTRATE];
		pItem->LoadPictures("menu/mouse_sliderbar.pcx", "menu/mouse_slider.pcx");
		pItem->m_nX = 188;
		pItem->SetY(220);
		pItem->SetText(GetTableString(236));
		pItem->SetValue(g_pSettings->m_Group0[3].GetFloat() * 1.6666666f);
		pItem->SetToolTip(GetTableString(237));
		pItem->m_pfnChange = OnInputRate;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[MOUSEMENU_INVERT];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = g_pSettings->m_Group0[1].GetFloat() != 0.0f;
		pItem->SetX(188);
		pItem->m_nY = 260;
		pItem->SetText(GetTableString(238));
		pItem->SetToolTip(GetTableString(239));
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[MOUSEMENU_LOOK];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = g_pSettings->m_Group0[0].GetFloat() != 0.0f;
		pItem->SetX(188);
		pItem->m_nY = 280;
		pItem->SetText(GetTableString(240));
		pItem->SetToolTip(GetTableString(241));
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[MOUSEMENU_WHEELUP];
		pItem->LoadList(GetTableString(629), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->m_nX = 188;
		pItem->m_nY = 320;
		FillActionList(pItem, OnWheel, ACTION_BUTTON);
		pItem->SetValue(0);
		pItem->SetToolTip(GetTableString(630));
		g_pWheelUpList = pItem;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[MOUSEMENU_WHEELDOWN];
		pItem->LoadList(GetTableString(631), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->m_nX = 188;
		pItem->m_nY = 360;
		FillActionList(pItem, OnWheel, ACTION_BUTTON);
		pItem->SetValue(0);
		pItem->SetToolTip(GetTableString(632));
		g_pWheelDownList = pItem;
	}

	ReadBindings();
}


void MouseMenu::Term()
{
	Menu::Term();

	for(int i=0; i < m_nItems; i++)
	{
		if(m_pItems[i])
		{
			m_pItems[i]->Term();
			if(m_pItems[i])
			{
				delete m_pItems[i];
				m_pItems[i] = 0;
			}
		}
	}

	g_pWheelUpList = 0;
	g_pWheelDownList = 0;
}


void MouseMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Draw(hDest);
}


void MouseMenu::Update()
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


bool MouseMenu::IsMouseOverItem()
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


void MouseMenu::OnSliderKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nSliders) / sizeof(g_nSliders[0])); i++)
	{
		if(g_nSliders[i] == m_nButton)
			m_pItems[g_nSliders[i]]->OnKey(nKey, bFirst);
	}
}


void MouseMenu::OnCheckBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nCheckBoxes) / sizeof(g_nCheckBoxes[0])); i++)
	{
		int nItem = g_nCheckBoxes[i];
		if(nItem == m_nButton)
		{
			MenuCheckBox *pCheckBox = (MenuCheckBox*)m_pItems[nItem];
			if(pCheckBox->OnKey(nKey, bFirst) == true)
			{
				switch(nItem)
				{
					case MOUSEMENU_INVERT:
						OnInvert(pCheckBox);
						break;
					case MOUSEMENU_LOOK:
						OnLook(pCheckBox);
						break;
				}
			}
		}
	}
}


bool MouseMenu::OnListKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nLists) / sizeof(g_nLists[0])); i++)
	{
		if(g_nLists[i] == m_nButton && !m_pItems[g_nLists[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


bool MouseMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive)
	{
		OnSliderKey(nKey, bFirst);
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
			if(m_nButton == MOUSEMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				Term();
			}
		}
	}
	return true;
}


void MouseMenu::Start()
{
	if(!m_bActive)
		return;

	m_nButton = 0;
	for(int i=0; i < m_nItems; i++)
	{
		if(m_pItems[i])
			m_pItems[i]->Reset();
	}
}


bool MouseMenu::SelectAction(MenuOptionList *pList, DeviceBinding *pBindings, char *pName, bool bHigh)
{
	DeviceBinding *pBinding = pBindings;
	while(pBinding)
	{
		if(stricmp(pName, pBinding->strRealName) == 0 || stricmp(pName, pBinding->strTriggerName) == 0)
		{
			GameAction *pAction = pBinding->pActionHead;
			while(pAction)
			{
				if(!bHigh)
				{
					if(pAction->nRangeHigh < 0.0f)
						break;
				}
				else if(bHigh == true)
				{
					if(pAction->nRangeHigh > 0.0f)
						break;
				}
				pAction = pAction->pNext;
			}
			if(!pAction)
				return false;

			for(int i=0; i < pList->m_nOptions; i++)
				{
					if(stricmp(pList->m_Options.GetText(i), pAction->strActionName) == 0)
					{
						pList->SetValue(i);
						return true;
					}
				}
		}
		pBinding = pBinding->pNext;
	}
	return false;
}


void MouseMenu::ReadBindings()
{
	DeviceBinding *pBindings = g_pClientDE->GetDeviceBindings(DEVICETYPE_MOUSE);
	SelectAction((MenuOptionList*)m_pItems[MOUSEMENU_WHEELUP], pBindings, "Wheel", false);
	SelectAction((MenuOptionList*)m_pItems[MOUSEMENU_WHEELDOWN], pBindings, "Wheel", true);
	g_pClientDE->FreeDeviceBindings(pBindings);
}
