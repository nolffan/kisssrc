//------------------------------------------------------------------
//
//	FILE	  : coninput.h
//
//	PURPOSE	  : CConInput, the line that the user types at the
//              console, and its history. The names are
//              ours: retail has no symbols.
//
//------------------------------------------------------------------

#ifndef __CONINPUT_H__
#define __CONINPUT_H__

#define MAX_CONLINE_LEN		79
#define MAX_HISTORY_LINES	32


class CConLine
{
public:

	CConLine()	{ memset(m_sText, 0, sizeof(m_sText)); m_pNext = NULL; }

	virtual void Clear()
	{
		memset(m_sText, 0, sizeof(m_sText));
		m_pNext = NULL;
	}

	virtual void SetText(char *sText)
	{
		if (!sText)
		{
			memset(m_sText, 0, sizeof(m_sText));
			return;
		}

		strncpy(m_sText, sText, MAX_CONLINE_LEN);
		m_sText[MAX_CONLINE_LEN - 1] = 0;
	}

	char		m_sText[MAX_CONLINE_LEN];	// 0x04
	CConLine	*m_pNext;					// 0x54
};


class CConHistory
{
public:

	CConHistory()	{ m_pHead = NULL; m_nLines = 0; m_nMaxLines = MAX_HISTORY_LINES; }
	~CConHistory()	{ Term(); }

	void		Term()
	{
		CConLine *pLine = m_pHead;

		while (pLine)
		{
			CConLine *pNext = pLine->m_pNext;
			m_nLines--;
			delete pLine;
			pLine = pNext;
		}

		m_nLines = 0;
	}

	CConLine* Add(char *sText)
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

	CConLine* GetLine(int nLine)
	{
		CConLine *pLine = m_pHead;
		int i = 0;

		while (pLine)
		{
			if (i == nLine)
				return pLine;

			pLine = pLine->m_pNext;
			i++;
		}

		return NULL;
	}

	CConLine	*m_pHead;		// 0x00
	int			m_nCurLine;		// 0x04
	int			m_nLines;		// 0x08
	int			m_nMaxLines;	// 0x0c
};


class CConInput : public CConLine
{
public:

	CConInput()
	{
		Clear();
		m_bInsert = TRUE;
		m_bRedraw = TRUE;
	}

	virtual void Clear()
	{
		CConLine::Clear();
		m_nCursor = 0;
		m_nLen = 0;
		SetPrompt(">");
	}

	virtual void SetText(char *sText)
	{
		if (!sText)
		{
			memset(m_sText, 0, sizeof(m_sText));
			m_nCursor = 0;
			m_nLen = 0;
			return;
		}

		CConLine::SetText(sText);
		m_nLen = strlen(sText);
		m_nCursor = m_nLen;
	}

	// Reads a key. Returns TRUE when the user completed a line.
	BOOL		Update();

	char*		GetLine()	{ return m_sLine; }
	void		Redraw()	{ m_bRedraw = TRUE; }

	void		SetPrompt(char *sPrompt)
	{
		if (!sPrompt)
		{
			m_nMaxLen = MAX_CONLINE_LEN;
			m_sPrompt[0] = 0;
		}

		_snprintf(m_sPrompt, MAX_CONLINE_LEN - 2, "%s", sPrompt);
		m_nMaxLen = MAX_CONLINE_LEN - strlen(m_sPrompt);
	}

protected:

	BOOL InsertChar(char c)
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

	BOOL OverwriteChar(char c)
	{
		if (m_nLen + 1 >= m_nMaxLen)
			return FALSE;

		if (m_nLen == m_nCursor)
		{
			if (m_nLen + 1 >= MAX_CONLINE_LEN)
				return FALSE;

			m_sText[m_nLen] = c;
			m_nLen++;
			m_sText[m_nLen] = 0;
			m_nCursor++;
		}
		else
		{
			m_sText[m_nCursor] = c;
		}

		return TRUE;
	}

	int			m_nCursor;						// 0x058
	int			m_nLen;							// 0x05c
	BOOL		m_bInsert;						// 0x060
	char		m_sPrompt[MAX_CONLINE_LEN];		// 0x064
	int			m_nMaxLen;						// 0x0b4
	char		m_sLine[MAX_CONLINE_LEN];		// 0x0b8
	CConHistory	m_History;						// 0x108
	BOOL		m_bRedraw;						// 0x118
};

extern CConInput g_ConInput;

#endif  // __CONINPUT_H__
