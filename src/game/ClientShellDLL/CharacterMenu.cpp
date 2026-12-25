// CharacterMenu.cpp -- the menu to select the character for a new game.
//
// cshell.dll 0x20008120 to 0x20009e40. The names are ours.

#include <direct.h>
#include <io.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "CharacterMenu.h"
#include "ClientShell.h"
#include "ClientUtil.h"
#include "ConVar.h"
#include "DisplayMgr.h"
#include "ExternalData.h"
#include "GameTables.h"
#include "LevelStats.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "OtherParts.h"
#include "RenderList.h"
#include "RotatingCamera.h"
#include "SceneLight.h"
#include "Settings.h"
#include "Sound.h"
#include "StringTable.h"

// The characters say their names.
static char		*s_pCharacterSounds[NUM_CHARACTERS] =	// 0x20109e60
{
	"sounds/menu/avatar1.wav",
	"sounds/menu/avatar2.wav",
	"sounds/menu/avatar3.wav",
	"sounds/menu/avatar4.wav"
};

static DVector	s_vCenter(0.0f, 0.0f, 0.0f);	// 0x20128140

#define TURN_ANGLE		MATH_HALFPI
#define NUM_OBJECTS		114


CharacterMenu::CharacterMenu()
{
	m_nButton = 0;
	m_nItems = NUM_CHARACTERMENU_ITEMS;
	for(int i=0; i < m_nItems; i++)
		m_pItems[i] = 0;
	for(int j=0; j < NUM_CHARACTERS; j++)
	{
		m_pAvatars[j] = 0;
		m_pHeads[j] = 0;
	}
	m_pCamera = 0;
	m_pObjects = 0;
	m_pLights = 0;
	m_bTurning = false;
	m_fStartYaw = 0.0f;
	m_fYaw = 0.0f;
	m_nCharacter = 0;
	m_fCameraPitch = 0.196349546f;
	m_fCameraDist = 125.0f;
	m_bPlaySound = true;
	m_nLines = 0;
	m_fMessageTime = 0.0f;
	m_hLoading = 0;
	m_bStartGame = false;
	m_nFrames = 0;
	m_bFogOff = false;
}


CharacterMenu::~CharacterMenu()
{
	CharacterMenu::Term();
}


void CharacterMenu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	Menu::Init(pClientDE, pMenuMgr, pDisplay, pParent);
	m_pCursor = m_pMenuMgr->m_pCursor;
}


void CharacterMenu::Load()
{
	Term();
	Menu::Load();
	m_bPlaySound = true;
	g_pClientDE->SetEnvMapTexture("Textures/metal2.dtx");
	g_LevelStats.m_nCharacter = 0;
	g_LevelStats.m_nRealm = 0;
	g_LevelStats.m_nDifficulty = (int)g_pSettings->m_Group0444[15].GetFloat();

	m_pItems[CHARACTERMENU_START] = new MenuControl;
	m_pItems[CHARACTERMENU_LEFT] = new MenuControl;
	m_pItems[CHARACTERMENU_RIGHT] = new MenuControl;
	m_pItems[CHARACTERMENU_BACK] = new MenuControl;

	for(int i=0; i < NUM_CHARACTERMENU_ITEMS; i++)
		m_pItems[i]->Init(m_pClientDE, m_pMenuMgr, m_pDisplay);

	m_pItems[CHARACTERMENU_START]->Load("menu/multi_st_n.pcx", "menu/multi_st_mo.pcx", 0);
	m_pItems[CHARACTERMENU_START]->SetLeft(19);
	m_pItems[CHARACTERMENU_START]->SetTop(424);
	m_pItems[CHARACTERMENU_START]->SetToolTip(GetTableString(39));
	m_pItems[CHARACTERMENU_START]->SetHighlightSound("sounds/menu/mouseover2.wav");

	m_pItems[CHARACTERMENU_LEFT]->Load("interface/worldmap/int_btnleft_n.pcx", "interface/worldmap/int_btnleft_mo.pcx", 0);
	m_pItems[CHARACTERMENU_LEFT]->SetLeft(210);
	m_pItems[CHARACTERMENU_LEFT]->SetTop(16);
	m_pItems[CHARACTERMENU_LEFT]->SetToolTip(GetTableString(40));
	m_pItems[CHARACTERMENU_LEFT]->SetHighlightSound("sounds/menu/mouseover2.wav");

	m_pItems[CHARACTERMENU_RIGHT]->Load("interface/worldmap/int_btnright_n.pcx", "interface/worldmap/int_btnright_mo.pcx", 0);
	m_pItems[CHARACTERMENU_RIGHT]->SetLeft(388);
	m_pItems[CHARACTERMENU_RIGHT]->SetTop(16);
	m_pItems[CHARACTERMENU_RIGHT]->SetToolTip(GetTableString(41));
	m_pItems[CHARACTERMENU_RIGHT]->SetHighlightSound("sounds/menu/mouseover2.wav");

	m_pItems[CHARACTERMENU_BACK]->Load("menu/back_n.pcx", "menu/back_mo.pcx", "menu/back_s.pcx");
	m_pItems[CHARACTERMENU_BACK]->SetLeft(543);
	m_pItems[CHARACTERMENU_BACK]->SetTop(424);
	m_pItems[CHARACTERMENU_BACK]->SetToolTip(GetTableString(38));

	m_nButton = 0;
	m_nCharacter = 0;

	m_pCamera = new CRotatingCamera;
	if(m_pCamera && m_pCamera->InitPos(&g_vZero, 0, 60, 640, 360) == true)
	{
		float fValue;

		if(g_ExternalData.GetFloat("AvatarCam", "CameraPitch", &fValue) == true)
			m_fCameraPitch = fValue;
		if(g_ExternalData.GetFloat("AvatarCam", "CameraDist", &fValue) == true)
			m_fCameraDist = fValue;
		m_pCamera->SetYaw(0.0f);
		m_pCamera->SetPitch(m_fCameraPitch);
		m_pCamera->SetDistance(m_fCameraDist);
		m_pCamera->SetOffset(0.0f, 16.0f, 0.0f);
		m_pCamera->Rotate(0.0f, 0.0f);
		m_fYaw = m_pCamera->m_fYaw;

		m_pObjects = new RenderList(NUM_OBJECTS);
		m_pLights = new SceneLights;
		if(m_pLights)
			m_pLights->Add(SCENELIGHT_GRAY, m_pCamera->m_hCamera, 0, 256.0f, false);
		CreateScene();
	}

	g_pClientDE->RenderUnknownF8(1);
	g_pCommonLT->RunConsoleString("SkyBox textures/skybox/sky");
	m_Cube.Create();
	m_pMenuMgr->m_bDrawRoot = false;
	m_pMenuMgr->m_bDrawBackground = false;
	g_pClientDE->ClearScreen(0, CLEARSCREEN_SCREEN | CLEARSCREEN_RENDER, (HDECOLOR)&g_vZero);
	m_pDisplay->RequestClear();
	m_pCursor->ForgetBackground();
	m_bShowHead = true;
	m_fShowTime = g_pClientDE->GetTime() + 1.0f;
	m_nFrames = 0;

	m_fFog = GetVarFloat("FogEnable");
	m_fFarZ = GetVarFloat("FarZ");
	g_pCommonLT->RunConsoleString("FogEnable 0");
	g_pCommonLT->RunConsoleString("FarZ 10000");
	m_bFogOff = true;
}


void CharacterMenu::Term()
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
	if(m_pCamera)
	{
		delete m_pCamera;
		m_pCamera = 0;
	}
	FreeLights();
	FreeScene();
	m_Cube.Term();
	if(m_pObjects)
	{
		delete m_pObjects;
		m_pObjects = 0;
	}
	if(m_hLoading)
	{
		g_pClientDE->DeleteSurface(m_hLoading);
		m_hLoading = 0;
	}
	m_bStartGame = false;
	m_pMenuMgr->m_bDrawRoot = true;
	m_pMenuMgr->m_bDrawBackground = true;
	g_pClientDE->RenderUnknownF8(0);
	m_pDisplay->RequestClear();
	m_pCursor->ForgetBackground();

	if(m_bFogOff == true)
	{
		char sCommand[0x40];

		_snprintf(sCommand, sizeof(sCommand)-1, "FogEnable %.2f", m_fFog);
		g_pCommonLT->RunConsoleString(sCommand);
		_snprintf(sCommand, sizeof(sCommand)-1, "FarZ %.2f", m_fFarZ);
		g_pCommonLT->RunConsoleString(sCommand);
		m_bFogOff = false;
	}
}


void CharacterMenu::DrawMessage(HSURFACE hDest, MenuFont *pFont)
{
	if(g_pClientDE->GetTime() < m_fMessageTime)
	{
		DDWORD y = (DDWORD)(480.0f - m_nLines * pFont->GetHeight()) / 5 * 3;
		for(int i=0; i < m_nLines; i++)
		{
			int nWidth, nHeight;

			pFont->GetTextSize(m_Message[i], &nWidth, &nHeight);
			pFont->DrawScaled(hDest, (int)((640.0f - (DDWORD)nWidth) * 0.5f), y, m_Message[i]);
			y += pFont->GetHeight();
		}
	}
}


void CharacterMenu::Draw(HSURFACE hDest)
{
	if(!m_bActive)
		return;

	if(m_bShowHead == true && g_pClientDE->GetTime() >= m_fShowTime)
	{
		m_bShowHead = false;
		m_pHeads[0]->FadeIn(1.5f);
		return;
	}

	if((m_bStartGame == true || m_hLoading) && m_nFrames > m_pDisplay->m_nBuffers)
	{
		if(m_hLoading)
		{
			if(m_pDisplay->m_bClear == true)
				g_pClientDE->ClearScreen(0, CLEARSCREEN_SCREEN | CLEARSCREEN_RENDER, (HDECOLOR)&g_vZero);
			m_pCursor->m_bHidden = true;

			DRect rect;
			rect.right = m_pDisplay->m_nWidth;
			rect.bottom = m_pDisplay->m_nHeight;
			rect.top = 0;
			rect.left = 0;
			g_pClientDE->ScaleSurfaceToSurface(hDest, m_hLoading, &rect, 0);
			m_pMenuMgr->GetBoldFont()->DrawRight(hDest, 624, 16, GetTableString(380));
		}
		if(m_bStartGame)
		{
			StartGame();
			m_bStartGame = false;
		}
		return;
	}

	if(m_pDisplay->m_bClear == true)
		g_pClientDE->ClearScreen(0, CLEARSCREEN_SCREEN | CLEARSCREEN_RENDER, (HDECOLOR)&g_vZero);

	if(m_pCamera && m_pObjects)
	{
		float fTime = g_pClientDE->GetFrameTime();

		ClearArea(hDest, 0, 60, 640, 360);
		g_pClientDE->EndOptimized2D();
		for(int i=0; i < NUM_CHARACTERS; i++)
		{
			if(m_pAvatars[i])
				m_pAvatars[i]->Update(fTime);
			if(m_pHeads[i])
				m_pHeads[i]->Update(fTime);
		}
		if(m_pLights)
			m_pLights->Update(fTime);
		m_Cube.Update(fTime);
		UpdateTurn(fTime);
		DrawScene();
		g_pClientDE->StartOptimized2D();
	}

	// The place of the name.
	int x, nWidth, y, nHeight;
	m_pMenuMgr->ScalePos(242, 16, &x, &y);
	m_pMenuMgr->ScalePos(146, 32, &nWidth, &nHeight);
	DRect rect;
	rect.top = y;
	rect.bottom = y + nHeight;
	rect.left = x;
	rect.right = x + nWidth;
	HDECOLOR hColor = g_pClientDE->SetupColor2(0.0f, 0.0f, 0.0f, DFALSE);
	g_pClientDE->FillRect(hDest, &rect, hColor);

	for(int i=0; i < NUM_CHARACTERMENU_ITEMS; i++)
		m_pItems[i]->Draw(hDest);

	MenuFont *pFont = &m_pMenuMgr->m_HighlightFont;
	int nTextWidth, nTextHeight;
	char sName[64];
	sprintf(sName, "%s %s", g_CharacterNames[m_nCharacter], g_CharacterLastNames[m_nCharacter]);
	pFont->GetTextSize(sName, &nTextWidth, &nTextHeight);
	pFont->DrawScaled(hDest, (DDWORD)(640 - nTextWidth) / 2, 16, sName);
	pFont->GetTextSize(g_CharacterTitles[m_nCharacter], &nTextWidth, &nTextHeight);
	pFont->DrawScaled(hDest, (DDWORD)(640 - nTextWidth) / 2, 32, g_CharacterTitles[m_nCharacter]);
	DrawMessage(hDest, pFont);

	if(m_bPlaySound == true)
	{
		SoundInfo sound;

		sound.PlayLocalVolume(s_pCharacterSounds[m_nCharacter], 2, 100, 0);
		m_bPlaySound = false;
	}
	m_nFrames++;
}


void CharacterMenu::ClearArea(HSURFACE hDest, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight)
{
	int nLeft, nScaledWidth, nTop, nScaledHeight;

	m_pMenuMgr->ScalePos(x, y, &nLeft, &nTop);
	m_pMenuMgr->ScalePos(nWidth, nHeight, &nScaledWidth, &nScaledHeight);

	DRect rect;
	rect.top = nTop;
	rect.bottom = nTop + nScaledHeight;
	rect.left = nLeft;
	rect.right = nLeft + nScaledWidth;
	HDECOLOR hColor = g_pClientDE->SetupColor2(0.0f, 0.0f, 0.0f, DFALSE);
	g_pClientDE->FillRect(hDest, &rect, hColor);
}


void CharacterMenu::Update()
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


bool CharacterMenu::IsMouseOverItem()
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


bool CharacterMenu::IsEasyCharacter()
{
	if(m_nCharacter == 0)
		return true;
	return false;
}


void CharacterMenu::AskCharacter()
{
	m_pMenuMgr->ShowDialog(MENUDIALOG_CHARACTER);
}


void CharacterMenu::SetMessage(char *pText, float fTime)
{
	m_fMessageTime = g_pClientDE->GetTime() + fTime;

	int nLength = strlen(pText);
	char *pLine = pText;
	char *pPos = pText;
	m_nLines = 0;
	for(int i=0; i < nLength; i++)
	{
		if(m_nLines >= MAX_CHARACTERMENU_LINES)
			break;
		if(*pPos == '\n')
		{
			int nLine = pPos - pLine;
			strncpy(m_Message[m_nLines], pLine, nLine);
			pPos++;
			pLine = pPos;
			m_Message[m_nLines][nLine] = 0;
			m_nLines++;
		}
		pPos++;
	}

	int nLine = pPos - pLine;
	if(m_nLines < MAX_CHARACTERMENU_LINES && nLine > 0)
	{
		strncpy(m_Message[m_nLines], pLine, nLine);
		m_Message[m_nLines][nLine] = 0;
		m_nLines++;
	}
	if(m_nLines <= 0)
		m_fMessageTime = 0.0f;
}


bool CharacterMenu::OnKey(int nKey, bool bFirst)
{
	if(!m_bActive)
		return true;

	if(nKey == VK_ESCAPE)
	{
		Term();
		m_pMenuMgr->SetMenu(m_pParent);
		return true;
	}
	if(nKey == VK_UP)
	{
		m_pItems[m_nButton]->SetHighlight(false, false);
		m_nButton--;
		if(m_nButton < 0)
			m_nButton = m_nItems-1;
		m_pItems[m_nButton]->SetHighlight(true, false);
		return true;
	}
	if(nKey == VK_DOWN)
	{
		m_pItems[m_nButton]->SetHighlight(false, false);
		m_nButton++;
		if(m_nButton >= m_nItems)
			m_nButton = 0;
		m_pItems[m_nButton]->SetHighlight(true, false);
		return true;
	}
	if(nKey == VK_LEFT)
	{
		TurnLeft();
		return true;
	}
	if(nKey == VK_RIGHT)
	{
		TurnRight();
		return true;
	}
	if((nKey == VK_RETURN || nKey == VK_LBUTTON) && !m_bTurning)
	{
		if(nKey != VK_LBUTTON || IsMouseOverItem())
		{
			m_pItems[m_nButton]->OnClick(true);
			if(m_nButton == CHARACTERMENU_LEFT)
			{
				TurnLeft();
				return true;
			}
			if(m_nButton == CHARACTERMENU_RIGHT)
			{
				TurnRight();
				return true;
			}
			if(m_nButton == CHARACTERMENU_START)
			{
				if(!IsEasyCharacter())
					AskCharacter();
				else
					StartLoading();
				return true;
			}
			if(m_nButton == CHARACTERMENU_BACK)
			{
				m_pMenuMgr->SetMenu(m_pParent);
				Term();
				return true;
			}
		}
	}
	return true;
}


void CharacterMenu::Start()
{
	if(m_bActive)
		m_nButton = 0;
}


void CharacterMenu::DrawScene()
{
	int i;

	if(!m_pCamera || !m_pObjects)
		return;

	m_pObjects->Clear();
	if(m_pLights)
	{
		for(i=0; i < m_pLights->m_nLights; i++)
			m_pObjects->Add(m_pLights->Get(i)->m_hLight);
	}
	for(i=0; i < NUM_CHARACTERS; i++)
	{
		if(m_pAvatars[i])
			m_pAvatars[i]->AddObjects(m_pObjects);
		if(m_pHeads[i])
			m_pHeads[i]->AddObjects(m_pObjects);
	}
	m_Cube.AddObjects(m_pObjects);

	RenderList *pList = m_pObjects;
	m_pCamera->Render(pList->m_pObjects, pList->m_nObjects);
}


bool CharacterMenu::CreateScene()
{
	DVector vDir;
	DRotation rRot;

	FreeScene();
	VEC_SET(vDir, 0.0f, 0.0f, -1.0f);
	g_pClientDE->AlignRotation(&rRot, &vDir, &g_vUp);

	for(int i=0; i < NUM_CHARACTERS; i++)
	{
		m_pAvatars[i] = new Avatar;
		if(m_pAvatars[i])
		{
			DVector vUp, vRight, vPos;

			g_pClientDE->GetRotationVectors(&rRot, &vUp, &vRight, &vDir);
			VEC_MULSCALAR(vPos, vDir, 75.0f);
			VEC_ADD(vPos, s_vCenter, vPos);
			vPos.y -= 2.0f;
			m_pAvatars[i]->Create(i, &vPos, &rRot, 0);
		}

		m_pHeads[i] = new AvatarHead;
		if(m_pHeads[i])
		{
			DVector vUp, vRight, vPos;

			g_pClientDE->GetRotationVectors(&rRot, &vUp, &vRight, &vDir);
			VEC_MULSCALAR(vPos, vDir, 78.0f);
			VEC_ADD(vPos, s_vCenter, vPos);
			if(i == 1)
				vPos.y += 39.0f;
			else
				vPos.y += 40.0f;
			m_pHeads[i]->Create(i, &vPos, &rRot);
		}
		g_pClientDE->EulerRotateY(&rRot, MATH_HALFPI);
	}
	return true;
}


void CharacterMenu::FreeScene()
{
	for(int i=0; i < NUM_CHARACTERS; i++)
	{
		if(m_pAvatars[i])
		{
			delete m_pAvatars[i];
			m_pAvatars[i] = 0;
		}
		if(m_pHeads[i])
		{
			delete m_pHeads[i];
			m_pHeads[i] = 0;
		}
	}
}


bool CharacterMenu::TurnLeft()
{
	if(m_bTurning == true)
		return false;

	m_pHeads[m_nCharacter]->FadeOut(0.5f);

	SoundInfo sound;
	sound.PlayLocalVolume("sounds/menu/rotate1.wav", 2, 100, 0);

	m_fTurn = 0.0f;
	m_fTurnSpeed = MATH_HALFPI;
	m_fStartYaw = m_fYaw;
	m_fYaw = m_fStartYaw + TURN_ANGLE;
	if(m_fYaw > MATH_CIRCLE)
		m_fYaw -= MATH_CIRCLE;
	m_bTurning = true;
	m_bRight = false;
	return true;
}


bool CharacterMenu::TurnRight()
{
	if(m_bTurning == true)
		return false;

	m_pHeads[m_nCharacter]->FadeOut(0.5f);

	SoundInfo sound;
	sound.PlayLocalVolume("sounds/menu/rotate1.wav", 2, 100, 0);

	m_fTurn = 0.0f;
	m_fTurnSpeed = MATH_HALFPI;
	m_fStartYaw = m_fYaw;
	m_fYaw = m_fStartYaw - TURN_ANGLE;
	if(m_fYaw < 0.0f)
		m_fYaw += MATH_CIRCLE;
	m_bTurning = true;
	m_bRight = true;
	return true;
}


void CharacterMenu::UpdateTurn(float fTime)
{
	float fYaw;

	if(!m_bTurning)
		return;

	m_fTurn += fTime * m_fTurnSpeed;
	if(m_fTurn >= TURN_ANGLE)
	{
		fYaw = m_fYaw;
		m_bTurning = false;
		if(m_bRight == true)
			NextCharacter();
		else
			PrevCharacter();
		m_pHeads[m_nCharacter]->FadeIn(1.5f);

		SoundInfo sound;
		sound.PlayLocalVolume(s_pCharacterSounds[m_nCharacter], 2, 100, 0);
	}
	else
	{
		float fAngle = (float)sin(m_fTurn) * TURN_ANGLE;
		if(!m_bRight)
			fYaw = fAngle + m_fStartYaw;
		else
			fYaw = m_fStartYaw - fAngle;
	}
	m_pCamera->m_fYaw = fYaw;
	m_pCamera->Rotate(0.0f, 0.0f);
}


bool CharacterMenu::PrepareGame()
{
	char sPath[_MAX_PATH], sDir[_MAX_DIR], sDrive[_MAX_DRIVE];
	bool bExists = true;

	if(GetGameFolder(sPath, sizeof(sPath)) != 0)
	{
		m_pMenuMgr->ShowMessage(GetTableString(42));
		return false;
	}
	_splitpath(sPath, sDrive, sDir, 0, 0);

	sprintf(sPath, "%s%ssave", sDrive, sDir);
	if(_access(sPath, 0) == -1)
	{
		if(_mkdir(sPath) == -1)
		{
			m_pMenuMgr->ShowMessage(GetTableString(43));
			return false;
		}
		bExists = false;
	}

	sprintf(sPath, "%s%ssave\\%s", sDrive, sDir, g_pSettings->m_Group0444[1].m_Text);
	if(_access(sPath, 0) == -1)
	{
		if(_mkdir(sPath) == -1)
		{
			m_pMenuMgr->ShowMessage(GetTableString(44));
			return false;
		}
	}
	else if(bExists == true)
	{
		sprintf(sPath, "%s%ssave\\%s\\%s", sDrive, sDir, g_pSettings->m_Group0444[1].m_Text, "AutoSave.nmc");
		if(_access(sPath, 0) != -1)
		{
			m_pMenuMgr->ShowDialog(MENUDIALOG_NEWGAME);
			return bExists;
		}
	}
	return StartGame();
}


char* CharacterMenu::GetWorld(int nRealm)
{
	float fIndex = 0.0f;

	switch(nRealm)
	{
		case 0:
			if(!g_ExternalData.GetFloat("WorldOrder", "WaterStart", &fIndex))
				fIndex = 0.0f;
			break;
		case 1:
			if(!g_ExternalData.GetFloat("WorldOrder", "EarthStart", &fIndex))
				fIndex = 0.0f;
			break;
		case 2:
			if(!g_ExternalData.GetFloat("WorldOrder", "AirStart", &fIndex))
				fIndex = 0.0f;
			break;
		case 3:
			if(!g_ExternalData.GetFloat("WorldOrder", "FireStart", &fIndex))
				fIndex = 0.0f;
			break;
		case 4:
			if(!g_ExternalData.GetFloat("WorldOrder", "NightmareStart", &fIndex))
				fIndex = 0.0f;
			break;
		default:
			return 0;
	}

	int nIndex = (int)fIndex;
	if(nIndex < g_pWorldOrder->m_nNames)
		return g_pWorldOrder->m_ppNames[nIndex];
	return 0;
}


void CharacterMenu::StartLoading()
{
	m_hLoading = LoadLevelPicture(GetWorld(m_nCharacter));
	m_bStartGame = true;
}


bool CharacterMenu::StartGame()
{
	RestoreFog();

	g_LevelStats.m_nDifficulty = (int)g_pSettings->m_Group0444[15].GetFloat();
	g_LevelStats.m_nRealm = m_nCharacter;
	char *pWorld = GetWorld(g_LevelStats.m_nRealm);
	if(!pWorld)
		return false;

	if(!g_pClientShell->StartGame(pWorld, 0, STARTGAME_CLIENT, 0, 0, 1))
	{
		m_pMenuMgr->ShowMessage(GetTableString(45));
		return false;
	}
	return true;
}


void CharacterMenu::OnDialog(int nDialog, int nAnswer)
{
	switch(nDialog)
	{
		case MENUDIALOG_NEWGAME:
		case MENUDIALOG_CHARACTER:
			if(nAnswer == 2)
				StartLoading();
			break;
	}
}


void CharacterMenu::OnMessage(int nMessage)
{
	if(nMessage == 5)
	{
		Term();
		m_pMenuMgr->SetMenu(m_pParent);
	}
}


void CharacterMenu::NextCharacter()
{
	int nCharacter = m_nCharacter + 1;
	if(nCharacter >= NUM_CHARACTERS)
		nCharacter = 0;
	m_nCharacter = nCharacter;
	g_LevelStats.m_nCharacter = nCharacter;
}


void CharacterMenu::PrevCharacter()
{
	int nCharacter = m_nCharacter - 1;
	if(nCharacter < 0)
		nCharacter = NUM_CHARACTERS-1;
	m_nCharacter = nCharacter;
	g_LevelStats.m_nCharacter = nCharacter;
}
