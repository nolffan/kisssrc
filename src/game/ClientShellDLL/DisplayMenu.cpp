// DisplayMenu.cpp -- the menu of the renderer, the device and the mode of the screen.
//
// cshell.dll 0x20031fa0 to 0x200342a0. The names are ours.

#include <windows.h>
#include <stdio.h>
#include "DisplayMenu.h"
#include "ConVar.h"
#include "DisplayMgr.h"
#include "MenuCheckBox.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "MenuOptionList.h"
#include "MenuSlider.h"
#include "Settings.h"
#include "StringTable.h"

static int	g_nLists[] = {DISPLAYMENU_RENDERER, DISPLAYMENU_DEVICE, DISPLAYMENU_MODE, DISPLAYMENU_DEPTH};
static int	g_nSliders[] = {DISPLAYMENU_GAMMA};		// 0x2010c058

static DisplayMenu	*g_pDisplayMenu;		// 0x201286d0


// 0x20031fa0
static void OnDevice(MenuOptionList *pList)
{
	g_pDisplayMenu->SelectDevice(pList->m_nValue);
	g_pDisplayMenu->ShowSelection();
}


// 0x20031fd0
static void OnRenderer(MenuOptionList *pList)
{
	g_pDisplayMenu->SelectRenderer(pList->m_nValue);
	g_pDisplayMenu->ShowSelection();
}


// Retail does not put the new mode in m_nMode. 0x20032000
static void OnMode(MenuOptionList *pList)
{
	g_pDisplayMenu->SelectDepth(pList->m_nValue, g_pDisplayMenu->m_nDepth);
}


// 0x20032020
static void OnDepth(MenuOptionList *pList)
{
	g_pDisplayMenu->SelectDepth(g_pDisplayMenu->m_nMode, pList->m_nValue);
}


// Nothing uses this function. 0x20032040
void OnDisplayCheckBox(MenuCheckBox *pCheckBox)
{
	g_pSettings->SetBool(SETTINGS_DISPLAY, 5, pCheckBox->m_bChecked);
}


// 0x20032070
static void OnGamma(MenuSlider *pSlider)
{
	char sCommand[0x40];
	float fGamma = (100.0f - pSlider->GetValue()) * 0.02f;

	if(fGamma < 0.05f)
		fGamma = 0.05f;
	_snprintf(sCommand, sizeof(sCommand)-1, "+Gamma %f", fGamma);
	g_pCommonLT->RunConsoleString(sCommand);
}


#ifdef KISSSRC_MODERN
#include "../../modern/cshell/displaymenu_impl.h"


#endif
DisplayMenu::DisplayMenu()
{
	m_nButton = 0;
	m_nItems = NUM_DISPLAYMENU_ITEMS;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
	g_pDisplayMenu = this;
	m_nRenderer = -1;
	m_nMode = -1;
	m_nDevice = -1;
}


DisplayMenu::~DisplayMenu()
{
	DisplayMenu::Term();
}


void DisplayMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
	g_pDisplayMenu = this;
}


void DisplayMenu::Load()
{
	g_pDisplayMenu = this;
	Term();
	Menu::Load();
	m_pCursor->SetPicture(0);
	ReadModes();

	m_pItems[DISPLAYMENU_DEVICE] = new MenuOptionList;
	m_pItems[DISPLAYMENU_RENDERER] = new MenuOptionList;
	m_pItems[DISPLAYMENU_MODE] = new MenuOptionList;
	m_pItems[DISPLAYMENU_DEPTH] = new MenuOptionList;
	m_pItems[DISPLAYMENU_GAMMA] = new MenuSlider;
	m_pItems[DISPLAYMENU_TEST] = new MenuControl;
	m_pItems[DISPLAYMENU_APPLY] = new MenuControl;
	m_pItems[DISPLAYMENU_BACK] = new MenuControl;

	for(int i=0; i < NUM_DISPLAYMENU_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[DISPLAYMENU_RENDERER];
		pItem->LoadList(GetTableString(311), "menu/optscroll_left", "menu/optscroll_right", 436, 18);
		pItem->AddOption(GetTableString(321));
		pItem->SetValue(0);
		pItem->m_nX = 188;
		pItem->m_nY = 136;
		pItem->SetToolTip(GetTableString(312));
		pItem->SetCallback(OnRenderer);
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[DISPLAYMENU_DEVICE];
		pItem->LoadList(GetTableString(313), "menu/optscroll_left", "menu/optscroll_right", 436, 18);
		pItem->AddOption(GetTableString(321));
		pItem->SetValue(0);
		pItem->m_nX = 188;
		pItem->m_nY = 176;
		pItem->SetToolTip(GetTableString(313));
		pItem->SetCallback(OnDevice);
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[DISPLAYMENU_MODE];
		pItem->LoadList(GetTableString(315), "menu/optscroll_left", "menu/optscroll_right", 436, 18);
		pItem->AddOption(GetTableString(321));
		pItem->SetValue(0);
		pItem->m_nX = 188;
		pItem->m_nY = 216;
		pItem->SetToolTip(GetTableString(316));
		pItem->SetCallback(OnMode);
	}

	{
		MenuOptionList *pItem = (MenuOptionList*)m_pItems[DISPLAYMENU_DEPTH];
		pItem->LoadList(GetTableString(322), "menu/optscroll_left", "menu/optscroll_right", 436, 18);
		pItem->AddOption(GetTableString(321));
		pItem->SetValue(0);
		pItem->m_nX = 188;
		pItem->m_nY = 256;
		pItem->SetToolTip(GetTableString(322));
		pItem->SetCallback(OnDepth);
	}

	{
		MenuSlider *pItem = (MenuSlider*)m_pItems[DISPLAYMENU_GAMMA];
		pItem->LoadPictures("menu/mouse_sliderbar.pcx", "menu/mouse_slider.pcx");
		pItem->m_nX = 188;
		pItem->SetY(316);
		pItem->SetText(GetTableString(587));

		float fGamma = 0.05f;
		HCONSOLEVAR hVar = g_pCommonLT->GetConVar("Gamma");
		if(hVar)
			fGamma = g_pCommonLT->GetVarValueFloat(hVar);
		if(fGamma < 0.05f)
			fGamma = 0.05f;
		else if(fGamma > 2.0f)
			fGamma = 2.0f;
		pItem->SetValue(100.0f - fGamma * 50.0f);
		pItem->SetToolTip(GetTableString(588));
		pItem->SetCallback(OnGamma);
	}

	m_pItems[DISPLAYMENU_TEST]->Load("menu/video_te_n.pcx", "menu/video_te_mo.pcx", 0);
	m_pItems[DISPLAYMENU_TEST]->SetLeft(188);
	m_pItems[DISPLAYMENU_TEST]->SetTop(376);
	m_pItems[DISPLAYMENU_TEST]->SetToolTip(GetTableString(319));

	m_pItems[DISPLAYMENU_APPLY]->Load("menu/video_ap_n.pcx", "menu/video_ap_mo.pcx", 0);
	m_pItems[DISPLAYMENU_APPLY]->SetLeft(188);
	m_pItems[DISPLAYMENU_APPLY]->SetTop(416);
	m_pItems[DISPLAYMENU_APPLY]->SetToolTip(GetTableString(320));

	m_pItems[DISPLAYMENU_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", 0);
	m_pItems[DISPLAYMENU_BACK]->SetLeft(543);
	m_pItems[DISPLAYMENU_BACK]->SetTop(431);
	m_pItems[DISPLAYMENU_BACK]->SetToolTip(GetTableString(38));

	m_nButton = 0;
	ReadMode();
}


void DisplayMenu::Term()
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


void DisplayMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	for(int i=0; i < m_nItems; i++)
		m_pItems[i]->Draw(hDest);
}


void DisplayMenu::Update()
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


bool DisplayMenu::IsMouseOverItem()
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


bool DisplayMenu::OnKey(int nKey, bool bFirst)
{
	if(m_bActive)
	{
		OnSliderKey(nKey, bFirst);
		OnListKey(nKey, bFirst);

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
			if(m_nButton == DISPLAYMENU_TEST)
				SetNewMode(true);
			else if(m_nButton == DISPLAYMENU_APPLY)
				SetNewMode(false);
			else if(m_nButton == DISPLAYMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				Term();
			}
		}
	}
	return true;
}


void DisplayMenu::Start()
{
	if(m_bActive)
		m_nButton = 0;
}


void DisplayMenu::OnSliderKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nSliders) / sizeof(g_nSliders[0])); i++)
	{
		if(g_nSliders[i] == m_nButton)
			m_pItems[g_nSliders[i]]->OnKey(nKey, bFirst);
	}
}


bool DisplayMenu::OnListKey(int nKey, bool bFirst)
{
	for(int i=0; i < (int)(sizeof(g_nLists) / sizeof(g_nLists[0])); i++)
	{
		if(g_nLists[i] == m_nButton && !m_pItems[g_nLists[i]]->OnKey(nKey, bFirst))
			return true;
	}
	return false;
}


// Only the modes of 640 x 480 and more, with 8 or 16 bits.
void DisplayMenu::ReadModes()
{
	RMode *pModes = g_pClientDE->GetRenderModes();
	if(!pModes)
		return;

	VideoRenderers *pRenderers = &m_Modes;
	pRenderers->Clear();
	for(RMode *pMode=pModes; pMode; pMode=pMode->m_pNext)
	{
		if(pMode->m_Width < 640 || pMode->m_Height < 480)
			continue;
		if(pMode->m_BitDepth != 8 && pMode->m_BitDepth != 16)
			continue;

		char *pDLL = pMode->m_RenderDLL;
		DBOOL bHardware = pMode->m_bHardware;
		VideoRenderer *pRenderer = pRenderers->Find(pDLL);
		if(!pRenderer)
		{
			pRenderer = pRenderers->Add();
			if(!pRenderer)
				continue;

			char *pName;
			if(stricmp(pDLL, "d3d.ren") == 0)
				pName = "Direct3D Renderer";
			else if(stricmp(pDLL, "soft.ren") == 0)
				pName = "DirectX Software Renderer";
			else if(stricmp(pDLL, "softdib.ren") == 0)
				pName = "Software Debug Renderer";
			else
				pName = pDLL;
			pRenderer->Clear();
			pRenderer->SetDLL(pDLL);
			pRenderer->SetName(pName);
			pRenderer->m_bHardware = bHardware;
			if(!pRenderer)
				continue;
		}

		VideoDevice *pDevice = pRenderer->Find(pMode->m_InternalName);
		if(!pDevice)
		{
			pDevice = pRenderer->Add();
			if(!pDevice)
				continue;
			pDevice->Clear();
			pDevice->SetInternalName(pMode->m_InternalName);
			pDevice->SetDescription(pMode->m_Description);
			if(!pDevice)
				continue;
		}

		if(!pDevice->Find(pMode->m_Width, pMode->m_Height, pMode->m_BitDepth))
			pDevice->Add(pMode->m_Width, pMode->m_Height, pMode->m_BitDepth);
	}

	g_pClientDE->RelinquishRenderModes(pModes);
}


void VideoRenderer::SetDLL(char *pName)
{
	strncpy(m_DLL, pName, sizeof(m_DLL)-1);
	m_DLL[sizeof(m_DLL)-1] = 0;
}


void VideoRenderer::SetName(char *pName)
{
	strncpy(m_Name, pName, sizeof(m_Name)-1);
	m_Name[sizeof(m_Name)-1] = 0;
}


void DisplayMenu::FillRenderers()
{
	MenuOptionList *pList = (MenuOptionList*)m_pItems[DISPLAYMENU_RENDERER];

	pList->ClearOptions();
	for(int i=0; i < m_Modes.m_nRenderers; i++)
	{
		VideoRenderer *pRenderer = m_Modes.GetRenderer(i);
		if(pRenderer)
			pList->AddOption(pRenderer->m_Name);
	}
	pList->MakePictures();
}


void DisplayMenu::FillDevices(VideoRenderer *pRenderer)
{
	MenuOptionList *pList = (MenuOptionList*)m_pItems[DISPLAYMENU_DEVICE];

	pList->ClearOptions();
	if(pRenderer->m_nDevices > 0)
	{
		for(int i=0; i < pRenderer->m_nDevices; i++)
		{
			VideoDevice *pDevice = pRenderer->GetDevice(i);
			if(pRenderer)
				pList->AddOption(pDevice->m_Description);
		}
	}
	else
		pList->AddOption(GetTableString(321));
	pList->MakePictures();
}


// Retail has 8 bits in the list also if the device cannot do it.
void DisplayMenu::FillModes(VideoDevice *pDevice)
{
	char sText[32];
	MenuOptionList *pList = (MenuOptionList*)m_pItems[DISPLAYMENU_MODE];

	pList->ClearOptions();
	bool b8 = true;
	bool b16 = false;
	bool b32 = false;
	if(pDevice->m_nModes > 0)
	{
		for(int i=0; i < pDevice->m_nModes; i++)
		{
			VideoMode *pMode = pDevice->GetMode(i);
			if(pMode)
			{
				sprintf(sText, "%u x %u", pMode->m_nWidth, pMode->m_nHeight);
				pList->AddOption(sText);
				if(pMode->m_nDepth == 16)
					b16 = true;
				else if(pMode->m_nDepth == 8)
					b8 = true;
				else if(pMode->m_nDepth == 32)
					b32 = true;
			}
		}
	}
	else
		pList->AddOption(GetTableString(321));
	pList->MakePictures();

	pList = (MenuOptionList*)m_pItems[DISPLAYMENU_DEPTH];
	pList->ClearOptions();
	if(!b16 && !b8 && !b32)
		pList->AddOption(GetTableString(321));
	else
	{
		if(b8 == true)
			pList->AddOption(GetTableString(324));
		if(b16 == true)
			pList->AddOption(GetTableString(325));
		if(b32 == true)
			pList->AddOption(GetTableString(326));
	}
	pList->MakePictures();
}


void DisplayMenu::SelectRenderer(int nRenderer)
{
	VideoRenderer *pNew = m_Modes.GetRenderer(nRenderer);
	VideoRenderer *pOld = m_Modes.GetRenderer(m_nRenderer);
	int i;

	if(!pOld || !pNew)
	{
		m_nDevice = 0;
		m_nMode = 0;
		return;
	}
	m_nRenderer = m_Modes.GetIndex(pNew);

	VideoDevice *pOldDevice = pOld->GetDevice(m_nDevice);
	if(!pOldDevice)
	{
		m_nDevice = 0;
		m_nMode = 0;
		return;
	}

	VideoDevice *pNewDevice = pNew->Find(pOldDevice->m_InternalName);
	if(!pNewDevice)
	{
		pNewDevice = pNew->GetDevice(0);
		if(!pNewDevice)
		{
			m_nDevice = 0;
			m_nMode = 0;
			return;
		}
	}
	m_nDevice = pNew->GetIndex(pNewDevice);

	VideoMode *pOldMode = pOldDevice->GetMode(m_nMode);
	if(!pOldMode)
	{
		m_nMode = 0;
		return;
	}

	for(i=0; i < pNewDevice->m_nModes; i++)
	{
		VideoMode *pMode = pNewDevice->GetMode(i);
		if(pMode && pMode->m_nDepth == pOldMode->m_nDepth && pMode->m_nHeight == pOldMode->m_nHeight &&
			pMode->m_nWidth == pOldMode->m_nWidth)
			m_nMode = i;
	}
	if(i > pNewDevice->m_nModes)
		m_nMode = 0;

	if(!pNewDevice->GetMode(m_nMode))
	{
		m_nMode = 0;
		m_nDepth = 0;
		return;
	}
	SelectDepth(m_nMode, m_nDepth);
}


void DisplayMenu::SelectDevice(int nDevice)
{
	int i;

	VideoRenderer *pRenderer = m_Modes.GetRenderer(m_nRenderer);
	if(!pRenderer)
	{
		m_nRenderer = 0;
		m_nDevice = 0;
		m_nMode = 0;
		return;
	}

	VideoDevice *pOldDevice = pRenderer->GetDevice(m_nDevice);
	if(!pOldDevice)
	{
		m_nDevice = 0;
		m_nMode = 0;
		return;
	}

	VideoDevice *pDevice = pRenderer->GetDevice(nDevice);
	if(!pDevice)
	{
		m_nDevice = 0;
		m_nMode = 0;
		return;
	}
	m_nDevice = nDevice;

	VideoMode *pOldMode = pOldDevice->GetMode(m_nMode);
	if(!pOldMode)
	{
		m_nMode = 0;
		return;
	}

	for(i=0; i < pDevice->m_nModes; i++)
	{
		VideoMode *pMode = pDevice->GetMode(i);
		if(pMode && pMode->m_nHeight == pOldMode->m_nHeight && pMode->m_nWidth == pOldMode->m_nWidth)
			m_nMode = i;
	}
	if(i > pDevice->m_nModes)
		m_nMode = 0;

	if(!pDevice->GetMode(m_nMode))
	{
		m_nMode = 0;
		m_nDepth = 0;
		return;
	}
	SelectDepth(m_nMode, m_nDepth);
}


// With bTest, the player must confirm the mode.
void DisplayMenu::SetNewMode(bool bTest)
{
	RMode mode;

	memset(&mode, 0, sizeof(mode));
	VideoRenderer *pRenderer = m_Modes.GetRenderer(((MenuOptionList*)m_pItems[DISPLAYMENU_RENDERER])->m_nValue);
	if(!pRenderer)
		return;
	strncpy(mode.m_RenderDLL, pRenderer->m_DLL, sizeof(mode.m_RenderDLL)-1);
	mode.m_RenderDLL[sizeof(mode.m_RenderDLL)-1] = 0;
	mode.m_bHardware = pRenderer->m_bHardware;

	VideoDevice *pDevice = pRenderer->GetDevice(((MenuOptionList*)m_pItems[DISPLAYMENU_DEVICE])->m_nValue);
	if(!pDevice)
		return;
	strncpy(mode.m_InternalName, pDevice->m_InternalName, sizeof(mode.m_InternalName)-1);
	mode.m_InternalName[sizeof(mode.m_InternalName)-1] = 0;
	strncpy(mode.m_Description, pDevice->m_Description, sizeof(mode.m_Description)-1);
	mode.m_Description[sizeof(mode.m_Description)-1] = 0;

	VideoMode *pMode = pDevice->GetMode(((MenuOptionList*)m_pItems[DISPLAYMENU_MODE])->m_nValue);
	if(!pMode)
		return;
	mode.m_Width = pMode->m_nWidth;
	mode.m_Height = pMode->m_nHeight;

	int nDepth = ((MenuOptionList*)m_pItems[DISPLAYMENU_DEPTH])->m_nValue;
	if(nDepth == 0)
		mode.m_BitDepth = 8;
	else if(nDepth == 1)
		mode.m_BitDepth = 16;
	else if(nDepth == 2)
		mode.m_BitDepth = 32;

	m_pCursor->SetPicture(1);
	if(bTest == true)
		m_pDisplay->SetNewMode(&mode, 1);
	else
		m_pDisplay->SetNewMode(&mode, 0);
}


void DisplayMenu::ReadMode()
{
	RMode mode;

	m_nRenderer = 0;
	m_nMode = 0;
	m_nDevice = 0;
	m_nDepth = 0;
	g_pClientDE->GetRenderMode(&mode);

	VideoRenderer *pRenderer = m_Modes.Find(mode.m_RenderDLL);
	if(!pRenderer)
	{
		m_pMenuMgr->ShowMessage(GetTableString(540));
		ShowSelection();
		return;
	}
	m_nRenderer = m_Modes.GetIndex(pRenderer);
	if(m_nRenderer < 0)
	{
		m_pMenuMgr->ShowMessage(GetTableString(541));
		ShowSelection();
		return;
	}

	VideoDevice *pDevice = pRenderer->Find(mode.m_InternalName);
	if(!pDevice)
	{
		m_pMenuMgr->ShowMessage(GetTableString(542));
		ShowSelection();
		return;
	}
	m_nDevice = pRenderer->GetIndex(pDevice);
	if(m_nDevice < 0)
	{
		m_pMenuMgr->ShowMessage(GetTableString(543));
		ShowSelection();
		return;
	}

	VideoMode *pMode = pDevice->Find(mode.m_Width, mode.m_Height, mode.m_BitDepth);
	if(!pMode)
	{
		DDWORD nDepth = 16;
		if(mode.m_BitDepth == 16)
			nDepth = 8;
		pMode = pDevice->Find(mode.m_Width, mode.m_Height, nDepth);
		if(!pMode)
			pMode = pDevice->Find(640, 480, 16);
		if(!pMode)
			pMode = pDevice->Find(640, 480, 8);
		if(!pMode)
		{
			m_pMenuMgr->ShowMessage(GetTableString(544));
			ShowSelection();
			return;
		}
		m_pMenuMgr->ShowMessage(GetTableString(545));
	}

	m_nMode = pDevice->GetIndex(pMode);
	if(m_nMode < 0)
	{
		m_nMode = 0;
		m_pMenuMgr->ShowMessage(GetTableString(546));
	}

	if(pMode->m_nDepth == 8)
		m_nDepth = 0;
	else if(pMode->m_nDepth == 16)
		m_nDepth = 1;
	else if(pMode->m_nDepth == 32)
		m_nDepth = 2;
	ShowSelection();
}


void DisplayMenu::ShowSelection()
{
	FillRenderers();
	VideoRenderer *pRenderer = m_Modes.GetRenderer(m_nRenderer);
	FillDevices(pRenderer);
	FillModes(pRenderer->GetDevice(m_nDevice));

	((MenuOptionList*)m_pItems[DISPLAYMENU_RENDERER])->SetValue(m_nRenderer);
	((MenuOptionList*)m_pItems[DISPLAYMENU_DEVICE])->SetValue(m_nDevice);
	((MenuOptionList*)m_pItems[DISPLAYMENU_MODE])->SetValue(m_nMode);
	((MenuOptionList*)m_pItems[DISPLAYMENU_DEPTH])->SetValue(m_nDepth);
}


// Retail does not test pMode.
void DisplayMenu::SelectDepth(int nMode, int nDepth)
{
	m_nDepth = 0;
	VideoRenderer *pRenderer = m_Modes.GetRenderer(m_nRenderer);
	if(!pRenderer)
		return;
	VideoDevice *pDevice = pRenderer->GetDevice(m_nDevice);
	if(!pDevice)
		return;
	VideoMode *pMode = pDevice->GetMode(nMode);

	if(pMode->m_nDepth == 8 && nDepth > 0)
	{
		m_nDepth = 0;
		return;
	}
	if(pMode->m_nDepth == 16 && nDepth > 1)
	{
		m_nDepth = 1;
		return;
	}
	m_nDepth = nDepth;
}
