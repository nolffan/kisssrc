// PauseTextScreen.cpp -- the text of the pause (a network game).
//
// cshell.dll 0x200ad420 to 0x200ad650. The names are ours.

#include "ScreenMgr.h"
#include "ClientShell.h"
#include "DisplayMgr.h"


PauseTextScreen::PauseTextScreen()
{
	m_pFont = 0;
}


PauseTextScreen::~PauseTextScreen()
{
	Term();
}


void PauseTextScreen::SetDisplay()
{
}


void PauseTextScreen::Init()
{
	if(!m_pDisplay)
		m_pDisplay = g_pClientShell->GetDisplay();
	m_pFont = new BitmapFont;
	m_pFont->Init(g_pClientDE, m_pDisplay, "Screens/Pause/Pause.pcf", true);
}


void PauseTextScreen::Draw(HSURFACE hDest)
{
	DDWORD nWidth, nHeight;

	m_pFont->GetTextSize("PAUSED", (int*)&nWidth, (int*)&nHeight);
	m_pFont->DrawScaled(hDest, (int)((640.0f - (float)nWidth) * 0.5f), (int)((480.0f - (float)nHeight) * 0.5f), "PAUSED");
}


void PauseTextScreen::Term()
{
	if(m_pFont)
	{
		delete m_pFont;
		m_pFont = 0;
	}
}


void PauseTextScreen::Close()
{
	Term();
}


bool PauseTextScreen::OnKey(int *pKey)
{
	if(*pKey == VK_PAUSE)
	{
		g_pClientShell->PauseServer(false, false);
		*pKey = -1;
		return false;
	}
	return true;
}
