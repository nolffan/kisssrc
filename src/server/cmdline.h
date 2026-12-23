//------------------------------------------------------------------
//
//	FILE	  : cmdline.h
//
//	PURPOSE	  : CCmdLine, a console line that is divided into arguments.
//              The names are ours: retail has no symbols.
//
//------------------------------------------------------------------

#ifndef __CMDLINE_H__
#define __CMDLINE_H__

#include <string.h>

#define MAX_CMDLINE_ARGS	32
#define MAX_CMDLINE_LEN		1024


class CCmdLine
{
public:

	CCmdLine()
	{
		m_nArgs = 0;
		memset(m_Args, 0, sizeof(m_Args));
	}

	~CCmdLine() { Term(); }		// 0x401b40

	void	Term()
	{
		for (int i = 0; i < MAX_CMDLINE_ARGS; i++)
		{
			if (m_Args[i])
			{
				delete m_Args[i];
				m_Args[i] = NULL;
			}
		}

		m_nArgs = 0;
	}

	// Divides the line. Returns the number of arguments.
	int		Parse(char *pLine);

	int		GetNumArgs()	{ return m_nArgs; }

	char*	GetArg(int nArg)
	{
		if (nArg < m_nArgs && m_nArgs > 0)
			return m_Args[nArg];

		return NULL;
	}

protected:

	BOOL	AddArg(char *pStart, int nLen);

public:

	int		m_nArgs;						// 0x00
	char	*m_Args[MAX_CMDLINE_ARGS];		// 0x04
	char	m_sLine[MAX_CMDLINE_LEN];		// 0x84
};

#endif  // __CMDLINE_H__
