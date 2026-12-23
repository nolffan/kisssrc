//------------------------------------------------------------------
//
//	FILE	  : concmd.h
//
//	PURPOSE	  : CConCmdMgr, the commands of the server's console. The names are
//              ours: retail has no symbols.
//
//------------------------------------------------------------------

#ifndef __CONCMD_H__
#define __CONCMD_H__

#include "cmdline.h"

#define MAX_CONCMD_NAME		32
#define MAX_CONCMD_VALUE	256

typedef void (*ConCmdFn)(CCmdLine *pCmdLine, int nParam1, int nParam2);


class CConCmd
{
public:

	CConCmd()
	{
		m_pFn = NULL;
		m_pNext = NULL;
		memset(m_sValue, 0, sizeof(m_sValue));
		m_fValue = 0.0f;
	}

	// Calls the function, or, without one, sets the value to argument 1.
	void		Exec(CCmdLine *pCmdLine);

	void		SetValue(char *sValue)
	{
		_snprintf(m_sValue, sizeof(m_sValue) - 1, "%s", sValue);
		m_fValue = (float)atof(sValue);
	}

	void		SetName(char *sName)
	{
		_snprintf(m_sName, sizeof(m_sName) - 1, "%s", sName);
	}

	ConCmdFn	m_pFn;						// 0x000
	CConCmd		*m_pNext;					// 0x004
	char		m_sName[MAX_CONCMD_NAME];	// 0x008
	char		m_sValue[MAX_CONCMD_VALUE];	// 0x028
	float		m_fValue;					// 0x128
};


class CConCmdMgr
{
public:

	CConCmdMgr()	{ m_pHead = NULL; }
	~CConCmdMgr();

	BOOL		AddCommand(char *sName, ConCmdFn pFn);
	CConCmd*	Find(char *sName);

protected:

	CConCmd*	FindOrCreate(char *sName);
	void		AddHead(CConCmd *pCmd);

	CConCmd		*m_pHead;					// 0x000
};

extern CConCmdMgr g_ConCmdMgr;

#endif  // __CONCMD_H__
