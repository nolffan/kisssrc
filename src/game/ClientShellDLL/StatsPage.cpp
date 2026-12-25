// StatsPage.cpp -- the page with the statistics of the last stage, before the next level.
//
// cshell.dll 0x2002fc60 to 0x20030580. The names are ours.

#include <stdio.h>
#include "StatsPage.h"
#include "DisplayMgr.h"
#include "IntermissionMenu.h"
#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "MouseCamera.h"
#include "OtherParts.h"
#include "SceneLight.h"
#include "StringTable.h"

#define COLUMN_X		365
#define COLUMN_WIDTH	236


StatsPage::StatsPage()
{
	m_bOpen = false;
	m_nState = STATSPAGE_START;
	m_hPicture = 0;
	m_nButton = 0;
	for(int i=0; i < NUM_STATSPAGE_ITEMS; i++)
		m_pItems[i] = 0;
}


StatsPage::~StatsPage()
{
	Term();
}


void StatsPage::Load(IntermissionMenu *pMenu)
{
	Term();
	m_pMenu = pMenu;
	m_hPicture = LoadLevelPicture(g_LevelStats.m_LastWorld);
	m_bOpen = true;
	m_Unknown0c = 0;
	m_fTime = 0.0f;
	m_nState = STATSPAGE_START;

	m_pItems[0] = new MenuControl;
	m_pItems[0]->Init(g_pClientDE, m_pMenu->m_pMenuMgr, m_pMenu->m_pDisplay);
	m_pItems[0]->Load("interface/worldmap/continue_mo.pcx", "interface/worldmap/continue_mo.pcx", 0);
	m_pItems[0]->SetLeft(488);
	m_pItems[0]->SetTop(416);
	m_pItems[0]->SetToolTip(GetTableString(295));
	m_pItems[0]->m_bTransparent = true;

	m_Font.Init(g_pClientDE, m_pMenu->m_pDisplay, "interface/menu_big.pcf", true);
	m_pStage = m_pMenu->GetLastStage();
}


void StatsPage::Term()
{
	if(m_hPicture)
	{
		g_pClientDE->DeleteSurface(m_hPicture);
		m_hPicture = 0;
	}
	for(int i=0; i < NUM_STATSPAGE_ITEMS; i++)
	{
		if(m_pItems[i])
		{
			m_pItems[i]->Term();
			if(m_pItems[i])
			{
				delete m_pItems[i];
				m_pItems[i] = 0;
			}
		}
	}
	m_Font.Term();
	m_bOpen = false;
}


void StatsPage::Update()
{
	if(!m_bOpen)
		return;
	if(m_pMenu->m_pCamera->m_bRotate == true || m_pMenu->m_pCamera->m_bZoom == true)
		return;

	int nOld = m_nButton;

	for(int i=0; i < NUM_STATSPAGE_ITEMS; i++)
	{
		if(m_pItems[i]->m_bCurrent != true)
		{
			m_pItems[i]->OnMouseMove((int)m_pMenu->m_pCursor->m_fX, (int)m_pMenu->m_pCursor->m_fY);
			if(m_pItems[i]->m_bHighlight == true)
			{
				m_pItems[m_nButton]->SetHighlight(false, false);
				m_nButton = i;
			}
		}
	}

	m_pItems[m_nButton]->SetHighlight(true, nOld != m_nButton);
}


bool StatsPage::IsMouseOverItem()
{
	int x = (int)m_pMenu->m_pCursor->m_fX;
	int y = (int)m_pMenu->m_pCursor->m_fY;

	for(int i=0; i < NUM_STATSPAGE_ITEMS; i++)
	{
		if(m_pItems[i] && m_pItems[i]->IsInside(x, y) == true)
			return true;
	}
	return false;
}


void StatsPage::Draw(HSURFACE hDest)
{
	int nWidth, nHeight;
	DDWORD x;

	if(m_nState == STATSPAGE_END)
		m_fTime += g_pClientDE->GetFrameTime();

	DRect rect;
	rect.top = 0;
	rect.left = 0;
	rect.right = m_pMenu->m_pDisplay->m_nWidth;
	rect.bottom = m_pMenu->m_pDisplay->m_nHeight;
	g_pClientDE->ScaleSurfaceToSurface(hDest, m_hPicture, &rect, 0);

	m_Font.GetTextSize(GetTableString(296), &nWidth, &nHeight);
	m_Font.DrawScaled(hDest, (DDWORD)(640 - nWidth) / 2, 8, GetTableString(296));

	MenuFont *pFont = &m_pMenu->m_pMenuMgr->m_HighlightFont;
	pFont->GetTextSize(GetTableString(613), &nWidth, &nHeight);
	x = (DDWORD)(COLUMN_WIDTH - nWidth) / 2 + COLUMN_X;
	pFont->DrawScaled(hDest, x, 48, GetTableString(613));
	DrawStats(hDest, COLUMN_X, 72, &m_pStage->m_Stats);

	pFont->GetTextSize(GetTableString(614), &nWidth, &nHeight);
	x = (DDWORD)(COLUMN_WIDTH - nWidth) / 2 + COLUMN_X;
	pFont->DrawScaled(hDest, x, 232, GetTableString(614));
	DrawStats(hDest, COLUMN_X, 256, &m_pMenu->m_Table.m_Total);

	for(int i=0; i < NUM_STATSPAGE_ITEMS; i++)
		m_pItems[i]->Draw(hDest);

	if(m_pMenu->m_pView && m_pMenu->m_pLights && m_pMenu->m_pView->m_hObject && m_pMenu->m_pCamera)
	{
		g_pClientDE->EndOptimized2D();
		m_pMenu->m_pCamera->Update();
		m_pMenu->m_pView->Update();
		m_pMenu->m_pLights->Update(g_pClientDE->GetFrameTime());
		m_pMenu->DrawView(false);
		g_pClientDE->StartOptimized2D();
	}
}


bool StatsPage::OnKey(int nKey, bool bFirst)
{
	if(m_pMenu->m_pCamera->OnKey(nKey, m_pMenu->m_pCursor) == true)
	{
		m_pMenu->m_pCamera->m_fUsedTime = g_pClientDE->GetTime();
		return false;
	}

	if(nKey == VK_ESCAPE)
	{
		Close();
		return true;
	}
	if(nKey == VK_SPACE)
	{
		GoToEnd();
		return false;
	}
	if(nKey == VK_RETURN || nKey == VK_LBUTTON)
	{
		if(nKey == VK_LBUTTON && !IsMouseOverItem() && m_nState != STATSPAGE_END)
		{
			GoToEnd();
			return false;
		}

		m_pItems[m_nButton]->OnClick(true);
		if(m_nButton == 0)
		{
			Close();
			return true;
		}
	}
	return false;
}


void StatsPage::DrawStats(HSURFACE hDest, DDWORD x, DDWORD y, LevelStats *pStats)
{
	char sText[64];
	MenuFont *pFont = &m_pMenu->m_pMenuMgr->m_HighlightFont;
	MenuFont *pBold = &m_pMenu->m_pMenuMgr->m_BoldFont;

	pBold->DrawScaled(hDest, x, y, GetTableString(297));
	pBold->DrawScaled(hDest, x, y + 20, GetTableString(298));
	pBold->DrawScaled(hDest, x, y + 40, GetTableString(299));
	pBold->DrawScaled(hDest, x, y + 60, GetTableString(300));
	pBold->DrawScaled(hDest, x, y + 80, GetTableString(302));
	pBold->DrawScaled(hDest, x, y + 100, GetTableString(611));
	pBold->DrawScaled(hDest, x, y + 120, GetTableString(612));

	DDWORD nRight = x + COLUMN_WIDTH;
	sprintf(sText, "%i", pStats->m_nPlayerKills);
	pFont->DrawRight(hDest, nRight, y, sText);
	sprintf(sText, "%i of %i", pStats->m_nFoundItems, pStats->m_nMaxItems);
	pFont->DrawRight(hDest, nRight, y + 20, sText);
	sprintf(sText, "%i of %i", pStats->m_nFoundSecrets, pStats->m_nMaxSecrets);
	pFont->DrawRight(hDest, nRight, y + 40, sText);
	sprintf(sText, "%i%%", (int)((float)pStats->m_nShotsHit / pStats->m_nShotsFired * 100.0f));
	pFont->DrawRight(hDest, nRight, y + 60, sText);
	float fDistance = pStats->m_fDistance * (1.0f/42.0f);
	sprintf(sText, "%.2f Km", fDistance * 0.001f);
	pFont->DrawRight(hDest, nRight, y + 80, sText);

	float fTime = pStats->m_fEndTime;
	int nHours = (int)fTime / 3600;
	fTime -= nHours * 3600.0f;
	int nMinutes = (int)fTime / 60;
	int nSeconds = (int)(fTime - nMinutes * 60.0f);
	sprintf(sText, "%ih:%im:%is", nHours, nMinutes, nSeconds);
	pFont->DrawRight(hDest, nRight, y + 100, sText);
	sprintf(sText, "%i", pStats->m_nEndScore);
	pFont->DrawRight(hDest, nRight, y + 120, sText);
}


void StatsPage::Close()
{
	m_bOpen = false;
}
