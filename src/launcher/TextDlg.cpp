// ----------------------------------------------------------------------- //
//
// MODULE  : TEXTDLG.CPP
//
// PURPOSE : The dialog that shows a text file (TextDlg.h)
//
// NOTES   : Retail range 0x00406f70..0x0040728b.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "TextDlg.h"

CTextDlg::CTextDlg(CWnd* pParent)
	: CDialog(CTextDlg::IDD, pParent)
{
	m_sText = _T("");
}

void CTextDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_TEXT, m_sText);
}

BEGIN_MESSAGE_MAP(CTextDlg, CDialog)
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

// Retail returns TRUE when the file does not open, too: only a null name
// gives FALSE.
BOOL CTextDlg::LoadFile(char *szFile)
{
	char szMsg[256];

	if (!szFile)
	{
		m_sText = (CString)"Help file not found!";
		return FALSE;
	}

	CFile file;
	if (!file.Open(szFile, CFile::modeRead))
	{
		wsprintf(szMsg, "Could not open help text file: '%s'", szFile);
		m_sText = (CString)szMsg;
#ifdef KISSSRC_MODERN
		// Then the callers try the directory psycho (docs/RETAIL_BUGS.md)
		return FALSE;
#endif
	}
	else
	{
		DWORD dwLen = file.GetLength();
		char *pText = new char[dwLen + 1];
		if (!pText)
		{
			wsprintf(szMsg, "Could not read help text file: '%s'", szFile);
			m_sText = (CString)szMsg;
		}
		else
		{
			memset(pText, 0, dwLen + 1);
			file.Read(pText, dwLen);
			m_sText = (CString)pText;
			delete pText;
		}
		file.Close();
	}
	return TRUE;
}

void CTextDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	SetWindowText(m_sTitle);
	CDialog::OnShowWindow(bShow, nStatus);
	SendDlgItemMessage(IDC_TEXT, EM_SETSEL, (WPARAM)-1, 0);
}

void CTextDlg::SetTitle(CString sTitle)
{
	m_sTitle = sTitle;
}
