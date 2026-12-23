// ----------------------------------------------------------------------- //
//
// MODULE  : CMDLINEARGS.H
//
// PURPOSE : The arguments of the launcher's own command line
//
// ----------------------------------------------------------------------- //

#ifndef __CMDLINEARGS_H__
#define __CMDLINEARGS_H__

#define MAX_CMDLINE_ARGS	32

class CCmdLineArgs
{
public:
	CCmdLineArgs()	{ Init(); }
	~CCmdLineArgs()	{ Term(); }

	void Init()
	{
		m_nArgs = 0;
		for (int i = 0; i < MAX_CMDLINE_ARGS; i++)
			m_pArgs[i] = NULL;
	}

	void Term()
	{
		for (int i = 0; i < MAX_CMDLINE_ARGS; i++)
		{
			if (m_pArgs[i])
			{
				delete m_pArgs[i];
				m_pArgs[i] = NULL;
			}
		}
		m_nArgs = 0;
	}

	int		Parse(char *szCmdLine);
	int		GetCount()		{ return m_nArgs; }
	char*	GetArg(int i)	{ return (i < m_nArgs && m_nArgs > 0) ? m_pArgs[i] : NULL; }

protected:
	BOOL	AddArg(char *pStart, int nLen);

	int		m_nArgs;						// +0x00
	char*	m_pArgs[MAX_CMDLINE_ARGS];		// +0x04
};

#endif  // __CMDLINEARGS_H__
