// ----------------------------------------------------------------------- //
//
// MODULE  : DISPLAYDLG.H
//
// PURPOSE : The Display Settings dialog
//
// ----------------------------------------------------------------------- //

#ifndef __DISPLAYDLG_H__
#define __DISPLAYDLG_H__

#include "Resource.h"

class CDisplayDlg : public CDialog
{
public:
	CDisplayDlg(CWnd* pParent = NULL);

	enum { IDD = IDD_DISPLAY };
	int		m_nUnused;		// +0x5c: no reference
	BOOL	m_bFailed;		// +0x60: no renderer was found. Nothing reads it

protected:
	void	ShowError(UINT nID, char *szTitle, int nUnused);

	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	DECLARE_MESSAGE_MAP()
};

#endif  // __DISPLAYDLG_H__
