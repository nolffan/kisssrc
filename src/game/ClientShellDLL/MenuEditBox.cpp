// MenuEditBox.cpp -- one line of text that the player can change.
//
// cshell.dll 0x20010d10 to 0x20011c30. The names are ours.

#include "MenuEditBox.h"
#include "MenuMgr.h"
#include "KeyNames.h"

#define ALL_CHARACTERS	".0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ "
#define MAX_EDIT_CHARS	(MAX_EDIT_TEXT-1)


MenuEditBox::MenuEditBox()
{
	strncpy(m_Label, "EditBox", MAX_EDIT_CHARS);
	m_Label[MAX_EDIT_CHARS] = 0;
	m_Text[0] = 0;
	m_OldText[0] = 0;
	m_bEditing = false;
	m_bInsert = true;
	m_nCursor = 0;
	m_nFirst = 0;
	m_bCursorOn = true;
	m_fCursorTime = 0;
	strncpy(m_Characters, ALL_CHARACTERS, MAX_EDIT_CHARS);
	m_Characters[MAX_EDIT_CHARS] = 0;
	m_nType = EDITBOX_ALL;
	m_pfnChange = 0;
	m_pFont = 0;
	m_pBoldFont = 0;
	m_pHighlightFont = 0;
}


void MenuEditBox::Reset()
{
	strncpy(m_Text, m_OldText, MAX_EDIT_CHARS);
	m_Text[MAX_EDIT_CHARS] = 0;
}


MenuEditBox::~MenuEditBox()
{
	MenuEditBox::Term();
}


void MenuEditBox::LoadBox(char *pLabel, char *pText, MenuMgr *pMenuMgr, DDWORD nWidth, int nType, bool bLabelAbove)
{
	Term();

	m_hTransparent = m_pClientDE->CreateColor(1.0f, 0.0f, 1.0f, DTRUE);
	m_nBoxWidth = nWidth;
	m_pMgr = pMenuMgr;
	m_pFont = &pMenuMgr->m_Font;
	m_pBoldFont = &pMenuMgr->m_BoldFont;
	m_pHighlightFont = &pMenuMgr->m_HighlightFont;

	if(m_nType >= 7 && m_nType != EDITBOX_CUSTOM)
		m_nType = EDITBOX_ALL;
	else
	{
		m_nType = nType;
		switch(nType)
		{
			case EDITBOX_LETTERS:
				strncpy(m_Characters, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ ", MAX_EDIT_CHARS);
				m_Characters[MAX_EDIT_CHARS] = 0;
				break;
			case EDITBOX_CAPITALS:
				strncpy(m_Characters, "ABCDEFGHIJKLMNOPQRSTUVWXYZ ", MAX_EDIT_CHARS);
				m_Characters[MAX_EDIT_CHARS] = 0;
				break;
			case EDITBOX_ADDRESS:
				strncpy(m_Characters, ".0123456789", MAX_EDIT_CHARS);
				m_Characters[MAX_EDIT_CHARS] = 0;
				break;
			case EDITBOX_NUMBER:
				strncpy(m_Characters, "0123456789", MAX_EDIT_CHARS);
				m_Characters[MAX_EDIT_CHARS] = 0;
				break;
			case EDITBOX_ALL:
				strncpy(m_Characters, ALL_CHARACTERS, MAX_EDIT_CHARS);
				m_Characters[MAX_EDIT_CHARS] = 0;
				break;
			case EDITBOX_LETTERS2:
				strncpy(m_Characters, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ ", MAX_EDIT_CHARS);
				m_Characters[MAX_EDIT_CHARS] = 0;
				break;
			default:
				strncpy(m_Characters, ALL_CHARACTERS, MAX_EDIT_CHARS);
				m_Characters[MAX_EDIT_CHARS] = 0;
				break;
		}
	}

	SetLabel(pLabel, bLabelAbove);
	SetText(pText);
	strncpy(m_OldText, pText, MAX_EDIT_CHARS);
	m_OldText[MAX_EDIT_CHARS] = 0;
}


void MenuEditBox::Term()
{
	MenuControl::Term();
}


void MenuEditBox::SetLabel(char *pLabel, bool bLabelAbove)
{
	if(!pLabel)
		m_Label[0] = 0;
	else
	{
		strncpy(m_Label, pLabel, MAX_EDIT_CHARS);
		m_Label[MAX_EDIT_CHARS] = 0;
	}
	m_bLabelAbove = bLabelAbove;
	MakePictures();
}


void MenuEditBox::SetText(char *pText)
{
	if(pText)
	{
		strncpy(m_Text, pText, MAX_EDIT_CHARS);
		m_Text[MAX_EDIT_CHARS] = 0;
	}
	else
		m_Text[0] = 0;
	MakePictures();
}


void MenuEditBox::MakePicture(HSURFACE *pSurface, MenuFont *pFont, char *pLabel, char *pText)
{
	DRect rect;
	HDECOLOR hBlack;
	int nTop = 0;

	if(*pSurface)
	{
		g_pClientDE->DeleteSurface(*pSurface);
		*pSurface = 0;
	}

	*pSurface = g_pClientDE->CreateSurface(m_nWidth, m_nHeight);
	if(!*pSurface)
		return;

	rect.top = 0;
	rect.bottom = m_nHeight;
	rect.left = 0;
	rect.right = m_nWidth;
	hBlack = g_pClientDE->SetupColor2(0.0f, 0.0f, 0.0f, DFALSE);
	if(m_bTransparent == true)
		g_pClientDE->FillRect(*pSurface, &rect, m_hTransparent);
	else
		g_pClientDE->FillRect(*pSurface, &rect, hBlack);

	int nHeight = m_nHeight;
	if(m_bLabelAbove == true)
	{
		m_pBoldFont->Draw(*pSurface, 0, 0, pLabel);
		nTop = m_nHeight / 2;
		nHeight = nTop;
	}
	else
		m_pBoldFont->Draw(*pSurface, 0, 2, pLabel);

	HDECOLOR hBorder = g_pClientDE->SetupColor2(1.0f, 0.5f, 0.0f, DFALSE);
	rect.top = nTop;
	rect.bottom = nTop + nHeight;
	rect.left = m_nLabelWidth;
	rect.right = m_nWidth;
	g_pClientDE->FillRect(*pSurface, &rect, hBorder);

	rect.top++;
	rect.bottom--;
	rect.left++;
	rect.right--;
	g_pClientDE->FillRect(*pSurface, &rect, hBlack);

	pFont->DrawMaxWidth(*pSurface, m_nTextX, nTop + 2, pText, m_nTextWidth);
	g_pClientDE->OptimizeSurface(*pSurface, m_hTransparent);
}


void MenuEditBox::MakePictures()
{
	FindPlaces();
	if(m_pFont)
		MakePicture(&m_hNormal, m_pFont, m_Label, m_pVisibleText);
	if(m_pHighlightFont)
		MakePicture(&m_hHighlight, m_pHighlightFont, m_Label, m_pVisibleText);
	if(m_pBoldFont)
		MakePicture(&m_hCurrent, m_pBoldFont, m_Label, m_pVisibleText);
}


int MenuEditBox::GetCursorPos(int nFirst)
{
	int nPos = 0;

	for(int i=nFirst; i < m_nCursor; i++)
	{
		if(m_Text[i] == ' ')
			nPos += m_pBoldFont->m_Data.m_nSpaceWidth;
		else
			nPos += m_pBoldFont->GetWidth(m_Text[i]) + 1;
	}
	return nPos;
}


int MenuEditBox::GetCursorWidth()
{
	int nWidth = m_pBoldFont->GetWidth(m_Text[m_nCursor]);
	if(nWidth <= 0)
		nWidth = m_pBoldFont->m_Data.m_nSpaceWidth;
	return nWidth;
}


void MenuEditBox::FindPlaces()
{
	int nLabelWidth = 0, nLabelHeight = 0;

	m_pBoldFont->GetTextSize(m_Label, &nLabelWidth, &nLabelHeight);

	m_pVisibleText = &m_Text[m_nFirst];
	int nWidth = 0, nHeight = 0;
	m_pBoldFont->GetTextSize(m_pVisibleText, &nWidth, &nHeight);
	nHeight = m_pBoldFont->GetHeight();

	m_nWidth = m_nBoxWidth;
	if(m_Label[0] && m_bLabelAbove != true)
		m_nLabelWidth = m_pBoldFont->m_Data.m_nSpaceWidth + nLabelWidth;
	else
		m_nLabelWidth = 0;
	m_nTextX = m_nLabelWidth + 2;

	int nCursorPos = GetCursorPos(m_nFirst) + m_nLabelWidth;
	int nCursorWidth = GetCursorWidth();
	m_nTextRight = m_nWidth - 2;
	m_nTextWidth = m_nTextRight - m_nTextX;

	if(m_nTextRight <= nCursorPos + nCursorWidth)
	{
		int i = m_nFirst;
		while(*m_pVisibleText && i < MAX_EDIT_CHARS)
		{
			int nTempWidth, nTempHeight;
			m_pVisibleText = &m_Text[i];
			m_pBoldFont->GetTextSize(m_pVisibleText, &nTempWidth, &nTempHeight);
			if(m_nTextRight > GetCursorPos(i) + m_nLabelWidth + nCursorWidth)
				break;
			i++;
		}
		m_nFirst = i;
		m_pVisibleText = &m_Text[i];
	}

	m_nHeight = ((DDWORD)nLabelHeight > (DDWORD)nHeight ? nLabelHeight : nHeight) + 4;
	if(m_bLabelAbove == true)
		m_nHeight *= 2;
}


void MenuEditBox::DeleteLeft()
{
	if(m_nCursor <= 0)
		return;

	if(m_bReplace == true)
	{
		m_nCursor = 0;
		memset(m_Text, 0, sizeof(m_Text));
		MakePictures();
		return;
	}

	for(int i=m_nCursor; i <= (int)strlen(m_Text); i++)
		m_Text[i-1] = m_Text[i];
	m_nCursor--;
}


void MenuEditBox::DeleteRight()
{
	int i = m_nCursor;

	if(m_Text[i] && i != (int)strlen(m_Text))
	{
		for(i++; i <= (int)strlen(m_Text); i++)
			m_Text[i-1] = m_Text[i];
	}
}


void MenuEditBox::CursorLeft()
{
	if(m_nCursor > 0)
	{
		m_nCursor--;
		if(m_nCursor < m_nFirst)
			m_nFirst = m_nCursor;
	}
}


void MenuEditBox::CursorRight()
{
	if(m_Text[m_nCursor])
		m_nCursor++;
}


void MenuEditBox::AddKey(int nKey)
{
	char sText[MAX_EDIT_TEXT];

	if(m_nCursor >= MAX_EDIT_CHARS)
		return;

	char c = KeyToChar(nKey);
	for(int i=0; i < (int)strlen(m_Characters); i++)
	{
		if(m_Characters[i] == c)
		{
			if(!m_bInsert && m_Text[m_nCursor])
			{
				m_Text[m_nCursor] = c;
				return;
			}

			if(strlen(m_Text) < MAX_EDIT_CHARS)
			{
				for(int j=0; j < m_nCursor; j++)
					sText[j] = m_Text[j];
				sText[m_nCursor] = c;
				for(j=m_nCursor; m_Text[j] && j < MAX_EDIT_CHARS; j++)
					sText[j+1] = m_Text[j];
				sText[j+1] = 0;
				strncpy(m_Text, sText, MAX_EDIT_CHARS);
				m_Text[MAX_EDIT_CHARS] = 0;
			}
			m_nCursor++;
			return;
		}
	}
}


void MenuEditBox::ToggleInsert()
{
	m_bInsert = !m_bInsert;
}


void MenuEditBox::CursorHome()
{
	m_nCursor = 0;
	m_nFirst = 0;
}


void MenuEditBox::CursorEnd()
{
	m_nCursor = strlen(m_Text);
	m_nFirst = 0;
}


bool MenuEditBox::OnKey(int nKey, bool bFirst)
{
	if(bFirst == true)
		return true;

	if(!m_bEditing)
	{
		if(nKey != VK_RETURN)
			return true;

		strncpy(m_OldText, m_Text, MAX_EDIT_CHARS);
		m_OldText[MAX_EDIT_CHARS] = 0;
		m_nCursor = strlen(m_Text);
		m_bReplace = true;
		m_bEditing = true;
		m_bInsert = true;
		MakePictures();
		return false;
	}

	if(nKey == VK_ESCAPE)
	{
		Reset();
		if(m_bEditing)
		{
			CursorHome();
			m_bEditing = false;
		}
	}
	else if(nKey == VK_HOME)
		CursorHome();
	else if(nKey == VK_END)
		CursorEnd();
	else if(nKey == VK_INSERT)
		ToggleInsert();
	else if(nKey == VK_BACK)
		DeleteLeft();
	else if(nKey == VK_DELETE)
		DeleteRight();
	else if(nKey == VK_LEFT)
		CursorLeft();
	else if(nKey == VK_RIGHT)
		CursorRight();
	else if(nKey >= ' ' && nKey <= 'Z')
		AddKey(nKey);
	else if(nKey == VK_RETURN)
	{
		CursorHome();
		m_bEditing = false;
		if(m_pfnChange)
			m_pfnChange(this);
	}
	else
	{
		if(KeyToChar(nKey) < ' ' || KeyToChar(nKey) > 0x7f)
			return true;
		AddKey(nKey);
	}

	m_bReplace = false;
	MakePictures();
	return false;
}


void MenuEditBox::Draw(HSURFACE hDest)
{
	if(!hDest)
		return;

	int x, y, nWidth, nHeight;
	m_pMgr->ScalePos(m_nX, m_nY, &x, &y);
	m_pMgr->ScalePos(m_nWidth, m_nHeight, &nWidth, &nHeight);

	DRect rect;
	rect.top = y;
	rect.left = x;
	rect.bottom = y + nHeight;
	rect.right = x + nWidth;

	int nState;
	if(m_bCurrent)
		nState = CONTROL_CURRENT;
	else
		nState = m_bHighlight ? CONTROL_HIGHLIGHT : CONTROL_NORMAL;
	if(nState != m_nLastState)
		m_nRedraw = m_pDisplay->m_nBuffers;

	if(m_nRedraw > 0)
	{
		if(nState == CONTROL_CURRENT)
			m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hCurrent, &rect, 0, m_hTransparent);
		else if(nState == CONTROL_HIGHLIGHT)
			m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hHighlight, &rect, 0, m_hTransparent);
		else
			m_pClientDE->ScaleSurfaceToSurfaceTransparent(hDest, m_hNormal, &rect, 0, m_hTransparent);

		m_nRedraw--;
		if(m_nRedraw < 0)
			m_nRedraw = 0;
	}

	if(m_bEditing == true)
	{
		if(g_pClientDE->GetTime() - m_fCursorTime > 0.25f)
		{
			m_bCursorOn = !m_bCursorOn;
			m_fCursorTime = g_pClientDE->GetTime();
		}

		if(m_bCursorOn == true)
		{
			DRect cursor;

			cursor.left = x + (int)((float)(GetCursorPos(m_nFirst) + m_nTextX) * m_pMgr->GetScaleX());
			cursor.right = cursor.left + (int)((float)GetCursorWidth() * m_pMgr->GetScaleX());
			if(m_bLabelAbove == true)
				y += (int)(m_nHeight / 2 * m_pMgr->GetScaleY());
			cursor.bottom = y + (int)(m_pBoldFont->GetHeight() * m_pMgr->GetScaleY());
			if(m_bInsert == true)
				cursor.top = y - (int)(m_pMgr->GetScaleY() * -2.0f);
			else
				cursor.top = cursor.bottom - (int)(m_pMgr->GetScaleY() * 2.0f);
			HDECOLOR hWhite = g_pClientDE->SetupColor2(1.0f, 1.0f, 1.0f, DFALSE);
			g_pClientDE->FillRect(hDest, &cursor, hWhite);
		}
	}
}


void MenuEditBox::OnClick(bool bSound)
{
	m_fClickTime = m_pClientDE->GetTime();
}
