// LoadingScreen.cpp -- the picture of the next level.
//
// cshell.dll 0x200ad650 to 0x200ada10. The names are ours.

#include <stdio.h>
#include <stdlib.h>
#include "ScreenMgr.h"
#include "ClientShell.h"
#include "DisplayMgr.h"
#include "LevelStats.h"
#include "StringTable.h"


LoadingScreen::LoadingScreen()
{
	m_pFont = 0;
}


LoadingScreen::~LoadingScreen()
{
	Term();
}


void LoadingScreen::SetDisplay()
{
	m_pDisplay = g_pClientShell->m_pDisplay;
}


static bool IsDigit(char c)						// 0x200ad6f0
{
	if(c >= '0' && c <= '9')
		return true;
	return false;
}


// "r1m2..."
static bool IsLevelName(char *pName)			// 0x200ad710
{
	if((pName[0] == 'r' || pName[0] == 'R') && (pName[2] == 'm' || pName[2] == 'M') &&
		IsDigit(pName[1]) == true && IsDigit(pName[3]) == true)
	{
		return true;
	}
	return false;
}


// "r1m2" from "r1m2a".
static void GetLevelPrefix(char *pName, char *pPrefix)	// 0x200ad750
{
	int nLen = strlen(pName);
	int i = 3;

	while(IsDigit(pName[i]) == true && i < nLen)
		i++;
	strncpy(pPrefix, pName, i);
	pPrefix[i] = 0;
}


HSURFACE LoadLevelPicture(char *pWorld)	// 0x200ad7b0
{
	char prefix[0x100];
	char name[0x100];
	char path[0x80];
	HSURFACE hPicture;

	_splitpath(pWorld, 0, 0, name, 0);
	if(IsLevelName(name) == true)
	{
		GetLevelPrefix(name, prefix);
		_snprintf(path, 0x7f, "screens/LoadingBackgrounds/%s.pcx", prefix);
		hPicture = g_pClientDE->CreateSurfaceFromBitmap(path);
		if(hPicture)
			return hPicture;
	}
	return g_pClientDE->CreateSurfaceFromBitmap("menu/titlescreen.pcx");
}


void LoadingScreen::Init()
{
	if(!m_pDisplay)
		m_pDisplay = g_pClientShell->GetDisplay();
	m_pFont = new BitmapFont;
	m_pFont->Init(g_pClientDE, m_pDisplay, "Menu/Menu_Bold.pcf", true);
	m_hPicture = LoadLevelPicture(g_LevelStats.m_NextWorld);
	m_nFrames = 0;
	m_pDisplay->RequestClear();
}


void LoadingScreen::Draw(HSURFACE hDest)
{
	m_nFrames++;
	if(m_pDisplay->m_bClear != true)
		return;
	if(m_hPicture)
		DrawFullScreen(m_pDisplay, hDest, m_hPicture);
	m_pFont->DrawRight(hDest, 624, 16, GetTableString(380));
}


void LoadingScreen::Term()
{
	if(m_pFont)
	{
		delete m_pFont;
		m_pFont = 0;
	}
	if(m_hPicture)
	{
		g_pClientDE->DeleteSurface(m_hPicture);
		m_hPicture = 0;
	}
}


void LoadingScreen::Close()
{
	Term();
}
