// PauseScreen.cpp -- the picture of the pause.
//
// cshell.dll 0x200ac740 to 0x200ac9a0. The names are ours.

#include "ScreenMgr.h"
#include "ClientShell.h"
#include "DisplayMgr.h"

#define SCALE_X(display)	((float)(display)->m_nWidth * (1.0f/640.0f))
#define SCALE_Y(display)	((float)(display)->m_nHeight * (1.0f/480.0f))


PauseScreen::PauseScreen()
{
	m_hPicture = 0;
}


PauseScreen::~PauseScreen()
{
	Term();
}


void PauseScreen::SetDisplay()
{
}


void PauseScreen::Init()
{
	if(!m_pDisplay)
		m_pDisplay = g_pClientShell->GetDisplay();
	m_hPicture = g_pClientDE->CreateSurfaceFromBitmap("Screens/Pause/Paused.pcx");
}


void PauseScreen::Draw(HSURFACE hDest)
{
	DDWORD nWidth, nHeight;

	g_pClientDE->GetSurfaceDims(m_hPicture, &nWidth, &nHeight);
	DisplayMgr *pDisplay = m_pDisplay;
	DDWORD x = (DDWORD)((640.0f - (float)nWidth) * 0.5f);
	x = (DDWORD)((float)x * SCALE_X(pDisplay));
	DDWORD y = (DDWORD)((480.0f - (float)nHeight) * 0.5f);
	y = (DDWORD)((float)y * SCALE_Y(pDisplay));
	HDECOLOR hTransparent = g_pClientDE->SetupColor2(1.0f, 0.0f, 1.0f, DTRUE);
	g_pClientDE->DrawSurfaceToSurfaceTransparent(hDest, m_hPicture, 0, x, y, hTransparent);
}


void PauseScreen::Term()
{
	if(m_hPicture)
	{
		g_pClientDE->DeleteSurface(m_hPicture);
		m_hPicture = 0;
	}
}


void PauseScreen::Close()
{
	Term();
}


bool PauseScreen::OnKey(int *pKey)
{
	if(*pKey == VK_PAUSE)
	{
		g_pClientShell->PauseServer(false, false);
		*pKey = -1;
		return false;
	}
	return true;
}
