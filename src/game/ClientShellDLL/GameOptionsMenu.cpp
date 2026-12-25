// GameOptionsMenu.cpp -- the settings of the game.
//
// cshell.dll 0x200129d0 to 0x200132b0. The names are ours.

#include "GameOptionsMenu.h"
#include "MenuCheckBox.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "MenuSlider.h"
#include "Settings.h"
#include "StringTable.h"

// The menu that is open: the functions of the controls use it. 0x20128164
static GameOptionsMenu	*g_pGameOptionsMenu = 0;

static int	g_nCheckBoxes[] = {GAMEOPT_SPEECH, GAMEOPT_SUBTITLES};
static int	g_nSliders[] = {GAMEOPT_HINTTIME};


// 0x200129d0
static void OnHintTime(MenuSlider *pSlider)
{
	g_pSettings->SetFloat(SETTINGS_GAME, 3, (pSlider->m_fValue / 100.0f) * 10.0f);
}


// 0x20012a00
static void OnSpeech(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_GAME, 4, pCheckBox->m_bChecked);
}


// 0x20012a30
static void OnSubtitles(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_GAME, 5, pCheckBox->m_bChecked);
}


GameOptionsMenu::GameOptionsMenu()
{
	m_nButton = 0;
	m_nItems = NUM_GAMEOPT_ITEMS;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
}


GameOptionsMenu::~GameOptionsMenu()
{
	GameOptionsMenu::Term();
}


void GameOptionsMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
}


void GameOptionsMenu::Load()
{
	g_pGameOptionsMenu = this;
	Term();
	Menu::Load();

	m_pItems[GAMEOPT_HINTTIME] = new MenuSlider;
	m_pItems[GAMEOPT_SPEECH] = new MenuCheckBox;
	m_pItems[GAMEOPT_SUBTITLES] = new MenuCheckBox;
	m_pItems[GAMEOPT_BACK] = new MenuControl;

	for(int i=0; i < NUM_GAMEOPT_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	{
		MenuSlider *pItem = (MenuSlider*)m_pItems[GAMEOPT_HINTTIME];
		pItem->LoadPictures("menu/mouse_sliderbar.pcx", "menu/mouse_slider.pcx");
		pItem->m_nX = 188;
		pItem->SetY(176);
		pItem->SetText(GetTableString(88));
		pItem->SetValue(g_pSettings->m_Group0444[3].GetFloat() * 10.0f);
		pItem->SetToolTip(GetTableString(89));
		pItem->m_pfnChange = OnHintTime;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[GAMEOPT_SPEECH];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = (DBOOL)g_pSettings->m_Group0444[4].GetFloat();
		pItem->SetX(188);
		pItem->m_nY = 216;
		pItem->SetText(GetTableString(90));
		pItem->SetToolTip(GetTableString(91));
		pItem->m_pfnChange = OnSpeech;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[GAMEOPT_SUBTITLES];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = (DBOOL)g_pSettings->m_Group0444[5].GetFloat();
		pItem->SetX(188);
		pItem->m_nY = 236;
		pItem->SetText(GetTableString(92));
		pItem->SetToolTip(GetTableString(93));
		pItem->m_pfnChange = OnSubtitles;
	}

	m_pItems[GAMEOPT_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_pItems[GAMEOPT_BACK]->SetLeft(543);
	m_pItems[GAMEOPT_BACK]->SetTop(431);
	m_pItems[GAMEOPT_BACK]->SetToolTip(GetTableString(38));

	m_nButton = 0;
}


void GameOptionsMenu::Term()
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


void GameOptionsMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Draw(hDest);
}


void GameOptionsMenu::Update()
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


bool GameOptionsMenu::IsMouseOverItem()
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


bool GameOptionsMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive)
	{
		OnSliderKey(nKey, bFirst);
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
			if(m_nButton == GAMEOPT_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				Term();
			}
		}
	}
	return true;
}


void GameOptionsMenu::Start()
{
	if(m_bActive)
		m_nButton = 0;
}


bool GameOptionsMenu::OnCheckBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nCheckBoxes) / sizeof(g_nCheckBoxes[0])); i++)
	{
		if(g_nCheckBoxes[i] == m_nButton && !m_pItems[g_nCheckBoxes[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


void GameOptionsMenu::OnSliderKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nSliders) / sizeof(g_nSliders[0])); i++)
	{
		if(g_nSliders[i] == m_nButton)
			m_pItems[g_nSliders[i]]->OnKey(nKey, bFirst);
	}
}
