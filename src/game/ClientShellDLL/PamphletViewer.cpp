// PamphletViewer.cpp -- the book that shows the pamphlets.
//
// cshell.dll 0x200dcf30 to 0x200df360. The names are ours.

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "PamphletViewer.h"
#include "BitmapFont.h"
#include "ClientShell.h"
#include "ConVar.h"
#include "InputLock.h"
#include "ShellParts.h"
#include "IndexFile.h"
#include "ObjectCreate.h"
#include "Sound.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/space.h"
#endif

#define PAMPHLET_PRESS_TIME		0.2f
#define PAMPHLET_CAMERA_DIST	150.0f
#define PAMPHLET_CAMERA_YAW		0.785398185f
#define PAMPHLET_CAMERA_PITCH	0.392699093f
#define PAMPHLET_LIGHT_RADIUS	512.0f
#define PAMPHLET_ROTATE_DELAY	5.0f

// The places are for a screen of 640 by 480.
struct PamphletButtonData
{
	int			m_nType;				// not in use
	char		*m_pNormal;
	char		*m_pCurrent;
	char		*m_pHighlight;
	int			m_nX;
	int			m_nY;
};

static PamphletButtonData	s_Buttons[NUM_PAMPHLET_BUTTONS] =		// 0x201221d8
{
	{0, "interface/tome/pam_armor_n.pcx", "interface/tome/pam_armor_s.pcx", "interface/tome/pam_armor_mo.pcx", 18, 1},
	{1, "interface/tome/pam_weap_n.pcx", "interface/tome/pam_weap_s.pcx", "interface/tome/pam_weap_mo.pcx", 117, 1},
	{4, "interface/tome/pam_enem_n.pcx", "interface/tome/pam_enem_s.pcx", "interface/tome/pam_enem_mo.pcx", 210, 1},
	{3, "interface/tome/pam_hazard_n.pcx", "interface/tome/pam_hazard_s.pcx", "interface/tome/pam_hazard_mo.pcx", 344, 1},
	{2, "interface/tome/pam_char_n.pcx", "interface/tome/pam_char_s.pcx", "interface/tome/pam_char_mo.pcx", 441, 1},
	{5, "interface/tome/pam_leftflip_n.pcx", "interface/tome/pam_leftflip_mo.pcx", "interface/tome/pam_leftflip_mo.pcx", 16, 388},
	{6, "interface/tome/pam_rightflip_n.pcx", "interface/tome/pam_rightflip_mo.pcx", "interface/tome/pam_rightflip_mo.pcx", 500, 388},
	{7, "interface/tome/pam_exit_n.pcx", "interface/tome/pam_exit_s.pcx", "interface/tome/pam_exit_mo.pcx", 604, 270}
};

PamphletViewer		g_PamphletViewer;		// 0x201d7bb8
static DVector		s_vModelPos(0.0f, 0.0f, 0.0f);	// 0x201d7ba8
static BitmapFont	s_TextFont;				// 0x201d7668
static BitmapFont	s_TitleFont;			// 0x201d7128


PamphletViewer::PamphletViewer() : m_rCamera(0.0f, 0.0f, 0.0f, 1.0f)
{
	m_hModel = 0;
	Reset();
}


PamphletViewer::~PamphletViewer()
{
	FreeText();
}


void PamphletViewer::Reset()
{
	m_nPage = PAMPHLET_FIENDS;
	m_pCursor = 0;
	m_bOpen = false;
	m_pCamera = 0;
	m_hModel = 0;
	m_pLight = 0;
	m_hPicture = 0;

	for(int i=0; i < NUM_PAMPHLET_PAGES; i++)
	{
		m_Pages[i].m_nCount = 0;
		m_Pages[i].m_nCurrent = 0;
		m_Pages[i].m_bLoaded = false;
	}
}


bool PamphletViewer::Open()
{
#ifdef KISSSRC_MODERN
	MODERN_PAGE

#endif
	DDWORD nWidth, nHeight;

	g_pCommonLT->SetConVar2("pam_vars", "0.0", 0);
	g_pCommonLT->SetConVar2("pam_scale", "1.0", 0);
	g_pCommonLT->SetConVar2("pam_yrot", "0.0", 0);

	m_nPressed = -1;
	m_pDisplay = g_pClientShell->GetDisplay();

	m_pCursor = new MenuCursor;
	if(!m_pCursor)
	{
		Close();
		return false;
	}
	if(!m_pCursor->Init(m_pDisplay, 0, 0))
	{
		Close();
		return false;
	}
	m_pCursor->m_nPicture = 0;
	m_pCursor->ForgetBackground();

	for(int i=0; i < NUM_PAMPHLET_BUTTONS; i++)
	{
		m_Buttons[i].InitCursor(g_pClientDE, m_pDisplay, m_pCursor);
		m_Buttons[i].Load(s_Buttons[i].m_pNormal, s_Buttons[i].m_pHighlight, s_Buttons[i].m_pCurrent);
		m_Buttons[i].m_nX = s_Buttons[i].m_nX;
		m_Buttons[i].m_nY = s_Buttons[i].m_nY;
		m_Buttons[i].m_bTransparent = true;
	}

	m_hBackground = g_pClientDE->CreateSurfaceFromBitmap("interface/tome/pam_background.pcx");
	if(!m_hBackground)
	{
		Close();
		return false;
	}

	g_pClientDE->GetSurfaceDims(m_hBackground, &nWidth, &nHeight);
	m_rcBackground.left = m_rcBackground.top = 0;
	m_rcBackground.right = nWidth;
	m_rcBackground.bottom = nHeight;
	HDECOLOR hColor = g_pClientDE->CreateColor(1.0f, 0.0f, 1.0f, DTRUE);
	g_pClientDE->OptimizeSurface(m_hBackground, hColor);

	InitScreen();
	CreateCamera();
	CreateLight();
	g_pClientShell->GetCameraRotation(&m_rCamera);
	Press(m_nPage);

	s_TextFont.Init(g_pClientDE, m_pDisplay, "interface/menu_pamphlet.pcf", true);
	s_TitleFont.Init(g_pClientDE, m_pDisplay, "interface/menu_pamphlet2.pcf", true);

	m_bOpen = true;
	m_nClose = 0;
	g_pClientShell->m_nState = CLIENTSTATE_PAMPHLET;
	g_pClientShell->PauseServer(true, false);
	g_InputLock.Lock(IT_COMMANDS, DISABLE_MENU, 0.0f);
	return true;
}


void PamphletViewer::Close()
{
	int i;

	g_pClientShell->PauseServer(false, false);
	s_TextFont.Term();
	s_TitleFont.Term();

	if(m_pCursor)
	{
		delete m_pCursor;
		m_pCursor = 0;
	}
	if(m_hBackground)
	{
		g_pClientDE->DeleteSurface(m_hBackground);
		m_hBackground = 0;
	}

	for(i=0; i < NUM_PAMPHLET_BUTTONS; i++)
		m_Buttons[i].Term();

	if(m_pCamera)
	{
		delete m_pCamera;
		m_pCamera = 0;
	}
	if(m_hModel)
		DeleteHooked(m_hModel);
	if(m_pLight)
	{
		delete m_pLight;
		m_pLight = 0;
	}

	DRotation rCamera = m_rCamera;
	g_pClientDE->SetObjectRotation(g_pClientShell->m_hCamera, &rCamera);

	m_bOpen = false;
	g_InputLock.Unlock(IT_COMMANDS, DISABLE_MENU, 0.5f);
	g_pClientShell->m_nState = CLIENTSTATE_PLAY;
}


void PamphletViewer::InitScreen()
{
	if(!m_pDisplay)
		return;

	m_pDisplay->InitScreen();
	m_pDisplay->RequestClear();
	m_nScreenWidth = m_pDisplay->m_nWidth;
	m_nScreenHeight = m_pDisplay->m_nHeight;

	if(m_pCursor)
	{
		m_pCursor->Reset();
		m_pCursor->m_nPicture = 0;
		m_pCursor->m_fX = 0.0f;
		m_pCursor->m_fY = 0.0f;
	}

	m_rcScreen.left = m_rcScreen.top = 0;
	m_rcScreen.right = m_nScreenWidth;
	m_rcScreen.bottom = m_nScreenHeight;
}


bool PamphletViewer::IsOnButton()
{
	DDWORD x = (DDWORD)m_pCursor->m_fX;
	DDWORD y = (DDWORD)m_pCursor->m_fY;

	for(int i=0; i < NUM_PAMPHLET_BUTTONS; i++)
	{
		if(m_Buttons[i].IsInside(x, y))
			return true;
	}
	return false;
}


void PamphletViewer::Draw()
{
	float fOldX = m_pCursor->m_fX;
	float fOldY = m_pCursor->m_fY;

	m_pCursor->Move(m_nScreenWidth, m_nScreenHeight);

	if(m_bCursorHidden)
	{
		float fX = m_pCursor->m_fX;
		float fY = m_pCursor->m_fY;
		if(fabs(fOldX - fX) > 2.0 || fabs(fOldY - fY) > 2.0)
			ShowCursor();
	}

	if(!m_bCursorHidden)
	{
		m_nSelected = -1;
		DDWORD x = (DDWORD)m_pCursor->m_fX;
		DDWORD y = (DDWORD)m_pCursor->m_fY;

		for(int i=0; i < NUM_PAMPHLET_BUTTONS; i++)
		{
			if(m_Buttons[i].IsInside(x, y))
			{
				m_nSelected = i;
				m_Buttons[i].SetHighlight(true, false);
			}
			else
				m_Buttons[i].SetHighlight(false, false);
		}
	}

	if(m_Timer.IsDone(g_pClientDE->GetFrameTime()))
	{
		m_Buttons[m_nPressed].OnClick(false);
		m_Buttons[m_nPressed].SetCurrent(false);
		m_Buttons[m_nPressed].Redraw();
		m_nPressed = -1;
	}

	DrawPage();

	if(m_nClose)
	{
		m_nClose--;
		if(!m_nClose)
			Close();
	}
}


void PamphletViewer::DrawPage()
{
	HSURFACE hScreen = m_pDisplay->m_hScreen;

	if(m_pDisplay->m_bClear)
	{
		g_pClientDE->ScaleSurfaceToSurface(hScreen, m_hBackground, &m_rcScreen, &m_rcBackground);

		if(LoadPage(&m_Pages[m_nPage]))
		{
			m_File.DrawBody();
			if(!m_hModel && !m_hPicture)
			{
				m_fAngle = PAMPHLET_CAMERA_YAW;
				CreateModel(m_File.m_Model, m_File.m_Skin);
			}
		}

		if(m_hPicture)
		{
			DRect rcDest;
			float fPicture, fScale, fScreen;
			float fScaleX = 214.0f / m_nPictureWidth;
			float fScaleY = 161.0f / m_nPictureHeight;
			fPicture = fScaleX < fScaleY ? fScaleX : fScaleY;

			HCONSOLEVAR hVar = g_pCommonLT->GetConVar("pam_vars");
			if(hVar && g_pCommonLT->GetVarValueFloat(hVar) != 0.0f)
				fScale = GetVarFloat("pam_scale");
			else
				fScale = (float)atof(m_File.m_Scale);

			fScreen = m_nScreenWidth * (1.0f/640.0f);
			rcDest.left = (int)(fScreen * 60.0f);
			rcDest.top = (int)(fScreen * 155.0f);
			rcDest.right = rcDest.left + (int)(m_nPictureWidth * fScreen * fScale * fPicture) - 1;
			rcDest.bottom = rcDest.top + (int)(m_nPictureHeight * fScreen * fScale * fPicture) - 1;

			DrawFrame(hScreen, 59, 154, 215, 162);
			g_pClientDE->ScaleSurfaceToSurface(hScreen, m_hPicture, &rcDest, &m_rcPicture);
		}
	}

	if(m_pCursor)
		m_pCursor->RestoreBackground(hScreen);

	for(int i=0; i < NUM_PAMPHLET_BUTTONS; i++)
		m_Buttons[i].Draw(hScreen);

	DrawModel();
	m_File.DrawTitle();

	if(m_pCursor)
		m_pCursor->Draw(hScreen);
}


void PamphletViewer::DrawFrame(HSURFACE hDest, DDWORD x, DDWORD y, DDWORD nWidth, DDWORD nHeight)
{
	int nDestWidth, nDestHeight, nX, nY;
	DRect rc;

	m_pDisplay->ScalePos(x, y, &nX, &nY);
	m_pDisplay->ScalePos(nWidth, nHeight, &nDestWidth, &nDestHeight);

	rc.top = nY;
	rc.bottom = nY + nDestHeight;
	rc.left = nX;
	rc.right = nX + nDestWidth;
	HDECOLOR hColor = g_pClientDE->SetupColor2(1.0f, 0.5f, 0.0f, DFALSE);
	g_pClientDE->FillRect(hDest, &rc, hColor);

	hColor = g_pClientDE->SetupColor2(0.0f, 0.0f, 0.0f, DFALSE);
	rc.top++;
	rc.bottom--;
	rc.left++;
	rc.right--;
	g_pClientDE->FillRect(hDest, &rc, hColor);
}


bool PamphletViewer::OnKey(int nKey)
{
	if(!IsOnButton())
	{
		if(m_pCamera->OnKey(nKey, m_pCursor) == true)
		{
			m_pCamera->m_fUsedTime = g_pClientDE->GetTime();
			return true;
		}
	}

	switch(nKey)
	{
		case VK_LBUTTON:
		case VK_RETURN:
			if(m_nSelected != -1)
				Press(m_nSelected);
			break;

		case VK_LEFT:
			HideCursor();
			if(m_nSelected != -1)
				m_Buttons[m_nSelected].SetHighlight(false, false);

			if(m_nSelected > PAMPHLET_CHARACTERS)
			{
				if(m_nSelected == PAMPHLET_LEFT)
					Press(m_nSelected);
				m_nSelected = PAMPHLET_LEFT;
			}
			else
			{
				if(m_nSelected == -1)
					m_nSelected = m_nPage;
				if(m_nSelected > 0)
					m_nSelected--;
			}
			m_Buttons[m_nSelected].SetHighlight(true, false);
			break;

		case VK_RIGHT:
			HideCursor();
			if(m_nSelected != -1)
				m_Buttons[m_nSelected].SetHighlight(false, false);

			if(m_nSelected > PAMPHLET_CHARACTERS)
			{
				if(m_nSelected == PAMPHLET_RIGHT)
					Press(m_nSelected);
				m_nSelected = PAMPHLET_RIGHT;
			}
			else
			{
				if(m_nSelected == -1)
					m_nSelected = m_nPage;
				if(m_nSelected < PAMPHLET_CHARACTERS)
					m_nSelected++;
			}
			m_Buttons[m_nSelected].SetHighlight(true, false);
			break;

		case VK_UP:
			HideCursor();
			if(m_nSelected > PAMPHLET_CHARACTERS)
			{
				m_Buttons[m_nSelected].SetHighlight(false, false);
				m_nSelected = m_nPage;
				m_Buttons[m_nSelected].SetHighlight(true, false);
			}
			break;

		case VK_DOWN:
			HideCursor();
			if(m_nSelected > -1 && m_nSelected <= PAMPHLET_CHARACTERS)
			{
				m_Buttons[m_nSelected].SetHighlight(false, false);
				m_nSelected = PAMPHLET_RIGHT;
				m_Buttons[m_nSelected].SetHighlight(true, false);
			}
			break;

		case VK_ESCAPE:
			if(m_nSelected != -1)
				m_Buttons[m_nSelected].SetHighlight(false, false);
			Press(PAMPHLET_EXIT);
			break;
	}
	return true;
}


void PamphletViewer::HideCursor()
{
	if(m_pCursor && !m_bCursorHidden)
	{
		m_nCursorX = (DDWORD)m_pCursor->m_fX;
		m_nCursorY = (DDWORD)m_pCursor->m_fY;
		m_pCursor->m_fX = (float)(m_nScreenWidth - m_pCursor->GetWidth());
		m_pCursor->m_fY = 0.0f;
		m_pCursor->m_bHidden = true;
		m_bCursorHidden = true;
	}
}


void PamphletViewer::ShowCursor()
{
	if(m_pCursor)
	{
		m_pCursor->m_bHidden = false;
		m_pCursor->m_fX = (float)m_nCursorX;
		m_pCursor->m_fY = (float)m_nCursorY;
		m_bCursorHidden = false;
	}
}


void PamphletViewer::Press(int nButton)
{
	m_Buttons[nButton].OnClick(true);
	m_Buttons[nButton].SetCurrent(true);

	switch(nButton)
	{
		case PAMPHLET_ARTIFACTS:
		case PAMPHLET_WEAPONS:
		case PAMPHLET_FIENDS:
		case PAMPHLET_ARMOR:
		case PAMPHLET_CHARACTERS:
			if(m_nPage != nButton)
			{
				m_nPage = nButton;
				DeleteModel();
				m_pDisplay->RequestClear();
				m_Pages[m_nPage].m_bLoaded = false;
			}
			break;

		case PAMPHLET_LEFT:
			PrevPamphlet();
			m_Timer.Start(PAMPHLET_PRESS_TIME);
			m_nPressed = PAMPHLET_LEFT;
			break;

		case PAMPHLET_RIGHT:
			NextPamphlet();
			m_Timer.Start(PAMPHLET_PRESS_TIME);
			m_nPressed = PAMPHLET_RIGHT;
			break;

		case PAMPHLET_EXIT:
			if(!m_nClose)
				m_nClose = 1;
			break;
	}

	for(int i=0; i < NUM_PAMPHLET_BUTTONS; i++)
	{
		if(i != nButton && i != m_nPressed && i != m_nPage)
		{
			m_Buttons[i].OnClick(false);
			m_Buttons[i].SetCurrent(false);
		}
	}
}


void PamphletViewer::PrevPamphlet()
{
	if(m_Pages[m_nPage].m_nCurrent > 0)
	{
		m_Pages[m_nPage].m_nCurrent--;
		m_pDisplay->RequestClear();
		DeleteModel();
		if(m_pCamera)
		{
			m_pCamera->m_fYaw = PAMPHLET_CAMERA_YAW;
			m_pCamera->m_fPitch = PAMPHLET_CAMERA_PITCH;
			m_pCamera->SetDistance(PAMPHLET_CAMERA_DIST);
			m_pCamera->m_bUsed = false;
		}

		SoundInfo sound;
		sound.PlayLocal("sounds/menu/pageturn1.wav", 2, 0);
		ClearPage();
	}
}


void PamphletViewer::NextPamphlet()
{
	if(m_Pages[m_nPage].m_nCurrent < m_Pages[m_nPage].m_nCount - 1)
	{
		m_Pages[m_nPage].m_nCurrent++;
		m_pDisplay->RequestClear();
		DeleteModel();
		if(m_pCamera)
		{
			m_pCamera->m_fYaw = PAMPHLET_CAMERA_YAW;
			m_pCamera->m_fPitch = PAMPHLET_CAMERA_PITCH;
			m_pCamera->SetDistance(PAMPHLET_CAMERA_DIST);
			m_pCamera->m_bUsed = false;
		}

		SoundInfo sound;
		sound.PlayLocal("sounds/menu/pageturn1.wav", 2, 0);
		ClearPage();
	}
}


void PamphletViewer::ClearPage()
{
	int nPage = m_nPage;
	m_File.Clear();
	m_Pages[nPage].m_bLoaded = false;
}


void PamphletViewer::CreateCamera()
{
	DVector vPos;

	m_pCamera = new MouseCamera;
	vPos.x = s_vModelPos.x;
	vPos.z = s_vModelPos.z + 200.0f;
	vPos.y = s_vModelPos.y;

	if(m_pCamera && m_pCamera->InitPos(&vPos, 36, 68, 255, 320) == true)
	{
		m_pCamera->m_fYaw = PAMPHLET_CAMERA_YAW;
		m_pCamera->m_fPitch = PAMPHLET_CAMERA_PITCH;
		m_pCamera->SetDistance(PAMPHLET_CAMERA_DIST);
	}
}


void PamphletViewer::CreateModel(char *pModel, char *pSkin)
{
	DeleteModel();
	m_hPicture = 0;

	if(strstr(pModel, ".pcx"))
	{
		m_hPicture = g_pClientDE->CreateSurfaceFromBitmap(pModel);
		g_pClientDE->GetSurfaceDims(m_hPicture, &m_nPictureWidth, &m_nPictureHeight);
		m_rcPicture.left = m_rcPicture.top = 0;
		m_rcPicture.right = m_nPictureWidth;
		m_rcPicture.bottom = m_nPictureHeight;
		HDECOLOR hColor = g_pClientDE->CreateColor(1.0f, 0.0f, 1.0f, DTRUE);
		g_pClientDE->OptimizeSurface(m_hPicture, hColor);
		return;
	}

	ObjectCreate create(OT_MODEL);
	create.SetFilename(pModel);
	create.SetSkinName(pSkin);
	*create.m_pFlags = FLAG_VISIBLE | FLAG_NOLIGHT;
	*create.m_pFlags2 = 0x100;
	if(m_hModel = CreateObject(&create))
	{
		DVector vPos;
		DRotation rRot;

		VEC_COPY(vPos, s_vModelPos);
		g_pClientDE->SetObjectPos(m_hModel, &vPos);
		ROT_INIT(rRot);
		g_pClientDE->SetObjectRotation(m_hModel, &rRot);
	}
}


void PamphletViewer::DeleteModel()
{
	if(m_hPicture)
	{
		g_pClientDE->DeleteSurface(m_hPicture);
		m_hPicture = 0;
	}
	if(m_hModel)
	{
		g_pClientDE->DeleteObject(m_hModel);
		m_hModel = 0;
	}
}


void PamphletViewer::DrawModel()
{
	if(!m_hModel || !m_pLight || !m_pLight->m_hLight || !m_pCamera)
		return;

	HSURFACE hScreen = m_pDisplay->m_hScreen;
	int nX, nWidth, nY, nHeight;
	DRect rcSource, rcDest;
	float fYRot, fScale;

	m_pDisplay->ScalePos(35, 67, &nX, &nY);
	m_pDisplay->ScalePos(257, 322, &nWidth, &nHeight);

	rcSource.left = 35;
	rcSource.right = 292;
	rcSource.top = 67;
	rcSource.bottom = 389;
	rcDest.left = nX;
	rcDest.right = nX + nWidth;
	rcDest.top = nY;
	rcDest.bottom = nY + nHeight;
	g_pClientDE->ScaleSurfaceToSurface(hScreen, m_hBackground, &rcDest, &rcSource);

	HCONSOLEVAR hVar = g_pCommonLT->GetConVar("pam_vars");
	if(hVar && g_pCommonLT->GetVarValueFloat(hVar) != 0.0f)
	{
		fYRot = GetVarFloat("pam_yrot");
		fScale = GetVarFloat("pam_scale");
	}
	else
	{
		fYRot = (float)atof(m_File.m_YRot);
		fScale = (float)atof(m_File.m_Scale);
	}

	{
		DVector vScale;
		VEC_SET(vScale, fScale, fScale, fScale);
		g_pClientDE->SetObjectScale(m_hModel, &vScale);
	}

	m_pCamera->Update();
	if(!m_pCamera->m_bUsed)
	{
		if(m_File.m_bRotate)
		{
			DRotation rRot;
			ROT_INIT(rRot);
			g_pClientDE->EulerRotateY(&rRot, m_fAngle);
			g_pClientDE->SetObjectRotation(m_hModel, &rRot);

			m_fAngle += g_pClientDE->GetFrameTime() * (MATH_PI*0.5f);
			if(m_fAngle > MATH_PI*2.0f)
				m_fAngle -= MATH_PI*2.0f;
		}
		else
		{
			DRotation rRot;
			ROT_INIT(rRot);
			g_pClientDE->EulerRotateY(&rRot, (float)(fYRot * MATH_PI) * (1.0f/180.0f));
			g_pClientDE->SetObjectRotation(m_hModel, &rRot);
		}
	}
	else
	{
		float fTime = m_pCamera->m_fUsedTime;
		if(g_pClientDE->GetTime() - fTime > PAMPHLET_ROTATE_DELAY && m_File.m_bRotate)
			m_pCamera->m_bUsed = false;
	}

	DVector vColor;
	VEC_SET(vColor, 1.0f, 0.7f, 0.7f);
	g_pClientDE->ClearScreen(DNULL, CLEARSCREEN_RENDER, (HDECOLOR)&vColor);
	g_pClientDE->EndOptimized2D();

	m_pLight->Update(g_pClientDE->GetFrameTime());
	HLOCALOBJ hObjects[3];
	hObjects[0] = m_pLight->m_hLight;
	hObjects[1] = m_hModel;
	m_pCamera->Render(hObjects, 2);
	g_pClientDE->StartOptimized2D();
}


void PamphletViewer::CreateLight()
{
	if(m_pLight)
		return;

	m_pLight = new SceneLight;
	if(m_pLight)
	{
		m_pLight->Create(0);
		m_pLight->SetMove(LIGHTMOVE_WITH, m_pCamera->m_hCamera);
		m_pLight->SetColor(0.75f, 0.75f, 0.75f);
		m_pLight->SetRadius(PAMPHLET_LIGHT_RADIUS);
		m_nLights++;
	}
}


bool PamphletViewer::LoadPage(PamphletPage *pPage)
{
	if(pPage->m_bLoaded)
		return true;

	FreeText();

	if(!pPage->m_nCount)
		return false;

	int nPamphlet = pPage->m_Pamphlets[pPage->m_nCurrent];
	if(!m_File.Open(nPamphlet))
	{
		m_File.Close();
		return false;
	}
	m_File.Parse();
	m_File.Close();
	pPage->m_bLoaded = true;
	return true;
}


void PamphletViewer::FreeText()
{
	m_File.Free();
	ClearPage();
}


// RETAIL BUG: nothing deletes the text of the file.
bool PamphletViewer::Add(int nPamphlet)
{
	PamphletFile file;
	int nPage;

	if(!file.Open(nPamphlet))
	{
		file.Close();
		return false;
	}
	file.Parse();
	file.Close();

	if(strstr("artifacts", file.m_Category) || strstr("artefacts", file.m_Category))
		nPage = PAMPHLET_ARTIFACTS;
	else if(strstr("weapons", file.m_Category))
		nPage = PAMPHLET_WEAPONS;
	else if(strstr("characters", file.m_Category))
		nPage = PAMPHLET_CHARACTERS;
	else if(strstr("fiends", file.m_Category))
		nPage = PAMPHLET_FIENDS;
	else if(strstr("armor", file.m_Category))
		nPage = PAMPHLET_ARMOR;
	else
		return false;

	PamphletPage *pPage = &m_Pages[nPage];
	if(pPage->m_nCount >= MAX_PAGE_PAMPHLETS)
		return false;
	for(int i=0; i < pPage->m_nCount; i++)
	{
		if(pPage->m_Pamphlets[i] == nPamphlet)
			return false;
	}

	pPage->m_Pamphlets[pPage->m_nCount] = nPamphlet;
	pPage->m_nCount++;
	m_nPage = nPage;
	pPage->m_nCurrent = pPage->m_nCount - 1;
	m_Pages[m_nPage].m_bLoaded = false;
	LoadPage(&m_Pages[m_nPage]);
	return true;
}


void PamphletViewer::Save(HMESSAGEWRITE hWrite)
{
	g_pClientDE->WriteToMessageByte(hWrite, (DBYTE)m_nPage);
	g_pClientDE->WriteToMessageByte(hWrite, (DBYTE)m_nSelected);

	for(int i=0; i < NUM_PAMPHLET_PAGES; i++)
	{
		g_pClientDE->WriteToMessageDWord(hWrite, m_Pages[i].m_nCurrent);
		g_pClientDE->WriteToMessageDWord(hWrite, m_Pages[i].m_nCount);
		for(int j=0; j < m_Pages[i].m_nCount; j++)
			g_pClientDE->WriteToMessageDWord(hWrite, m_Pages[i].m_Pamphlets[j]);
	}
}


void PamphletViewer::Load(HMESSAGEREAD hRead)
{
	Reset();
	m_nPage = g_pClientDE->ReadFromMessageByte(hRead);
	m_nSelected = g_pClientDE->ReadFromMessageByte(hRead);

	for(int i=0; i < NUM_PAMPHLET_PAGES; i++)
	{
		m_Pages[i].m_nCurrent = g_pClientDE->ReadFromMessageDWord(hRead);
		m_Pages[i].m_nCount = g_pClientDE->ReadFromMessageDWord(hRead);
		for(int j=0; j < m_Pages[i].m_nCount; j++)
			m_Pages[i].m_Pamphlets[j] = g_pClientDE->ReadFromMessageDWord(hRead);
		m_Pages[i].m_bLoaded = false;
	}
}


PamphletFile::PamphletFile()
{
	m_pStream = 0;
	m_pText = 0;
	strcpy(m_Scale, "1.0");
	strcpy(m_YRot, "0.0");
}


bool PamphletFile::Open(int nPamphlet)
{
	char path[128];

	m_pDisplay = g_pClientShell->GetDisplay();

	char *pName = g_pPamphletIndices->GetName(nPamphlet);
	if(!pName)
		return false;

	sprintf(path, "interface/tome/pamphlets/%s", pName);
	if(g_pClientDE->OpenFile(path, &m_pStream) != DE_OK)
		return false;

	m_pStream->GetLen(&m_nSize);
	m_pText = new char[m_nSize + 1];
	if(!m_pText)
		return false;

	m_pEnd = m_pText + m_nSize;
	*m_pEnd = 0;
	m_pStream->SeekTo(0);
	m_pStream->Read(m_pText, m_nSize);
	return true;
}


void PamphletFile::Close()
{
	if(m_pStream)
	{
		m_pStream->Release();
		m_pStream = 0;
	}
}


void PamphletFile::Parse()
{
	GetField("category", m_Category, sizeof(m_Category));
	GetField("title", m_Title, sizeof(m_Title));
	GetField("model", m_Model, sizeof(m_Model));
	GetField("skin", m_Skin, sizeof(m_Skin));
	GetField("anim", m_Anim, sizeof(m_Anim));
	GetField("scale", m_Scale, sizeof(m_Scale));
	if(GetField("yrot", m_YRot, sizeof(m_YRot)))
		m_bRotate = false;
	else
		m_bRotate = true;
}


// A field is "[name: value]".
bool PamphletFile::GetField(char *pName, char *pOut, int nMax)
{
	char tag[128];
	char *pValue, *pEnd;
	char cOld;
	bool bFound = false;

	sprintf(tag, "[%s: ", pName);
	pValue = strstr(m_pText, tag);
	if(pValue)
	{
		pValue += strlen(tag);
		pEnd = strstr(pValue, "]");
		if(pEnd)
		{
			cOld = *pEnd;
			*pEnd = 0;
			if((int)strlen(pValue) < nMax)
			{
				bFound = true;
				strcpy(pOut, pValue);
			}
			*pEnd = cOld;
		}
	}
	return bFound;
}


void PamphletFile::DrawTitle()
{
	DDWORD nWidth, nHeight;

	if(!m_pDisplay)
		return;

	HSURFACE hScreen = m_pDisplay->m_hScreen;
	s_TitleFont.GetTextSize(m_Title, (int*)&nWidth, (int*)&nHeight);

	if(nWidth > 255)
	{
		float fScale = 255.0f / nWidth;
		nHeight = (DDWORD)(nHeight * fScale);
		s_TitleFont.DrawScaled(hScreen, 36, 74 - nHeight/2, fScale, fScale, m_Title);
	}
	else
		s_TitleFont.DrawScaled(hScreen, 164 - nWidth/2, 74 - nHeight/2, m_Title);
}


void PamphletFile::DrawBody()
{
	char *pText = strstr(m_pText, "[start]");
	if(pText)
	{
		pText += strlen("[start]");
		while(*pText == ' ' || *pText == '\r' || *pText == '\n')
			pText++;
		DrawLines(pText, 332, 46, 244, 342);
	}
}


char* PamphletFile::DrawLines(char *pText, int x, int y, int nWidth, int nHeight)
{
	HSURFACE hScreen = m_pDisplay->m_hScreen;
	nHeight += y - s_TextFont.GetHeight();		// the end
	char *p = pText;

	while(*p && y < nHeight)
	{
		int nLine = 0;
		while(nLine < nWidth-4 && *p && *p != '\n' && *p != '\r')
		{
			nLine += s_TextFont.GetWidth(*p++) + 1;
		}

		// Go back to the end of a word.
		char *pBreak = p;
		while(*p && p > pText && *p != '\n' && *p != ' ' && *p != '\r')
			p--;
		if(p == pText)
			p = pBreak - 1;

		char cOld = *p;
		*p = 0;
		s_TextFont.PrintAligned(hScreen, x, y, ALIGN_SCALED, "%s", pText);
		*p = cOld;
		if(cOld == ' ')
			p++;

		if(*p && *p == '\r' && p[1] == '\n')
		{
			while(*p && *p == '\r' && p[1] == '\n')
			{
				p += 2;
				y += s_TextFont.GetHeight();
			}
		}
		else
			y += s_TextFont.GetHeight();

		pText = p;
	}
	return p;
}
