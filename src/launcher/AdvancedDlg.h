// ----------------------------------------------------------------------- //
//
// MODULE  : ADVANCEDDLG.H
//
// PURPOSE : The Advanced Options dialog
//
// ----------------------------------------------------------------------- //

#ifndef __ADVANCEDDLG_H__
#define __ADVANCEDDLG_H__

#include "Resource.h"
#include "Settings.h"

class CAdvancedDlg : public CDialog
{
public:
	CAdvancedDlg(CWnd* pParent = NULL);

	void	GetSettings();
	void	SetSettings();
	void	UpdateControls();

	enum { IDD = IDD_ADVANCED };
	BOOL	m_bNoLines;			// +0x5c
	BOOL	m_bNoEnvMap;		// +0x60
	BOOL	m_bNoFog;			// +0x64
	BOOL	m_bNoModelFB;		// +0x68
	BOOL	m_bNoJoystick;		// +0x6c
	BOOL	m_bNoLightMap;		// +0x70
	BOOL	m_bNoMovies;		// +0x74
	BOOL	m_bNoMultiTex;		// +0x78
	BOOL	m_bNoMusic;			// +0x7c
	BOOL	m_bNoOptSurf;		// +0x80
	BOOL	m_bNoSound;			// +0x84
	BOOL	m_bNoTJuncs;		// +0x88
	BOOL	m_bNoTripBuff;		// +0x8c
	BOOL	m_bUseCmdLine;		// +0x90
	BOOL	m_bNoDX7Cmds;		// +0x94: not set by the constructor
	CString	m_sCmdLine;			// +0x98

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	virtual void OnCancel();

	CSettings	m_OldSettings;	// +0x9c: Cancel puts them back

	afx_msg void OnHelp();
	afx_msg void OnRestoreDefaults();
	DECLARE_MESSAGE_MAP()
};

#endif  // __ADVANCEDDLG_H__
