// MenuDialog.cpp -- a question or a message in front of the menus.
//
// cshell.dll 0x20022b80 to 0x20023930. The names are ours.

#include <stdio.h>
#include "MenuDialog.h"
#include "MenuCursor.h"
#include "MenuFont.h"
#include "MenuMgr.h"

#define WIDE_TEXT		240			// a text with more pixels gets the wide window


MenuDialog::MenuDialog()
{
	m_hWindow = 0;
	m_nButton = 0;
	m_bVisible = false;
	for(int i=0; i < MAX_DIALOG_LINES; i++)
		memset(m_Lines[i], 0, MAX_DIALOG_LINE);
	m_nLines = 0;
}


MenuDialog::~MenuDialog()
{
	MenuDialog::Term();
}


bool MenuDialog::InitDialog(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay)
{
	if(!pClientDE || !pMenuMgr || !pDisplay)
		return false;

	m_pClientDE = pClientDE;
	m_pMenuMgr = pMenuMgr;
	m_pDisplay = pDisplay;
	m_pCursor = m_pMenuMgr->m_pCursor;
	m_pFont = &m_pMenuMgr->m_BoldFont;
	if(m_pCursor)
		m_pCursor->m_bHidden = false;

	for(int i=0; i < 2; i++)
		m_Buttons[i].Init(pClientDE, pMenuMgr, pDisplay);

	m_nButton = 0;
	m_bVisible = false;
	m_nLines = 0;
	return true;
}


bool MenuDialog::Open(char *pName, int nType, int x, int y, char *pText)
{
	char sWindow[_MAX_PATH];
	char sGlow[_MAX_PATH];
	char sNormal[_MAX_PATH];
	char sCurrent[_MAX_PATH];
	char sHighlight[_MAX_PATH];

	m_nType = nType;
	m_nX = x;
	m_nY = y;
	m_nItems = 1;
	m_nLines = 0;
	SetText(pText);

	if(m_nMaxLineWidth > WIDE_TEXT)
		sprintf(sWindow, "%s_window_wide.pcx", pName);
	else if(m_nLines > 3)
		sprintf(sWindow, "%s_window.pcx", pName);
	else
	{
		sprintf(sWindow, "%s_window_small.pcx", pName);
		m_nY += 22;
	}

	m_hWindow = m_pClientDE->CreateSurfaceFromBitmap(sWindow);
	if(!m_hWindow)
		return false;
	m_pClientDE->GetSurfaceDims(m_hWindow, &m_nWidth, &m_nHeight);
	FindLinePlaces();

	int nCenterX = m_nX + m_nWidth / 2;
	int nTop = m_nLineY[m_nLines - 1] + m_pFont->GetHeight();

	if(nType == DIALOG_YESNO || nType == DIALOG_NOYES)
	{
		sprintf(sNormal, "%s_yes_n.pcx", pName);
		sprintf(sCurrent, "%s_yes_s.pcx", pName);
		sprintf(sHighlight, "%s_yes_mo.pcx", pName);
		sprintf(sGlow, "%s_yes_glow.pcx", pName);
		m_Buttons[0].LoadGlow(sNormal, sHighlight, sCurrent, sGlow);
		DDWORD nSpace = m_Buttons[0].m_nWidth / 4;
		m_Buttons[0].m_nX = nCenterX - nSpace - m_Buttons[0].m_nWidth;
		m_Buttons[0].m_nY = nTop + m_Buttons[0].m_nHeight / 4;
		m_Buttons[0].SetGlowPos(m_Buttons[0].m_nX, m_Buttons[0].m_nY);

		sprintf(sNormal, "%s_no_n.pcx", pName);
		sprintf(sCurrent, "%s_no_s.pcx", pName);
		sprintf(sHighlight, "%s_no_mo.pcx", pName);
		sprintf(sGlow, "%s_no_glow.pcx", pName);
		m_Buttons[1].LoadGlow(sNormal, sHighlight, sCurrent, sGlow);
		m_Buttons[1].m_nX = nCenterX + nSpace;
		m_Buttons[1].m_nY = m_Buttons[0].m_nY;
		m_Buttons[1].SetGlowPos(m_Buttons[1].m_nX, m_Buttons[1].m_nY);

		m_Keys[0] = 'Y';
		m_Keys[1] = 'N';
		m_nItems = 2;
	}
	else if(nType == DIALOG_OKAY)
	{
		sprintf(sNormal, "%s_okay_n.pcx", pName);
		sprintf(sCurrent, "%s_okay_s.pcx", pName);
		sprintf(sHighlight, "%s_okay_mo.pcx", pName);
		sprintf(sGlow, "%s_okay_glow.pcx", pName);
		m_Buttons[0].LoadGlow(sNormal, sHighlight, sCurrent, sGlow);
		m_Buttons[0].m_nX = nCenterX - m_Buttons[0].m_nWidth / 2;
		m_Buttons[0].m_nY = nTop + m_Buttons[0].m_nHeight / 4;
		m_Buttons[0].SetGlowPos(m_Buttons[0].m_nX, m_Buttons[0].m_nY);
		m_Keys[0] = 'O';
	}
	else if(nType == DIALOG_CANCEL)
	{
		// Retail puts the name of the light in the wrong buffer.
		sprintf(sNormal, "%s_cancel_n.pcx", pName);
		sprintf(sCurrent, "%s_cancel_s.pcx", pName);
		sprintf(sHighlight, "%s_cancel_mo.pcx", pName);
		sprintf(sHighlight, "%s_cancel_glow.pcx", pName);
		m_Buttons[0].LoadGlow(sNormal, sHighlight, sCurrent, sGlow);
		m_Buttons[0].m_nX = nCenterX - m_Buttons[0].m_nWidth / 2;
		m_Buttons[0].m_nY = nTop + m_Buttons[0].m_nHeight / 4;
		m_Buttons[0].SetGlowPos(m_Buttons[0].m_nX, m_Buttons[0].m_nY);
		m_Keys[0] = 'C';
	}
	else if(nType != DIALOG_WAIT)
	{
		Term();
		return false;
	}

	if(nType == DIALOG_NOYES)
		m_nButton = 1;
	else
		m_nButton = 0;
	return true;
}


void MenuDialog::Term()
{
	for(int i=0; i < 2; i++)
		m_Buttons[i].Term();

	if(m_hWindow)
		m_pClientDE->DeleteSurface(m_hWindow);
	m_hWindow = 0;
}


void MenuDialog::Update()
{
	if(m_nType == DIALOG_WAIT)
		return;

	int nOld = m_nButton;
	for(int i=0; i < m_nItems; i++)
	{
		if(m_Buttons[i].m_bCurrent != true)
		{
			m_Buttons[i].OnMouseMove((int)m_pCursor->m_fX, (int)m_pCursor->m_fY);
			if(m_Buttons[i].m_bHighlight == true)
			{
				m_Buttons[m_nButton].SetHighlight(false, false);
				m_nButton = i;
			}
		}
	}
	m_Buttons[m_nButton].SetHighlight(true, nOld != m_nButton);
}


bool MenuDialog::IsMouseOverItem()
{
	if(m_nType != DIALOG_WAIT)
	{
		int x = (int)m_pCursor->m_fX;
		int y = (int)m_pCursor->m_fY;

		for(int i=0; i < m_nItems; i++)
		{
			if(m_Buttons[i].IsInside(x, y) == true)
				return true;
		}
	}
	return false;
}


int MenuDialog::OnDialogKey(int nKey)
{
	if(!m_bVisible || m_nType == DIALOG_WAIT)
		return ANSWER_NONE;

	if(nKey >= 0)
	{
		for(int i=0; i < m_nItems; i++)
		{
			if(nKey == m_Keys[i])
			{
				m_nButton = i;
				goto Select;
			}
		}
	}

	if(nKey != VK_LBUTTON && nKey != VK_RETURN)
	{
		if(nKey == VK_ESCAPE)
		{
			m_pDisplay->RequestClear();
			m_pCursor->ForgetBackground();
			switch(m_nType)
			{
				case DIALOG_YESNO:
				case DIALOG_NOYES:
					return ANSWER_NO;
				case DIALOG_CANCEL:
					return ANSWER_CANCEL;
				case DIALOG_OKAY:
					return ANSWER_OKAY;
				default:
					return ANSWER_OKAY;
			}
		}

		if(nKey == VK_UP || nKey == VK_LEFT)
		{
			m_Buttons[m_nButton].SetHighlight(false, false);
			m_nButton--;
			if(m_nButton < 0)
				m_nButton = m_nItems - 1;
			m_Buttons[m_nButton].SetHighlight(true, true);
		}
		if(nKey == VK_DOWN || nKey == VK_RIGHT)
		{
			m_Buttons[m_nButton].SetHighlight(false, false);
			m_nButton++;
			if(m_nButton >= m_nItems)
				m_nButton = 0;
			m_Buttons[m_nButton].SetHighlight(true, true);
		}
		return ANSWER_NONE;
	}

	if(nKey == VK_LBUTTON && IsMouseOverItem() != true)
		return ANSWER_NONE;

Select:
	m_Buttons[m_nButton].OnClick(true);
	m_pDisplay->RequestClear();
	m_pCursor->ForgetBackground();
	switch(m_nType)
	{
		case DIALOG_YESNO:
		case DIALOG_NOYES:
			return m_nButton ? ANSWER_NO : ANSWER_YES;
		case DIALOG_CANCEL:
			return ANSWER_CANCEL;
		case DIALOG_OKAY:
			return ANSWER_OKAY;
		default:
			return ANSWER_OKAY;
	}
}


void MenuDialog::FindLinePlaces()
{
	int i;

	if(!m_pFont)
	{
		for(i=0; i < MAX_DIALOG_LINES; i++)
		{
			m_nLineX[i] = m_nX;
			m_nLineY[i] = m_nY;
		}
		return;
	}

	int nWidth, nHeight;
	int nCenterX = m_nX + m_nWidth / 2;
	int y = m_nY;
	for(i=0; i < m_nLines; i++)
	{
		m_pFont->GetTextSize(m_Lines[i], &nWidth, &nHeight);
		if(!nHeight)
			nHeight = m_pFont->m_Data.m_nHeight;
		m_nLineX[i] = nCenterX - (DDWORD)nWidth / 2;
		m_nLineY[i] = y;
		y += nHeight;
	}
}


void MenuDialog::SetText(char *pText)
{
	int i;

	if(!pText)
		return;

	int nStart = 0;
	for(i=0; i <= (int)strlen(pText); i++)
	{
		if(m_nLines >= MAX_DIALOG_LINES)
			break;

		if(pText[i] == '\n' || !pText[i])
		{
			strncpy(m_Lines[m_nLines], &pText[nStart], i - nStart);
			m_Lines[m_nLines][i - nStart] = 0;
			nStart = i + 1;
			m_nLines++;
			m_Lines[m_nLines][0] = 0;
		}
	}

	m_nMaxLineWidth = 0;
	for(i=0; i < m_nLines; i++)
	{
		int nWidth, nHeight;
		m_pFont->GetTextSize(m_Lines[i], &nWidth, &nHeight);
		if((DDWORD)nWidth > m_nMaxLineWidth)
			m_nMaxLineWidth = nWidth;
	}
	if(m_nMaxLineWidth > WIDE_TEXT)
		m_nX -= 64;

	FindLinePlaces();
}


void MenuDialog::SetFont(MenuFont *pFont)
{
	m_pFont = pFont;
	FindLinePlaces();
}


int MenuDialog::DrawLines(HSURFACE hDest)
{
	for(int i=0; i < m_nLines; i++)
		m_pFont->DrawScaled(hDest, m_nLineX[i], m_nLineY[i], m_Lines[i]);
	return m_pFont->GetHeight() * i;
}


void MenuDialog::Draw(HSURFACE hDest)
{
	if(!m_bVisible)
		return;

	Update();

	int x, y, nWidth, nHeight;
	m_pMenuMgr->ScalePos(m_nX, m_nY, &x, &y);
	m_pMenuMgr->ScalePos(m_nWidth, m_nHeight, &nWidth, &nHeight);

	DRect rect;
	rect.left = x;
	rect.right = x + nWidth;
	rect.top = y;
	rect.bottom = y + nHeight;
	m_pClientDE->ScaleSurfaceToSurface(hDest, m_hWindow, &rect, 0);

	int nTextHeight = DrawLines(hDest);
	for(int i=0; i < m_nItems; i++)
	{
		m_Buttons[i].m_nY = m_nLineY[0] + nTextHeight;
		m_Buttons[i].SetGlowPos(m_Buttons[i].m_nX, m_nLineY[0] + nTextHeight);
		m_Buttons[i].DrawGlow(hDest, 0.0f);
	}
}
