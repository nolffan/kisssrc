// ----------------------------------------------------------------------- //
//
// MODULE  : DISPLAYDLG.CPP
//
// PURPOSE : The Display Settings dialog (DisplayDlg.h)
//
// NOTES   : Retail range 0x00401b20..0x00401f47.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "Psycho.h"
#include "DisplayDlg.h"
#include "DisplayMgr.h"
#include "CDCheck.h"

CDisplayDlg::CDisplayDlg(CWnd* pParent)
	: CDialog(CDisplayDlg::IDD, pParent)
{
}

void CDisplayDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CDisplayDlg, CDialog)
	ON_WM_CREATE()
END_MESSAGE_MAP()

void CDisplayDlg::ShowError(UINT nID, char *szTitle, int nUnused)
{
	char szText[256];

	LoadString(g_Globals.m_hInstance, nID, szText, 255);
	MessageBox(szText, szTitle, MB_OKCANCEL);
}

BOOL CDisplayDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	if (g_Globals.m_pDisplayMgr)
	{
		g_Globals.m_pDisplayMgr->FillLists(GetDlgItem(IDC_RENDERERS)->m_hWnd,
			GetDlgItem(IDC_DISPLAYS)->m_hWnd, GetDlgItem(IDC_RESOLUTIONS)->m_hWnd);
		g_Globals.m_pDisplayMgr->UpdateLists(GetDlgItem(IDC_RENDERERS)->m_hWnd,
			GetDlgItem(IDC_DISPLAYS)->m_hWnd, GetDlgItem(IDC_RESOLUTIONS)->m_hWnd);
	}
	return TRUE;
}

void CDisplayDlg::OnOK()
{
	if (g_Globals.m_pDisplayMgr)
	{
		g_Globals.m_pDisplayMgr->UpdateLists(GetDlgItem(IDC_RENDERERS)->m_hWnd,
			GetDlgItem(IDC_DISPLAYS)->m_hWnd, GetDlgItem(IDC_RESOLUTIONS)->m_hWnd);
	}
	CDialog::OnOK();
}

void CDisplayDlg::OnCancel()
{
	if (g_Globals.m_pDisplayMgr)
		g_Globals.m_pDisplayMgr->m_pCurRenderer = NULL;
	CDialog::OnCancel();
}

BOOL CDisplayDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
	if (HIWORD(wParam) == LBN_SELCHANGE)
	{
		if (g_Globals.m_pDisplayMgr)
		{
			g_Globals.m_pDisplayMgr->UpdateLists(GetDlgItem(IDC_RENDERERS)->m_hWnd,
				GetDlgItem(IDC_DISPLAYS)->m_hWnd, GetDlgItem(IDC_RESOLUTIONS)->m_hWnd);
		}
	}
	return CDialog::OnCommand(wParam, lParam);
}

int CDisplayDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	char szCurDir[MAX_PATH];

	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;

	szCurDir[0] = 0;
	GetCurrentDirectory(MAX_PATH, szCurDir);

	if (!g_Globals.m_pDisplayMgr)
	{
		g_Globals.m_pDisplayMgr = new CDisplayMgr;
		if (!g_Globals.m_pDisplayMgr)
		{
			ShowError(IDS_DISPLAYMGR_FAILED, "Psycho Circus Launcher", 1);
			m_bFailed = TRUE;
			return -1;
		}

		if (!g_Globals.m_pDisplayMgr->Init(szCurDir, "autoexec.cfg"))
		{
			char szDiscDir[MAX_PATH];
			memset(szDiscDir, 0, sizeof(szDiscDir));

			CCDCheck cd;
			szDiscDir[0] = cd.GetDrive();
			strcat(szDiscDir, ":\\psycho");
			if (!g_Globals.m_pDisplayMgr->Init(szDiscDir, "autoexec.cfg"))
			{
				strcat(szCurDir, "   ");
				strcat(szCurDir, szDiscDir);
				MessageBox(szCurDir, "Uh-oh!!!", MB_OK);
				ShowError(IDS_DISPLAYMGR_FAILED, "Psycho Circus Launcher", 1);
				m_bFailed = TRUE;
				return -1;
			}
		}
	}

	if (g_Globals.m_pDisplayMgr)
	{
		if (g_Globals.m_pDisplayMgr->GetNumRenderers() <= 0)
		{
			ShowError(IDS_NO_RENDERERS, "Psycho Circus Launcher", 1);
			m_bFailed = TRUE;
			return -1;
		}
	}
	return 0;
}
