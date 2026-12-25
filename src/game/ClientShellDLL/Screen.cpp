// Screen.cpp -- the base class of the screens.
//
// cshell.dll 0x200abc60 to 0x200abd10. The names are ours.

#include "ScreenMgr.h"
#include "ClientShell.h"
#include "DisplayMgr.h"


Screen::Screen()
{
	m_pDisplay = 0;
}


Screen::~Screen()
{
	Term();
}


void Screen::SetDisplay()
{
	m_pDisplay = g_pClientShell->m_pDisplay;
}


void Screen::Init()
{
	if(!m_pDisplay)
		m_pDisplay = g_pClientShell->GetDisplay();
}


void Screen::Draw(HSURFACE hDest)
{
}


void Screen::Term()
{
}


void Screen::Close()
{
}


bool Screen::OnKey(int *pKey)
{
	return true;
}
