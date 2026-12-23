// ----------------------------------------------------------------------- //
//
// MODULE  : PSYCHODLG.H
//
// PURPOSE : The main window
//
// ----------------------------------------------------------------------- //

#ifndef __PSYCHODLG_H__
#define __PSYCHODLG_H__

#include "Resource.h"
#include "Pic.h"
#include "PicButton.h"

class CPsychoDlg : public CDialog
{
public:
	CPsychoDlg(CWnd* pParent = NULL);

	enum { IDD = IDD_PSYCHO_DIALOG };

protected:
	void	DrawBackground(CDC *pDC);

	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

	HICON		m_hIcon;		// +0x5c
	CPic		m_Background;	// +0x60
	CDC			m_dcUnused;		// +0x88
	CPicButton	m_Play;			// +0x98
	CPicButton	m_Display;		// +0x16c
	CPicButton	m_Advanced;		// +0x240
	CPicButton	m_Updates;		// +0x314
	CPicButton	m_Help;			// +0x3e8
	CPicButton	m_Quit;			// +0x4bc
	CPicButton	m_GetLatest;	// +0x590

	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnPlay();
	afx_msg void OnDisplay();
	afx_msg void OnAdvanced();
	afx_msg void OnUpdates();
	afx_msg void OnReadMe();
	afx_msg void OnGetLatest();
	afx_msg void OnQuit();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg BOOL OnQueryNewPalette();
	afx_msg void OnPaletteChanged(CWnd* pFocusWnd);
	afx_msg void OnGetMinMaxInfo(MINMAXINFO FAR* lpMMI);
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	DECLARE_MESSAGE_MAP()
};

#endif  // __PSYCHODLG_H__
