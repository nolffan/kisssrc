//------------------------------------------------------------------
//
//	FILE	  : coninput.cpp
//
//	PURPOSE	  : CConInput, the line that the user types at the console,
//              and its history.
//
//	CREATED	  : dedicated.exe 0x402320..0x402a0a
//
//------------------------------------------------------------------

// Includes....
#include <windows.h>
#include <stdio.h>
#include <conio.h>
#include "coninput.h"


#define KEY_BACKSPACE	8
#define KEY_ENTER		13
#define KEY_ESCAPE		27
#define KEY_EXTENDED	0xe0

// The second code of an extended key
#define KEY_UP			72
#define KEY_LEFT		75
#define KEY_RIGHT		77
#define KEY_DOWN		80


CConInput g_ConInput;		// 0x412f70


BOOL CConInput::Update()
{
	if (!_kbhit())
	{
		if (m_bRedraw == TRUE)
		{
			printf("%c%s%s", 13, m_sPrompt, m_sText);
			m_bRedraw = FALSE;
		}

		return FALSE;
	}

	int nOldLen = m_nLen;
	int nKey = _getch();
	int i;

	if (nKey != KEY_EXTENDED && nKey != 0)
	{
		switch (nKey)
		{
			case KEY_BACKSPACE:
			{
				if (m_nLen > 0 && m_nCursor > 0)
				{
					m_nCursor--;

					for (i = m_nCursor; i < m_nLen; i++)
						m_sText[i] = m_sText[i + 1];

					m_nLen--;
				}
				break;
			}

			case KEY_ENTER:
			{
				m_History.Add(m_sText);
				_snprintf(m_sLine, MAX_CONLINE_LEN - 1, "%s", m_sText);
				Clear();
				printf("%c%c", 13, 10);
				m_bRedraw = TRUE;
				return TRUE;
			}

			case KEY_ESCAPE:
			{
				Clear();
				break;
			}

			default:
			{
				if (m_bInsert == TRUE && m_nCursor < m_nLen)
					InsertChar(nKey);
				else
					OverwriteChar(nKey);
				break;
			}
		}
	}
	else
	{
		switch (_getch())
		{
			case KEY_LEFT:
			{
				if (m_nCursor > 0)
					m_nCursor--;
				break;
			}

			case KEY_RIGHT:
			{
				if (m_nCursor < m_nLen)
					m_nCursor++;
				break;
			}

			case KEY_UP:
			{
				if (m_History.Older())
					SetText(m_History.GetCurLine()->m_sText);
				break;
			}

			case KEY_DOWN:
			{
				if (m_History.m_nCurLine > 0)
				{
					m_History.m_nCurLine--;

					if (m_History.ScanCurLine())
						SetText(m_History.ScanCurLine()->m_sText);
				}
				break;
			}
		}
	}

	// Draw the line again, and erase what is left of the old one.
	printf("%c", 13);
	printf("%s%s", m_sPrompt, m_sText);

	for (i = 0; i < nOldLen - m_nLen; i++)
		printf(" ");

	for (i = 0; i < nOldLen - m_nLen; i++)
		printf("%c", 8);

	int nLen = m_nLen;

	if (m_nCursor < nLen)
	{
		for (i = 0; i < m_nLen - m_nCursor; i++)
			printf("%c", 8);
	}

	return FALSE;
}


CConLine* CConHistory::Add(char *sText)
{
	m_nCurLine = -1;

	if (m_pHead && stricmp(sText, m_pHead->m_sText) == 0)
		return m_pHead;

	if (!sText || strlen(sText) == 0)
		return m_pHead;

	CConLine *pLine;

	m_nLines++;

	if (m_nLines >= m_nMaxLines)
	{
		// Use the oldest line again.
		CConLine *pPrev = NULL;
		pLine = m_pHead;

		while (pLine)
		{
			if (!pLine->m_pNext)
			{
				pPrev->m_pNext = NULL;
				m_nLines--;
				pLine->Clear();
				break;
			}

			pPrev = pLine;
			pLine = pLine->m_pNext;
		}
	}
	else
	{
		pLine = new CConLine;
	}

	if (!pLine)
		return NULL;

	pLine->m_pNext = m_pHead;
	m_pHead = pLine;
	pLine->SetText(sText);

	return pLine;
}


CConLine* CConHistory::GetLine(int nLine)
{
	int i = 0;

	for (CConLine *pLine = m_pHead; pLine; pLine = pLine->m_pNext, i++)
	{
		if (i == nLine)
			return pLine;
	}

	return NULL;
}


BOOL CConInput::InsertChar(char c)
{
	if (m_nLen + 1 >= MAX_CONLINE_LEN)
		return FALSE;

	for (int i = m_nLen; i >= m_nCursor; i--)
		m_sText[i + 1] = m_sText[i];

	m_sText[m_nCursor] = c;
	m_nCursor++;
	m_nLen++;

	return TRUE;
}


BOOL CConInput::OverwriteChar(char c)
{
	if (m_nLen + 1 >= m_nMaxLen)
		return FALSE;

	if (m_nLen == m_nCursor)
	{
		if (m_nLen + 1 < MAX_CONLINE_LEN)
		{
			m_sText[m_nLen] = c;
			m_nLen++;
			m_sText[m_nLen] = 0;
			m_nCursor++;

			return TRUE;
		}

		return FALSE;
	}

	m_sText[m_nCursor] = c;

	return TRUE;
}
