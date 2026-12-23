// ----------------------------------------------------------------------- //
//
// MODULE  : ADVANCEDDLG.CPP
//
// PURPOSE : The Advanced Options dialog (AdvancedDlg.h)
//
// NOTES   : Retail range 0x00401000..0x0040177d.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "AdvancedDlg.h"
#include "TextDlg.h"
#include "StringMgr.h"

CAdvancedDlg::CAdvancedDlg(CWnd* pParent)
	: CDialog(CAdvancedDlg::IDD, pParent)
{
	m_bNoLines = FALSE;
	m_bNoEnvMap = FALSE;
	m_bNoFog = FALSE;
	m_bNoModelFB = FALSE;
	m_bNoJoystick = FALSE;
	m_bNoLightMap = FALSE;
	m_bNoMovies = FALSE;
	m_bNoMultiTex = FALSE;
	m_bNoMusic = FALSE;
	m_bNoOptSurf = FALSE;
	m_bNoSound = FALSE;
	m_bNoTJuncs = FALSE;
	m_bNoTripBuff = FALSE;
	m_bUseCmdLine = FALSE;
	m_sCmdLine = _T("");
}

void CAdvancedDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_NO_LINES, m_bNoLines);
	DDX_Check(pDX, IDC_NO_ENVMAP, m_bNoEnvMap);
	DDX_Check(pDX, IDC_NO_FOG, m_bNoFog);
	DDX_Check(pDX, IDC_NO_MODELFB, m_bNoModelFB);
	DDX_Check(pDX, IDC_NO_JOYSTICK, m_bNoJoystick);
	DDX_Check(pDX, IDC_NO_LIGHTMAP, m_bNoLightMap);
	DDX_Check(pDX, IDC_NO_MOVIES, m_bNoMovies);
	DDX_Check(pDX, IDC_NO_MULTITEX, m_bNoMultiTex);
	DDX_Check(pDX, IDC_NO_MUSIC, m_bNoMusic);
	DDX_Check(pDX, IDC_NO_OPTSURF, m_bNoOptSurf);
	DDX_Check(pDX, IDC_NO_SOUND, m_bNoSound);
	DDX_Check(pDX, IDC_NO_TJUNCS, m_bNoTJuncs);
	DDX_Check(pDX, IDC_NO_TRIPBUFF, m_bNoTripBuff);
	DDX_Check(pDX, IDC_NO_DX7CMDS, m_bNoDX7Cmds);
	DDX_Check(pDX, IDC_USE_CMDLINE, m_bUseCmdLine);
	DDX_Text(pDX, IDC_CMDLINE, m_sCmdLine);
}

BEGIN_MESSAGE_MAP(CAdvancedDlg, CDialog)
	ON_BN_CLICKED(IDRETRY, OnHelp)
	ON_BN_CLICKED(IDABORT, OnRestoreDefaults)
END_MESSAGE_MAP()

void CAdvancedDlg::GetSettings()
{
	m_bNoLines = g_Settings.m_EnableLines.m_nValue;
	m_bNoEnvMap = g_Settings.m_EnableEnvMap.m_nValue;
	m_bNoFog = g_Settings.m_EnableFog.m_nValue;
	m_bNoModelFB = g_Settings.m_EnableModelFB.m_nValue;
	m_bNoJoystick = g_Settings.m_DisableJoystick.m_nValue;
	m_bNoLightMap = g_Settings.m_EnableLightMap.m_nValue;
	m_bNoMovies = g_Settings.m_DisableMovies.m_nValue;
	m_bNoMultiTex = g_Settings.m_EnableMultiTex.m_nValue;
	m_bNoMusic = g_Settings.m_DisableMusic.m_nValue;
	m_bNoOptSurf = g_Settings.m_EnableOptSurf.m_nValue;
	m_bNoSound = g_Settings.m_DisableSound.m_nValue;
	m_bNoTJuncs = g_Settings.m_EnableTJuncs.m_nValue;
	m_bNoTripBuff = g_Settings.m_EnableTripBuff.m_nValue;
	m_bNoDX7Cmds = g_Settings.m_EnableDX7Cmds.m_nValue;
	m_bUseCmdLine = g_Settings.m_UseCommandLine.m_nValue;
	m_sCmdLine = g_Settings.m_CommandLine.m_szValue;
}

void CAdvancedDlg::SetSettings()
{
	g_Settings.m_EnableLines.SetInt(m_bNoLines, FALSE);
	g_Settings.m_EnableEnvMap.SetInt(m_bNoEnvMap, FALSE);
	g_Settings.m_EnableFog.SetInt(m_bNoFog, FALSE);
	g_Settings.m_EnableModelFB.SetInt(m_bNoModelFB, FALSE);
	g_Settings.m_DisableJoystick.SetInt(m_bNoJoystick, FALSE);
	g_Settings.m_EnableLightMap.SetInt(m_bNoLightMap, FALSE);
	g_Settings.m_DisableMovies.SetInt(m_bNoMovies, FALSE);
	g_Settings.m_EnableMultiTex.SetInt(m_bNoMultiTex, FALSE);
	g_Settings.m_DisableMusic.SetInt(m_bNoMusic, FALSE);
	g_Settings.m_EnableOptSurf.SetInt(m_bNoOptSurf, FALSE);
	g_Settings.m_DisableSound.SetInt(m_bNoSound, FALSE);
	g_Settings.m_EnableTJuncs.SetInt(m_bNoTJuncs, FALSE);
	g_Settings.m_EnableTripBuff.SetInt(m_bNoTripBuff, FALSE);
	g_Settings.m_EnableDX7Cmds.SetInt(m_bNoDX7Cmds, FALSE);
	g_Settings.m_UseCommandLine.SetInt(m_bUseCmdLine, FALSE);
	g_Settings.m_CommandLine.SetString(m_sCmdLine.GetBuffer(256), FALSE);
	m_sCmdLine.ReleaseBuffer();
}

void CAdvancedDlg::UpdateControls()
{
	CheckDlgButton(IDC_NO_LINES, m_bNoLines);
	CheckDlgButton(IDC_NO_ENVMAP, m_bNoEnvMap);
	CheckDlgButton(IDC_NO_FOG, m_bNoFog);
	CheckDlgButton(IDC_NO_MODELFB, m_bNoModelFB);
	CheckDlgButton(IDC_NO_JOYSTICK, m_bNoJoystick);
	CheckDlgButton(IDC_NO_LIGHTMAP, m_bNoLightMap);
	CheckDlgButton(IDC_NO_MOVIES, m_bNoMovies);
	CheckDlgButton(IDC_NO_MULTITEX, m_bNoMultiTex);
	CheckDlgButton(IDC_NO_MUSIC, m_bNoMusic);
	CheckDlgButton(IDC_NO_OPTSURF, m_bNoOptSurf);
	CheckDlgButton(IDC_NO_SOUND, m_bNoSound);
	CheckDlgButton(IDC_NO_TJUNCS, m_bNoTJuncs);
	CheckDlgButton(IDC_NO_TRIPBUFF, m_bNoTripBuff);
	CheckDlgButton(IDC_NO_DX7CMDS, m_bNoDX7Cmds);
	CheckDlgButton(IDC_USE_CMDLINE, m_bUseCmdLine);
	SetDlgItemText(IDC_CMDLINE, m_sCmdLine.GetBuffer(256));
	m_sCmdLine.ReleaseBuffer();
}

void CAdvancedDlg::OnOK()
{
	CDialog::OnOK();
}

BOOL CAdvancedDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	m_OldSettings = g_Settings;
	return TRUE;
}

void CAdvancedDlg::OnHelp()
{
	CTextDlg dlg;

	dlg.SetTitle(GetResString(IDS_ADVANCED_HELP));
	if (!dlg.LoadFile("Help.txt"))
	{
		char szFile[MAX_PATH];
		_snprintf(szFile, MAX_PATH - 1, "psycho\\%s", "Help.txt");
		dlg.LoadFile(szFile);
	}
	dlg.DoModal();
}

void CAdvancedDlg::OnRestoreDefaults()
{
	g_Settings.SetDefaults();
	GetSettings();
	UpdateControls();
}

void CAdvancedDlg::OnCancel()
{
	g_Settings = m_OldSettings;
	CDialog::OnCancel();
}
