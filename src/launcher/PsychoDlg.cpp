// ----------------------------------------------------------------------- //
//
// MODULE  : PSYCHODLG.CPP
//
// PURPOSE : The main window (PsychoDlg.h)
//
// NOTES   : Retail range 0x00405240..0x00405f77.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "Psycho.h"
#include "PsychoDlg.h"
#include "AdvancedDlg.h"
#include "DisplayDlg.h"
#include "TextDlg.h"
#include "Launch.h"
#include "Settings.h"
#include "StringMgr.h"

#define PSYCHODLG_WIDTH		640
#define PSYCHODLG_HEIGHT	480

CPsychoDlg::CPsychoDlg(CWnd* pParent)
	: CDialog(CPsychoDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CPsychoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CPsychoDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_PLAY, OnPlay)
	ON_BN_CLICKED(IDC_DISPLAY, OnDisplay)
	ON_BN_CLICKED(IDC_ADVANCED, OnAdvanced)
	ON_BN_CLICKED(IDC_UPDATES, OnUpdates)
	ON_BN_CLICKED(IDC_README, OnReadMe)
	ON_BN_CLICKED(IDC_GETLATEST, OnGetLatest)
	ON_BN_CLICKED(IDC_QUIT, OnQuit)
	ON_WM_CREATE()
	ON_WM_ERASEBKGND()
	ON_WM_QUERYNEWPALETTE()
	ON_WM_PALETTECHANGED()
	ON_WM_GETMINMAXINFO()
	ON_WM_CHAR()
END_MESSAGE_MAP()

BOOL CPsychoDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	PlayResSound("LAUNCH_WAV", FALSE);
	AfxGetMainWnd()->SetWindowText("Psycho Launcher");
	return TRUE;
}

HCURSOR CPsychoDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CPsychoDlg::OnPlay()
{
	PlayResSound("CLICK_WAV", TRUE);
#ifndef KISSSRC_MODERN
	if (!g_Settings.m_DisplayWarned.m_nValue)
	{
		MessageBox(GetResString(IDS_CHOOSE_DISPLAY), GetResString(IDS_CHOOSE_DISPLAY_TITLE), MB_OK);
		return;
	}
#endif
	if (LaunchGame(m_hWnd) == TRUE)
		EndDialog(0);
}

// The Enter key: the button with the focus. Retail does what "Get Latest"
// does for "Quit", too.
void CPsychoDlg::OnOK()
{
	if ((m_Play.GetState() & BST_FOCUS) == BST_FOCUS)
		OnPlay();
	else if ((m_Display.GetState() & BST_FOCUS) == BST_FOCUS)
		OnDisplay();
	else if ((m_Advanced.GetState() & BST_FOCUS) == BST_FOCUS)
		OnAdvanced();
	else if ((m_Updates.GetState() & BST_FOCUS) == BST_FOCUS)
		OnUpdates();
	else if ((m_Help.GetState() & BST_FOCUS) == BST_FOCUS)
		OnReadMe();
#ifdef KISSSRC_MODERN
	else if ((m_Quit.GetState() & BST_FOCUS) == BST_FOCUS)
		OnQuit();
#else
	else if ((m_Quit.GetState() & BST_FOCUS) == BST_FOCUS)
		OnGetLatest();
#endif
	else if ((m_GetLatest.GetState() & BST_FOCUS) == BST_FOCUS)
		OnGetLatest();
}

void CPsychoDlg::OnDisplay()
{
	PlayResSound("CLICK_WAV", TRUE);
#ifndef KISSSRC_MODERN
	if (!g_Settings.m_DisplayWarned.m_nValue)
	{
		char szText[256];
		LoadString(g_Globals.m_hInstance, IDS_ENUM_DISPLAYS, szText, 255);
		if (MessageBox(GetResString(IDS_ENUM_DISPLAYS), "!", MB_OKCANCEL) != IDOK)
			return;
	}
#endif

	CDisplayDlg dlg;
	g_Globals.m_bUseDisplay = (dlg.DoModal() == IDOK);
	if (g_Globals.m_bUseDisplay == TRUE)
	{
		g_Settings.m_DisplayWarned.SetInt(TRUE, FALSE);
		g_Settings.Save();
	}
}

void CPsychoDlg::OnAdvanced()
{
	PlayResSound("CLICK_WAV", TRUE);

	CAdvancedDlg dlg;
	dlg.GetSettings();
	if (dlg.DoModal() == IDOK)
		dlg.SetSettings();
}

void CPsychoDlg::OnUpdates()
{
	PlayResSound("CLICK_WAV", FALSE);
	if ((UINT)ShellExecute(m_hWnd, NULL, "http://www.kisspsychocircus.com/support", NULL, NULL, SW_SHOWNORMAL) <= 32)
		MessageBox(GetResString(IDS_NO_BROWSER), GetResString(IDS_APP_TITLE), MB_OK);
}

void CPsychoDlg::OnReadMe()
{
	PlayResSound("CLICK_WAV", TRUE);

	CTextDlg dlg;
	dlg.SetTitle(GetResString(IDS_HELP));
	if (!dlg.LoadFile("ReadMe.txt"))
	{
		char szFile[MAX_PATH];
		_snprintf(szFile, MAX_PATH - 1, "psycho\\%s", "ReadMe.txt");
		dlg.LoadFile(szFile);
	}
	dlg.DoModal();
}

void CPsychoDlg::OnGetLatest()
{
	PlayResSound("HORN_WAV", TRUE);
}

void CPsychoDlg::OnQuit()
{
	PlayResSound("CLICK_WAV", TRUE);
	EndDialog(0);
}

int CPsychoDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;

	CClientDC dc(this);
	m_Background.Load(g_Globals.m_hInstance, &dc, "BACKGROUND_BMP", "BACKGROUND_ACT");
	MoveWindow(lpCreateStruct->x, lpCreateStruct->y, PSYCHODLG_WIDTH, PSYCHODLG_HEIGHT, FALSE);

	CRect rc(96, 256, 224, 286);
	m_Play.Create("Play", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, rc, this, IDC_PLAY);
	rc.SetRect(96, 292, 224, 322);
	m_Display.Create("Display", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, rc, this, IDC_DISPLAY);
	rc.SetRect(96, 328, 224, 358);
	m_Advanced.Create("Advanced", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, rc, this, IDC_ADVANCED);
	rc.SetRect(96, 364, 224, 394);
	m_Updates.Create("Previews", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, rc, this, IDC_UPDATES);
	rc.SetRect(96, 400, 224, 430);
	m_Help.Create("Help", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, rc, this, IDC_README);
	rc.SetRect(96, 436, 224, 466);
	m_Quit.Create("Quit", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, rc, this, IDC_QUIT);
	rc.SetRect(480, 53, 525, 95);
	m_GetLatest.Create("Get Latest", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, rc, this, IDC_GETLATEST);

	m_Play.LoadPics(&dc, "PLAY_N", "PLAY_MO", NULL, 96, 256, 128, 32, m_Background.GetPalette());
	m_Display.LoadPics(&dc, "DISPLAY_N", "DISPLAY_MO", NULL, 96, 292, 128, 32, m_Background.GetPalette());
	m_Advanced.LoadPics(&dc, "ADVANCED_N", "ADVANCED_MO", NULL, 96, 328, 128, 32, m_Background.GetPalette());
	m_Updates.LoadPics(&dc, "UPDATES_N", "UPDATES_MO", NULL, 96, 364, 128, 32, m_Background.GetPalette());
	m_Help.LoadPics(&dc, "HELP_N", "HELP_MO", NULL, 96, 400, 128, 32, m_Background.GetPalette());
	m_Quit.LoadPics(&dc, "QUIT_N", "QUIT_MO", NULL, 96, 436, 128, 32, m_Background.GetPalette());
	m_GetLatest.LoadPics(&dc, "GETLATEST_N", "GETLATEST_MO", NULL, 480, 53, 45, 42, m_Background.GetPalette());
	return 0;
}

void CPsychoDlg::DrawBackground(CDC *pDC)
{
	m_Background.Draw(pDC, 0, 0);
}

BOOL CPsychoDlg::OnEraseBkgnd(CDC* pDC)
{
	DrawBackground(pDC);
	return CDialog::OnEraseBkgnd(pDC);
}

void CPsychoDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CPaintDC dc(this);
		DrawBackground(&dc);
		CDialog::OnPaint();
	}
}

BOOL CPsychoDlg::OnQueryNewPalette()
{
	CPaintDC dc(this);

	CPalette *pOldPalette = m_Background.SelectPalette(&dc, FALSE);
	if (!pOldPalette)
		return CDialog::OnQueryNewPalette();

	UINT nColors = dc.RealizePalette();
	if (nColors)
		Invalidate();
	dc.SelectPalette(pOldPalette, FALSE);
	return nColors;
}

void CPsychoDlg::OnPaletteChanged(CWnd* pFocusWnd)
{
	if (pFocusWnd != this)
	{
		CClientDC dc(this);

		CPalette *pOldPalette = m_Background.SelectPalette(&dc, FALSE);
		if (!pOldPalette)
			return;

		// Not a call, but the address of the function: always TRUE, and
		// the palette is not realized.
#ifdef KISSSRC_MODERN
		if (dc.RealizePalette())
#else
		if (dc.RealizePalette)
#endif
			Invalidate();
		dc.SelectPalette(pOldPalette, FALSE);
	}
}

void CPsychoDlg::OnGetMinMaxInfo(MINMAXINFO FAR* lpMMI)
{
	lpMMI->ptMaxSize.x = PSYCHODLG_WIDTH;
	lpMMI->ptMaxSize.y = PSYCHODLG_HEIGHT;
	CDialog::OnGetMinMaxInfo(lpMMI);
}

BOOL CPsychoDlg::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.cx = PSYCHODLG_WIDTH;
	cs.cy = PSYCHODLG_HEIGHT;
	return CDialog::PreCreateWindow(cs);
}

void CPsychoDlg::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CDialog::OnChar(nChar, nRepCnt, nFlags);
}
