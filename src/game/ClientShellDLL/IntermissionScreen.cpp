// IntermissionScreen.cpp -- the scores at the end of a level of a network game.
//
// cshell.dll 0x200abd10 to 0x200ac520. The names are ours.

#include <stdio.h>
#include "ScreenMgr.h"
#include "ClientShell.h"
#include "DisplayMgr.h"
#include "NetClient.h"
#include "ShellParts.h"

#define SCALE_X(display)	((float)(display)->m_nWidth * (1.0f/640.0f))
#define SCALE_Y(display)	((float)(display)->m_nHeight * (1.0f/480.0f))

// The icon of each character, for m_hIcons.
int			g_CharacterIcons[4] = {3, 0, 1, 2};		// 0x20118aa0

static char	g_IntermissionText[0x80];	// 0x201c4a18


IntermissionScreen::IntermissionScreen()
{
	m_pFont = 0;
}


IntermissionScreen::~IntermissionScreen()
{
	Term();
}


void IntermissionScreen::SetDisplay()
{
	m_pDisplay = g_pClientShell->m_pDisplay;
}


void IntermissionScreen::Init()
{
	if(!m_pDisplay)
		m_pDisplay = g_pClientShell->GetDisplay();
	m_pFont = new BitmapFont;
	m_hTransparent = g_pClientDE->SetupColor2(1.0f, 0.0f, 1.0f, DTRUE);
	m_pFont->Init(g_pClientDE, m_pDisplay, "Screens/MultiLoad/MultiLoad.pcf", true);

	PlayerViewList *pViews = &g_NetClient.m_Views;
	if(pViews)
		pViews->Sort();

	// The fourth one is wrong in retail.
	m_Columns.m_Columns[0].Init(0);
	m_Columns.m_Columns[1].Init(1);
	m_Columns.m_Columns[2].Init(2);
	m_Columns.m_Columns[3].Init(1);
	m_Columns.m_Columns[4].Init(4);
	m_Columns.m_Columns[5].Init(5);
	m_Columns.m_Columns[6].Init(6);
	m_Columns.m_Columns[7].Init(7);

	m_hBackground = g_pClientDE->CreateSurfaceFromBitmap("Screens/DMIntermission/dm_background.pcx");
	g_pClientDE->OptimizeSurface(m_hBackground, m_hTransparent);
	m_hIcons[3] = g_pClientDE->CreateSurfaceFromBitmap("Screens/Scoreboard/icon_star.pcx");
	g_pClientDE->OptimizeSurface(m_hIcons[3], m_hTransparent);
	m_hIcons[0] = g_pClientDE->CreateSurfaceFromBitmap("Screens/Scoreboard/icon_beast.pcx");
	g_pClientDE->OptimizeSurface(m_hIcons[0], m_hTransparent);
	m_hIcons[1] = g_pClientDE->CreateSurfaceFromBitmap("Screens/Scoreboard/icon_cel.pcx");
	g_pClientDE->OptimizeSurface(m_hIcons[1], m_hTransparent);
	m_hIcons[2] = g_pClientDE->CreateSurfaceFromBitmap("Screens/Scoreboard/icon_dem.pcx");
	g_pClientDE->OptimizeSurface(m_hIcons[2], m_hTransparent);
	m_hIcons[4] = g_pClientDE->CreateSurfaceFromBitmap("Screens/Scoreboard/icon_star.pcx");
	g_pClientDE->OptimizeSurface(m_hIcons[4], m_hTransparent);
	m_hIcons[5] = g_pClientDE->CreateSurfaceFromBitmap("Screens/Scoreboard/icon_beast.pcx");
	g_pClientDE->OptimizeSurface(m_hIcons[5], m_hTransparent);
	m_hIcons[6] = g_pClientDE->CreateSurfaceFromBitmap("Screens/Scoreboard/icon_cel.pcx");
	g_pClientDE->OptimizeSurface(m_hIcons[6], m_hTransparent);
	m_hIcons[7] = g_pClientDE->CreateSurfaceFromBitmap("Screens/Scoreboard/icon_dem.pcx");
	g_pClientDE->OptimizeSurface(m_hIcons[7], m_hTransparent);

	HudMgr *pHud = g_pClientShell->m_pHudMgr;
	if(pHud)
	{
		m_bHud = pHud->IsOn();
		pHud->SetOn(false);
	}
	else
		m_bHud = false;
}


void IntermissionScreen::Draw(HSURFACE hDest)
{
	DRect rect;

	m_hTransparent = g_pClientDE->SetupColor2(1.0f, 0.0f, 1.0f, DTRUE);
	rect.top = 0;
	rect.bottom = (int)(SCALE_Y(m_pDisplay) * 480.0f);
	rect.left = 0;
	rect.right = (int)(SCALE_X(m_pDisplay) * 640.0f);
	g_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hBackground, &rect, 0, m_hTransparent);

	if(g_NetClient.m_Game.m_nTeams)
		DrawTeamPlayers(hDest, 64, 114);
	else
	{
		PlayerViewList *pViews = &g_NetClient.m_Views;
		if(pViews)
			DrawPlayers(hDest, 64, 114);
	}
}


void IntermissionScreen::Term()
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
	for(int i=0; i < NUM_SCORE_ICONS; i++)
	{
		if(m_hIcons[i])
		{
			g_pClientDE->DeleteSurface(m_hIcons[i]);
			m_hIcons[i] = 0;
		}
	}
}


void IntermissionScreen::Close()
{
	Term();
	HudMgr *pHud = g_pClientShell->m_pHudMgr;
	if(pHud)
	{
		if(m_bHud == true)
			pHud->SetOn(true);
		else
			pHud->SetOn(false);
	}
}


void IntermissionScreen::DrawPlayer(HSURFACE hDest, DDWORD x, DDWORD y, int nIcon, int nPlace, char *pName, int nScore, int nPing)
{
	DRect rect;

	sprintf(g_IntermissionText, "%i", nPlace);
	m_pFont->DrawScaled2(hDest, x + 28, y, g_IntermissionText, 64);

	rect.top = (int)(SCALE_Y(m_pDisplay) * y);
	rect.bottom = rect.top - (int)(SCALE_Y(m_pDisplay) * -16.0f);
	rect.left = (int)(SCALE_X(m_pDisplay) * (x + 89));
	rect.right = rect.left - (int)(SCALE_X(m_pDisplay) * -22.0f);
	g_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hIcons[nIcon], &rect, 0, m_hTransparent);

	m_pFont->DrawScaled2(hDest, x + 112, y, pName, 175);
	sprintf(g_IntermissionText, "%i", nScore);
	m_pFont->DrawScaled2(hDest, x + 340, y, g_IntermissionText, 64);
	sprintf(g_IntermissionText, "%i", nPing);
	m_pFont->DrawScaled2(hDest, x + 430, y, g_IntermissionText, 64);
}


void IntermissionScreen::DrawPlayers(HSURFACE hDest, DDWORD x, DDWORD nTop)
{
	DDWORD y = nTop;
	DDWORD nHeight = m_pDisplay->m_nHeight;
	PlayerViewItem *pItem = g_NetClient.m_Views.m_pFirst;
	if(!pItem)
		return;

	int nPlace = 1;
	do
	{
		PlayerView *pView = &pItem->m_View;
		if(pView)
			DrawPlayer(hDest, x, y, g_CharacterIcons[pView->m_nCharacter], nPlace, pView->m_Name, (int)pView->m_fScore, pView->m_nPing);
		y += m_pFont->GetHeight() + 4;
		if(y > nHeight - 32)
			break;
		nPlace++;
		pItem = pItem->m_pNext;
	} while(pItem);
}


void IntermissionScreen::DrawTeamPlayers(HSURFACE hDest, DDWORD x, DDWORD nTop)
{
	DDWORD y = nTop;
	DDWORD nHeight = m_pDisplay->m_nHeight;
	PlayerViewItem *pItem = g_NetClient.m_Views.m_pFirst;
	if(!pItem)
		return;

	int nPlace = 1;
	do
	{
		PlayerView *pView = &pItem->m_View;
		if(pView)
			DrawPlayer(hDest, x, y, pView->m_nColor, nPlace, pView->m_Name, (int)pView->m_fScore, pView->m_nPing);
		y += m_pFont->GetHeight() + 4;
		if(y > nHeight - 32)
			break;
		nPlace++;
		pItem = pItem->m_pNext;
	} while(pItem);
}
