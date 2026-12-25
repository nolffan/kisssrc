// MenuControl.cpp -- the base class of the controls of the menus: a picture for each state.
//
// cshell.dll 0x200221d0 to 0x20022b80. The names are ours.

#include "MenuControl.h"
#include "MenuCursor.h"
#include "MenuMgr.h"
#include "Sound.h"


MenuControl::MenuControl()
{
	m_bHighlight = false;
	m_bCurrent = false;
	m_bDisabled = false;
	m_hNormal = 0;
	m_hCurrent = 0;
	m_hHighlight = 0;
	m_hTransparent = 0;
	m_nX = 0;
	m_nY = 0;
	m_nWidth = 0;
	m_nHeight = 0;
	m_nRedraw = 0;
	m_nLastState = -1;
	m_bMouseOver = false;
	m_bWasMouseOver = false;
	m_fMouseOverTime = 99999999.0f;
	m_Unknowncc = 0;
	m_ToolTip[0] = 0;
	m_pClientDE = 0;
	m_pMenuMgr = 0;
	m_pDisplay = 0;
	m_pCursor = 0;
	m_bTransparent = false;
	m_pHighlightSound = "sounds/menu/mouseover1.wav";
	m_pClickSound = "sounds/menu/clicked1.wav";
	m_bUseHitRect = false;
}


MenuControl::~MenuControl()
{
	MenuControl::Term();
}


bool MenuControl::Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay)
{
	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	if(pMenuMgr)
		m_pCursor = pMenuMgr->m_pCursor;
	return true;
}


bool MenuControl::InitCursor(ClientDE *pClientDE, DisplayMgr *pDisplay, MenuCursor *pCursor)
{
	Init(pClientDE, 0, pDisplay);
	m_pCursor = pCursor;
	return true;
}


void MenuControl::Load(char *pNormal, char *pHighlight, char *pCurrent)
{
	Term();

	m_hTransparent = m_pClientDE->CreateColor(1.0f, 0.0f, 1.0f, DTRUE);

	m_hNormal = m_pClientDE->CreateSurfaceFromBitmap(pNormal);
	if(m_hNormal)
		m_pClientDE->OptimizeSurface(m_hNormal, m_hTransparent);

	if(pHighlight)
	{
		m_hHighlight = m_pClientDE->CreateSurfaceFromBitmap(pHighlight);
		if(m_hHighlight)
			m_pClientDE->OptimizeSurface(m_hHighlight, m_hTransparent);
	}

	if(pCurrent)
	{
		m_hCurrent = m_pClientDE->CreateSurfaceFromBitmap(pCurrent);
		if(m_hCurrent)
			m_pClientDE->OptimizeSurface(m_hCurrent, m_hTransparent);
	}

	HSURFACE hSurface = m_hNormal;
	if(!hSurface)
	{
		hSurface = m_hCurrent;
		if(!hSurface)
			hSurface = m_hHighlight;
	}
	if(hSurface)
		m_pClientDE->GetSurfaceDims(hSurface, &m_nWidth, &m_nHeight);
}


void MenuControl::Term()
{
	if(m_hNormal)
		m_pClientDE->DeleteSurface(m_hNormal);
	if(m_hHighlight)
		m_pClientDE->DeleteSurface(m_hHighlight);
	if(m_hCurrent)
		m_pClientDE->DeleteSurface(m_hCurrent);
	if(m_hTransparent)
		m_pClientDE->DeleteColor(m_hTransparent);

	m_hNormal = 0;
	m_hHighlight = 0;
	m_hCurrent = 0;
	m_hTransparent = 0;
}


void MenuControl::DrawPicture(HSURFACE hDest)
{
	if(!hDest)
		return;

	int x, y, nWidth, nHeight;
	m_pDisplay->ScalePos(m_nX, m_nY, &x, &y);
	m_pDisplay->ScalePos(m_nWidth, m_nHeight, &nWidth, &nHeight);

	DRect rect;
	rect.left = x;
	rect.top = y;
	rect.right = x + nWidth;
	rect.bottom = y + nHeight;

	int nState = GetState();
	if(m_bTransparent == true)
	{
		if(nState == CONTROL_CURRENT)
			m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hCurrent, &rect, 0, m_hTransparent);
		else if(nState == CONTROL_HIGHLIGHT)
			m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hHighlight, &rect, 0, m_hTransparent);
		else
			m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hNormal, &rect, 0, m_hTransparent);
	}
	else
	{
		if(nState == CONTROL_CURRENT)
			m_pClientDE->ScaleSurfaceToSurface(hDest, m_hCurrent, &rect, 0);
		else if(nState == CONTROL_HIGHLIGHT)
			m_pClientDE->ScaleSurfaceToSurface(hDest, m_hHighlight, &rect, 0);
		else
			m_pClientDE->ScaleSurfaceToSurface(hDest, m_hNormal, &rect, 0);
	}
}


void MenuControl::Draw(HSURFACE hDest)
{
	if(!hDest)
		return;

	int nState = GetState();
	if(nState != m_nLastState || m_pDisplay->m_bClear == true)
	{
		m_nRedraw = m_pDisplay->m_nBuffers;
		m_nLastState = nState;
	}

	if(m_nRedraw > 0)
	{
		DrawPicture(hDest);
		m_nRedraw--;
		if(m_nRedraw < 0)
			m_nRedraw = 0;
	}
}


void MenuControl::DrawClicked(HSURFACE hDest)
{
	if(!hDest)
		return;

	int x, y, nWidth, nHeight;
	m_pDisplay->ScalePos(m_nX, m_nY, &x, &y);
	m_pDisplay->ScalePos(m_nWidth, m_nHeight, &nWidth, &nHeight);

	DRect rect;
	rect.left = x;
	rect.top = y;
	rect.right = x + nWidth;
	rect.bottom = y + nHeight;

	int nState = (m_pClientDE->GetTime() - m_fClickTime < 0.25) ? CONTROL_CURRENT : CONTROL_NORMAL;
	if(nState != m_nLastState || m_pDisplay->m_bClear == true)
	{
		m_nRedraw = m_pDisplay->m_nBuffers;
		m_nLastState = nState;
	}

	if(m_nRedraw > 0)
	{
		if(m_bTransparent == true)
		{
			if(nState == CONTROL_CURRENT)
				m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hCurrent, &rect, 0, m_hTransparent);
			else
				m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hNormal, &rect, 0, m_hTransparent);
		}
		else
		{
			if(nState == CONTROL_CURRENT)
				m_pClientDE->ScaleSurfaceToSurface(hDest, m_hCurrent, &rect, 0);
			else
				m_pClientDE->ScaleSurfaceToSurface(hDest, m_hNormal, &rect, 0);
		}

		m_nRedraw--;
		if(m_nRedraw < 0)
			m_nRedraw = 0;
	}
}


void MenuControl::DrawNormal(HSURFACE hDest)
{
	if(!hDest)
		return;

	int x, y, nWidth, nHeight;
	m_pDisplay->ScalePos(m_nX, m_nY, &x, &y);
	m_pDisplay->ScalePos(m_nWidth, m_nHeight, &nWidth, &nHeight);

	DRect rect;
	rect.left = x;
	rect.top = y;
	rect.right = x + nWidth;
	rect.bottom = y + nHeight;

	if(m_pDisplay->m_bClear == true)
		m_nRedraw = m_pDisplay->m_nBuffers;

	if(m_nRedraw > 0)
	{
		if(m_bTransparent == true)
			m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hNormal, &rect, 0, m_hTransparent);
		else
			m_pClientDE->ScaleSurfaceToSurface(hDest, m_hNormal, &rect, 0);

		m_nRedraw--;
		if(m_nRedraw < 0)
			m_nRedraw = 0;
	}
}


void MenuControl::OnMouseMove(DDWORD x, DDWORD y)
{
	bool bInside = false;
	DDWORD nLeft, nTop, nWidth, nHeight;

	m_bWasMouseOver = m_bMouseOver;
	m_bMouseOver = false;

	if(!m_bUseHitRect)
	{
		m_pDisplay->ScalePos(m_nX, m_nY, (int*)&nLeft, (int*)&nTop);
		m_pDisplay->ScalePos(m_nWidth, m_nHeight, (int*)&nWidth, (int*)&nHeight);
	}
	else
	{
		m_pDisplay->ScalePos(m_nHitX, m_nHitY, (int*)&nLeft, (int*)&nTop);
		m_pDisplay->ScalePos(m_nHitWidth, m_nHitHeight, (int*)&nWidth, (int*)&nHeight);
	}

	if(x >= nLeft && x <= nLeft + nWidth && y >= nTop && y <= nTop + nHeight)
	{
		if(!m_bWasMouseOver)
			m_fMouseOverTime = m_pClientDE->GetTime();
		bInside = true;
		m_bMouseOver = true;
	}

	SetHighlight(bInside, false);

	if(!m_bMouseOver && m_bWasMouseOver == true)
	{
		m_fMouseOverTime = m_pClientDE->GetTime() + 999999.0f;
		return;
	}

	if(m_ToolTip && m_pClientDE->GetTime() - m_fMouseOverTime >= 1.0f)
		m_pCursor->SetToolTip(m_ToolTip);
}


bool MenuControl::IsInside(DDWORD x, DDWORD y)
{
	DDWORD nLeft, nTop, nWidth, nHeight;

	if(!m_bUseHitRect)
	{
		m_pDisplay->ScalePos(m_nX, m_nY, (int*)&nLeft, (int*)&nTop);
		m_pDisplay->ScalePos(m_nWidth, m_nHeight, (int*)&nWidth, (int*)&nHeight);
	}
	else
	{
		m_pDisplay->ScalePos(m_nHitX, m_nHitY, (int*)&nLeft, (int*)&nTop);
		m_pDisplay->ScalePos(m_nHitWidth, m_nHitHeight, (int*)&nWidth, (int*)&nHeight);
	}

	if(x >= nLeft && x <= nLeft + nWidth && y >= nTop && y <= nTop + nHeight)
		return true;
	return false;
}


bool MenuControl::OnKey(int nKey, bool bFirst)
{
	return true;
}


void MenuControl::Reset()
{
	m_fMouseOverTime = m_pClientDE->GetTime() + 999999.0f;
	m_bHighlight = false;
	m_bMouseOver = false;
	m_bWasMouseOver = false;
	m_bCurrent = false;
}


void MenuControl::OnClick(bool bSound)
{
	m_fClickTime = m_pClientDE->GetTime();
	if(bSound == true)
	{
		SoundInfo sound;
		sound.PlayLocal(m_pClickSound, 4, 0);
	}
}


void MenuControl::SetHighlight(bool bHighlight, bool bSound)
{
	if(m_bDisabled != true)
	{
		if(bSound == true && bHighlight == true)
		{
			SoundInfo sound;
			sound.PlayLocal(m_pHighlightSound, 0, 0);
		}
		m_bHighlight = bHighlight;
	}
}


void MenuControl::SetCurrent(bool bCurrent)
{
	if(!m_bDisabled)
		m_bCurrent = bCurrent;
}
