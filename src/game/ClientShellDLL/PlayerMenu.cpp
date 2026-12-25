// PlayerMenu.cpp -- the screen with the player of the network games.
//
// cshell.dll 0x20027710 to 0x20029b20. The names are ours.

#include <stdio.h>
#include "PlayerMenu.h"
#include "ConVar.h"
#include "DisplayMgr.h"
#include "MenuCheckBox.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuEditBox.h"
#include "MenuMgr.h"
#include "MenuOptionList.h"
#include "MenuSlider.h"
#include "MouseCamera.h"
#include "ObjectCreate.h"
#include "OtherParts.h"
#include "Random.h"
#include "RenderList.h"
#include "SceneLight.h"
#include "Settings.h"
#include "StringTable.h"

// The menu that is open: the functions of the controls use it. 0x2012861c
static PlayerMenu	*g_pPlayerMenu = 0;

static int	g_nSliders[] = {PLAYERMENU_HUE, PLAYERMENU_LIGHT};
static int	g_nLists[] = {PLAYERMENU_CHARACTER, PLAYERMENU_TITLECOLOR, PLAYERMENU_RATE};
static int	g_nCheckBoxes[] = {PLAYERMENU_PREDICTION, PLAYERMENU_LIMITFPS, PLAYERMENU_ROTATE, PLAYERMENU_LIGHTS};
static int	g_nEditBoxes[] = {PLAYERMENU_NAME, PLAYERMENU_TITLE};

// The rates of updates for the types of connection.
static char	*s_pRateNames[] = {"High Ping Modem", "28.8k/56k Modem", "Cable/DSL", "T1", "LAN"};	// 0x2010b688
static int	s_nRates[] = {3, 6, 10, 15, 20};		// 0x2010b69c

#define NUM_RATES	((int)(sizeof(s_nRates) / sizeof(s_nRates[0])))

static char	*s_pCharacterNames[] = {"The Starbearer", "The Beast King", "The Celestial", "The Demon"};	// 0x20118a6c
static char	*s_pTitleColors[] = {"Earth", "Wind", "Fire", "Water", "Alpha", "Beta", "Gamma", "Epsilon"};	// 0x20118a2c

// What the screen changes. Apply writes it to the settings.
static bool		s_bLights;				// 0x20128590
static bool		s_bRotate;				// 0x20128591
static DBYTE	s_nTitleColor;			// 0x20128592
static float	s_fOldLight;			// 0x20128594
static float	s_fLight;				// 0x20128598
static float	s_fOldHue;				// 0x2012859c
static float	s_fHue;					// 0x201285a0
static char		s_Title[0x41];			// 0x201285a4
static char		s_Name[0x21];			// 0x201285e8
static DVector	s_vViewPos(0.0f, 0.0f, 0.0f);	// 0x20128610

#define VIEW_FLAGS	0xfc040000


// 0x20027740
static int GetRateIndex()
{
	int nRate = (int)GetVarFloat("UpdateRate");

	for(int i=0; i < NUM_RATES; i++)
	{
		if(s_nRates[i] == nRate)
			return i;
		if(s_nRates[i] > nRate)
			return i > 0 ? i-1 : 0;
	}
	return NUM_RATES-1;
}


// 0x200277a0
static void OnName(MenuEditBox *pBox)
{
	strncpy(s_Name, pBox->m_Text, sizeof(s_Name)-1);
	s_Name[sizeof(s_Name)-1] = 0;
}


// 0x200277d0
static void OnHue(MenuSlider *pSlider)
{
	s_fHue = pSlider->GetValue();
}


// 0x200277f0
static void OnLight(MenuSlider *pSlider)
{
	s_fLight = (pSlider->m_fValue / 100.0f) * 1.8f + 0.2f;
}


// 0x20027820
static void OnTitle(MenuEditBox *pBox)
{
	strncpy(s_Title, pBox->m_Text, sizeof(s_Title)-1);
	s_Title[sizeof(s_Title)-1] = 0;
}


// 0x20027850
static void OnCharacter(MenuOptionList *pList)
{
	int nCharacter = pList->m_nValue;
	if(nCharacter < 0 || nCharacter > 4)
		nCharacter = 0;
	g_pSettings->SetFloat(SETTINGS_PLAYER, 5, (float)nCharacter);
	g_pPlayerMenu->ReloadView();
}


// 0x200278a0
static void OnTitleColor(MenuOptionList *pList)
{
	int nColor = pList->m_nValue;
	if(nColor < 0 || nColor > 8)
		nColor = 0;
	s_nTitleColor = (DBYTE)nColor;
}


// 0x200278c0
static void OnRate(MenuOptionList *pList)
{
	int nRate = pList->m_nValue;
	if(nRate < 0 || nRate >= NUM_RATES)
		nRate = 0;
	g_pSettings->SetFloat(SETTINGS_SERVER, 22, (float)s_nRates[nRate]);
}


// 0x200278f0
static void OnRotate(MenuCheckBox *pCheckBox)
{
	s_bRotate = pCheckBox->m_bChecked;
}


// 0x20027910
static void OnLights(MenuCheckBox *pCheckBox)
{
	s_bLights = pCheckBox->m_bChecked;
}


// 0x20027930
static void OnLimitFPS(MenuCheckBox *pCheckBox)
{
	if(pCheckBox->m_bChecked)
		g_pCommonLT->RunConsoleString("MaxFPS 30");
	else
		g_pCommonLT->RunConsoleString("MaxFPS 0");
}


// 0x20027960
static void OnPrediction(MenuCheckBox *pCheckBox)
{
	char sText[16];

	g_pSettings->SetFloat(SETTINGS_PLAYER, 6, (float)(DBOOL)(pCheckBox->m_bChecked != 0));
	sprintf(sText, "%f", pCheckBox->m_bChecked ? 1.0f : 0.0f);
	g_pCommonLT->SetConVar("prediction", sText);
}


PlayerMenu::PlayerMenu()
{
	m_nButton = 0;
	m_nItems = NUM_PLAYERMENU_ITEMS;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
	m_pCamera = 0;
	m_pObjects = 0;
	m_pLights = 0;
	m_pView = 0;
	s_bRotate = false;
	s_bLights = false;
	m_bFogOff = false;
}


PlayerMenu::~PlayerMenu()
{
	PlayerMenu::Term();
}


void PlayerMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
}


void PlayerMenu::Load()
{
	g_pPlayerMenu = this;
	Menu::Load();

	ReadSettings();

	m_pItems[PLAYERMENU_NAME] = new MenuEditBox;
	m_pItems[PLAYERMENU_TITLE] = new MenuEditBox;
	m_pItems[PLAYERMENU_HUE] = new MenuSlider;
	m_pItems[PLAYERMENU_LIGHT] = new MenuSlider;
	m_pItems[PLAYERMENU_CHARACTER] = new MenuOptionList;
	m_pItems[PLAYERMENU_TITLECOLOR] = new MenuOptionList;
	m_pItems[PLAYERMENU_ROTATE] = new MenuCheckBox;
	m_pItems[PLAYERMENU_LIGHTS] = new MenuCheckBox;
	m_pItems[PLAYERMENU_PREDICTION] = new MenuCheckBox;
	m_pItems[PLAYERMENU_RATE] = new MenuOptionList;
	m_pItems[PLAYERMENU_LIMITFPS] = new MenuCheckBox;
	m_pItems[PLAYERMENU_BACK] = new MenuControl;

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	{
		MenuEditBox *pItem = (MenuEditBox*)m_pItems[PLAYERMENU_NAME];
		pItem->LoadBox(GetTableString(250), g_pSettings->m_Group1110[0].m_Text, m_pMenuMgr, 214, EDITBOX_ALL, false);
		pItem->m_nX = 188;
		pItem->m_nY = 424;
		pItem->SetToolTip(GetTableString(242));
		pItem->m_pfnChange = OnName;
	}

	{
		MenuEditBox *pItem = (MenuEditBox*)m_pItems[PLAYERMENU_TITLE];
		pItem->LoadBox(GetTableString(251), g_pSettings->m_Group1110[1].m_Text, m_pMenuMgr, 214, EDITBOX_ALL, false);
		pItem->m_nX = 188;
		pItem->m_nY = 442;
		pItem->SetToolTip(GetTableString(243));
		pItem->m_pfnChange = OnTitle;
	}

	{
		MenuSlider *pItem = (MenuSlider*)m_pItems[PLAYERMENU_HUE];
		pItem->LoadPictures("menu/mouse_sliderbar.pcx", "menu/mouse_slider.pcx");
		pItem->m_nX = 410;
		pItem->SetY(136);
		pItem->SetText(GetTableString(252));
		pItem->SetValue(s_fHue);
		pItem->SetToolTip(GetTableString(244));
		pItem->m_pfnChange = OnHue;
	}

	{
		MenuSlider *pItem = (MenuSlider*)m_pItems[PLAYERMENU_LIGHT];
		pItem->LoadPictures("menu/mouse_sliderbar.pcx", "menu/mouse_slider.pcx");
		pItem->m_nX = 410;
		pItem->SetY(172);
		pItem->SetText(GetTableString(253));
		float fLight = (s_fLight - 0.2f) / 1.8f;
		pItem->SetValue(fLight * 100.0f);
		pItem->SetToolTip(GetTableString(245));
		pItem->m_pfnChange = OnLight;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[PLAYERMENU_CHARACTER];
		pItem->LoadList(GetTableString(254), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		for(int i=0; i < (int)(sizeof(s_pCharacterNames) / sizeof(s_pCharacterNames[0])); i++)
			pItem->AddOption(s_pCharacterNames[i]);
		int nCharacter = (int)g_pSettings->m_Group1110[5].GetFloat();
		if(nCharacter >= 4 || nCharacter < 0)
			nCharacter = 0;
		pItem->SetValue((DBYTE)nCharacter);
		pItem->m_nX = 410;
		pItem->m_nY = 208;
		pItem->SetToolTip(GetTableString(246));
		pItem->m_pfnChange = OnCharacter;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[PLAYERMENU_TITLECOLOR];
		pItem->LoadList(GetTableString(255), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		for(int i=0; i < (int)(sizeof(s_pTitleColors) / sizeof(s_pTitleColors[0])); i++)
			pItem->AddOption(s_pTitleColors[i]);
		DBYTE nColor = (DBYTE)g_pSettings->m_Group1110[4].GetFloat();
		if(nColor >= 8)
			nColor = 0;
		pItem->SetValue(nColor);
		pItem->m_nX = 410;
		pItem->m_nY = 248;
		pItem->SetToolTip(GetTableString(247));
		pItem->m_pfnChange = OnTitleColor;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[PLAYERMENU_PREDICTION];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = g_pSettings->m_Group1110[6].GetFloat() != 0.0f;
		pItem->SetX(410);
		pItem->m_nY = 304;
		pItem->SetText(GetTableString(615));
		pItem->SetToolTip(GetTableString(616));
		pItem->m_pfnChange = OnPrediction;
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[PLAYERMENU_RATE];
		pItem->LoadList(GetTableString(617), "menu/optscroll_left", "menu/optscroll_right", 214, 18);
		for(int i=0; i < NUM_RATES; i++)
			pItem->AddOption(s_pRateNames[i]);
		pItem->SetValue(GetRateIndex());
		pItem->m_nX = 410;
		pItem->m_nY = 324;
		pItem->SetToolTip(GetTableString(618));
		pItem->m_pfnChange = OnRate;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[PLAYERMENU_LIMITFPS];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = IsVarOn("MaxFPS");
		pItem->SetX(410);
		pItem->m_nY = 370;
		pItem->SetText("Limit Frame Rate");
		pItem->SetToolTip("Limiting the framerate can help modem performance.");
		pItem->m_pfnChange = OnLimitFPS;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[PLAYERMENU_ROTATE];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = s_bRotate;
		pItem->SetX(410);
		pItem->m_nY = 390;
		pItem->SetText(GetTableString(256));
		pItem->SetToolTip(GetTableString(248));
		pItem->m_pfnChange = OnRotate;
	}

	{
		MenuCheckBox *pItem = (MenuCheckBox*)m_pItems[PLAYERMENU_LIGHTS];
		pItem->LoadPictures("menu/checkbox_checked.pcx", "menu/checkbox_unchecked.pcx");
		pItem->m_bChecked = s_bLights;
		pItem->SetX(410);
		pItem->m_nY = 408;
		pItem->SetText(GetTableString(257));
		pItem->SetToolTip(GetTableString(249));
		pItem->m_pfnChange = OnLights;
	}

	m_pItems[PLAYERMENU_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_pItems[PLAYERMENU_BACK]->m_nX = 543;
	m_pItems[PLAYERMENU_BACK]->m_nY = 431;
	m_pItems[PLAYERMENU_BACK]->SetToolTip(GetTableString(38));

	m_nButton = 0;
	if(LoadView() == true)
	{
		if(m_pCamera)
		{
			delete m_pCamera;
			m_pCamera = 0;
		}

		m_pCamera = new MouseCamera;
		if(m_pCamera && m_pCamera->InitObject(m_pView->m_hObject, 190, 138, 210, 262) == true)
		{
			m_pCamera->m_fYaw = 3.14159274f;
			m_pCamera->SetDistance(150.0f);
			if(m_pLights)
			{
				delete m_pLights;
				m_pLights = 0;
			}

			m_pObjects = new RenderList(29);
			m_pLights = new SceneLights;
			if(m_pLights)
				m_pLights->Add(SCENELIGHT_GRAY, m_pCamera->m_hCamera, 0, 1024.0f, false);
		}
		else
			FreeView();
	}

	m_fFog = GetVarFloat("FogEnable");
	m_fFarZ = GetVarFloat("FarZ");
	g_pCommonLT->RunConsoleString("FogEnable 0");
	g_pCommonLT->RunConsoleString("FarZ 10000");
	m_bFogOff = true;
}


void PlayerMenu::Term()
{
	char sText[64];

	Menu::Term();

	for(int i=0; i < m_nItems; i++)
	{
		if(m_pItems[i])
		{
			m_pItems[i]->Term();
			delete m_pItems[i];
			m_pItems[i] = 0;
		}
	}

	FreeLights();
	FreeCamera();
	if(m_pObjects)
	{
		delete m_pObjects;
		m_pObjects = 0;
	}
	FreeView();

	if(m_bFogOff == true)
	{
		_snprintf(sText, sizeof(sText)-1, "FogEnable %.2f", m_fFog);
		g_pCommonLT->RunConsoleString(sText);
		_snprintf(sText, sizeof(sText)-1, "FarZ %.2f", m_fFarZ);
		g_pCommonLT->RunConsoleString(sText);
		m_bFogOff = false;
	}
}


void PlayerMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	bool bClear = m_pDisplay->m_bClear == true;

	if(m_pLights->m_nTypes[0] == SCENELIGHT_GRAY)
	{
		if(s_bLights == true)
			m_pLights->Get(0)->SetMove(0, 0);
		else
		{
			HLOCALOBJ hCamera = m_pCamera->m_hCamera;
			m_pLights->Get(0)->SetMove(LIGHTMOVE_WITH, hCamera);
		}
	}

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Draw(hDest);

	if(bClear == true)
		m_pMenuMgr->DrawFrame(hDest, 189, 137, 212, 264);

	m_pCamera->Update();
	if(s_bRotate == true)
	{
		if(!m_pCamera->m_bUsed)
		{
			DRotation rRot;
			g_pClientDE->GetObjectRotation(m_pView->m_hObject, &rRot);
			g_pClientDE->EulerRotateY(&rRot, g_pClientDE->GetFrameTime() * 0.52359879f);
			g_pClientDE->SetObjectRotation(m_pView->m_hObject, &rRot);
		}
		else
		{
			float fUsedTime = m_pCamera->m_fUsedTime;
			if(g_pClientDE->GetTime() - fUsedTime > 5.0f)
				m_pCamera->m_bUsed = false;
		}
	}

	g_pClientDE->EndOptimized2D();
	if(m_pLights)
		m_pLights->Update(g_pClientDE->GetFrameTime());
	if(m_pView)
	{
		if(s_fOldHue != s_fHue || s_fOldLight != s_fLight)
		{
			HueToColor(s_fHue, s_fLight, &m_pView->m_vColor);
			m_pView->SetColor(&m_pView->m_vColor);
			s_fOldHue = s_fHue;
			s_fOldLight = s_fLight;
		}
		m_pView->Update();
		DrawView();
	}
	g_pClientDE->StartOptimized2D();
}


void PlayerMenu::Update()
{
	if(!m_bActive)
		return;

	if(m_pCamera->m_bRotate == true || m_pCamera->m_bZoom == true)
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


bool PlayerMenu::IsMouseOverItem()
{
	int x = (int)m_pCursor->m_fX;
	int y = (int)m_pCursor->m_fY;

	for(int i=0; i < m_nItems; i++)
	{
		if(m_pItems[i] && m_pItems[i]->IsInside(x, y) == true)
			return true;
	}
	return false;
}


void PlayerMenu::OnSliderKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nSliders) / sizeof(g_nSliders[0])); i++)
	{
		if(g_nSliders[i] == m_nButton)
			m_pItems[g_nSliders[i]]->OnKey(nKey, bFirst);
	}
}


void PlayerMenu::OnListKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nLists) / sizeof(g_nLists[0])); i++)
	{
		if(g_nLists[i] == m_nButton)
			m_pItems[g_nLists[i]]->OnKey(nKey, bFirst);
	}
}


// A box that the player edits gets each key.
bool PlayerMenu::OnEditBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nEditBoxes) / sizeof(g_nEditBoxes[0])); i++)
	{
		MenuEditBox *pBox = (MenuEditBox*)m_pItems[g_nEditBoxes[i]];
		if(pBox && pBox->m_bEditing == true && !pBox->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


bool PlayerMenu::OnCheckBoxKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nCheckBoxes) / sizeof(g_nCheckBoxes[0])); i++)
	{
		if(g_nCheckBoxes[i] == m_nButton && !m_pItems[g_nCheckBoxes[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


bool PlayerMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive)
	{
		if(m_pCamera->OnKey(nKey, m_pCursor) == true)
		{
			m_pCamera->m_fUsedTime = g_pClientDE->GetTime();
			return true;
		}

		if(OnEditBoxKey(nKey, bFirst) == true)
			return true;
		OnSliderKey(nKey, bFirst);
		OnListKey(nKey, bFirst);
		OnCheckBoxKey(nKey, bFirst);

		if(nKey == VK_SPACE)
		{
			DDWORD dwFlags = g_pClientDE->GetObjectFlags(m_pView->m_hObject);
			if(dwFlags & FLAG_MODELGOURAUDSHADE)
			{
				g_pClientDE->SetObjectColor(m_pView->m_hObject, 0.5f, 0.5f, 0.5f, 1.0f);
				dwFlags &= ~FLAG_MODELGOURAUDSHADE;
			}
			else
			{
				g_pClientDE->SetObjectColor(m_pView->m_hObject, 0.0f, 0.0f, 0.0f, 1.0f);
				dwFlags |= FLAG_MODELGOURAUDSHADE;
			}
			g_pClientDE->SetObjectFlags(m_pView->m_hObject, dwFlags);
			return true;
		}

		if(nKey == VK_ESCAPE)
		{
			m_pMenuMgr->SetMenu(m_pParent);
			Apply();
			return true;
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
		else if((nKey == VK_RETURN || nKey == VK_LBUTTON) && IsMouseOverItem())
		{
			m_pItems[m_nButton]->OnClick(true);
			if(m_nButton == PLAYERMENU_NAME || m_nButton == PLAYERMENU_TITLE)
			{
				for(int i=0; i < (int)(sizeof(g_nEditBoxes) / sizeof(g_nEditBoxes[0])); i++)
					((MenuEditBox*)m_pItems[g_nEditBoxes[i]])->StopEdit();
				((MenuEditBox*)m_pItems[m_nButton])->StartEdit();
			}
			else if(m_nButton == PLAYERMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				Apply();
			}
			else
				m_pMenuMgr->m_pCurrent->Start();
			return true;
		}
	}
	return true;
}


void PlayerMenu::Start()
{
	m_nButton = 0;
}


inline void SaveFloat(int nSetting, float f)
{
	g_pSettings->SetFloat(SETTINGS_PLAYER, nSetting, f);
}


inline void SaveByte(int nSetting, DBYTE n)
{
	g_pSettings->SetFloat(SETTINGS_PLAYER, nSetting, (float)n);
}


void PlayerMenu::Apply()
{
	SaveSettings();
	Term();
}


void PlayerMenu::SaveSettings()
{
	g_pSettings->SetText(SETTINGS_PLAYER, 0, s_Name);
	g_pSettings->SetText(SETTINGS_PLAYER, 1, s_Title);
	SaveFloat(2, s_fHue);
	SaveFloat(3, s_fLight);
	SaveByte(4, s_nTitleColor);
}


void PlayerMenu::ReadSettings()
{
	strncpy(s_Name, g_pSettings->m_Group1110[0].m_Text, sizeof(s_Name)-1);
	s_Name[sizeof(s_Name)-1] = 0;
	strncpy(s_Title, g_pSettings->m_Group1110[1].m_Text, sizeof(s_Title)-1);
	s_Title[sizeof(s_Title)-1] = 0;
	s_fHue = g_pSettings->m_Group1110[2].GetFloat();
	s_fLight = g_pSettings->m_Group1110[3].GetFloat();
	s_nTitleColor = (DBYTE)g_pSettings->m_Group1110[4].GetFloat();
}


bool PlayerMenu::CreateBody(int nCharacter)
{
	ObjectCreate create;
	char *pModel, *pSkin;

	GetCharacterFiles(nCharacter, &pModel, &pSkin, true);
	create.m_pStruct->m_ObjectType = OT_MODEL;
	create.SetFilename(pModel);
	create.SetSkinName(pSkin);
	*create.m_pFlags = FLAG_VISIBLE | FLAG_MODELGOURAUDSHADE;
	m_pView->m_hObject = CreateObject(&create);
	if(!m_pView->m_hObject)
		return false;

	g_pClientDE->SetObjectPos(m_pView->m_hObject, &s_vViewPos);
	HMODELANIM hAnim = g_pClientDE->GetAnimIndex(m_pView->m_hObject, "Stand");
	g_pClientDE->SetModelAnimation(m_pView->m_hObject, hAnim);
	g_pClientDE->SetModelLooping(m_pView->m_hObject, DTRUE);
	return true;
}


bool PlayerMenu::LoadView()
{
	FreeView();

	m_pView = new PlayerView;
	if(!m_pView)
		return false;

	int nCharacter = (int)g_pSettings->m_Group1110[5].GetFloat();
	CreateBody(nCharacter);
	if(!m_pView->m_hObject)
	{
		FreeView();
		return false;
	}

	g_pClientDE->SetObjectUserFlags(m_pView->m_hObject, VIEW_FLAGS);
	m_pView->m_nCharacter = nCharacter;
	m_pView->m_nID = g_NetClient.m_nID - 1;
	m_pView->m_fYaw = 0.0f;
	m_pView->m_fPitch = 0.0f;
	m_pView->m_fTorsoYaw = m_pView->m_fYaw;
	m_pView->m_bMask = true;
	HueToColor(s_fHue, s_fLight, &m_pView->m_vColor);
	m_pView->CreateParts(VIEW_FLAGS, 0, 0);

	DDWORD dwFlags = g_pClientDE->GetObjectFlags(m_pView->m_hTorso) & ~FLAG_ANIMTRANSITION;
	g_pClientDE->SetObjectFlags(m_pView->m_hTorso, dwFlags);
	g_pClientDE->SetObjectClientFlags(m_pView->m_hTorso, 0);
	m_pView->m_nAnim = (D_WORD)g_pClientDE->GetAnimIndex(m_pView->m_hTorso, "Stand");
	g_pClientDE->SetModelAnimation(m_pView->m_hTorso, m_pView->m_nAnim);
	g_pClientDE->SetModelLooping(m_pView->m_hTorso, DTRUE);
	m_pView->m_dwUserFlags = VIEW_FLAGS;
	m_pView->SetColor(&m_pView->m_vColor);
	return true;
}


void PlayerMenu::FreeView()
{
	if(m_pView)
	{
		if(m_pView->m_hObject)
		{
			g_pClientDE->DeleteObject(m_pView->m_hObject);
			m_pView->m_hObject = 0;
		}
		m_pView->Term();
		if(m_pView)
		{
			delete m_pView;
			m_pView = 0;
		}
	}
}


void PlayerMenu::DrawView()
{
	int i;

	m_pObjects->Clear();
	if(m_pLights && m_pCamera)
	{
		for(i=0; i < m_pLights->m_nLights; i++)
			m_pObjects->Add(m_pLights->Get(i)->m_hLight);

		if(m_pView && m_pView->m_hObject)
		{
			m_pObjects->Add(m_pView->m_hObject);
			m_pObjects->Add(m_pView->m_hTorso);
			for(i=0; i < NUM_VIEW_PARTS; i++)
			{
				if(m_pView->m_hParts[i])
					m_pObjects->Add(m_pView->m_hParts[i]);
			}
			for(i=0; i < NUM_VIEW_ATTACHMENTS; i++)
			{
				if(m_pView->m_Attachments[i].m_hObject)
					m_pObjects->Add(m_pView->m_Attachments[i].m_hObject);
			}
		}

		for(i=0; i < m_pLights->m_nLights; i++)
		{
			if(m_pLights->Get(i)->m_hSprite)
				m_pObjects->Add(m_pLights->Get(i)->m_hSprite);
		}

		RenderList *pList = m_pObjects;
		m_pCamera->Render(pList->m_pObjects, pList->m_nObjects);
	}
}


void PlayerMenu::FreeLights()
{
	if(m_pLights)
	{
		delete m_pLights;
		m_pLights = 0;
	}
}


void PlayerMenu::FreeCamera()
{
	if(m_pCamera)
	{
		delete m_pCamera;
		m_pCamera = 0;
	}
}


void PlayerMenu::ReloadView()
{
	FreeView();
	if(LoadView() == true)
	{
		if(m_pCamera)
			m_pCamera->m_hTarget = m_pView->m_hObject;
		if(m_pLights)
		{
			for(int i=0; i < m_pLights->m_nLights; i++)
				m_pLights->Get(i)->m_hObject = m_pView->m_hObject;
		}
	}
	else
	{
		FreeLights();
		FreeCamera();
	}
}
