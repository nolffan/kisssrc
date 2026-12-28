// ----------------------------------------------------------------------- //
//
// MODULE  : CMDLINEARGS.CPP
//
// PURPOSE : Splits a command line into arguments (CmdLineArgs.h)
//
// NOTES   : Retail range 0x00407290..0x004073dd.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "CmdLineArgs.h"

char *g_pDelimiters = " \n\r";		// 0x0042578c

#define NUM_DELIMITERS	3

static inline BOOL IsDelimiter(char c)
{
	for (int i = 0; i < NUM_DELIMITERS; i++)
	{
		if (c == g_pDelimiters[i])
			return TRUE;
	}
	if (!c)
		return TRUE;
	return FALSE;
}

BOOL CCmdLineArgs::AddArg(char *pStart, int nLen)
{
#ifdef KISSSRC_MODERN
	// Retail does not test for a full table (docs/RETAIL_BUGS.md)
	if (m_nArgs >= sizeof(m_pArgs) / sizeof(m_pArgs[0]))
		return FALSE;
#endif
	char *pArg = new char[nLen + 1];
	if (!pArg)
		return FALSE;

	strncpy(pArg, pStart, nLen);
	pArg[nLen] = 0;
	m_pArgs[m_nArgs] = pArg;
	m_nArgs++;
	return TRUE;
}

int CCmdLineArgs::Parse(char *szCmdLine)
{
	Term();
	Init();

	if (!szCmdLine || !*szCmdLine)
		return 0;

	char *p = szCmdLine;
	char *pStart = NULL;
	BOOL bQuote = FALSE;
	BOOL bBetween = TRUE;

	do
	{
		if (*p == '\"')
		{
			bQuote = !bQuote;
			if (pStart)
			{
				AddArg(pStart, p - pStart);
#ifdef KISSSRC_MODERN
				// Retail keeps the start, and adds the argument again
				pStart = NULL;
#endif
				bBetween = TRUE;
			}
		}
		else if (IsDelimiter(*p) && pStart && !bQuote)
		{
			AddArg(pStart, p - pStart);
#ifdef KISSSRC_MODERN
			pStart = NULL;
#endif
			bBetween = TRUE;
		}
		else if (bBetween == TRUE && !IsDelimiter(*p))
		{
			pStart = p;
			bBetween = FALSE;
		}
		p++;
	} while (*p);

	if (!*p && pStart)
		AddArg(pStart, p - pStart);
	return m_nArgs;
}
