// Menu.cpp -- the base class of the menu screens.
//
// cshell.dll 0x2000c740 to 0x2000c870. The names are ours.

#include "Menu.h"


Menu::Menu()
{
	m_nItems = 1;
	memset(m_Keys, 0xff, sizeof(m_Keys));
	m_bActive = false;
}


Menu::~Menu()
{
}


void Menu::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent)
{
	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pParent = pParent;
}


void Menu::Load()
{
	m_bActive = true;
}


void Menu::Term()
{
	m_bActive = false;
}


void Menu::Draw(HSURFACE hDest)
{
}


void Menu::Update()
{
}


bool Menu::OnKey(int nKey, bool bFirst)
{
	return true;
}


void Menu::Start()
{
	if(m_bActive)
		m_nSelected = 0;
}


bool Menu::IsMouseOverItem()
{
	return false;
}


void Menu::Unknown20()
{
}


void Menu::Apply()
{
}


void Menu::OnDialog(int nDialog, int nAnswer)
{
}


void Menu::OnMessage(int nMessage)
{
}
