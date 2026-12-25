// MenuButton.cpp -- a button of the menus. It has a light around it when it is in use.
//
// cshell.dll 0x200132b0 to 0x20013970. The names are ours.

#include <math.h>
#include "MenuButton.h"
#include "MenuMgr.h"
#include "Settings.h"


MenuButton::MenuButton()
{
	m_hGlow = 0;
	m_nGlowWidth = 0;
	m_nGlowHeight = 0;
	m_fAngle = 0;
	m_hGlowTransparent = 0;
	m_bRestored = false;
	m_bGlowPos = false;
	m_bPulse = true;
	m_fPulseSpeed = MATH_HALFPI;
	m_fMaxAlpha = 1.0f;
	m_nGlowState = CONTROL_HIGHLIGHT;
}


MenuButton::~MenuButton()
{
	MenuButton::Term();
}


void MenuButton::LoadGlow(char *pNormal, char *pHighlight, char *pCurrent, char *pGlow)
{
	MenuControl::Load(pNormal, pHighlight, pCurrent);

	if(pGlow && (DBYTE)g_pSettings->m_Group1be4[6].m_fValue == 1)
	{
		HCONSOLEVAR hVar = g_pCommonLT->GetConVar("OptimizeSurfaces");
		if(!hVar || g_pCommonLT->GetVarValueFloat(hVar) != 0.0f)
		{
			m_hGlow = g_pClientDE->CreateSurfaceFromBitmap(pGlow);
			if(m_hGlow)
			{
				g_pClientDE->GetSurfaceDims(m_hGlow, &m_nGlowWidth, &m_nGlowHeight);
				m_hGlowTransparent = m_pClientDE->CreateColor(0.0f, 0.0f, 0.0f, DTRUE);
				m_pClientDE->OptimizeSurface(m_hGlow, m_hGlowTransparent);
			}
		}
	}
}


void MenuButton::Term()
{
	MenuControl::Term();

	if(m_hGlow)
	{
		g_pClientDE->DeleteSurface(m_hGlow);
		m_hGlow = 0;
	}
	if(m_hGlowTransparent)
	{
		m_pClientDE->DeleteColor(m_hGlowTransparent);
		m_hGlowTransparent = 0;
	}
}


void MenuButton::FindGlowPos()
{
	if(m_bGlowPos != true)
	{
		if(m_nWidth <= m_nGlowWidth)
			m_nGlowX = m_nX - (m_nGlowWidth - m_nWidth) / 2;
		else
			m_nGlowX = m_nX + (m_nWidth - m_nGlowWidth) / 2;

		if(m_nHeight <= m_nGlowHeight)
			m_nGlowY = m_nY - (m_nGlowHeight - m_nHeight) / 2;
		else
			m_nGlowY = m_nY + (m_nHeight - m_nGlowHeight) / 2;
	}
}


void MenuButton::GetGlowRects(DRect *pSource, DRect *pDest)
{
	int x, y, nWidth, nHeight;
	m_pMenuMgr->ScalePos(m_nGlowX, m_nGlowY, &x, &y);
	m_pMenuMgr->ScalePos(m_nGlowWidth, m_nGlowHeight, &nWidth, &nHeight);

	pSource->top = m_nGlowY;
	pSource->bottom = m_nGlowY + m_nGlowHeight;
	pSource->left = m_nGlowX;
	pSource->right = m_nGlowX + m_nGlowWidth;

	pDest->top = y;
	pDest->bottom = y + nHeight;
	pDest->left = x;
	pDest->right = x + nWidth;
}


void MenuButton::RestoreBackground(HSURFACE hDest)
{
	DRect source, dest;

	FindGlowPos();
	GetGlowRects(&source, &dest);
	g_pClientDE->ScaleSurfaceToSurface(hDest, m_pMenuMgr->GetBackground(), &dest, &source);
	m_bRestored = true;
}


void MenuButton::DrawGlowState(HSURFACE hDest, float fAlpha)
{
	DRect source, dest;

	if(GetState() == m_nGlowState && m_hGlow)
	{
		FindGlowPos();
		GetGlowRects(&source, &dest);

		if(m_bPulse == true)
		{
			m_fAngle += g_pClientDE->GetFrameTime() * m_fPulseSpeed;
			if(m_fAngle > MATH_PI)
				m_fAngle -= (float)(floor(m_fAngle / MATH_PI) * MATH_PI);
			fAlpha = (float)sin(m_fAngle) * m_fMaxAlpha;
		}

		g_pClientDE->SetSurfaceAlpha(m_hGlow, fAlpha, 1);
		if(!m_bRestored)
			g_pClientDE->ScaleSurfaceToSurface(hDest, m_pMenuMgr->GetBackground(), &dest, &source);
		MenuControl::DrawPicture(hDest);
		g_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hGlow, &dest, 0, m_hGlowTransparent);
		m_bRestored = false;
	}
	else
	{
		MenuControl::DrawPicture(hDest);
		m_bRestored = false;
	}
}


void MenuButton::DrawGlow(HSURFACE hDest, float fAlpha)
{
	if(!hDest)
		return;

	if(m_hGlow && (DBYTE)g_pSettings->m_Group1be4[6].m_fValue)
	{
		if(GetState() != m_nLastState)
			m_nRedraw = m_pDisplay->m_nBuffers;

		if(m_nRedraw > 0)
		{
			RestoreBackground(hDest);
			DrawGlowState(hDest, fAlpha);
			m_nRedraw--;
			if(m_nRedraw < 0)
				m_nRedraw = 0;
		}
	}
	else
		MenuControl::Draw(hDest);
}


void MenuButton::SetCurrent(bool bCurrent)
{
	bool bOld = m_bCurrent;

	MenuControl::SetCurrent(bCurrent);
	if(m_nGlowState == CONTROL_CURRENT)
	{
		if(bOld == true && !m_bCurrent)
		{
			m_nRedraw = m_pDisplay->m_nBuffers;
			m_fOffTime = g_pClientDE->GetTime();
		}
		else if(!bOld && m_bCurrent == true)
		{
			if(g_pClientDE->GetTime() != m_fOffTime)
				m_fAngle = 0;
		}
	}
}


void MenuButton::SetHighlight(bool bHighlight, bool bSound)
{
	if(m_bDisabled != true)
	{
		bool bOld = m_bHighlight;

		MenuControl::SetHighlight(bHighlight, bSound);
		if(m_nGlowState == CONTROL_HIGHLIGHT)
		{
			if(bOld == true && !m_bHighlight)
			{
				m_nRedraw = m_pDisplay->m_nBuffers;
				m_fOffTime = g_pClientDE->GetTime();
			}
			else if(!bOld && m_bHighlight == true)
			{
				if(g_pClientDE->GetTime() != m_fOffTime)
					m_fAngle = 0;
			}
		}
	}
}
