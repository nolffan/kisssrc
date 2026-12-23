// ----------------------------------------------------------------------- //
//
// MODULE  : DISPLAYMGR.H
//
// PURPOSE : The renderers (*.REN), their displays and their modes
//
// ----------------------------------------------------------------------- //

#ifndef __DISPLAYMGR_H__
#define __DISPLAYMGR_H__

#include <basedefs_de.h>		// RMode, which a renderer gives

typedef RMode*	(*GetSupportedModesFn)();
typedef void	(*FreeModeListFn)(RMode *pModes);

// A resolution. 0x10 bytes.
class CDisplayMode
{
public:
	CDisplayMode()	{ m_nWidth = 0; m_nHeight = 0; }
	~CDisplayMode()	{ Term(); }

	BOOL	Init(int nWidth, int nHeight, int nDepth);
	void	Term()	{ m_nWidth = 0; m_nHeight = 0; }

	CString	GetListText();
	CString	GetName();
	int		GetWidth()	{ return m_nWidth; }
	int		GetHeight()	{ return m_nHeight; }
	int		GetDepth()	{ return m_nDepth; }

public:
	int		m_nWidth;		// +0x00
	int		m_nHeight;		// +0x04
	int		m_nDepth;		// +0x08
	CString	m_sName;		// +0x0c
};

// A display of a renderer. 0x30 bytes.
class CDisplay
{
public:
	CDisplay()		{ m_sName.Empty(); m_bHardware = FALSE; m_pCurMode = NULL; }
	~CDisplay()		{ Term(); }

	BOOL	Init(char *szName, char *szDescription, BOOL bHardware);
	void	Term();

	CString	GetListText();
	CString	GetName();
	CString	GetDescription();

	CDisplayMode*	GetSelected(HWND hList);
	CDisplayMode*	AddMode(int nWidth, int nHeight, int nDepth);
	CDisplayMode*	FindMode(int nWidth, int nHeight, int nDepth);
	BOOL			SetCurMode(int nWidth, int nHeight, int nDepth);
	BOOL			SelectCurMode(HWND hList);
	BOOL			FillList(HWND hList);

public:
	CString			m_sName;		// +0x00: RMode::m_InternalName
	CString			m_sDescription;	// +0x04
	BOOL			m_bHardware;	// +0x08
	CPtrList		m_Modes;		// +0x0c: of CDisplayMode
	CDisplayMode*	m_pCurMode;		// +0x28
	POSITION		m_Pos;			// +0x2c
};

// A renderer DLL. 0x2c bytes.
class CRenderer
{
public:
	CRenderer()		{ m_sName.Empty(); m_sDescription.Empty(); m_pCurDisplay = NULL; }
	~CRenderer()	{ Term(); }

	BOOL	Init(char *szFile);
	void	Term();

	CString	GetListText();
	CString	GetName();
	CString	GetDescription();

	CDisplay*	GetSelected(HWND hList);
	CDisplay*	AddDisplay(char *szName, char *szDescription, BOOL bHardware);
	CDisplay*	AddDisplay(RMode *pMode);
	CDisplay*	FindDisplay(char *szName);
	CDisplay*	FindDisplay(RMode *pMode);
	BOOL		SetCurDisplay(char *szName);
	BOOL		SelectCurDisplay(HWND hList);
	BOOL		FillList(HWND hList);

	CDisplay* GetFirst()
	{
		m_Pos = m_Displays.GetHeadPosition();
		if (!m_Pos)
			return NULL;
		return (CDisplay*)m_Displays.GetNext(m_Pos);
	}
	CDisplay* GetNext()
	{
		if (!m_Pos)
			return NULL;
		return (CDisplay*)m_Displays.GetNext(m_Pos);
	}

public:
	CString		m_sName;		// +0x00: the file name
	CString		m_sDescription;	// +0x04
	CPtrList	m_Displays;		// +0x08: of CDisplay
	CDisplay*	m_pCurDisplay;	// +0x24
	POSITION	m_Pos;			// +0x28
};

// All renderers. 0x28 bytes.
class CDisplayMgr
{
public:
	CDisplayMgr()	{ m_pCurRenderer = NULL; }
	~CDisplayMgr()	{ Term(); }

	BOOL	Init(char *szDir, char *szConfig);
	void	Term();
	int		GetNumRenderers()	{ return m_Renderers.GetCount(); }

	BOOL	UpdateLists(HWND hRenderers, HWND hDisplays, HWND hModes);
	BOOL	FillLists(HWND hRenderers, HWND hDisplays, HWND hModes);
	CString	GetCmdLine();

	CRenderer* GetFirst()
	{
		m_Pos = m_Renderers.GetHeadPosition();
		if (!m_Pos)
			return NULL;
		return (CRenderer*)m_Renderers.GetNext(m_Pos);
	}
	CRenderer* GetNext()
	{
		if (!m_Pos)
			return NULL;
		return (CRenderer*)m_Renderers.GetNext(m_Pos);
	}

protected:
	CRenderer*	GetSelected(HWND hList);
	CRenderer*	AddRenderer(char *szFile);
	CRenderer*	FindRenderer(char *szName);
	BOOL		FillList(HWND hList);
	BOOL		SelectCurRenderer(HWND hList);
	int			FindRenderers(char *szDir);
	BOOL		LoadConfig(char *szConfig);
	void		SetDefaults();

public:
	CString		m_sDir;			// +0x00
	CPtrList	m_Renderers;	// +0x04: of CRenderer
	CRenderer*	m_pCurRenderer;	// +0x20
	POSITION	m_Pos;			// +0x24
};

#endif  // __DISPLAYMGR_H__
