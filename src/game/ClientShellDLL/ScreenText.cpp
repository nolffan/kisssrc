// ScreenText.cpp -- the text that the screen shows for some seconds.
//
// cshell.dll 0x200d4b80 to 0x200d67f0. The names are ours.

#include <stdio.h>
#include <string.h>
#include "ScreenText.h"
#include "BitmapFont.h"
#include "ClientShell.h"
#include "ClientUtil.h"
#include "ConVar.h"
#include "ScreenMgr.h"
#include "Settings.h"
#include "ShellParts.h"
#include "StringTable.h"

#define NUM_INPUT_COMMANDS	105

extern char		g_InputCommands[NUM_INPUT_COMMANDS][32];		// InputCommands.h

static char		*s_pSeparators = " -,\\/><)*&^%@}]|;:~";		// 0x2011c9e0
#define NUM_SEPARATORS		20		// with the end of the text

static char		*s_FontNames[NUM_TEXT_COLORS] =				// 0x2011c9e4
{
	"_grey.pcf",
	"_white.pcf",
	"_blue.pcf",
	"_green.pcf",
	"_red.pcf",
	"_yellow.pcf"
};

ScreenText		g_ScreenText;


ScreenText::ScreenText()
{
	memset(m_pFonts, 0, sizeof(m_pFonts));
	m_nWidth = 226;
	m_nHeight = 100;
	m_rcArea.left = 0;
	m_rcArea.right = 226;
	m_rcArea.top = 324;
	m_rcArea.bottom = 424;
	m_Center.m_bShown = false;
}


// RETAIL BUG: it does not delete m_pCaptionFont.
ScreenText::~ScreenText()
{
	FreeFonts();
}


// RETAIL BUG: it divides by 0 if the first font has no picture.
void ScreenText::Init(char *pFont, int x, int y, int nWidth, int nHeight, int nExtraSpace)
{
	LoadFonts(pFont, nExtraSpace);
	SetArea(x, y, nWidth, nHeight);
#ifdef KISSSRC_MODERN
	m_nMaxLines = m_pFonts[0]->GetHeight() ? nHeight / m_pFonts[0]->GetHeight() : 0;
#else
	m_nMaxLines = nHeight / m_pFonts[0]->GetHeight();
#endif
}


void ScreenText::Clear()
{
	m_Caption.m_bShown = false;
	m_Center.m_bShown = false;

	ScreenLine *pNext;
	for(ScreenLine *pLine = m_Lines.m_pFirst; pLine; pLine = pNext)
	{
		pNext = pLine->m_pNext;
		m_Lines.Remove(pLine);
	}
}


void ScreenText::ClearCaption()
{
	m_Caption.m_bShown = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScreenText::Update   [0x200d50c0]
//	PURPOSE:	Removes the texts that are old. The time of the next text
//				starts when the first one goes away.
// ----------------------------------------------------------------------- //

void ScreenText::Update()
{
	float fTime = g_pClientDE->GetTime();
	float fOptimize = GetVarFloat("OptimizeSurfaces");

	ScreenLine *pNext;
	for(ScreenLine *pLine = m_Lines.m_pFirst; pLine; pLine = pNext)
	{
		pNext = pLine->m_pNext;

		if(!pLine->m_bShown)
		{
			m_Lines.Remove(pLine);
			StartFirst(fTime);
		}
		else if(pLine->m_bFadeOut == true)
		{
			float fAlpha = 1.0f - (fTime - pLine->m_fFadeStart) / pLine->m_fFadeLength;
			if(fAlpha > 0.0f)
				pLine->m_fAlpha = fAlpha;
			else
			{
				m_Lines.Remove(pLine);
				StartFirst(fTime);
			}
		}
		else if(pLine->m_fEnd <= fTime && pLine == m_Lines.m_pFirst)
		{
			if(fOptimize != 0.0f)
				pLine->StartFadeOut(1.0f);
			else if(Remove(pLine) == true)
				StartFirst(fTime);
		}
	}
}


void ScreenText::LoadFonts(char *pName, int nExtraSpace)
{
	FreeFonts();
	for(int i=0; i < NUM_TEXT_COLORS; i++)
	{
		m_pFonts[i] = new BitmapFont;
		if(m_pFonts[i])
		{
			char file[0x104];
			_snprintf(file, 0x103, "%s%s", pName, s_FontNames[i]);
			if(!m_pFonts[i]->Init(g_pClientDE, g_pClientShell->m_pDisplay, file, true))
			{
				delete m_pFonts[i];
				m_pFonts[i] = 0;
			}
		}
		if(m_pFonts[i])
			m_pFonts[i]->m_nExtraSpace = nExtraSpace;
	}

	m_pCaptionFont = new BitmapFont;
	m_pCaptionFont->Init(g_pClientDE, g_pClientShell->m_pDisplay, "interface/arial.pcf", true);
}


void ScreenText::FreeFonts()
{
	for(int i=0; i < NUM_TEXT_COLORS; i++)
	{
		if(m_pFonts[i])
		{
			delete m_pFonts[i];
			m_pFonts[i] = 0;
		}
	}
}


void ScreenText::SetArea(int x, int y, int nWidth, int nHeight)
{
	m_rcArea.left = x;
	m_rcArea.top = y;
	m_rcArea.right = x + nWidth;
	m_rcArea.bottom = y + nHeight;
	m_nWidth = nWidth;
	m_nHeight = nHeight;
}


bool ScreenText::IsSeparator(char c)
{
	for(int i=0; i < NUM_SEPARATORS; i++)
	{
		if(c == s_pSeparators[i])
			return true;
	}
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScreenText::FindBreak   [0x200d55a0]
//	PURPOSE:	Finds the part of a text that a line has room for. *ppEnd is
//				NULL if there is room for all of it.
// ----------------------------------------------------------------------- //

void ScreenText::FindBreak(BitmapFont *pFont, char *pText, bool bSkipSpaces, char **ppStart, char **ppEnd, DDWORD nWidth)
{
	*ppStart = pText;
	*ppEnd = 0;
	if(!pText)
		return;

	int nLen = strlen(pText);
	DDWORD nWide = 0;
	char *pBreak = 0;
	int i = 0;

	if(bSkipSpaces == true)
	{
		while(**ppStart == ' ' && i < nLen)
		{
			i++;
			(*ppStart)++;
		}
		if(i > nLen)
			return;
	}

	char *p = *ppStart;
	for(int j = i; j < nLen && nWide < nWidth; j++, p++)
	{
		if(IsSeparator(*p) == true)
			pBreak = p;
		nWide += pFont->GetWidth(*p);
	}

	if(nWide >= nWidth)
		*ppEnd = pBreak;
	else
		*ppEnd = 0;
}


int ScreenText::CountLines(BitmapFont *pFont, char *pText, DDWORD nWidth)
{
	int nLines = 0;
	char *pEnd = 0;
	char *pStart = pText;

	do
	{
		FindBreak(pFont, pStart, true, &pStart, &pEnd, nWidth);
		nLines++;
		pStart = pEnd;
	} while(pEnd);
	return nLines;
}


void ScreenText::Print(char *pText, float fTime, int nFlags, int nFont)
{
	char text[0x200];
	ScreenLine *pLine = 0;

	ReplaceKeys(pText, text);

	if(!(nFlags & SCREENTEXT_NOLIST))
	{
		float fNow = g_pClientDE->GetTime();
		pLine = AddLine(text, fNow, fTime, nFlags, nFont);
	}

	if(nFlags & SCREENTEXT_CAPTION)
	{
		float fNow = g_pClientDE->GetTime();
		m_Caption.Set(text, fNow, fTime, nFlags, nFont);
		m_Caption.m_nLines = CountLines(m_pCaptionFont, text, 480);
		m_Caption.m_bShown = true;
		m_Caption.StartFadeIn(fTime * 0.2f);
	}
	else if(nFlags & SCREENTEXT_CENTER)
	{
		float fNow = g_pClientDE->GetTime();
		m_Center.Set(text, fNow, fTime, nFlags, nFont);
		m_Center.m_nLines = CountLines(m_pFonts[nFont], text, 480);
		m_Center.m_bShown = true;
	}

	if(pLine)
		pLine->m_nLines = CountLines(m_pFonts[nFont], text, m_nWidth);
	if(!(nFlags & SCREENTEXT_NOCONSOLE))
		ConsolePrintf(text);
}


bool ScreenText::RemoveOldest()
{
	float fOldest = 999999.0f;
	ScreenLine *pOldest = 0;

	for(ScreenLine *pLine = m_Lines.m_pFirst; pLine; pLine = pLine->m_pNext)
	{
		if(pLine->m_fStart < fOldest || !pOldest)
		{
			pOldest = pLine;
			fOldest = pLine->m_fStart;
		}
	}
	if(!pOldest)
		return false;

	m_Lines.Remove(pOldest);
	return true;
}


void ScreenText::DrawCenter(HSURFACE hDest)
{
	float fOptimize = GetVarFloat("OptimizeSurfaces");

	if(m_Center.m_bShown == true)
	{
		float fTime = g_pClientDE->GetTime();
		if(m_Center.m_bFadeOut == true)
		{
			float fAlpha = 1.0f - (fTime - m_Center.m_fFadeStart) / m_Center.m_fFadeLength;
			if(fAlpha > 0.0f)
				m_Center.m_fAlpha = fAlpha;
			else
				m_Center.m_bShown = false;
		}
		else if(m_Center.m_fEnd <= fTime)
		{
			if(fOptimize != 0.0f)
				m_Center.StartFadeOut(1.0f);
			else
				m_Center.m_bShown = false;
		}

		if(m_Center.m_bShown == true)
			DrawCentered(hDest, &m_Center, 172, 480, 0);
	}
}


void ScreenText::DrawCaption(HSURFACE hDest)
{
	if(!(bool)(DBYTE)(int)g_pSettings->m_Group0444[5].m_fValue)
		return;

	float fOptimize = GetVarFloat("OptimizeSurfaces");

	if(m_Caption.m_bShown == true)
	{
		float fTime = g_pClientDE->GetTime();
		if(m_Caption.m_bFadeIn == true)
		{
			float fAlpha = (fTime - m_Caption.m_fFadeStart) / m_Caption.m_fFadeLength;
			if(fAlpha >= 1.0f)
			{
				m_Caption.m_fAlpha = 1.0f;
				m_Caption.m_bFadeIn = false;
			}
			else
				m_Caption.m_fAlpha = fAlpha;
		}
		else if(m_Caption.m_bFadeOut == true)
		{
			float fAlpha = 1.0f - (fTime - m_Caption.m_fFadeStart) / m_Caption.m_fFadeLength;
			if(fAlpha > 0.0f)
				m_Caption.m_fAlpha = fAlpha;
			else
				m_Caption.m_bShown = false;
		}
		else if(m_Caption.m_fEnd <= fTime)
		{
			if(fOptimize != 0.0f)
				m_Caption.StartFadeOut(m_Caption.m_fFadeLength);
			else
				m_Caption.m_bShown = false;
		}

		if(m_Caption.m_bShown == true && IsSceneOn() == true)
			DrawCentered(hDest, &m_Caption, 452 - m_pCaptionFont->GetTextHeight(m_Caption.m_nLines) / 2, 480, m_pCaptionFont);
	}
}


void ScreenText::Draw(HSURFACE hDest)
{
	int nMove = 60;

	// The text goes down when the parts of the screen at the bottom are not there.
	HudMgr *pHud = g_pClientShell->m_pHudMgr;
	if(pHud)
	{
		if(pHud->IsItemVisible(HUD_HEALTH) || pHud->IsItemVisible(HUD_CHAOS) || pHud->IsItemVisible(HUD_3))
			nMove = 0;
	}
	if(g_pClientShell->m_pScreenMgr && g_pClientShell->m_pScreenMgr->IsOpen(2))
		nMove = 36;

	DRect rcOld;
	memset(&rcOld, 0, sizeof(rcOld));
	if(nMove)
	{
		rcOld = m_rcArea;
		m_rcArea.top += nMove;
		m_rcArea.bottom += nMove;
	}

	Update();

	int nLines = 0;
	for(ScreenLine *pLine = m_Lines.m_pFirst; pLine; pLine = pLine->m_pNext)
	{
		pLine->m_bShown = false;
		nLines += pLine->m_nLines;
	}

	if(nLines < m_nMaxLines)
		DrawDown(hDest);
	else
		DrawUp(hDest);
	DrawCenter(hDest);
	DrawCaption(hDest);

	if(nMove)
		m_rcArea = rcOld;
}


void ScreenText::DrawDown(HSURFACE hDest)
{
	DDWORD nUsed = 0;
	int y = m_rcArea.top;
	ScreenLine *pLine = m_Lines.m_pFirst;

	while(nUsed < m_nHeight && pLine)
	{
		DrawLine(hDest, pLine, y, m_nWidth);
		int nLines = pLine->m_nLines;
		nUsed += m_pFonts[0]->GetHeight() * nLines;
		y += m_pFonts[0]->GetHeight() * nLines;
		pLine = pLine->m_pNext;
	}
}


void ScreenText::DrawUp(HSURFACE hDest)
{
	int nLines = m_nHeight / m_pFonts[0]->GetHeight();
	int y = m_pFonts[0]->GetHeight() * nLines + m_rcArea.top;
	ScreenLine *pLine = m_Lines.m_pLast;

	while(nLines > 0 && pLine)
	{
		DrawLineUp(hDest, pLine, y, m_nWidth, nLines);
		int nCount = pLine->m_nLines;
		y -= m_pFonts[0]->GetHeight() * nCount;
		nLines -= nCount;
		pLine = pLine->m_pPrev;
	}
}


// The second line and the next ones start one character to the right.
void ScreenText::DrawLine(HSURFACE hDest, ScreenLine *pLine, int y, DDWORD nWidth)
{
	char *pStart = pLine->m_Text;
	char *pEnd = 0;
	int nIndent = 0;
	int nFont = pLine->m_nFont;

	pLine->m_bShown = true;
	if(pLine->m_bFadeOut == true)
		m_pFonts[nFont]->SetAlpha(pLine->m_fAlpha);
	else
		m_pFonts[nFont]->SetAlpha(1.0f);

	for(int i=0; i < pLine->m_nLines; i++)
	{
		FindBreak(m_pFonts[nFont], pStart, true, &pStart, &pEnd, nWidth);
		if(i == 0)
			nIndent = m_pFonts[nFont]->GetWidth(*pStart);

		if(!pEnd)
		{
			if(i)
				m_pFonts[nFont]->DrawScaled(hDest, m_rcArea.left + nIndent, y, pStart);
			else
				m_pFonts[nFont]->DrawScaled(hDest, m_rcArea.left, y, pStart);
		}
		else
		{
			char text[MAX_SCREEN_TEXT];
			strncpy(text, pStart, pEnd - pStart);
			text[pEnd - pStart] = 0;
			if(i)
				m_pFonts[nFont]->DrawScaled(hDest, m_rcArea.left + nIndent, y, text);
			else
				m_pFonts[nFont]->DrawScaled(hDest, m_rcArea.left, y, text);
		}

		pStart = pEnd;
		pEnd = 0;
		y += m_pFonts[0]->GetHeight();
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScreenText::DrawLineUp   [0x200d6150]
//	PURPOSE:	Draws the last lines of a text, from y up.
//
//	NOTE:		RETAIL BUG: for a text of more than 24 lines, the second
//				loop reads after the end of the tables.
// ----------------------------------------------------------------------- //

void ScreenText::DrawLineUp(HSURFACE hDest, ScreenLine *pLine, int y, DDWORD nWidth, int nMaxLines)
{
	char *starts[MAX_SCREEN_LINES];
	char *ends[MAX_SCREEN_LINES];
	int nIndent = 0;
	int nFont = pLine->m_nFont;
	int i;

	pLine->m_bShown = true;
	if(pLine->m_bFadeOut == true)
		m_pFonts[nFont]->SetAlpha(pLine->m_fAlpha);
	else
		m_pFonts[nFont]->SetAlpha(1.0f);

	for(i=0; i < pLine->m_nLines && i < MAX_SCREEN_LINES; i++)
	{
		if(i == 0)
		{
			FindBreak(m_pFonts[nFont], pLine->m_Text, true, &starts[i], &ends[i], nWidth);
			nIndent = m_pFonts[nFont]->GetWidth(pLine->m_Text[0]);
		}
		else
			FindBreak(m_pFonts[nFont], ends[i - 1], true, &starts[i], &ends[i], nWidth);
	}

#ifdef KISSSRC_MODERN
	for(i = (pLine->m_nLines < MAX_SCREEN_LINES ? pLine->m_nLines : MAX_SCREEN_LINES) - 1; i >= 0 && nMaxLines > 0; i--, nMaxLines--)
#else
	for(i = pLine->m_nLines - 1; i >= 0 && nMaxLines > 0; i--, nMaxLines--)
#endif
	{
		y -= m_pFonts[0]->GetHeight();
		if(!ends[i])
		{
			if(i)
				m_pFonts[nFont]->DrawScaled(hDest, m_rcArea.left + nIndent, y, starts[i]);
			else
				m_pFonts[nFont]->DrawScaled(hDest, m_rcArea.left, y, starts[0]);
		}
		else
		{
			char text[MAX_SCREEN_TEXT];
			strncpy(text, starts[i], ends[i] - starts[i]);
			text[ends[i] - starts[i]] = 0;
			if(i)
				m_pFonts[nFont]->DrawScaled(hDest, m_rcArea.left + nIndent, y, text);
			else
				m_pFonts[nFont]->DrawScaled(hDest, m_rcArea.left, y, text);
		}
	}
}


// pFont is NULL for the font of the text.
void ScreenText::DrawCentered(HSURFACE hDest, ScreenLine *pLine, int y, DDWORD nWidth, BitmapFont *pFont)
{
	char *pStart = pLine->m_Text;
	char *pEnd = 0;

	pLine->m_bShown = true;
	if(!pFont)
		pFont = m_pFonts[pLine->m_nFont];

	if(pLine->m_bFadeOut == true || pLine->m_bFadeIn == true)
		pFont->SetAlpha(pLine->m_fAlpha);
	else
		pFont->SetAlpha(1.0f);

	for(int i=0; i < pLine->m_nLines; i++)
	{
		FindBreak(pFont, pStart, true, &pStart, &pEnd, nWidth);
		if(!pEnd)
		{
			DDWORD nTextWidth, nTextHeight;
			pFont->GetTextSize(pStart, (int*)&nTextWidth, (int*)&nTextHeight);
			pFont->DrawScaled(hDest, 320 - nTextWidth / 2, y, pStart);
		}
		else
		{
			char text[MAX_SCREEN_TEXT];
			DDWORD nTextWidth, nTextHeight;
			strncpy(text, pStart, pEnd - pStart);
			text[pEnd - pStart] = 0;
			pFont->GetTextSize(text, (int*)&nTextWidth, (int*)&nTextHeight);
			pFont->DrawScaled(hDest, 320 - nTextWidth / 2, y, text);
		}
		pStart = pEnd;
		y += pFont->GetHeight();
	}
}


char* ScreenText::FindKeyName(char *pCommand)
{
	for(int i=0; i < NUM_INPUT_COMMANDS; i++)
	{
		if(stricmp(pCommand, g_InputCommands[i]) == 0)
			return g_pClientDE->GetCommandObjectName(i);
	}
	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScreenText::ReplaceKey   [0x200d6520]
//	PURPOSE:	Copies a text, with the name of a key in place of the
//				command at pMark: ##command.
//
//	NOTE:		RETAIL BUG: if the mark is at the start of the text, nothing
//				clears pOut before the strcat.
// ----------------------------------------------------------------------- //

void ScreenText::ReplaceKey(char *pText, char *pMark, char *pOut)
{
	char name[0x20];
	int nLen = pMark - pText;

	if(nLen > 0)
	{
		strncpy(pOut, pText, nLen);
		pOut[nLen] = 0;
	}

	int i = 0;
	char *p = pMark + 2;
	while(!IsSeparator(*p))
	{
		name[i] = *p;
		i++;
		p++;
	}
	name[i] = 0;

	char *pKey = FindKeyName(name);
	if(!pKey)
		pKey = GetTableString(626);
	strcat(pOut, pKey);
	strcat(pOut, p);
}


void ScreenText::ReplaceKeys(char *pText, char *pOut)
{
	char texts[2][MAX_SCREEN_TEXT];
	char *pResult = 0;
	int nText = 0;
	bool bMark = false;
	char *pSource = pText;

	for(char *p = pSource; *p; p++)
	{
		if(*p == '#')
		{
			if(bMark == true)
			{
				pResult = texts[nText];
				ReplaceKey(pSource, p - 1, pResult);
				int nDone = p - pSource - 1;
				pSource = pResult;
				p = pSource + nDone;
				nText++;
				if(nText >= 2)
					nText = 0;
				bMark = false;
			}
			else
				bMark = true;
		}
		else
			bMark = false;
	}

	if(pResult)
		strcpy(pOut, pResult);
	else
		strcpy(pOut, pSource);
}
