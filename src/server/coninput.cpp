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
				if (m_History.m_nCurLine < m_History.m_nLines - 1)
				{
					m_History.m_nCurLine++;

					if (m_History.GetLine(m_History.m_nCurLine))
						SetText(m_History.GetLine(m_History.m_nCurLine)->m_sText);
				}
				break;
			}

			case KEY_DOWN:
			{
				if (m_History.m_nCurLine > 0)
				{
					m_History.m_nCurLine--;

					if (m_History.GetLine(m_History.m_nCurLine))
						SetText(m_History.GetLine(m_History.m_nCurLine)->m_sText);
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

	if (m_nCursor < m_nLen)
	{
		for (i = 0; i < m_nLen - m_nCursor; i++)
			printf("%c", 8);
	}

	return FALSE;
}
