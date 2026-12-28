// ----------------------------------------------------------------------- //
//
// MODULE  : PSYCHO.H
//
// PURPOSE : The application
//
// ----------------------------------------------------------------------- //

#ifndef __PSYCHO_H__
#define __PSYCHO_H__

#include "Resource.h"
#include "CmdLineArgs.h"

class CDisplayMgr;

// What all of the launcher uses. 0x98 bytes.
class CGlobals
{
public:
	CGlobals()
	{
		m_hInstance = NULL;
		m_pDisplayMgr = NULL;
		m_bUseDisplay = FALSE;
		m_bCheckCD = TRUE;
		m_bConnect = FALSE;
	}
	~CGlobals();

	HINSTANCE		m_hInstance;	// +0x00
	CDisplayMgr*	m_pDisplayMgr;	// +0x04
	BOOL			m_bUseDisplay;	// +0x08: OK was chosen in the display dialog
	BOOL			m_bCheckCD;		// +0x0c: FALSE with -nocd
	BOOL			m_bConnect;		// +0x10: TRUE with +connect
	CCmdLineArgs	m_Args;			// +0x14
};

extern CGlobals g_Globals;			// 0x00426dc8

BOOL	PlayResSound(char *szName, BOOL bStopFirst);
void	StopResSound();

class CPsychoApp : public CWinApp
{
public:
	CPsychoApp();

	virtual BOOL InitInstance();

protected:
	void	ParseCmdLine(char *szCmdLine);
	BOOL	IsInstalled();
	void	RunSetup(char *szDrive);

	DECLARE_MESSAGE_MAP()
};

#ifdef KISSSRC_MODERN
extern CPsychoApp theApp;

#endif
#endif  // __PSYCHO_H__
