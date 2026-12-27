// DetailMenu.cpp -- the settings of the detail.
//
// cshell.dll 0x2000de10 to 0x2000fd50. The names are ours.

#include "DetailMenu.h"
#include "MenuCheckBox.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "MenuOptionList.h"
#include "MenuSlider.h"
#include "Settings.h"
#include "StringTable.h"

// The menu that is open: the functions of the controls use it. 0x2012815c
static DetailMenu	*g_pDetailMenu = 0;

static int	g_nSliders[] = {DETAILMENU_PARTICLES};
static int	g_nLists[] = {DETAILMENU_DETAIL, DETAILMENU_TEXTURESIZE};
static int	g_nCheckBoxes[] = {DETAILMENU_POLYGRIDS, DETAILMENU_HEADBOB, DETAILMENU_WEAPONFX, DETAILMENU_DX6, DETAILMENU_FOG, DETAILMENU_TRIPLEBUF, DETAILMENU_MULTITEX, DETAILMENU_OPTSURF, DETAILMENU_LIGHTMAP, DETAILMENU_ENVMAP, DETAILMENU_FLASHBLEND, DETAILMENU_PORTALS};
static bool	g_bNewMode;			// 0x20128160: the player must start the game again


// 0x2000de10
static void OnDetail(MenuOptionList *pList)
{
	g_pSettings->SetFloat(SETTINGS_DETAIL, 0, (float)pList->m_nValue);
	if(g_pDetailMenu)
		g_pDetailMenu->SetDetail();
}


// 0x2000de40
static void OnPolyGrids(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetFloat(SETTINGS_DETAIL, 1, (float)pCheckBox->m_bChecked);
}


// 0x2000de70
static void OnHeadBob(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_DETAIL, 3, pCheckBox->m_bChecked);
}


// 0x2000dea0
static void OnWeaponFX(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_DETAIL, 4, pCheckBox->m_bChecked);
}


// 0x2000ded0
static void OnDx6(MenuCheckBox *pCheckBox)
{
	g_bNewMode = true;
	if(pCheckBox->m_bChecked == true)
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 10, 1.0f);
	else
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 10, 0.0f);
}


// 0x2000df20
static void OnFog(MenuCheckBox *pCheckBox)
{
	g_bNewMode = true;
	if(pCheckBox->m_bChecked == true)
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 11, 1.0f);
	else
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 11, 0.0f);
}


// 0x2000df70
static void OnTripleBuf(MenuCheckBox *pCheckBox)
{
	g_bNewMode = true;
	if(pCheckBox->m_bChecked == true)
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 8, 1.0f);
	else
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 8, 0.0f);
}


// 0x2000dfc0
static void OnMultiTex(MenuCheckBox *pCheckBox)
{
	g_bNewMode = true;
	if(pCheckBox->m_bChecked == true)
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 15, 1.0f);
	else
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 15, 0.0f);
}


// 0x2000e010
static void OnOptSurf(MenuCheckBox *pCheckBox)
{
	g_bNewMode = true;
	if(pCheckBox->m_bChecked == true)
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 6, 1.0f);
	else
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 6, 0.0f);
}


// 0x2000e060
static void OnLightmap(MenuCheckBox *pCheckBox)
{
	g_bNewMode = true;
	if(pCheckBox->m_bChecked == true)
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 7, 1.0f);
	else
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 7, 0.0f);
}


// 0x2000e0b0
static void OnEnvMap(MenuCheckBox *pCheckBox)
{
	g_bNewMode = true;
	if(pCheckBox->m_bChecked == true)
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 16, 1.0f);
	else
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 16, 0.0f);
}


// 0x2000e100
static void OnFlashblend(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_DETAIL, 6, pCheckBox->m_bChecked);
}


// 0x2000e130
static void OnPortals(MenuCheckBox *pCheckBox)
{
	if(pCheckBox->m_bChecked == true)
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 17, 1.0f);
	else
		g_pSettings->SetAndApply(SETTINGS_DISPLAY, 17, 0.0f);
}


// 0x2000e180
static void OnParticles(MenuSlider *pSlider)
{
	g_pSettings->SetFloat(SETTINGS_DETAIL, 5, pSlider->m_fValue * 0.01f);
}


// 0x2000e1b0
static void OnTextureSize(MenuOptionList *pList)
{
	g_bNewMode = true;
	int nValue = pList->m_nValue;
	float fSize = 256.0f;
	if(nValue == 0)
		fSize = 64.0f;
	else if(nValue == 1)
		fSize = 128.0f;
	g_pSettings->SetFloat(SETTINGS_DETAIL, 7, fSize);
}


DetailMenu::DetailMenu()
{
	m_nButton = 0;
	m_nItems = NUM_DETAILMENU_ITEMS;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
}


DetailMenu::~DetailMenu()
{
	DetailMenu::Term();
}


void DetailMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
}


void DetailMenu::Load()
{
	g_pDetailMenu = this;
	Term();
	g_bNewMode = false;
	Menu::Load();

	m_pItems[DETAILMENU_DETAIL] = new MenuOptionList;
	m_pItems[DETAILMENU_POLYGRIDS] = new MenuCheckBox;
	m_pItems[DETAILMENU_HEADBOB] = new MenuCheckBox;
	m_pItems[DETAILMENU_WEAPONFX] = new MenuCheckBox;
	m_pItems[DETAILMENU_DX6] = new MenuCheckBox;
	m_pItems[DETAILMENU_FOG] = new MenuCheckBox;
	m_pItems[DETAILMENU_TRIPLEBUF] = new MenuCheckBox;
	m_pItems[DETAILMENU_MULTITEX] = new MenuCheckBox;
	m_pItems[DETAILMENU_OPTSURF] = new MenuCheckBox;
	m_pItems[DETAILMENU_LIGHTMAP] = new MenuCheckBox;
	m_pItems[DETAILMENU_ENVMAP] = new MenuCheckBox;
	m_pItems[DETAILMENU_FLASHBLEND] = new MenuCheckBox;
	m_pItems[DETAILMENU_PORTALS] = new MenuCheckBox;
	m_pItems[DETAILMENU_TEXTURESIZE] = new MenuOptionList;
	m_pItems[DETAILMENU_PARTICLES] = new MenuSlider;
	m_pItems[DETAILMENU_BACK] = new MenuControl;

	for(int i=0; i < NUM_DETAILMENU_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[DETAILMENU_DETAIL];
		pItem->LoadList(GetTableString(49), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(50));
		pItem->AddOption(GetTableString(51));
		pItem->AddOption(GetTableString(52));
		pItem->AddOption(GetTableString(53));
		pItem->SetValue((int)g_pSettings->m_Group0a2c[0].GetFloat());
		pItem->m_nX = 188;
		pItem->m_nY = 156;
		pItem->SetToolTip(GetTableString(54));
		pItem->m_pfnChange = OnDetail;
	}

	{
		MenuSlider *pItem = (MenuSlider*)m_pItems[DETAILMENU_PARTICLES];
		pItem->LoadPictures("menu/mouse_sliderbar.pcx", "menu/mouse_slider.pcx");
		pItem->m_nX = 188;
		pItem->SetY(196);
		pItem->SetText(GetTableString(55));
		pItem->SetValue(g_pSettings->m_Group0a2c[5].GetFloat());
		pItem->SetToolTip(GetTableString(56));
		pItem->m_pfnChange = OnParticles;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[DETAILMENU_POLYGRIDS];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = g_pSettings->m_Group0a2c[1].GetFloat() != 0.0f;
		pItem->SetX(188);
		pItem->m_nY = 236;
		pItem->SetText(GetTableString(57));
		pItem->SetToolTip(GetTableString(58));
		pItem->m_pfnChange = OnPolyGrids;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[DETAILMENU_HEADBOB];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = (DBOOL)g_pSettings->m_Group0a2c[3].GetFloat();
		pItem->SetX(188);
		pItem->m_nY = 256;
		pItem->SetText(GetTableString(59));
		pItem->SetToolTip(GetTableString(60));
		pItem->m_pfnChange = OnHeadBob;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[DETAILMENU_WEAPONFX];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = (DBOOL)g_pSettings->m_Group0a2c[4].GetFloat();
		pItem->SetX(188);
		pItem->m_nY = 276;
		pItem->SetText(GetTableString(61));
		pItem->SetToolTip(GetTableString(62));
		pItem->m_pfnChange = OnWeaponFX;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[DETAILMENU_DX6];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = g_pSettings->IsOn(&g_pSettings->m_Group1be4[10]);
		pItem->SetX(188);
		pItem->m_nY = 296;
		pItem->SetText(GetTableString(63));
		pItem->SetToolTip(GetTableString(64));
		pItem->m_pfnChange = OnDx6;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[DETAILMENU_FOG];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = g_pSettings->IsOn(&g_pSettings->m_Group1be4[11]);
		pItem->SetX(188);
		pItem->m_nY = 316;
		pItem->SetText(GetTableString(65));
		pItem->SetToolTip(GetTableString(66));
		pItem->m_pfnChange = OnFog;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[DETAILMENU_TRIPLEBUF];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = g_pSettings->IsOn(&g_pSettings->m_Group1be4[8]);
		pItem->SetX(188);
		pItem->m_nY = 336;
		pItem->SetText(GetTableString(67));
		pItem->SetToolTip(GetTableString(54));
		pItem->m_pfnChange = OnTripleBuf;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[DETAILMENU_MULTITEX];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = g_pSettings->IsOn(&g_pSettings->m_Group1be4[15]);
		pItem->SetX(188);
		pItem->m_nY = 356;
		pItem->SetText(GetTableString(69));
		pItem->SetToolTip(GetTableString(70));
		pItem->m_pfnChange = OnMultiTex;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[DETAILMENU_OPTSURF];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = (DBOOL)g_pSettings->m_Group1be4[6].GetFloat();
		pItem->SetX(188);
		pItem->m_nY = 376;
		pItem->SetText(GetTableString(71));
		pItem->SetToolTip(GetTableString(72));
		pItem->m_pfnChange = OnOptSurf;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[DETAILMENU_LIGHTMAP];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = g_pSettings->IsOn(&g_pSettings->m_Group1be4[7]);
		pItem->SetX(188);
		pItem->m_nY = 396;
		pItem->SetText(GetTableString(73));
		pItem->SetToolTip(GetTableString(74));
		pItem->m_pfnChange = OnLightmap;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[DETAILMENU_ENVMAP];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = g_pSettings->IsOn(&g_pSettings->m_Group1be4[16]);
		pItem->SetX(188);
		pItem->m_nY = 416;
		pItem->SetText(GetTableString(75));
		pItem->SetToolTip(GetTableString(76));
		pItem->m_pfnChange = OnEnvMap;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[DETAILMENU_TEXTURESIZE];
		pItem->LoadList(GetTableString(548), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(50));
		pItem->AddOption(GetTableString(51));
		pItem->AddOption(GetTableString(52));
		if(g_pSettings->m_Group0a2c[7].GetFloat() >= 256.0f)
			pItem->SetValue(2);
		else if(g_pSettings->m_Group0a2c[7].GetFloat() >= 128.0f)
			pItem->SetValue(1);
		else
			pItem->SetValue(0);
		pItem->m_nX = 410;
		pItem->m_nY = 156;
		pItem->SetToolTip(GetTableString(549));
		pItem->m_pfnChange = OnTextureSize;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[DETAILMENU_FLASHBLEND];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = (DBOOL)g_pSettings->m_Group0a2c[6].GetFloat();
		pItem->SetX(410);
		pItem->m_nY = 196;
		pItem->SetText(GetTableString(227));
		pItem->SetToolTip(GetTableString(228));
		pItem->m_pfnChange = OnFlashblend;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[DETAILMENU_PORTALS];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = g_pSettings->IsOn(&g_pSettings->m_Group1be4[17]);
		pItem->SetX(410);
		pItem->m_nY = 216;
		pItem->SetText(GetTableString(604));
		pItem->SetToolTip(GetTableString(605));
		pItem->m_pfnChange = OnPortals;
	}

	m_pItems[DETAILMENU_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_pItems[DETAILMENU_BACK]->SetLeft(543);
	m_pItems[DETAILMENU_BACK]->SetTop(431);
	m_pItems[DETAILMENU_BACK]->SetToolTip(GetTableString(38));

	m_nButton = 0;
	SetDetail();
}


void DetailMenu::Term()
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


void DetailMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Draw(hDest);
}


void DetailMenu::Update()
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


bool DetailMenu::IsMouseOverItem()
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


bool DetailMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive)
	{
		// With the custom detail only, the player can change the other settings.
		if(nKey == VK_RETURN || (nKey == VK_LBUTTON && IsMouseOverItem()) ||
			((nKey == VK_LEFT || nKey == VK_RIGHT) && IsList(m_nButton) == true))
		{
			if(m_nButton != DETAILMENU_DETAIL && g_pSettings->m_Group0a2c[0].GetFloat() != 3.0f && m_nButton != DETAILMENU_BACK)
			{
				m_pMenuMgr->ShowMessage(GetTableString(508));
				return true;
			}
		}

		OnSliderKey(nKey, bFirst);
		OnListKey(nKey, bFirst);
		OnCheckBoxKey(nKey, bFirst);

		if(nKey == VK_ESCAPE || nKey == VK_RBUTTON)
		{
			if(g_bNewMode == true)
				m_pMenuMgr->ShowMessage(GetTableString(509));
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
			if(m_nButton == DETAILMENU_BACK)
			{
				if(g_bNewMode == true)
					m_pMenuMgr->ShowMessage(GetTableString(509));
				m_pMenuMgr->SetMenu(m_pParent);
				Term();
			}
		}
	}
	return true;
}


void DetailMenu::Start()
{
	if(m_bActive)
		m_nButton = 0;
}


void DetailMenu::OnSliderKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nSliders) / sizeof(g_nSliders[0])); i++)
	{
		if(g_nSliders[i] == m_nButton)
			m_pItems[g_nSliders[i]]->OnKey(nKey, bFirst);
	}
}


bool DetailMenu::OnListKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nLists) / sizeof(g_nLists[0])); i++)
	{
		if(g_nLists[i] == m_nButton && !m_pItems[g_nLists[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


bool DetailMenu::OnCheckBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nCheckBoxes) / sizeof(g_nCheckBoxes[0])); i++)
	{
		if(g_nCheckBoxes[i] == m_nButton && !m_pItems[g_nCheckBoxes[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


void DetailMenu::SetDetail()
{
	switch((int)g_pSettings->m_Group0a2c[0].GetFloat())
	{
		case 0:
			SetLow();
			break;
		case 1:
			SetMedium();
			break;
		case 2:
			SetHigh();
			break;
		default:
			ReadSettings();
			break;
	}
}


void DetailMenu::SetLow()
{
	g_pSettings->SetFloat(SETTINGS_DETAIL, 1, 0.0f);
	g_pSettings->SetFloat(SETTINGS_DETAIL, 3, 0.0f);
	g_pSettings->SetFloat(SETTINGS_DETAIL, 5, 0.25f);
	g_pSettings->SetFloat(SETTINGS_DETAIL, 6, 0.0f);
	g_pSettings->SetAndApply(SETTINGS_DISPLAY, 17, 0.0f);
	g_pSettings->SetAndApply(SETTINGS_DISPLAY, 7, 0.0f);
	g_pSettings->SetAndApply(SETTINGS_DISPLAY, 16, 0.0f);
	g_pSettings->SetAndApply(SETTINGS_DISPLAY, 10, 0.0f);
	ReadSettings();
}


void DetailMenu::SetMedium()
{
	g_pSettings->SetFloat(SETTINGS_DETAIL, 1, 1.0f);
	g_pSettings->SetFloat(SETTINGS_DETAIL, 3, 1.0f);
	g_pSettings->SetFloat(SETTINGS_DETAIL, 5, 0.5f);
	g_pSettings->SetFloat(SETTINGS_DETAIL, 6, 1.0f);
	g_pSettings->SetAndApply(SETTINGS_DISPLAY, 17, 1.0f);
	g_pSettings->SetAndApply(SETTINGS_DISPLAY, 7, 1.0f);
	g_pSettings->SetAndApply(SETTINGS_DISPLAY, 10, 1.0f);
	g_pSettings->SetAndApply(SETTINGS_DISPLAY, 16, 0.0f);
	ReadSettings();
}


void DetailMenu::SetHigh()
{
	g_pSettings->SetFloat(SETTINGS_DETAIL, 1, 1.0f);
	g_pSettings->SetFloat(SETTINGS_DETAIL, 3, 1.0f);
	g_pSettings->SetFloat(SETTINGS_DETAIL, 5, 0.75f);
	g_pSettings->SetFloat(SETTINGS_DETAIL, 6, 1.0f);
	g_pSettings->SetAndApply(SETTINGS_DISPLAY, 17, 1.0f);
	g_pSettings->SetAndApply(SETTINGS_DISPLAY, 7, 1.0f);
	g_pSettings->SetAndApply(SETTINGS_DISPLAY, 16, 1.0f);
	g_pSettings->SetAndApply(SETTINGS_DISPLAY, 10, 1.0f);
	ReadSettings();
}


void DetailMenu::ReadSettings()
{
	((MenuCheckBox*)m_pItems[DETAILMENU_POLYGRIDS])->SetChecked(g_pSettings->m_Group0a2c[1].GetFloat() != 0.0f);
	((MenuCheckBox*)m_pItems[DETAILMENU_HEADBOB])->SetChecked((DBOOL)g_pSettings->m_Group0a2c[3].GetFloat());
	((MenuCheckBox*)m_pItems[DETAILMENU_FLASHBLEND])->SetChecked((DBOOL)g_pSettings->m_Group0a2c[6].GetFloat());
	((MenuSlider*)m_pItems[DETAILMENU_PARTICLES])->SetValue(g_pSettings->m_Group0a2c[5].GetFloat() * 100.0f);
	((MenuCheckBox*)m_pItems[DETAILMENU_PORTALS])->SetChecked(g_pSettings->IsOn(&g_pSettings->m_Group1be4[17]));
	((MenuCheckBox*)m_pItems[DETAILMENU_LIGHTMAP])->SetChecked(g_pSettings->IsOn(&g_pSettings->m_Group1be4[7]));
	((MenuCheckBox*)m_pItems[DETAILMENU_ENVMAP])->SetChecked(g_pSettings->IsOn(&g_pSettings->m_Group1be4[16]));
	((MenuCheckBox*)m_pItems[DETAILMENU_DX6])->SetChecked(g_pSettings->IsOn(&g_pSettings->m_Group1be4[10]));
}


bool DetailMenu::IsList(int nItem)
{
	for(int i=0; i < (int)(sizeof(g_nLists) / sizeof(g_nLists[0])); i++)
	{
		if(g_nLists[i] == nItem)
			return true;
	}
	return false;
}
