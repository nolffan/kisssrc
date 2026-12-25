// MenuSlider.cpp -- a bar with a part that the player moves, and its text above it.
//
// cshell.dll 0x2002f000 to 0x2002fc60. The names are ours.

#include "MenuSlider.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "Sound.h"
#include "StringTable.h"

#define SLIDER_KEY_STEP		5.0f


MenuSlider::MenuSlider()
{
	m_hBar = 0;
	m_hSlider = 0;
	m_fValue = 50.0f;
	m_bDragging = false;
	m_bHighlight = false;
	strncpy(m_Text, GetTableString(294), MAX_SLIDER_TEXT-1);
	m_Text[MAX_SLIDER_TEXT-1] = 0;
	m_pFont = 0;
	m_pBoldFont = 0;
	m_pHighlightFont = 0;
	m_pfnChange = 0;
	m_fNextSound = 0.0f;
	m_pClickSound = "sounds/menu/slider1.wav";
}


MenuSlider::~MenuSlider()
{
	MenuSlider::Term();
}


bool MenuSlider::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay)
{
	MenuControl::Init(pClientDE, pMenuMgr, pDisplay);
	m_pFont = &pMenuMgr->m_Font;
	m_pBoldFont = &pMenuMgr->m_BoldFont;
	m_pHighlightFont = &pMenuMgr->m_HighlightFont;
	return true;
}


bool MenuSlider::LoadPictures(char *pBar, char *pSlider)
{
	Term();

	m_hTransparent = m_pClientDE->CreateColor(1.0f, 0.0f, 1.0f, DTRUE);
	m_hBar = m_pClientDE->CreateSurfaceFromBitmap(pBar);
	m_hSlider = m_pClientDE->CreateSurfaceFromBitmap(pSlider);
	if(!m_hBar)
		return false;
	if(!m_hSlider)
		return false;

	g_pClientDE->OptimizeSurface(m_hBar, m_hTransparent);
	g_pClientDE->OptimizeSurface(m_hSlider, m_hTransparent);
	m_pClientDE->GetSurfaceDims(m_hBar, &m_nWidth, &m_nHeight);
	m_pClientDE->GetSurfaceDims(m_hSlider, &m_nSliderWidth, &m_nSliderHeight);
	m_nHalf = m_nSliderWidth / 2 + 1;
	m_bHighlight = false;
	PlaceSlider();
	return true;
}


void MenuSlider::Term()
{
	if(m_hBar)
		m_pClientDE->DeleteSurface(m_hBar);
	if(m_hSlider)
		m_pClientDE->DeleteSurface(m_hSlider);
	m_hBar = 0;
	m_hSlider = 0;
	m_fNextSound = 0.0f;
}


bool MenuSlider::IsMouseOverBar()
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


bool MenuSlider::IsMouseOverSlider()
{
	DDWORD nLeft, nTop, nWidth, nHeight;
	DDWORD x = (DDWORD)m_pCursor->m_fX;
	DDWORD y = (DDWORD)m_pCursor->m_fY;

	PlaceSlider();
	m_pMenuMgr->ScalePos(m_nSliderX, m_nSliderY, (int*)&nLeft, (int*)&nTop);
	m_pMenuMgr->ScalePos(m_nSliderWidth, m_nSliderHeight, (int*)&nWidth, (int*)&nHeight);
	if(x >= nLeft && y >= nTop && x < nLeft + nWidth && y < nTop + nHeight)
		return true;
	return false;
}


bool MenuSlider::IsMouseOverText()
{
	int nTextWidth, nTextHeight;
	DDWORD nLeft, nTop, nWidth, nHeight;

	DDWORD x = (DDWORD)m_pCursor->m_fX;
	DDWORD y = (DDWORD)m_pCursor->m_fY;

	m_pFont->GetTextSize(m_Text, &nTextWidth, &nTextHeight);
	m_pMenuMgr->ScalePos(m_nX, m_nTextY, (int*)&nLeft, (int*)&nTop);
	m_pMenuMgr->ScalePos(nTextWidth, nTextHeight, (int*)&nWidth, (int*)&nHeight);

	if(x >= nLeft && y >= nTop && x < nLeft + nWidth && y < nTop + nHeight)
		return true;
	return false;
}


void MenuSlider::OnMouseMove(DDWORD x, DDWORD y)
{
	m_bMouseOver = false;
	m_bHighlight = false;

	bool bText = IsMouseOverText();
	if(IsMouseOverBar() == true || bText == true)
	{
		m_bHighlight = true;
		m_bMouseOver = true;
		if(!m_bWasMouseOver && bText == true)
			m_fMouseOverTime = m_pClientDE->GetTime();
	}

	if((!m_bMouseOver && m_bWasMouseOver == true) || !bText)
		m_fMouseOverTime = m_pClientDE->GetTime() + 999999.0f;
	else if(m_ToolTip && m_pClientDE->GetTime() - m_fMouseOverTime >= 1.0f)
		m_pCursor->SetToolTip(m_ToolTip);
	m_bWasMouseOver = bText;
}


bool MenuSlider::MoveToMouse()
{
	DDWORD nLeft, nTop, nWidth, nHeight;
	DDWORD x = (DDWORD)m_pCursor->m_fX;
	DDWORD y = (DDWORD)m_pCursor->m_fY;

	m_pMenuMgr->ScalePos(m_nX, m_nY, (int*)&nLeft, (int*)&nTop);
	m_pMenuMgr->ScalePos(m_nWidth, m_nHeight, (int*)&nWidth, (int*)&nHeight);
	if(x >= nLeft && y >= nTop && x < nLeft + nWidth && y < nTop + nHeight)
	{
		int nHalf = (int)(m_pMenuMgr->GetScaleX() * m_nHalf);
		int nPos = x - nHalf - nLeft;
		if(nPos < 0)
			nPos = 0;
		SetValue((float)nPos / (nWidth - nHalf*2) * 100.0f);
		return true;
	}
	return false;
}


bool MenuSlider::DragToMouse()
{
	DDWORD nLeft, nTop, nWidth, nHeight;
	float x = m_pCursor->m_fX;

	m_pMenuMgr->ScalePos(m_nX, m_nY, (int*)&nLeft, (int*)&nTop);
	m_pMenuMgr->ScalePos(m_nWidth, m_nHeight, (int*)&nWidth, (int*)&nHeight);

	int nHalf = (int)(m_pMenuMgr->GetScaleX() * m_nHalf);
	int nPos = (int)x - nHalf - nLeft;
	if(nPos < 0)
		nPos = 0;
	SetValue((float)nPos / (nWidth - nHalf*2) * 100.0f);
	return true;
}


void MenuSlider::PlayMoveSound()
{
	if(g_pClientDE->GetTime() >= m_fNextSound)
	{
		SoundInfo sound;
		sound.PlayLocal(m_pClickSound, 2, 0);
		m_fNextSound = g_pClientDE->GetTime() + 0.5f;
	}
}


bool MenuSlider::OnKey(int nKey, bool bFirst)
{
	if(nKey == VK_LBUTTON)
	{
		if(IsMouseOverBar() == true)
		{
			MoveToMouse();
			if(m_pfnChange)
				m_pfnChange(this);
			PlayMoveSound();
		}
	}
	else if(nKey == KEY_MOUSE_FIRST+3)
	{
		if(IsMouseOverSlider() == true || m_bDragging)
		{
			DragToMouse();
			m_bDragging = true;
			if(m_pfnChange)
				m_pfnChange(this);
			PlayMoveSound();
		}
		return true;
	}

	m_bDragging = false;

	if((nKey == VK_LEFT || nKey == VK_NUMPAD4) && m_bHighlight == true)
	{
		SetValue(m_fValue - SLIDER_KEY_STEP);
		if(m_pfnChange)
			m_pfnChange(this);
		PlayMoveSound();
	}
	if((nKey == VK_RIGHT || nKey == VK_NUMPAD6) && m_bHighlight == true)
	{
		SetValue(m_fValue + SLIDER_KEY_STEP);
		if(m_pfnChange)
			m_pfnChange(this);
		PlayMoveSound();
	}
	return true;
}


void MenuSlider::Draw(HSURFACE hDest)
{
	int x, y, nWidth, nHeight;
	DRect rect;

	if(!m_bHighlight)
		m_pBoldFont->DrawScaled(hDest, m_nX, m_nTextY, m_Text);
	else
		m_pHighlightFont->DrawScaled(hDest, m_nX, m_nTextY, m_Text);

	m_pMenuMgr->ScalePos(m_nX, m_nY, &x, &y);
	m_pMenuMgr->ScalePos(m_nWidth, m_nHeight, &nWidth, &nHeight);
	rect.left = x;
	rect.top = y;
	rect.right = x + nWidth;
	rect.bottom = y + nHeight;
	m_pClientDE->ScaleSurfaceToSurface(hDest, m_hBar, &rect, 0);

	m_pMenuMgr->ScalePos(m_nSliderX, m_nSliderY, &x, &y);
	m_pMenuMgr->ScalePos(m_nSliderWidth, m_nSliderHeight, &nWidth, &nHeight);
	rect.left = x;
	rect.top = y;
	rect.right = x + nWidth;
	rect.bottom = y + nHeight;
	m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hSlider, &rect, 0, m_hTransparent);
}


void MenuSlider::OnClick(bool bSound)
{
	m_fClickTime = m_pClientDE->GetTime();
}
