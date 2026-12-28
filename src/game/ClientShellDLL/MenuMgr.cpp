// MenuMgr.cpp -- the menus: which one is open, the background, the fonts and the messages.
//
// cshell.dll 0x2002a3e0 to 0x2002c160. The names are ours.

#include <math.h>
#include <stdlib.h>
#include <time.h>
#include "MenuMgr.h"
#include "ClientShell.h"
#include "ConVar.h"
#include "IntermissionMenu.h"
#include "MainMenu.h"
#include "MenuCursor.h"
#include "MenuDialog.h"
#include "MusicMgr.h"
#include "OtherParts.h"
#include "Random.h"
#include "StringTable.h"
#include "TitleMenu.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/space.h"
#endif

#define MAX_HIDDEN_TEXT		256
#define DIALOG_PICTURES		"menu/dialog"

// The texts of the question before the player leaves the game.
int g_nQuitTexts[] = {264, 265, 266, 267, 268, 269, 278};	// 0x2010b880

MusicState	g_GameMusic;			// 0x20128620
bool		g_bRandomReady;			// 0x201286bc


MenuMgr::MenuMgr()
{
	m_nState = MENUSTATE_NONE;
	m_pCursor = 0;
	m_bIgnoreKeys = false;
	m_pRoot = 0;
	m_pDialog = 0;
	m_nDialog = -1;
	m_pCurrent = 0;
	m_nType = MENUTYPE_TITLE;
	m_nNextType = MENUTYPE_MAIN;
	m_bChangeType = false;
	ResetCursor();
	m_bDrawRoot = true;
	m_bDrawBackground = true;
	m_hOtherBackground = 0;
	m_fKeyTime = 0;
	m_bFogSaved = false;
}


MenuMgr::~MenuMgr()
{
	Term();
}


void MenuMgr::Term()
{
	if(m_hBackground)
	{
		g_pClientDE->DeleteSurface(m_hBackground);
		m_hBackground = 0;
	}

	if(m_pCursor)
	{
		delete m_pCursor;
		m_pCursor = 0;
	}

	m_Font.Term();
	m_BoldFont.Term();
	m_HighlightFont.Term();

	m_pCurrent = 0;
	if(m_pRoot)
	{
		delete m_pRoot;
		m_pRoot = 0;
	}

	CloseDialog();
}


bool MenuMgr::Init(ClientDE *pClientDE, CClientShell *pShell)
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	if(!pClientDE || !pShell)
		return false;

	m_pClientDE = pClientDE;
	m_pClientShell = pShell;
	m_pDisplay = pShell->m_pDisplay;

	m_hBackground = pClientDE->CreateSurfaceFromBitmap("menu/basemenu.pcx");
	if(!m_hBackground)
		return false;

	m_nWidth = m_pDisplay->m_nWidth;
	m_nHeight = m_pDisplay->m_nHeight;
	m_ScreenRect.top = 0;
	m_ScreenRect.left = 0;
	m_ScreenRect.right = m_nWidth;
	m_ScreenRect.bottom = m_nHeight;

	DDWORD nWidth, nHeight;
	m_pClientDE->GetSurfaceDims(m_hBackground, &nWidth, &nHeight);
	m_BackgroundRect.top = 0;
	m_BackgroundRect.left = 0;
	m_BackgroundRect.right = nWidth;
	m_BackgroundRect.bottom = nHeight;
	m_pClientDE->DeleteSurface(m_hBackground);
	m_hBackground = 0;

	m_KeyBindings.SetClient(m_pClientDE);
	m_pCurrent = 0;
	m_pDialog = 0;
	m_nState = MENUSTATE_READY;
	return true;
}


bool MenuMgr::Open(int nType, int nMode)
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	if(m_pClientDE && m_nState != MENUSTATE_NONE)
	{
		if(m_nState == MENUSTATE_OPEN)
		{
			m_pCursor->SetPicture(0);
			return true;
		}

		m_nOpenMode = nMode;
		if(nMode == 1)
			g_pClientDE->RenderUnknownEC("savescreen.pcx", (void*)242, (void*)182);

		if(!m_hBackground)
		{
			m_Font.Init(m_pClientDE, m_pDisplay, "interface/menu_normal.pcf", true);
			m_BoldFont.Init(m_pClientDE, m_pDisplay, "interface/menu_bold.pcf", true);
			m_HighlightFont.Init(m_pClientDE, m_pDisplay, "interface/menu_mo.pcf", true);

			m_pCursor = new MenuCursor;
			if(m_pCursor && m_pCursor->Init(m_pDisplay, 0, 2))
			{
				bool bOpen;

				m_nState = MENUSTATE_OPEN;
				if(nType == MENUTYPE_TITLE)
					bOpen = OpenTitle();
				else if(nType == MENUTYPE_INTERMISSION)
					bOpen = OpenIntermission();
				else
					bOpen = OpenMain();

				if(bOpen)
				{
					m_bIgnoreKeys = false;
					ResetCursor();
					m_pDisplay->RequestClear();
					m_pCursor->SetPicture(0);
					m_pCursor->ForgetBackground();
					m_pCursor->SetX(0);
					m_pCursor->SetY(0);
					m_pClientDE->SetConsoleEnabled(DFALSE);
					if(nType != MENUTYPE_INTERMISSION)
						StartMusic();

					m_fFogEnable = GetVarFloat("FogEnable");
					m_bFogSaved = true;
					if(g_pClientShell->m_pCameraSway)
						g_pClientShell->m_pCameraSway->m_bStop = true;
					return true;
				}
			}
		}
	}
	return false;
}


void MenuMgr::LoadBackground(char *pName)
{
	if(m_hBackground)
		m_pClientDE->DeleteSurface(m_hBackground);
	m_hBackground = m_pClientDE->CreateSurfaceFromBitmap(pName);
	m_hOtherBackground = 0;
}


bool MenuMgr::OpenTitle()
{
	if(m_nState != MENUSTATE_OPEN)
		return false;

	LoadBackground("menu/titlescreen.pcx");
	if(!m_hBackground)
		return false;

	if(m_pRoot)
		delete m_pRoot;
	m_pRoot = new TitleMenu;
	m_pRoot->Init(m_pClientDE, this, m_pDisplay, 0);
	m_pRoot->Load();
	m_pRoot->Start();
	m_pCurrent = m_pRoot;

	if(m_nType != MENUTYPE_TITLE)
	{
		m_pDisplay->RequestClear();
		m_pCursor->SetPicture(0);
		m_pCursor->ForgetBackground();
	}
	m_nType = MENUTYPE_TITLE;
	return true;
}


bool MenuMgr::OpenIntermission()
{
	if(m_nState != MENUSTATE_OPEN)
		return false;

	LoadBackground("interface/worldmap/intermission.pcx");
	if(!m_hBackground)
		return false;

	if(m_pRoot)
		delete m_pRoot;
	m_pRoot = new IntermissionMenu;
	m_pRoot->Init(m_pClientDE, this, m_pDisplay, 0);
	m_pRoot->Load();
	m_pRoot->Start();
	m_pCurrent = m_pRoot;

	if(m_nType != MENUTYPE_INTERMISSION)
	{
		m_pDisplay->RequestClear();
		m_pCursor->SetPicture(0);
		m_pCursor->ForgetBackground();
	}
	m_nType = MENUTYPE_INTERMISSION;
	return true;
}


bool MenuMgr::OpenMain()
{
	if(m_nState != MENUSTATE_OPEN)
		return false;

	LoadBackground("menu/basemenu.pcx");
	if(!m_hBackground)
		return false;

	if(m_pRoot)
		delete m_pRoot;
	m_pRoot = new MainMenu;
	m_pRoot->Init(m_pClientDE, this, m_pDisplay, 0);
	m_pRoot->Load();
	m_pRoot->Start();
	m_pCurrent = m_pRoot;

	if(m_nType != MENUTYPE_MAIN)
	{
		m_pDisplay->RequestClear();
		m_pCursor->SetPicture(0);
		m_pCursor->ForgetBackground();
	}
	m_nType = MENUTYPE_MAIN;
	return true;
}


bool MenuMgr::Close(bool bForce)
{
	g_pClientShell->m_pWeaponMgr->ReadSlots();

	if(m_hBackground && m_pClientDE && m_nState != MENUSTATE_NONE)
	{
		if(m_nState == MENUSTATE_CLOSED)
			return true;

		if(m_pClientShell->IsInWorld() || bForce)
		{
			if(m_pCurrent)
			{
				m_pCurrent->Apply();
				m_pCurrent->Term();
			}
			m_nState = MENUSTATE_CLOSED;
			m_pDisplay->RequestClear();

			if(m_pRoot)
			{
				delete m_pRoot;
				m_pRoot = 0;
			}

			m_pClientDE->SetConsoleEnabled(DTRUE);
			Term();
			g_pClientShell->SaveProfile();
			g_pClientShell->m_pHudMgr->ReadKeys();
			StopMusic();

			if(m_bFogSaved == true)
				m_bFogSaved = false;
			if(g_pClientShell->m_pCameraSway)
				g_pClientShell->m_pCameraSway->m_bStop = false;
			return true;
		}
	}
	return false;
}


void MenuMgr::ScalePos(DDWORD x, DDWORD y, int *pX, int *pY)
{
	if(m_pDisplay)
	{
		float fScaleY = m_pDisplay->GetScaleY();
		float fScaleX = m_pDisplay->GetScaleX();
		*pX = (int)(x * fScaleX);
		*pY = (int)(y * fScaleY);
	}
}


float MenuMgr::GetScaleX()
{
	if(!m_pDisplay)
		return 1.0f;
	return m_pDisplay->GetScaleX();
}


float MenuMgr::GetScaleY()
{
	if(!m_pDisplay)
		return 1.0f;
	return m_pDisplay->GetScaleY();
}


float MenuMgr::GetInvScaleX()
{
	if(!m_pDisplay)
		return 1.0f;
	return 640.0f / m_pDisplay->m_nWidth;
}


float MenuMgr::GetInvScaleY()
{
	if(!m_pDisplay)
		return 1.0f;
	return 480.0f / m_pDisplay->m_nHeight;
}


// Some texts are not easy to read in the file. Nothing calls this function.
void ShowHiddenText(char *pHidden, char *pText)				// 0x2002afd0
{
	for(int i=MAX_HIDDEN_TEXT; i > 0; i--)
	{
		char c = *pHidden;
		if(!c)
			break;
		*pText = ~c;
		pHidden++;
		pText++;
	}
	*pText = 0;
}


void MenuMgr::Draw()
{
	if(!m_pClientDE || !m_pClientShell || m_nState != MENUSTATE_OPEN || !m_pRoot || !m_pCurrent)
		return;

	if(m_bChangeType == true)
	{
		m_bChangeType = false;
		switch(m_nNextType)
		{
			case MENUTYPE_MAIN:
				OpenMain();
				break;
			case MENUTYPE_TITLE:
				OpenTitle();
				break;
			case MENUTYPE_INTERMISSION:
				OpenIntermission();
				break;
		}
	}

	HSURFACE hDest = m_pDisplay->m_hScreen;
	if(m_pDisplay->m_bClear == true && m_bDrawBackground == true)
	{
		if(m_hOtherBackground)
			m_pClientDE->ScaleSurfaceToSurface(hDest, m_hOtherBackground, &m_ScreenRect, &m_BackgroundRect);
		else
			m_pClientDE->ScaleSurfaceToSurface(hDest, m_hBackground, &m_ScreenRect, &m_BackgroundRect);
	}

	if(!m_pDialog)
	{
		if(m_pCurrent != m_pRoot && m_bDrawRoot == true)
			m_pRoot->Update();
		m_pCurrent->Update();
	}

	if(m_pCursor)
		m_pCursor->RestoreBackground(hDest);

	if(m_pCurrent != m_pRoot && m_bDrawRoot == true)
		m_pRoot->Draw(hDest);
	m_pCurrent->Draw(hDest);

	if(m_pDialog)
	{
		m_pDialog->Draw(hDest);
		if(m_nDialog == MENUDIALOG_KEEPMODE && g_pClientDE->GetTime() - m_fDialogTime >= 10.0f)
		{
			CloseDialog();
			m_pDisplay->RestoreMode(1);
		}
	}

	if(m_pCursor)
	{
		m_pCursor->SaveBackground(hDest);
		m_pCursor->Draw(hDest);
	}
}


bool MenuMgr::OnKey(int nKey)
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	if(m_bIgnoreKeys == true || !m_pRoot || !m_pCurrent)
		return true;

	if(m_pDialog)
	{
		OnDialogAnswer(m_pDialog->OnDialogKey(nKey));
		return true;
	}

	if(m_pClientDE->GetTime() - m_fKeyTime < 0.1f)
		return true;

	// A key of the keyboard: the cursor goes to a corner until the mouse moves.
	if(m_nKeyMode > 0 && !m_bKeys)
	{
		if(nKey > VK_MBUTTON && nKey < KEY_MOUSE_FIRST && nKey != VK_CONTROL && nKey != VK_SHIFT &&
			nKey != VK_LCONTROL && nKey != VK_RCONTROL && nKey != VK_LSHIFT && nKey != VK_RSHIFT &&
			nKey != VK_MENU && nKey != VK_LMENU && nKey != VK_RMENU && m_pCursor)
		{
			m_nMouseX = (DDWORD)m_pCursor->m_fX;
			m_nMouseY = (DDWORD)m_pCursor->m_fY;
			m_pCursor->SetX((float)(m_nWidth - m_pCursor->GetWidth()));
			m_pCursor->SetY(0);
			if(m_nKeyMode == 2)
				m_pCursor->m_bHidden = true;
			m_bKeys = true;
		}
	}

	bool bRoot;
	if(m_pCurrent != m_pRoot && m_pRoot && m_bDrawRoot)
		bRoot = m_pRoot->OnKey(nKey, true);
	else
		bRoot = true;

	// If the mouse moved while the button was down, the release is a click too.
	if(m_pCursor && !m_bKeys)
	{
		if(nKey == VK_LBUTTON)
		{
			m_nMouseX = (DDWORD)m_pCursor->m_fX;
			m_nMouseY = (DDWORD)m_pCursor->m_fY;
		}
		else if(nKey == KEY_MOUSE_FIRST)
		{
			DDWORD x = (DDWORD)m_pCursor->m_fX;
			int nMoveX = m_nMouseX < x ? x - m_nMouseX : m_nMouseX - x;
			DDWORD y = (DDWORD)m_pCursor->m_fY;
			int nMoveY = m_nMouseY < y ? y - m_nMouseY : m_nMouseY - y;
			if(nMoveX > GetSystemMetrics(SM_CXDOUBLECLK) || nMoveY > GetSystemMetrics(SM_CYDOUBLECLK))
				nKey = VK_LBUTTON;
		}
	}

	if(m_bNewMenu && nKey == KEY_MOUSE_FIRST)
	{
		nKey = VK_LBUTTON;
		m_bNewMenu = false;
	}

	Menu *pMenu = m_pCurrent;
	bool bResult = false;
	if(pMenu)
		bResult = pMenu->OnKey(nKey, false);

	if(pMenu != m_pCurrent)
		m_bNewMenu = true;
	else if(nKey == VK_LBUTTON || nKey == KEY_MOUSE_FIRST)
		m_bNewMenu = false;

	if(bRoot && bResult)
		return true;
	return false;
}


void MenuMgr::Update()
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	float x = m_pCursor->m_fX;
	float y = m_pCursor->m_fY;

	m_pCursor->Move(m_nWidth, m_nHeight);
	if(m_bKeys == true)
	{
		if(fabs(m_pCursor->m_fX - x) > 2.0 || fabs(m_pCursor->m_fY - y) > 2.0)
		{
			if(m_pCursor)
			{
				m_pCursor->m_bHidden = false;
				m_pCursor->SetX((float)m_nMouseX);
				m_pCursor->SetY((float)m_nMouseY);
				m_bKeys = false;
			}
		}
	}
	Draw();
}


void MenuMgr::SetMenu(Menu *pMenu)
{
	if(pMenu == m_pRoot && m_nType == MENUTYPE_MAIN)
		((MainMenu*)m_pRoot)->m_bBracketOn = false;

	m_pCurrent = pMenu;
	pMenu->Unknown20();
	m_pDisplay->RequestClear();
	m_pCursor->ForgetBackground();
}


void MenuMgr::ResetCursor()
{
	m_nKeyMode = 2;
	m_bKeys = false;
	if(!m_pCursor)
	{
		m_Unknown1028 = 0;
		m_Unknown102c = 0;
	}
	else
	{
		m_pCursor->m_bHidden = false;
		m_Unknown1028 = m_nWidth - m_pCursor->GetWidth();
		m_Unknown102c = 0;
	}
}


void MenuMgr::GetDialogPos(int *pX, int *pY)
{
	if(m_nType == MENUTYPE_MAIN)
	{
		*pX = 282;
		*pY = 198;
	}
	else
	{
		*pX = 192;
		*pY = 172;
	}
}


void MenuMgr::ShowMessage(char *pText)
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	if(m_pDialog)
		CloseDialog();
	m_pDialog = new MenuDialog;
	if(m_pDialog)
	{
		int x, y;
		GetDialogPos(&x, &y);
		m_pDialog->InitDialog(m_pClientDE, this, m_pDisplay);
		m_pDialog->Open(DIALOG_PICTURES, DIALOG_OKAY, x, y, pText);
		m_pDialog->m_bVisible = true;
		m_nDialog = MENUDIALOG_MESSAGE;
	}
}


void MenuMgr::ShowIntermissionMessage(char *pText)
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	if(m_pDialog)
		CloseDialog();
	m_pDialog = new MenuDialog;
	if(m_pDialog)
	{
		int x, y;
		int nOldType = m_nType;
		m_nType = MENUTYPE_INTERMISSION;
		GetDialogPos(&x, &y);
		m_nType = nOldType;
		m_pDialog->InitDialog(m_pClientDE, this, m_pDisplay);
		m_pDialog->Open(DIALOG_PICTURES, DIALOG_OKAY, x, y, pText);
		m_pDialog->m_bVisible = true;
		m_nDialog = MENUDIALOG_MESSAGE;
	}
}


void MenuMgr::ShowDialog(int nDialog)
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	if(m_pDialog)
		CloseDialog();
	m_pDialog = new MenuDialog;
	if(!m_pDialog)
		return;

	int x, y;
	m_pDialog->InitDialog(m_pClientDE, this, m_pDisplay);
	GetDialogPos(&x, &y);
	switch(nDialog)
	{
		case MENUDIALOG_QUIT:
		{
			time_t nTime;
			time(&nTime);
			struct tm *pTime = localtime(&nTime);
			// 19 November 1998 has a text of its own.
			if(pTime->tm_mon == 10 && pTime->tm_mday == 19)
			{
				if(pTime->tm_year == 98)
					m_pDialog->Open(DIALOG_PICTURES, DIALOG_YESNO, x, y, GetTableString(263));
				else
				{
					if(!g_bRandomReady)
					{
						srand(nTime);
						g_bRandomReady = true;
					}
					m_pDialog->Open(DIALOG_PICTURES, DIALOG_NOYES, x, y, GetTableString(g_nQuitTexts[RandomInt(0, 6999) / 1000]));
				}
			}
			else
				m_pDialog->Open(DIALOG_PICTURES, DIALOG_NOYES, x, y, GetTableString(627));
			break;
		}
		case MENUDIALOG_KEEPMODE:
			m_pDialog->Open(DIALOG_PICTURES, DIALOG_YESNO, x, y, GetTableString(271));
			m_fDialogTime = g_pClientDE->GetTime();
			break;
		case MENUDIALOG_NEWGAME:
			m_pDialog->Open(DIALOG_PICTURES, DIALOG_YESNO, x, y, GetTableString(272));
			break;
		case 3:
			m_pDialog->Open(DIALOG_PICTURES, DIALOG_YESNO, x, y, GetTableString(273));
			break;
		case 4:
			m_pDialog->Open(DIALOG_PICTURES, DIALOG_YESNO, x, y, GetTableString(274));
			break;
		case 5:
			m_pDialog->Open(DIALOG_PICTURES, DIALOG_YESNO, x, y, GetTableString(275));
			break;
		case 8:
			m_pDialog->Open(DIALOG_PICTURES, DIALOG_OKAY, x, y, GetTableString(276));
			break;
		case 6:
		{
			int nOldType = m_nType;
			m_nType = MENUTYPE_INTERMISSION;
			GetDialogPos(&x, &y);
			m_nType = nOldType;
			m_pDialog->Open(DIALOG_PICTURES, DIALOG_NOYES, x, y, GetTableString(277));
			break;
		}
		case 9:
			m_pDialog->Open(DIALOG_PICTURES, DIALOG_WAIT, x, y, GetTableString(589));
			break;
		case MENUDIALOG_LOADING:
			m_pDialog->Open(DIALOG_PICTURES, DIALOG_WAIT, x, y, GetTableString(10));
			break;
		case 11:
			m_pDialog->Open(DIALOG_PICTURES, DIALOG_WAIT, x, y, GetTableString(11));
			break;
		case 12:
			m_pDialog->Open(DIALOG_PICTURES, DIALOG_WAIT, x, y, GetTableString(129));
			break;
		case 13:
			m_pDialog->Open(DIALOG_PICTURES, DIALOG_WAIT, x, y, GetTableString(130));
			break;
	}
	m_pDialog->m_bVisible = true;
	m_nDialog = nDialog;
	g_pClientDE->ClearInput();
}


void MenuMgr::CloseDialog()
{
	if(m_pDialog)
	{
		m_pDialog->m_bVisible = false;
		SAFE_DELETE(m_pDialog);
	}
	m_nDialog = -1;
}


void MenuMgr::SendMessage5()
{
	if(m_pCurrent)
		m_pCurrent->OnMessage(5);
}


void MenuMgr::OnMessage(int nMessage)
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	if(m_pCurrent)
		m_pCurrent->OnMessage(nMessage);
	if(m_pRoot)
		m_pRoot->OnMessage(nMessage);

	switch(nMessage)
	{
		case 0:
			ShowDialog(8);
			break;
		case 1:
			ShowMessage(GetTableString(534));
			break;
		case MENUDIALOG_NEWGAME:
			ShowMessage(GetTableString(535));
			break;
		case 3:
			ShowMessage(GetTableString(536));
			break;
		case 6:
			ShowMessage(GetTableString(619));
			break;
	}
}


void MenuMgr::OnDialogAnswer(int nAnswer)
{
	if(nAnswer == ANSWER_NONE)
		return;

	int nDialog = m_nDialog;
	switch(nDialog)
	{
		case MENUDIALOG_QUIT:
			if(nAnswer == ANSWER_YES || nAnswer == ANSWER_OKAY)
			{
				if(m_pCurrent)
					m_pCurrent->Apply();
				if(m_pRoot)
					m_pRoot->Apply();
				CloseDialog();
				g_pCommonLT->RunConsoleString("quit");
			}
			else if(nAnswer == ANSWER_NO)
				CloseDialog();
			break;

		case MENUDIALOG_KEEPMODE:
			if(nAnswer == ANSWER_YES)
			{
				CloseDialog();
				m_pDisplay->SaveMode();
			}
			else if(nAnswer == ANSWER_NO)
			{
				CloseDialog();
				m_pDisplay->RestoreMode(1);
			}
			break;

		case MENUDIALOG_MESSAGE:
			CloseDialog();
			break;

		default:
			m_pCurrent->OnDialog(nDialog, nAnswer);
			if(m_nDialog == nDialog)
				CloseDialog();
			break;
	}
}


void MenuMgr::FillRect(HSURFACE hDest, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight, DVector *pColor)
{
	int nLeft, nTop, nRealWidth, nRealHeight;
	ScalePos(x, y, &nLeft, &nTop);
	ScalePos(nWidth, nHeight, &nRealWidth, &nRealHeight);

	DRect rect;
	rect.top = nTop;
	rect.bottom = nTop + nRealHeight;
	rect.left = nLeft;
	rect.right = nLeft + nRealWidth;
	HDECOLOR hColor = g_pClientDE->SetupColor2(pColor->x, pColor->y, pColor->z, DFALSE);
	g_pClientDE->FillRect(hDest, &rect, hColor);
}


void MenuMgr::DrawFrame(HSURFACE hDest, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight)
{
	int nLeft, nTop, nRealWidth, nRealHeight;
	ScalePos(x, y, &nLeft, &nTop);
	ScalePos(nWidth, nHeight, &nRealWidth, &nRealHeight);

	DRect rect;
	rect.top = nTop;
	rect.bottom = nTop + nRealHeight;
	rect.left = nLeft;
	rect.right = nLeft + nRealWidth;
	HDECOLOR hBorder = g_pClientDE->SetupColor2(1.0f, 0.5f, 0.0f, DFALSE);
	g_pClientDE->FillRect(hDest, &rect, hBorder);

	HDECOLOR hBlack = g_pClientDE->SetupColor2(0.0f, 0.0f, 0.0f, DFALSE);
	rect.top++;
	rect.bottom--;
	rect.left++;
	rect.right--;
	g_pClientDE->FillRect(hDest, &rect, hBlack);
}


void MenuMgr::OnNewMode()
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	if(!m_pDisplay)
		return;

	m_pDisplay->InitScreen();
	m_pDisplay->RequestClear();
	m_nWidth = m_pDisplay->m_nWidth;
	m_nHeight = m_pDisplay->m_nHeight;

	if(m_pCursor)
	{
		m_pCursor->Reset();
		m_pCursor->SetPicture(0);
		m_pCursor->SetX(0);
		m_pCursor->SetY(0);
	}

	m_ScreenRect.top = 0;
	m_ScreenRect.left = 0;
	m_ScreenRect.right = m_nWidth;
	m_ScreenRect.bottom = m_nHeight;
}


void MenuMgr::OpenDisplayMenu(int bAsk)
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	if(m_nType == MENUTYPE_MAIN)
		((MainMenu*)m_pRoot)->OpenDisplayMenu();
	if(bAsk == 1)
		ShowDialog(MENUDIALOG_KEEPMODE);
}


void MenuMgr::OpenLoadMenu()
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	if(m_nType == MENUTYPE_MAIN)
		((MainMenu*)m_pRoot)->OpenLoadMenu();
}


void MenuMgr::OpenSaveMenu()
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	if(m_nType == MENUTYPE_MAIN)
		((MainMenu*)m_pRoot)->OpenSaveMenu();
}


void MenuMgr::OpenGameMenu()
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	if(m_nType == MENUTYPE_MAIN)
		((MainMenu*)m_pRoot)->OpenGameMenu();
}


void MenuMgr::OpenViewMenu()
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	if(m_nType == MENUTYPE_MAIN)
		((MainMenu*)m_pRoot)->OpenViewMenu();
}


void MenuMgr::StartMusic()
{
	if(g_pMusicMgr && IsMenuMusicOn())
	{
		g_pMusicMgr->SaveState(&g_GameMusic);
		g_pMusicMgr->SetBoundary(0);
		g_pMusicMgr->Pause();
		g_pMusicMgr->LoadSong("menu", 2);
		g_pMusicMgr->Play("menu");
		g_pMusicMgr->SetVolume(1);
	}
}


void MenuMgr::StopMusic()
{
	if(g_pMusicMgr && IsMenuMusicOn())
	{
		if(g_pMusicMgr->m_pPlaying && stricmp(g_pMusicMgr->m_pPlaying->m_pFiles->m_Name, "menu") == 0)
			g_pMusicMgr->Stop();
		g_pMusicMgr->UnloadSong("menu");

		if(g_pMusicMgr->RestoreState(&g_GameMusic))
		{
			g_pMusicMgr->SetBoundary(0);
			g_pMusicMgr->Resume();
			g_pMusicMgr->SetBoundary(g_GameMusic.m_nBoundary);
		}
	}
}


MusicState* GetGameMusic()
{
	return &g_GameMusic;
}
