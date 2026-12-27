// ConnectScreen.cpp -- the screen while the client connects.
//
// cshell.dll 0x200ac520 to 0x200ac740. The names are ours.

#include "ScreenMgr.h"
#include "ClientShell.h"
#include "DisplayMgr.h"
#include "StringTable.h"


ConnectScreen::ConnectScreen()
{
	m_pFont = 0;
	m_hBackground = 0;
}


ConnectScreen::~ConnectScreen()
{
	Term();
}


void ConnectScreen::SetDisplay()
{
	m_pDisplay = g_pClientShell->m_pDisplay;
}


void ConnectScreen::Init()
{
	if(!m_pDisplay)
		m_pDisplay = g_pClientShell->GetDisplay();
	m_pFont = new BitmapFont;
	m_pFont->Init(g_pClientDE, m_pDisplay, "Screens/MultiLoad/MultiLoad.pcf", true);
	m_hBackground = g_pClientDE->CreateSurfaceFromBitmap("menu/titlescreen.pcx");
}


void ConnectScreen::Draw(HSURFACE hDest)
{
	if(m_hBackground)
		DrawFullScreen(m_pDisplay, hDest, m_hBackground);
	m_pFont->DrawRight(hDest, 624, 16, GetTableString(380));
}


void ConnectScreen::Term()
{
	if(m_pFont)
	{
		delete m_pFont;
		m_pFont = 0;
	}
	if(m_hBackground)
	{
		g_pClientDE->DeleteSurface(m_hBackground);
		m_hBackground = 0;
	}
}


void ConnectScreen::Close()
{
}
