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

	~CConHistory()	{ Term(); }

	void		Init()
	{
		m_pHead = NULL;
		m_nLines = 0;
		m_nMaxLines = MAX_HISTORY_LINES;
	}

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

	CConLine* Add(char *sText);

	CConLine* GetLine(int nLine);

	CConLine*	GetCurLine()	{ return GetLine(m_nCurLine); }

	// The same search, not through GetLine: retail has it inline.
	CConLine*	ScanCurLine()
	{
		int i = 0;

		for (CConLine *pLine = m_pHead; pLine; pLine = pLine->m_pNext, i++)
		{
			if (i == m_nCurLine)
				return pLine;
		}

		return NULL;
	}

	BOOL		Older()
	{
		if (m_nCurLine < m_nLines - 1)
		{
			m_nCurLine++;

			if (GetLine(m_nCurLine))
				return TRUE;
		}

		return FALSE;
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
		m_History.Init();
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
		m_nCursor = strlen(sText);
		m_nLen = m_nCursor;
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

	BOOL InsertChar(char c);

	BOOL OverwriteChar(char c);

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
