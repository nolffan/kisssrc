// MenuOptionList.cpp -- a list of texts. The player sees one, between two arrows.
//
// cshell.dll 0x20025660 to 0x200262d0. The names are ours.

#include <stdio.h>
#include "MenuOptionList.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "Sound.h"


MenuOptionList::MenuOptionList()
{
	m_nOptions = 0;
	m_nValue = 0;
	m_nOldValue = 0;
	m_hLeftOff = 0;
	m_hLeft = 0;
	m_hLeftHighlight = 0;
	m_hRightOff = 0;
	m_hRight = 0;
	m_hRightHighlight = 0;
	m_bOverLeft = false;
	m_bOverRight = false;
	m_Label[0] = 0;
	m_pfnChange = 0;
	m_pFont = 0;
	m_pBoldFont = 0;
	m_pHighlightFont = 0;
	m_pClickSound = "sounds/menu/clicked2.wav";
	m_bTransparent = true;
}


MenuOptionList::~MenuOptionList()
{
	MenuOptionList::Term();
}


void MenuOptionList::LoadList(char *pLabel, char *pLeft, char *pRight, DDWORD nWidth, DDWORD nHeight)
{
	char sName[_MAX_PATH];

	Term();

	m_pFont = &m_pMenuMgr->m_Font;
	m_pBoldFont = &m_pMenuMgr->m_BoldFont;
	m_pHighlightFont = &m_pMenuMgr->m_HighlightFont;
	m_hTransparent = m_pClientDE->CreateColor(1.0f, 0.0f, 1.0f, DTRUE);
	m_nWidth = nWidth;
	m_nHeight = nHeight;

	// The label is above the arrows.
	if(pLabel)
	{
		strncpy(m_Label, pLabel, MAX_OPTION_TEXT-1);
		m_Label[MAX_OPTION_TEXT-1] = 0;
		m_nHeight *= 2;
	}
	else
		m_Label[0] = 0;

	sprintf(sName, "%s_d.pcx", pLeft);
	m_hLeftOff = g_pClientDE->CreateSurfaceFromBitmap(sName);
	sprintf(sName, "%s_e.pcx", pLeft);
	m_hLeft = g_pClientDE->CreateSurfaceFromBitmap(sName);
	sprintf(sName, "%s_mo.pcx", pLeft);
	m_hLeftHighlight = g_pClientDE->CreateSurfaceFromBitmap(sName);

	if(m_hLeftOff)
	{
		g_pClientDE->GetSurfaceDims(m_hLeftOff, (DDWORD*)&m_nLeftWidth, (DDWORD*)&m_nLeftHeight);
		g_pClientDE->OptimizeSurface(m_hLeftOff, m_hTransparent);
	}
	else if(m_hLeft)
	{
		g_pClientDE->GetSurfaceDims(m_hLeft, (DDWORD*)&m_nLeftWidth, (DDWORD*)&m_nLeftHeight);
		g_pClientDE->OptimizeSurface(m_hLeft, m_hTransparent);
	}
	else if(m_hLeftHighlight)
	{
		g_pClientDE->GetSurfaceDims(m_hLeftHighlight, (DDWORD*)&m_nLeftWidth, (DDWORD*)&m_nLeftHeight);
		g_pClientDE->OptimizeSurface(m_hLeftHighlight, m_hTransparent);
	}

	sprintf(sName, "%s_d.pcx", pRight);
	m_hRightOff = g_pClientDE->CreateSurfaceFromBitmap(sName);
	sprintf(sName, "%s_e.pcx", pRight);
	m_hRight = g_pClientDE->CreateSurfaceFromBitmap(sName);
	sprintf(sName, "%s_mo.pcx", pRight);
	m_hRightHighlight = g_pClientDE->CreateSurfaceFromBitmap(sName);

	if(m_hRightOff)
	{
		g_pClientDE->GetSurfaceDims(m_hRightOff, (DDWORD*)&m_nRightWidth, (DDWORD*)&m_nRightHeight);
		g_pClientDE->OptimizeSurface(m_hRightOff, m_hTransparent);
	}
	else if(m_hRight)
	{
		g_pClientDE->GetSurfaceDims(m_hRight, (DDWORD*)&m_nRightWidth, (DDWORD*)&m_nRightHeight);
		g_pClientDE->OptimizeSurface(m_hRight, m_hTransparent);
	}
	else if(m_hRightHighlight)
	{
		g_pClientDE->GetSurfaceDims(m_hRightHighlight, (DDWORD*)&m_nRightWidth, (DDWORD*)&m_nRightHeight);
		g_pClientDE->OptimizeSurface(m_hRightHighlight, m_hTransparent);
	}
}


void MenuOptionList::Term()
{
	MenuControl::Term();

	if(m_hLeftOff)
	{
		g_pClientDE->DeleteSurface(m_hLeftOff);
		m_hLeftOff = 0;
	}
	if(m_hLeft)
	{
		g_pClientDE->DeleteSurface(m_hLeft);
		m_hLeft = 0;
	}
	if(m_hLeftHighlight)
	{
		g_pClientDE->DeleteSurface(m_hLeftHighlight);
		m_hLeftHighlight = 0;
	}
	if(m_hRightOff)
	{
		g_pClientDE->DeleteSurface(m_hRightOff);
		m_hRightOff = 0;
	}
	if(m_hRight)
	{
		g_pClientDE->DeleteSurface(m_hRight);
		m_hRight = 0;
	}
	if(m_hRightHighlight)
	{
		g_pClientDE->DeleteSurface(m_hRightHighlight);
		m_hRightHighlight = 0;
	}

	m_Options.Clear();
}


bool MenuOptionList::IsMouseOverLabel()
{
	if(m_Label[0])
	{
		DDWORD x = (DDWORD)m_pCursor->m_fX;
		DDWORD y = (DDWORD)m_pCursor->m_fY;
		DDWORD nLeft, nTop, nWidth, nHeight;
		int nTextWidth = 0;
		int nTextHeight = 0;

		m_pBoldFont->GetTextSize(m_Label, &nTextWidth, &nTextHeight);
		m_pMenuMgr->ScalePos(m_nX, m_nY, (int*)&nLeft, (int*)&nTop);
		m_pMenuMgr->ScalePos(nTextWidth, nTextHeight, (int*)&nWidth, (int*)&nHeight);
		if(x >= nLeft && y >= nTop && x < nLeft + nWidth && y < nTop + nHeight)
			return true;
	}
	return false;
}


void MenuOptionList::OnMouseMove(DDWORD x, DDWORD y)
{
	int nLeft, nTop, nWidth, nHeight;

	m_bMouseOver = false;
	m_bHighlight = false;
	m_bMouseOver = IsInside(x, y);
	bool bLabel = IsMouseOverLabel();
	m_pMenuMgr->ScalePos(m_nX, m_nY, &nLeft, &nTop);
	m_pMenuMgr->ScalePos(m_nWidth, m_nHeight, &nWidth, &nHeight);

	if(m_bMouseOver == true)
	{
		m_bHighlight = true;
		if(bLabel == true && !m_bWasMouseOver)
			m_fMouseOverTime = m_pClientDE->GetTime();
	}

	if((!m_bMouseOver && m_bWasMouseOver == true) || !bLabel)
		m_fMouseOverTime = m_pClientDE->GetTime() + 999999.0f;
	else if(m_ToolTip && m_pClientDE->GetTime() - m_fMouseOverTime >= 1.0f)
		m_pCursor->SetToolTip(m_ToolTip);

	bool bOldLeft = m_bOverLeft;
	bool bOldRight = m_bOverRight;
	if(m_bMouseOver == true)
	{
		float fScale = m_pDisplay->GetScaleX();
		if(x < (DDWORD)(nLeft + (int)(m_nLeftWidth * fScale)))
		{
			m_bOverLeft = true;
			m_bOverRight = false;
		}
		else if(x > (DDWORD)(nLeft + nWidth - (int)(m_nRightWidth * fScale)))
		{
			m_bOverLeft = false;
			m_bOverRight = true;
		}
		else
		{
			m_bOverLeft = false;
			m_bOverRight = false;
		}
	}
	else
	{
		m_bOverLeft = false;
		m_bOverRight = false;
	}

	if(m_bOverLeft != bOldLeft || m_bOverRight != bOldRight)
		MakePictures();
	m_bWasMouseOver = bLabel;
}


bool MenuOptionList::OnKey(int nKey, bool bFirst)
{
	if((nKey == VK_LBUTTON && m_bOverLeft == true) || nKey == VK_LEFT)
	{
		if(m_nValue > 0)
		{
			m_nOldValue = m_nValue;
			m_nValue--;
			MakePictures();
			if(m_pfnChange)
				m_pfnChange(this);

			SoundInfo sound;
			sound.PlayLocal(m_pClickSound, 2, 0);
			return false;
		}
	}
	else if((nKey == VK_LBUTTON && m_bOverRight == true) || nKey == VK_RIGHT)
	{
		if(m_nValue < m_nOptions-1)
		{
			m_nOldValue = m_nValue;
			m_nValue++;
			MakePictures();
			if(m_pfnChange)
				m_pfnChange(this);

			SoundInfo sound;
			sound.PlayLocal(m_pClickSound, 2, 0);
			return false;
		}
	}
	return true;
}


void MenuOptionList::Reset()
{
	MenuControl::Reset();
	m_bOverLeft = false;
	m_bOverRight = false;
	m_nOldValue = 0;
	m_nValue = 0;
}


// The function does not use the argument pText: it gets the text of the option itself.
void MenuOptionList::MakePicture(HSURFACE *pSurface, MenuFont *pFont, char *pText)
{
	DRect rect;
	HDECOLOR hColor;

	if(*pSurface)
		g_pClientDE->DeleteSurface(*pSurface);
	*pSurface = g_pClientDE->CreateSurface(m_nWidth, m_nHeight);
	if(!*pSurface)
		return;

	int nTop = 0;
	rect.top = 0;
	rect.left = 0;
	rect.bottom = m_nHeight;
	rect.right = m_nWidth;
	if(m_bTransparent == true)
		g_pClientDE->FillRect(*pSurface, &rect, m_hTransparent);
	else
	{
		hColor = g_pClientDE->SetupColor2(0.0f, 0.0f, 0.0f, DFALSE);
		g_pClientDE->FillRect(*pSurface, &rect, hColor);
	}

	int nHeight = m_nHeight;
	if(m_Label[0])
	{
		m_pBoldFont->Draw(*pSurface, 0, 0, m_Label);
		nHeight = m_nHeight / 2;
		nTop = nHeight;
	}

	HSURFACE hArrow = m_hLeftOff;
	if(m_nValue > 0)
	{
		if(m_bOverLeft == true)
			hArrow = m_hLeftHighlight;
		else
			hArrow = m_hLeft;
	}
	g_pClientDE->DrawSurfaceToSurface(*pSurface, hArrow, 0, 0, nTop);

	hArrow = m_hRightOff;
	if(m_nValue < m_nOptions-1)
	{
		if(m_bOverRight == true)
			hArrow = m_hRightHighlight;
		else
			hArrow = m_hRight;
	}
	g_pClientDE->DrawSurfaceToSurface(*pSurface, hArrow, 0, m_nWidth - m_nRightWidth, nTop);

	rect.top = nTop;
	rect.left = m_nLeftWidth;
	rect.bottom = nTop + nHeight;
	rect.right = m_nWidth - m_nRightWidth;
	hColor = g_pClientDE->SetupColor2(1.0f, 0.5f, 0.0f, DFALSE);
	g_pClientDE->FillRect(*pSurface, &rect, hColor);
	rect.top++;
	rect.bottom--;
	rect.left++;
	rect.right--;
	hColor = g_pClientDE->SetupColor2(0.0f, 0.0f, 0.0f, DFALSE);
	g_pClientDE->FillRect(*pSurface, &rect, hColor);

	int nMax = m_nWidth - m_nRightWidth - m_nLeftWidth - 2;
	pText = m_Options.GetText(m_nValue);
	pFont->DrawMaxWidth(*pSurface, m_nLeftWidth + 2, nTop + 2, pText, nMax);
	g_pClientDE->OptimizeSurface(*pSurface, m_hTransparent);
}


void MenuOptionList::MakePictures()
{
	MakePicture(&m_hNormal, m_pFont, m_Options.GetText(m_nValue));
	MakePicture(&m_hHighlight, m_pHighlightFont, m_Options.GetText(m_nValue));
}


void MenuOptionList::OnClick(bool bSound)
{
	m_fClickTime = m_pClientDE->GetTime();
}
