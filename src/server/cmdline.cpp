//------------------------------------------------------------------
//
//	FILE	  : cmdline.cpp
//
//	PURPOSE	  : CCmdLine: divides a console line into arguments.
//
//	CREATED	  : dedicated.exe 0x404130..0x40429f
//
//------------------------------------------------------------------

// Includes....
#include <windows.h>
#include <stdio.h>
#include "cmdline.h"


#define NUM_WHITESPACE	3

static char *s_pWhitespace = " \n\r";


static inline BOOL IsWhitespace(char c)
{
	for (int i = 0; i < NUM_WHITESPACE; i++)
	{
		if (c == s_pWhitespace[i])
			return TRUE;
	}

	if (c == 0)
		return TRUE;

	return FALSE;
}


BOOL CCmdLine::AddArg(char *pStart, int nLen)
{
#ifdef KISSSRC_MODERN
	if (m_nArgs >= sizeof(m_Args) / sizeof(m_Args[0]))
		return FALSE;

#endif
	char *pArg = new char[nLen + 1];
	if (!pArg)
		return FALSE;

	strncpy(pArg, pStart, nLen);
	pArg[nLen] = 0;

	m_Args[m_nArgs] = pArg;
	m_nArgs++;

	return TRUE;
}


int CCmdLine::Parse(char *pLine)
{
	Term();
	memset(m_Args, 0, sizeof(m_Args));

	if (!pLine || !*pLine)
		return 0;

	_snprintf(m_sLine, sizeof(m_sLine) - 1, "%s", pLine);

	char *pStart = NULL;
	BOOL bInQuotes = FALSE;
	BOOL bInSpace = TRUE;

	do
	{
		if (*pLine == '"')
		{
			bInQuotes = !bInQuotes;

#ifdef KISSSRC_MODERN
			if (pStart && !bInSpace)
			{
				AddArg(pStart, pLine - pStart);
				pStart = NULL;
				bInSpace = TRUE;
			}
#else
			if (pStart && !bInSpace)
			{
				AddArg(pStart, pLine - pStart);
				bInSpace = TRUE;
			}
#endif
		}
#ifdef KISSSRC_MODERN
		else if (IsWhitespace(*pLine) && pStart && !bInQuotes)
		{
			AddArg(pStart, pLine - pStart);
			pStart = NULL;
#else
		else if (IsWhitespace(*pLine) && pStart && !bInQuotes)
		{
			AddArg(pStart, pLine - pStart);
#endif
			bInSpace = TRUE;
		}
		else if (bInSpace == TRUE && !IsWhitespace(*pLine))
		{
			pStart = pLine;
			bInSpace = FALSE;
		}

		pLine++;
	}
	while (*pLine);

	if (!*pLine && pStart)
		AddArg(pStart, pLine - pStart);

	return m_nArgs;
}
