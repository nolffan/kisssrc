// MenuCursor.cpp -- the mouse pointer of the menus, and the small text next to it.
//
// cshell.dll 0x20023df0 to 0x20024650. The names are ours.

#include <stdio.h>
#include "MenuCursor.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/space.h"
#endif

#define MOUSE_SPEED		50.0f
#define TEXT_OFFSET		12			// the text is above the pointer


MenuCursor::MenuCursor()
{
	m_fX = 0;
	m_fY = 0;
	m_nPictures = 2;
	m_nPicture = 0;
	for(int i=0; i < 2; i++)
		m_hPictures[i] = 0;
	for(i=0; i < MAX_CURSOR_BUFFERS; i++)
	{
		m_hBackgrounds[i] = 0;
		m_hTextBackgrounds[i] = 0;
		m_bTextSaved[i] = false;
	}
	m_Unknown81 = false;
	m_bToolTip = false;
	m_pToolTip = 0;
	m_bHidden = false;
	m_hFont = 0;
	m_hTextColor = 0;
	m_hBackColor = 0;
	m_hText = 0;
	ForgetBackground();
}


MenuCursor::~MenuCursor()
{
	Term();
}


void MenuCursor::ForgetBackground()
{
	for(int i=0; i < MAX_CURSOR_BUFFERS; i++)
	{
		m_nOldX[i] = 0;
		m_nOldY[i] = 0;
		m_bSaved[i] = false;
		m_bTextSaved[i] = false;
	}
}


bool MenuCursor::CreateBackground()
{
	int i;

	m_nBuffers = m_pDisplay->m_nBuffers;
	ForgetBackground();

	m_nMaxHeight = 0;
	m_nMaxWidth = 0;
	for(i=0; i < m_nPictures; i++)
	{
		if(m_nMaxWidth < m_nWidths[i])
			m_nMaxWidth = m_nWidths[i];
		if(m_nMaxHeight < m_nHeights[i])
			m_nMaxHeight = m_nHeights[i];
	}

	for(i=0; i < m_nBuffers; i++)
	{
		m_hBackgrounds[i] = g_pClientDE->CreateSurface(m_nMaxWidth, m_nMaxHeight);
		if(!m_hBackgrounds[i])
		{
			g_pClientDE->CPrint("Count not create cursor background surface.");
			return false;
		}
	}
	return true;
}


void MenuCursor::DeleteBackground()
{
	for(int i=0; i < m_nBuffers; i++)
	{
		if(m_hBackgrounds[i])
		{
			g_pClientDE->DeleteSurface(m_hBackgrounds[i]);
			m_hBackgrounds[i] = 0;
		}
	}
}


void MenuCursor::Reset()
{
	DeleteBackground();
	CreateBackground();
	ForgetBackground();
}


bool MenuCursor::Init(DisplayMgr *pDisplay, char *pName, int nPictures)
{
	char sName[256];

	m_pDisplay = pDisplay;
	if(!pName)
		pName = "menu/pointer";
	if(nPictures == 0)
		m_nPictures = 2;
	else
		m_nPictures = nPictures;

	for(int i=0; i < m_nPictures; i++)
	{
		sprintf(sName, "%s%i.pcx", pName, i+1);
		m_hPictures[i] = g_pClientDE->CreateSurfaceFromBitmap(sName);
		if(!m_hPictures[i])
		{
			g_pClientDE->CPrint("Could not load %s.", sName);
			m_hPictures[i] = 0;
			m_nWidths[i] = 0;
			m_nHeights[i] = 0;
		}
		else
			g_pClientDE->GetSurfaceDims(m_hPictures[i], &m_nWidths[i], &m_nHeights[i]);
	}

	m_nPicture = 0;
	if(!CreateBackground())
		return false;

	m_hFont = g_pClientDE->CreateFont("Arial", 5, 12, DFALSE, DFALSE, DFALSE);
	m_hTextColor = g_pClientDE->CreateColor(0.0f, 0.0f, 0.0f, DFALSE);
	m_hBackColor = g_pClientDE->CreateColor(1.0f, 1.0f, 0.75f, DFALSE);
	m_bHidden = false;
	return true;
}


void MenuCursor::Term()
{
	for(int i=0; i < m_nPictures; i++)
	{
		if(m_hPictures[i])
		{
			g_pClientDE->DeleteSurface(m_hPictures[i]);
			m_hPictures[i] = 0;
		}
	}

	DeleteBackground();

	if(m_hFont)
		g_pClientDE->DeleteFont(m_hFont);
	if(m_hTextColor)
		g_pClientDE->DeleteColor(m_hTextColor);
	if(m_hBackColor)
		g_pClientDE->DeleteColor(m_hBackColor);
	if(m_hText)
		g_pClientDE->FreeString(m_hText);
}


void MenuCursor::GetTextSize(char *pText, int *pWidth, int *pHeight)
{
	int nWidth, nHeight;

	if(!pText)
	{
		*pWidth = 0;
		*pHeight = 0;
	}

	if(m_hText)
		g_pClientDE->FreeString(m_hText);
	m_hText = g_pClientDE->CreateString(pText);
	g_pClientDE->GetStringDimensions(m_hFont, m_hText, &nWidth, &nHeight);
	*pWidth = nWidth + 2;
	*pHeight = nHeight + 2;
}


void MenuCursor::RestoreBackground(HSURFACE hDest)
{
#ifdef KISSSRC_MODERN
	// The modern build draws all of the screen in each frame.
	return;

#endif
	int nBuffer = m_pDisplay->m_nBuffer;

	if(m_bSaved[nBuffer])
		g_pClientDE->DrawSurfaceToSurface(hDest, m_hBackgrounds[nBuffer], 0, m_nOldX[nBuffer], m_nOldY[nBuffer]);
	if(m_bTextSaved[nBuffer])
		g_pClientDE->DrawSurfaceToSurface(hDest, m_hTextBackgrounds[nBuffer], 0, m_nOldX[nBuffer], m_nOldY[nBuffer] - TEXT_OFFSET);
}


void MenuCursor::SaveBackground(HSURFACE hDest)
{
#ifdef KISSSRC_MODERN
	if(m_bToolTip && m_pToolTip)
		GetTextSize(m_pToolTip, &m_nTextWidth, &m_nTextHeight);
	return;

#endif
	DRect rect;
	int nBuffer = m_pDisplay->m_nBuffer;

	rect.left = (int)m_fX;
	rect.top = (int)m_fY;
	rect.right = rect.left + m_nMaxWidth;
	rect.bottom = rect.top + m_nMaxHeight;
	g_pClientDE->DrawSurfaceToSurface(m_hBackgrounds[nBuffer], hDest, &rect, 0, 0);
	m_bSaved[nBuffer] = true;
	m_nOldX[nBuffer] = (int)m_fX;
	m_nOldY[nBuffer] = (int)m_fY;

	if(m_bToolTip && m_pToolTip)
	{
		if(m_hTextBackgrounds[nBuffer])
			g_pClientDE->DeleteSurface(m_hTextBackgrounds[nBuffer]);

		GetTextSize(m_pToolTip, &m_nTextWidth, &m_nTextHeight);
		m_hTextBackgrounds[nBuffer] = g_pClientDE->CreateSurface(m_nTextWidth, m_nTextHeight);

		rect.left = (int)m_fX;
		rect.top = (int)m_fY - TEXT_OFFSET;
		rect.right = rect.left + m_nTextWidth;
		rect.bottom = rect.top + m_nTextHeight;
		g_pClientDE->DrawSurfaceToSurface(m_hTextBackgrounds[nBuffer], hDest, &rect, 0, 0);
		m_bTextSaved[nBuffer] = true;
	}
	else
		m_bTextSaved[nBuffer] = false;
}


void MenuCursor::SetToolTip(char *pText)
{
	if(pText && strlen(pText) > 0)
	{
		m_pToolTip = pText;
		m_bToolTip = true;
	}
}


void MenuCursor::Draw(HSURFACE hDest)
{
	if(m_bHidden == true)
		return;

	if(m_bToolTip == true && m_pToolTip)
	{
		DRect rect;

		rect.left = (int)m_fX;
		rect.top = (int)m_fY - TEXT_OFFSET;
		rect.right = rect.left + m_nTextWidth;
		rect.bottom = rect.top + m_nTextHeight;
		if((DDWORD)rect.right >= m_pDisplay->m_nWidth)
		{
			rect.right = m_pDisplay->m_nWidth - 1;
			rect.left = m_pDisplay->m_nWidth - m_nTextWidth - 1;
		}

		HDECOLOR hWhite = g_pClientDE->SetupColor2(1.0f, 1.0f, 1.0f, DFALSE);
		g_pClientDE->FillRect(hDest, &rect, hWhite);
		rect.top++;
		rect.bottom--;
		rect.left++;
		rect.right--;
#ifdef KISSSRC_MODERN
		// The text of a system font does not scale: a surface does.
		HSURFACE hText = g_pClientDE->CreateSurface(m_nTextWidth, m_nTextHeight);
		if(hText)
		{
			DRect text;
			text.left = 0;
			text.top = 0;
			text.right = m_nTextWidth;
			text.bottom = m_nTextHeight;
			g_pClientDE->FillRect(hText, &text, m_hBackColor);
			g_pClientDE->DrawStringToSurface(hText, m_hFont, m_hText, &text, m_hTextColor, m_hBackColor);
			g_pClientDE->DrawSurfaceToSurface(hDest, hText, &text, rect.left, rect.top);
			g_pClientDE->DeleteSurface(hText);
		}
#else
		g_pClientDE->DrawStringToSurface(hDest, m_hFont, m_hText, &rect, m_hTextColor, m_hBackColor);
#endif
	}

#ifdef KISSSRC_MODERN
	M22_DrawAt(hDest, m_hPictures[m_nPicture], m_fX, m_fY, 0);
#else
	g_pClientDE->DrawSurfaceToSurfaceTransparent(hDest, m_hPictures[m_nPicture], 0, (int)m_fX, (int)m_fY, 0);
#endif
	m_bToolTip = false;
}


void MenuCursor::Move(DDWORD nMaxX, DDWORD nMaxY)
{
	float fOffsets[3];

	g_pClientDE->GetAxisOffsets(fOffsets);

	m_fX += fOffsets[0] * MOUSE_SPEED;
	if(m_fX > (float)nMaxX)
		m_fX = (float)nMaxX;
	else if(m_fX < 0.0f)
		m_fX = 0.0f;

	m_fY += fOffsets[1] * MOUSE_SPEED;
	if(m_fY > (float)nMaxY)
		m_fY = (float)nMaxY;
	else if(m_fY < 0.0f)
		m_fY = 0.0f;
}
