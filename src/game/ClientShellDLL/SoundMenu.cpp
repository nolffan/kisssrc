// SoundMenu.cpp -- the settings of the sound.
//
// cshell.dll 0x20006e40 to 0x200080b0. The names are ours.

#include "SoundMenu.h"
#include "MenuCheckBox.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "MenuOptionList.h"
#include "MenuSlider.h"
#include "MusicMgr.h"
#include "OtherParts.h"
#include "Settings.h"
#include "StringTable.h"

static int	g_nLists[] = {SOUNDMENU_MUSICTYPE, SOUNDMENU_PROVIDER, SOUNDMENU_UNKNOWN6};
static int	g_nCheckBoxes[] = {SOUNDMENU_MUSIC, SOUNDMENU_SOUND};
static int	g_nSliders[] = {SOUNDMENU_MUSICVOLUME, SOUNDMENU_SOUNDVOLUME};

// The names of the providers of 3D sound.
static int	g_nProviders[] = {29, 30, 656, 31};


// Nothing uses it. 0x20006e40
void OnMusicType(MenuOptionList *pList)
{
	if(pList->m_nValue == 0)
		g_pSettings->SetText(SETTINGS_MUSIC, 2, "DirectMusic");
	else if(pList->m_nValue == 1)
		g_pSettings->SetText(SETTINGS_MUSIC, 2, "Redbook");
}


// 0x20006e80
static void OnProvider(MenuOptionList *pList)
{
	char *pText = pList->m_Options.GetText(pList->m_nValue);

	if(stricmp(pText, GetTableString(29)) == 0)
		g_pSettings->SetFloat(SETTINGS_SOUND, 3, 0.0f);
	else if(stricmp(pText, GetTableString(30)) == 0)
		g_pSettings->SetFloat(SETTINGS_SOUND, 3, 1.0f);
	else if(stricmp(pText, GetTableString(31)) == 0)
		g_pSettings->SetFloat(SETTINGS_SOUND, 3, 4.0f);
	else if(stricmp(pText, GetTableString(656)) == 0)
		g_pSettings->SetFloat(SETTINGS_SOUND, 3, 3.0f);
}


// The number of a provider in the list. 0x20006f60
static int FindProvider(char *pName)
{
	for(int i=0; i < (int)(sizeof(g_nProviders) / sizeof(g_nProviders[0])); i++)
	{
		if(stricmp(GetTableString(g_nProviders[i]), pName) == 0)
			return i;
	}
	return 0;
}


// The text for a value of 3DSoundProvider. 0x20006fa0
static int GetProviderText(int nProvider)
{
	if(nProvider == 1)
		return 30;
	if(nProvider == 3)
		return 656;
	return nProvider == 4 ? 31 : 29;
}


// 0x20006fd0
static void OnMusicVolume(MenuSlider *pSlider)
{
	float fVolume = pSlider->m_fValue;
	g_pSettings->SetFloat(SETTINGS_MUSIC, 1, fVolume);
	g_pMusicMgr->SetMasterVolume((int)fVolume);
}


// 0x20007010
static void OnSoundVolume(MenuSlider *pSlider)
{
	g_pSettings->SetFloat(SETTINGS_SOUND, 1, pSlider->GetValue());
	g_pSoundStart->SetVolume((int)g_pSettings->m_Group0d74[1].GetFloat());
}


// 0x20007080
static void OnMusic(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_MUSIC, 0, !pCheckBox->m_bChecked);
	if(!g_pSettings->IsOn(&g_pSettings->m_Group135c[0]))
	{
		g_pMusicMgr->Init();
		if(IsMenuMusicOn())
		{
			g_pMusicMgr->LoadSong("menu", 2);
			g_pMusicMgr->Play("menu");
		}
		g_pMusicMgr->SetVolume(1);
	}
	else if(g_pSettings->IsOn(&g_pSettings->m_Group135c[0]))
		g_pMusicMgr->Term();
}


// 0x200071b0
static void OnSound(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_SOUND, 0, !pCheckBox->m_bChecked);
	if(g_pSettings->IsOn(&g_pSettings->m_Group0d74[0]) && g_pSoundStart->m_bInit == true)
		g_pSoundStart->Term();
	else if(!g_pSettings->IsOn(&g_pSettings->m_Group0d74[0]) && !g_pSoundStart->m_bInit)
		g_pSoundStart->Init();
}


SoundMenu::SoundMenu()
{
	m_nButton = 0;
	m_nItems = NUM_SOUNDMENU_ITEMS;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
}


SoundMenu::~SoundMenu()
{
	SoundMenu::Term();
}


void SoundMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
}


void SoundMenu::Load()
{
	Term();
	Menu::Load();

	m_pItems[SOUNDMENU_MUSIC] = new MenuCheckBox;
	m_pItems[SOUNDMENU_MUSICTYPE] = new MenuOptionList;
	m_pItems[SOUNDMENU_MUSICVOLUME] = new MenuSlider;
	m_pItems[SOUNDMENU_SOUND] = new MenuCheckBox;
	m_pItems[SOUNDMENU_SOUNDVOLUME] = new MenuSlider;
	m_pItems[SOUNDMENU_PROVIDER] = new MenuOptionList;
	m_pItems[SOUNDMENU_UNKNOWN6] = new MenuOptionList;
	m_pItems[SOUNDMENU_BACK] = new MenuControl;

	for(int i=0; i < NUM_SOUNDMENU_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[SOUNDMENU_MUSIC];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = !g_pSettings->IsOn(&g_pSettings->m_Group135c[0]);
		pItem->SetX(188);
		pItem->m_nY = 136;
		pItem->SetText(GetTableString(16));
		pItem->SetToolTip(GetTableString(17));
		pItem->m_pfnChange = OnMusic;
	}

	{
		MenuSlider *pItem = (MenuSlider*)m_pItems[SOUNDMENU_MUSICVOLUME];
		pItem->LoadPictures("menu/mouse_sliderbar.pcx", "menu/mouse_slider.pcx");
		pItem->m_nX = 188;
		pItem->SetY(156);
		pItem->SetText(GetTableString(18));
		pItem->SetValue((float)(int)g_pSettings->m_Group135c[1].GetFloat());
		pItem->SetToolTip(GetTableString(19));
		pItem->m_pfnChange = OnMusicVolume;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[SOUNDMENU_SOUND];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = !g_pSettings->IsOn(&g_pSettings->m_Group0d74[0]);
		pItem->SetX(188);
		pItem->m_nY = 256;
		pItem->SetText(GetTableString(24));
		pItem->SetToolTip(GetTableString(25));
		pItem->m_pfnChange = OnSound;
	}

	{
		MenuSlider *pItem = (MenuSlider*)m_pItems[SOUNDMENU_SOUNDVOLUME];
		pItem->LoadPictures("menu/mouse_sliderbar.pcx", "menu/mouse_slider.pcx");
		pItem->m_nX = 188;
		pItem->SetY(276);
		pItem->SetText(GetTableString(26));
		pItem->SetValue((float)(int)g_pSettings->m_Group0d74[1].GetFloat());
		pItem->SetToolTip(GetTableString(27));
		pItem->m_pfnChange = OnSoundVolume;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[SOUNDMENU_PROVIDER];
		pItem->LoadList(GetTableString(28), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		for(int j=0; j < (int)(sizeof(g_nProviders) / sizeof(g_nProviders[0])); j++)
			pItem->AddOption(GetTableString(g_nProviders[j]));
		pItem->SetValue(FindProvider(GetTableString(GetProviderText((int)g_pSettings->m_Group0d74[3].GetFloat()))));
		pItem->m_nX = 188;
		pItem->m_nY = 316;
		pItem->SetToolTip(GetTableString(33));
		pItem->m_pfnChange = OnProvider;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[SOUNDMENU_UNKNOWN6];
		pItem->LoadList(GetTableString(34), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		pItem->AddOption(GetTableString(35));
		pItem->AddOption(GetTableString(36));
		pItem->SetValue(1);
		pItem->m_nX = 188;
		pItem->m_nY = 356;
		pItem->SetToolTip(GetTableString(37));
		pItem->m_pfnChange = OnProvider;
	}

	m_pItems[SOUNDMENU_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_pItems[SOUNDMENU_BACK]->SetLeft(543);
	m_pItems[SOUNDMENU_BACK]->SetTop(431);
	m_pItems[SOUNDMENU_BACK]->SetToolTip(GetTableString(38));

	m_nButton = 0;
}


void SoundMenu::Term()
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


void SoundMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Draw(hDest);
}


void SoundMenu::Update()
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


bool SoundMenu::IsMouseOverItem()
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


bool SoundMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive)
	{
		OnListKey(nKey, bFirst);
		OnCheckBoxKey(nKey, bFirst);
		OnSliderKey(nKey, bFirst);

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
			if(m_nButton == SOUNDMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				Term();
			}
		}
	}
	return true;
}


void SoundMenu::Start()
{
	if(m_bActive)
		m_nButton = 0;
}


bool SoundMenu::OnListKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nLists) / sizeof(g_nLists[0])); i++)
	{
		if(g_nLists[i] == m_nButton && !m_pItems[g_nLists[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


bool SoundMenu::OnCheckBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nCheckBoxes) / sizeof(g_nCheckBoxes[0])); i++)
	{
		if(g_nCheckBoxes[i] == m_nButton && !m_pItems[g_nCheckBoxes[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


void SoundMenu::OnSliderKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nSliders) / sizeof(g_nSliders[0])); i++)
	{
		if(g_nSliders[i] == m_nButton)
			m_pItems[g_nSliders[i]]->OnKey(nKey, bFirst);
	}
}
