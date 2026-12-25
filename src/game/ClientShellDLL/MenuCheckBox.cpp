// MenuCheckBox.cpp -- a box with a mark, and its text.
//
// cshell.dll 0x2000d060 to 0x2000d680. The names are ours.

#include "MenuCheckBox.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "Sound.h"


MenuCheckBox::MenuCheckBox()
{
	m_hChecked = 0;
	m_hUnchecked = 0;
	strcpy(m_Text, "No Text");
	m_bChecked = false;
	m_bHighlight = false;
	m_pClientDE = 0;
	m_pMenuMgr = 0;
	m_pDisplay = 0;
	m_pFont = 0;
	m_pBoldFont = 0;
	m_pHighlightFont = 0;
	m_pfnChange = 0;
	m_pClickSound = "sounds/menu/checkbox1.wav";
}


MenuCheckBox::~MenuCheckBox()
{
	MenuCheckBox::Term();
}


bool MenuCheckBox::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay)
{
	MenuControl::Init(pClientDE, pMenuMgr, pDisplay);
	m_pFont = &m_pMenuMgr->m_Font;
	m_pBoldFont = &m_pMenuMgr->m_BoldFont;
	m_pHighlightFont = &m_pMenuMgr->m_HighlightFont;
	return true;
}


bool MenuCheckBox::LoadPictures(char *pChecked, char *pUnchecked)
{
	Term();

	m_hChecked = m_pClientDE->CreateSurfaceFromBitmap(pChecked);
	m_hUnchecked = m_pClientDE->CreateSurfaceFromBitmap(pUnchecked);
	if(!m_hChecked)
		return false;
	if(!m_hUnchecked)
		return false;

	m_pClientDE->GetSurfaceDims(m_hChecked, &m_nWidth, &m_nHeight);
	if(m_pFont)
		m_nTextX = m_nX + (m_nWidth + m_pFont->m_Data.m_nSpaceWidth);
	m_bHighlight = false;
	return true;
}


void MenuCheckBox::Term()
{
	if(m_hChecked)
		m_pClientDE->DeleteSurface(m_hChecked);
	if(m_hUnchecked)
		m_pClientDE->DeleteSurface(m_hUnchecked);
	m_hChecked = 0;
	m_hUnchecked = 0;
}


void MenuCheckBox::Draw(HSURFACE hDest)
{
	if(!m_bHighlight)
		m_pBoldFont->DrawScaled(hDest, m_nTextX, m_nY, m_Text);
	else
		m_pHighlightFont->DrawScaled(hDest, m_nTextX, m_nY, m_Text);

	int x, y, nWidth, nHeight;
	m_pMenuMgr->ScalePos(m_nX, m_nY, &x, &y);
	m_pMenuMgr->ScalePos(m_nWidth, m_nHeight, &nWidth, &nHeight);

	DRect rect;
	rect.left = x;
	rect.right = x + nWidth;
	rect.top = y;
	rect.bottom = y + nHeight;

	if(m_bChecked == true)
		m_pClientDE->ScaleSurfaceToSurface(hDest, m_hChecked, &rect, 0);
	else
		m_pClientDE->ScaleSurfaceToSurface(hDest, m_hUnchecked, &rect, 0);
}


bool MenuCheckBox::IsMouseOverBox()
{
	DDWORD nLeft, nTop, nWidth, nHeight;
	m_pMenuMgr->ScalePos(m_nX, m_nY, (int*)&nLeft, (int*)&nTop);
	m_pMenuMgr->ScalePos(m_nWidth, m_nHeight, (int*)&nWidth, (int*)&nHeight);

	DDWORD x = (DDWORD)m_pCursor->m_fX;
	DDWORD y = (DDWORD)m_pCursor->m_fY;
	if(x >= nLeft && y >= nTop && x < nLeft + nWidth && y < nTop + nHeight)
		return true;
	return false;
}


bool MenuCheckBox::IsMouseOverText()
{
	int nTextWidth, nTextHeight;
	DDWORD nLeft, nTop, nWidth, nHeight;

	DDWORD x = (DDWORD)m_pCursor->m_fX;
	DDWORD y = (DDWORD)m_pCursor->m_fY;

	m_pFont->GetTextSize(m_Text, &nTextWidth, &nTextHeight);
	m_pMenuMgr->ScalePos(m_nTextX, m_nY, (int*)&nLeft, (int*)&nTop);
	m_pMenuMgr->ScalePos(nTextWidth, nTextHeight, (int*)&nWidth, (int*)&nHeight);

	if(x >= nLeft && y >= nTop && x < nLeft + nWidth && y < nTop + nHeight)
		return true;
	return false;
}


bool MenuCheckBox::IsInside(DDWORD x, DDWORD y)
{
	return IsMouseOverText() || IsMouseOverBox();
}


void MenuCheckBox::OnMouseMove(DDWORD x, DDWORD y)
{
	m_bWasMouseOver = m_bMouseOver;
	m_bMouseOver = false;
	m_bHighlight = false;

	if(IsMouseOverBox() == true || IsMouseOverText() == true)
	{
		m_bHighlight = true;
		m_bMouseOver = true;
		if(!m_bWasMouseOver)
			m_fMouseOverTime = m_pClientDE->GetTime();
	}

	if(!m_bMouseOver && m_bWasMouseOver == true)
	{
		m_fMouseOverTime = m_pClientDE->GetTime() + 999999.0f;
		return;
	}

	if(m_ToolTip && m_pClientDE->GetTime() - m_fMouseOverTime >= 1.0f)
		m_pCursor->SetToolTip(m_ToolTip);
}


bool MenuCheckBox::OnKey(int nKey, bool bFirst)
{
	if(nKey == VK_LBUTTON)
	{
		if(IsMouseOverBox() == true || IsMouseOverText() == true)
		{
			m_bChecked = !m_bChecked;
			if(m_pfnChange)
				m_pfnChange(this);

			SoundInfo sound;
			sound.PlayLocal(m_pClickSound, 2, 0);
			return true;
		}
	}
	else if(nKey == VK_RETURN || nKey == VK_SPACE)
	{
		if(m_bHighlight == true)
		{
			m_bChecked = !m_bChecked;
			if(m_pfnChange)
				m_pfnChange(this);

			SoundInfo sound;
			sound.PlayLocal(m_pClickSound, 2, 0);
		}
	}
	return true;
}


void MenuCheckBox::OnClick(bool bSound)
{
	m_fClickTime = m_pClientDE->GetTime();
}
