// DisplayMgr.cpp -- the screen: the mode, the sizes and the main surface.
//
// cshell.dll 0x200e2720 to 0x200e2d40, and 0x200e3fb0. The names are ours.

#include "DisplayMgr.h"
#include "Settings.h"
#include "StrCopy.h"
#ifdef KISSSRC_MODERN
#include "ClientShell.h"
#define M22_UISCALE_IMPLEMENTATION
#include "../../modern/cshell/displaymenu.h"
#include "../../modern/cshell/space.h"
#endif


#ifdef KISSSRC_MODERN
void ModernSpace::UpdateDisplay()
{
	DisplayMgr *pDisplay = g_pClientShell ? g_pClientShell->m_pDisplay : 0;
	if(!pDisplay)
		return;

	DRect rect;
	pDisplay->m_hScreen = g_pClientDE->GetScreenSurface();
	pDisplay->GetScreenRect(&rect);
}


#endif
DisplayMgr::DisplayMgr()
{
	Reset();
}


void DisplayMgr::Reset()
{
	m_bHasOldMode = false;
	m_bOldWindowed = false;
	m_bWindowed = false;
	m_bNewMode = false;
	m_vClearColor.x = 0.0f;
	m_vClearColor.y = 0.0f;
	m_vClearColor.z = 0.0f;
}


int DisplayMgr::InitScreen()
{
	DRect rcScreen;
	DDWORD nBackBuffers;

	m_hScreen = g_pClientDE->GetScreenSurface();
	GetScreenRect(&rcScreen);

	g_pClientDE->GetNumBackBuffers(&nBackBuffers);
	g_pClientDE->CPrint("BackBufferCount: %i", nBackBuffers);

	m_nBuffers = nBackBuffers + 1;
	RequestClear();
	m_bAlwaysClear = true;
	return 0;
}


void DisplayMgr::SaveMode()
{
	RMode mode;

	if(g_pClientDE->GetRenderMode(&mode) == LT_OK)
	{
		g_pSettings->SetText(SETTINGS_DISPLAY, 0, mode.m_RenderDLL);
		g_pSettings->SetText(SETTINGS_DISPLAY, 1, mode.m_InternalName);
		g_pSettings->SetFloat(SETTINGS_DISPLAY, 2, (float)mode.m_Width);
		g_pSettings->SetFloat(SETTINGS_DISPLAY, 3, (float)mode.m_Height);
		g_pSettings->SetFloat(SETTINGS_DISPLAY, 4, (float)mode.m_BitDepth);
	}
}


int DisplayMgr::Init(RMode *pMode, bool bSave)
{
	RMode mode;

	if(!pMode)
		return 1;

	if(g_pClientDE->GetRenderMode(&mode) == LT_OK)
	{
		m_OldMode = mode;
		m_bOldWindowed = m_bWindowed;
		m_bHasOldMode = true;
	}

	if(g_pClientDE->SetRenderMode(pMode) != LT_OK)
	{
		g_pClientDE->Shutdown();
		return 1;
	}

	*(DBYTE*)&m_bWindowed = (DBYTE)g_pSettings->m_Group1be4[5].m_fValue;
	if(bSave == true)
		SaveMode();
	g_pSettings->Apply();
	return InitScreen();
}


int DisplayMgr::RestoreMode(int nReason)
{
	if(!m_bHasOldMode)
		return 1;

	if(nReason == 1)
		nReason = 0;
#ifdef KISSSRC_MODERN
	ModernRestoreWindow();
#endif

	g_pSettings->SetFloat(SETTINGS_DISPLAY, 5, m_bOldWindowed == true ? 1.0f : 0.0f);
	m_nReason = nReason;
	m_NewMode = m_OldMode;
	m_bNewMode = true;
	return 0;
}


void DisplayMgr::SetModeFromSettings(int nReason)
{
	m_NewMode.m_Width = (int)g_pSettings->m_Group1be4[2].m_fValue;
	m_NewMode.m_Height = (int)g_pSettings->m_Group1be4[3].m_fValue;
	m_NewMode.m_BitDepth = (int)g_pSettings->m_Group1be4[4].m_fValue;
	strncpy(m_NewMode.m_InternalName, g_pSettings->m_Group1be4[1].m_Text, sizeof(m_NewMode.m_InternalName)-1);
	m_NewMode.m_InternalName[sizeof(m_NewMode.m_InternalName)-1] = 0;
	strncpy(m_NewMode.m_RenderDLL, g_pSettings->m_Group1be4[0].m_Text, sizeof(m_NewMode.m_RenderDLL)-1);
	m_NewMode.m_RenderDLL[sizeof(m_NewMode.m_RenderDLL)-1] = 0;
	m_bNewMode = true;
	m_nReason = nReason;
}


int DisplayMgr::GetScreenRect(DRect *pRect)
{
	if(!m_hScreen)
		return 1;

	g_pClientDE->GetSurfaceDims(m_hScreen, &m_nWidth, &m_nHeight);
	pRect->left = 0;
	pRect->top = 0;
	pRect->right = m_nWidth;
	pRect->bottom = m_nHeight;
	m_rcScreen = *pRect;
	return 0;
}


void DisplayMgr::ShowTitle(HLOCALOBJ hCamera)
{
	HSURFACE hTitle = g_pClientDE->CreateSurfaceFromBitmap("menu/titlescreen.pcx");
	if(!hTitle)
		return;

	DDWORD nWidth, nHeight;
	DRect rcTitle;
#ifdef KISSSRC_MODERN
	MODERN_PAGE
#endif

	g_pClientDE->GetSurfaceDims(hTitle, &nWidth, &nHeight);
	rcTitle.top = 0;
	rcTitle.left = 0;
	rcTitle.right = nWidth;
	rcTitle.bottom = nHeight;

	g_pClientDE->ClearScreen(0, CLEARSCREEN_SCREEN, 0);
	g_pClientDE->Start3D();
	g_pClientDE->RenderCamera(hCamera);
	g_pClientDE->StartOptimized2D();
	g_pClientDE->ScaleSurfaceToSurface(m_hScreen, hTitle, &m_rcScreen, &rcTitle);
	g_pClientDE->EndOptimized2D();
	g_pClientDE->End3D();
	g_pClientDE->FlipScreen(0);
	g_pClientDE->DeleteSurface(hTitle);
}


bool DisplayMgr::Clear()
{
	if(m_bAlwaysClear == true || m_bClear)
	{
		g_pClientDE->ClearScreen(0, CLEARSCREEN_SCREEN | CLEARSCREEN_RENDER, (DDWORD)&m_vClearColor);
		return true;
	}
	return false;
}


void DisplayMgr::Flip(DDWORD dwFlags)
{
	g_pClientDE->FlipScreen(dwFlags);

	if(--m_nClears <= 0)
	{
		m_nClears = 0;
		m_bClear = false;
	}

	m_nLastBuffer = m_nBuffer;
	if(++m_nBuffer >= m_nBuffers)
		m_nBuffer = 0;
}


// From 640 x 480 to the size of the screen.
void DisplayMgr::ScalePos(DDWORD x, DDWORD y, int *pX, int *pY)
{
	float fScaleY = m_nHeight * (1.0f/480.0f);
	float fScaleX = m_nWidth * (1.0f/640.0f);
	*pX = (int)(x * fScaleX);
	*pY = (int)(y * fScaleY);
}


void DisplayMgr::SetClearColor(float r, float g, float b)
{
	m_vClearColor.x = r;
	m_vClearColor.y = g;
	m_vClearColor.z = b;
}
