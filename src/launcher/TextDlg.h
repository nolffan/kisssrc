// ----------------------------------------------------------------------- //
//
// MODULE  : TEXTDLG.H
//
// PURPOSE : The dialog that shows a text file
//
// ----------------------------------------------------------------------- //

#ifndef __TEXTDLG_H__
#define __TEXTDLG_H__

#include "Resource.h"

class CTextDlg : public CDialog
{
public:
	CTextDlg(CWnd* pParent = NULL);

	BOOL	LoadFile(char *szFile);
	void	SetTitle(CString sTitle);

	enum { IDD = IDD_TEXT };
	CString	m_sTitle;		// +0x5c
	CString	m_sText;		// +0x60

protected:
	virtual void DoDataExchange(CDataExchange* pDX);

	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	DECLARE_MESSAGE_MAP()
};

#endif  // __TEXTDLG_H__
