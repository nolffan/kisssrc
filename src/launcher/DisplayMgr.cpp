// ----------------------------------------------------------------------- //
//
// MODULE  : DISPLAYMGR.CPP
//
// PURPOSE : The renderers, their displays and their modes (DisplayMgr.h)
//
// NOTES   : Retail range 0x00401f50..0x004039a4. The three classes have
//           functions that are the same code (GetName, GetSelected, ...): the
//           linker keeps one copy of each.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "DisplayMgr.h"

// ----------------------------------------------------------------------- //
//  CDisplayMode
// ----------------------------------------------------------------------- //

BOOL CDisplayMode::Init(int nWidth, int nHeight, int nDepth)
{
	m_nWidth = nWidth;
	m_nHeight = nHeight;
	m_nDepth = nDepth;
	m_sName.Format("%i x %i x %i", nWidth, nHeight, nDepth);
	return TRUE;
}

CString CDisplayMode::GetListText()
{
	return GetName();
}

CString CDisplayMode::GetName()
{
	return m_sName;
}


// ----------------------------------------------------------------------- //
//  CDisplay
// ----------------------------------------------------------------------- //

BOOL CDisplay::Init(char *szName, char *szDescription, BOOL bHardware)
{
	m_sName = szName;
	m_sDescription = szDescription;
	m_bHardware = bHardware;
	return TRUE;
}

void CDisplay::Term()
{
	POSITION pos = m_Modes.GetHeadPosition();
	while (pos)
	{
		CDisplayMode *pMode = (CDisplayMode*)m_Modes.GetNext(pos);
		if (pMode)
			delete pMode;
	}
	m_Modes.RemoveAll();
	m_sName.Empty();
	m_bHardware = FALSE;
	m_pCurMode = NULL;
}

CString CDisplay::GetListText()
{
	CString sText;
	sText.Format("%s (%s)", GetDescription(), GetName());
	return sText;
}

CString CDisplay::GetName()
{
	return m_sName;
}

CString CDisplay::GetDescription()
{
	return m_sDescription;
}

CDisplayMode* CDisplay::GetSelected(HWND hList)
{
	if (hList)
	{
		int nSel = ::SendMessage(hList, LB_GETCURSEL, 0, 0);
		if (nSel != LB_ERR)
		{
			LRESULT lData = ::SendMessage(hList, LB_GETITEMDATA, nSel, 0);
			if (lData != LB_ERR)
				return (CDisplayMode*)lData;
		}
	}
	return NULL;
}

CDisplayMode* CDisplay::AddMode(int nWidth, int nHeight, int nDepth)
{
	CDisplayMode *pMode = new CDisplayMode;
	if (!pMode->Init(nWidth, nHeight, nDepth))
	{
		delete pMode;
		return NULL;
	}
	m_Modes.AddTail(pMode);
	return pMode;
}

CDisplayMode* CDisplay::FindMode(int nWidth, int nHeight, int nDepth)
{
	POSITION pos = m_Modes.GetHeadPosition();
	while (pos)
	{
		CDisplayMode *pMode = (CDisplayMode*)m_Modes.GetNext(pos);
		if (pMode->m_nWidth == nWidth && pMode->m_nHeight == nHeight && pMode->m_nDepth == nDepth)
			return pMode;
	}
	return NULL;
}

BOOL CDisplay::SetCurMode(int nWidth, int nHeight, int nDepth)
{
	CDisplayMode *pMode = FindMode(nWidth, nHeight, nDepth);
	if (!pMode)
		return FALSE;
	m_pCurMode = pMode;
	return TRUE;
}

BOOL CDisplay::SelectCurMode(HWND hList)
{
	if (hList && m_pCurMode)
	{
		int nCount = ::SendMessage(hList, LB_GETCOUNT, 0, 0);
		if (nCount > 0)
		{
			for (int i = 0; i < nCount; i++)
			{
				LRESULT lData = ::SendMessage(hList, LB_GETITEMDATA, i, 0);
				if (lData != LB_ERR && (CDisplayMode*)lData == m_pCurMode)
				{
					::SendMessage(hList, LB_SETCURSEL, i, 0);
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

BOOL CDisplay::FillList(HWND hList)
{
	if (!hList)
		return FALSE;

	::SendMessage(hList, LB_RESETCONTENT, 0, 0);
	POSITION pos = m_Modes.GetHeadPosition();
	while (pos)
	{
		CDisplayMode *pMode = (CDisplayMode*)m_Modes.GetNext(pos);
		int nItem = ::SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)(LPCTSTR)pMode->GetListText());
		if (nItem != LB_ERR)
			::SendMessage(hList, LB_SETITEMDATA, nItem, (LPARAM)pMode);
	}
	if (!SelectCurMode(hList))
		::SendMessage(hList, LB_SETCURSEL, 0, 0);
	return TRUE;
}


// ----------------------------------------------------------------------- //
//  CRenderer
// ----------------------------------------------------------------------- //

BOOL CRenderer::Init(char *szFile)
{
	m_sName = szFile;

	UINT nOldMode = SetErrorMode(SEM_NOOPENFILEERRORBOX);
	HINSTANCE hLib = LoadLibrary(szFile);
	SetErrorMode(nOldMode);
	if (!hLib)
		return FALSE;

	GetSupportedModesFn pGetSupportedModes = (GetSupportedModesFn)GetProcAddress(hLib, "GetSupportedModes");
	if (!pGetSupportedModes)
	{
		FreeLibrary(hLib);
		return FALSE;
	}

	FreeModeListFn pFreeModeList = (FreeModeListFn)GetProcAddress(hLib, "FreeModeList");
	if (!pFreeModeList)
	{
		FreeLibrary(hLib);
		return FALSE;
	}

	char szDescription[256];
	szDescription[0] = 0;
	if (LoadString(hLib, RDLL_DESCRIPTION_STRINGID, szDescription, 255) > 0)
		m_sDescription = szDescription;

	RMode *pModes = pGetSupportedModes();
	if (!pModes)
	{
		FreeLibrary(hLib);
		return FALSE;
	}

	RMode *pMode = pModes;
	while (pMode)
	{
		CDisplay *pDisplay = FindDisplay(pMode);
		if (!pDisplay)
			pDisplay = AddDisplay(pMode);
		if (pDisplay)
		{
#ifdef KISSSRC_MODERN
			// M-4, M-5 (docs/MODERN.md): the modes of 32 bits
			if (pMode->m_BitDepth == 32 && pMode->m_Height >= 480 && pMode->m_Width >= 640)
#else
			if (pMode->m_BitDepth <= 16 && pMode->m_Height >= 480 && pMode->m_Width >= 640)
#endif
				pDisplay->AddMode(pMode->m_Width, pMode->m_Height, pMode->m_BitDepth);
		}
		pMode = pMode->m_pNext;
	}

	pFreeModeList(pModes);
	FreeLibrary(hLib);
	return TRUE;
}

void CRenderer::Term()
{
	POSITION pos = m_Displays.GetHeadPosition();
	while (pos)
	{
		CDisplay *pDisplay = (CDisplay*)m_Displays.GetNext(pos);
		if (pDisplay)
			delete pDisplay;
	}
	m_Displays.RemoveAll();
	m_sName.Empty();
	m_sDescription.Empty();
	m_pCurDisplay = NULL;
}

CString CRenderer::GetListText()
{
	CString sText;
	if (m_sDescription.IsEmpty())
		sText = m_sName;
	else
		sText.Format("%s (%s)", GetDescription(), GetName());
	return sText;
}

CString CRenderer::GetName()
{
	return m_sName;
}

CString CRenderer::GetDescription()
{
	return m_sDescription;
}

CDisplay* CRenderer::GetSelected(HWND hList)
{
	if (hList)
	{
		int nSel = ::SendMessage(hList, LB_GETCURSEL, 0, 0);
		if (nSel != LB_ERR)
		{
			LRESULT lData = ::SendMessage(hList, LB_GETITEMDATA, nSel, 0);
			if (lData != LB_ERR)
				return (CDisplay*)lData;
		}
	}
	return NULL;
}

CDisplay* CRenderer::AddDisplay(char *szName, char *szDescription, BOOL bHardware)
{
	if (!szName)
		return NULL;
	if (!szDescription)
		return NULL;

	CDisplay *pDisplay = new CDisplay;
	if (!pDisplay->Init(szName, szDescription, bHardware))
	{
		delete pDisplay;
		return NULL;
	}
	m_Displays.AddTail(pDisplay);
	return pDisplay;
}

CDisplay* CRenderer::AddDisplay(RMode *pMode)
{
	if (!pMode)
		return NULL;
	return AddDisplay(pMode->m_InternalName, pMode->m_Description, pMode->m_bHardware);
}

CDisplay* CRenderer::FindDisplay(char *szName)
{
	POSITION pos = m_Displays.GetHeadPosition();
	while (pos)
	{
		CDisplay *pDisplay = (CDisplay*)m_Displays.GetNext(pos);
		if (strcmp(pDisplay->GetName(), szName) == 0)
			return pDisplay;
	}
	return NULL;
}

CDisplay* CRenderer::FindDisplay(RMode *pMode)
{
	if (!pMode)
		return NULL;
	return FindDisplay(pMode->m_InternalName);
}

BOOL CRenderer::SetCurDisplay(char *szName)
{
	CDisplay *pDisplay = FindDisplay(szName);
	if (!pDisplay)
		return FALSE;
	m_pCurDisplay = pDisplay;
	return TRUE;
}

BOOL CRenderer::SelectCurDisplay(HWND hList)
{
	if (hList && m_pCurDisplay)
	{
		int nCount = ::SendMessage(hList, LB_GETCOUNT, 0, 0);
		if (nCount > 0)
		{
			for (int i = 0; i < nCount; i++)
			{
				LRESULT lData = ::SendMessage(hList, LB_GETITEMDATA, i, 0);
				if (lData != LB_ERR && (CDisplay*)lData == m_pCurDisplay)
				{
					::SendMessage(hList, LB_SETCURSEL, i, 0);
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

BOOL CRenderer::FillList(HWND hList)
{
	if (!hList)
		return FALSE;

	::SendMessage(hList, LB_RESETCONTENT, 0, 0);
	POSITION pos = m_Displays.GetHeadPosition();
	while (pos)
	{
		CDisplay *pDisplay = (CDisplay*)m_Displays.GetNext(pos);
		int nItem = ::SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)(LPCTSTR)pDisplay->GetListText());
		if (nItem != LB_ERR)
			::SendMessage(hList, LB_SETITEMDATA, nItem, (LPARAM)pDisplay);
	}
	if (!SelectCurDisplay(hList))
	{
		int nCount = ::SendMessage(hList, LB_GETCOUNT, 0, 0);
		if (nCount > 0)
		{
			if (::SendMessage(hList, LB_SETCURSEL, nCount - 1, 0) == LB_ERR)
				::SendMessage(hList, LB_SETCURSEL, 0, 0);
		}
	}
	return TRUE;
}


// ----------------------------------------------------------------------- //
//  CDisplayMgr
// ----------------------------------------------------------------------- //

BOOL CDisplayMgr::Init(char *szDir, char *szConfig)
{
	m_sDir = szDir;

	CWaitCursor wait;
	if (FindRenderers(szDir) <= 0)
		return FALSE;
	SetDefaults();
	LoadConfig(szConfig);
	return TRUE;
}

void CDisplayMgr::Term()
{
	POSITION pos = m_Renderers.GetHeadPosition();
	while (pos)
	{
		CRenderer *pRenderer = (CRenderer*)m_Renderers.GetNext(pos);
		if (pRenderer)
			delete pRenderer;
	}
	m_Renderers.RemoveAll();
	m_pCurRenderer = NULL;
}

CRenderer* CDisplayMgr::GetSelected(HWND hList)
{
	if (hList)
	{
		int nSel = ::SendMessage(hList, LB_GETCURSEL, 0, 0);
		if (nSel != LB_ERR)
		{
			LRESULT lData = ::SendMessage(hList, LB_GETITEMDATA, nSel, 0);
			if (lData != LB_ERR)
				return (CRenderer*)lData;
		}
	}
	return NULL;
}

CRenderer* CDisplayMgr::AddRenderer(char *szFile)
{
	if (!szFile)
		return NULL;

	CRenderer *pRenderer = new CRenderer;
	if (!pRenderer->Init(szFile))
	{
		delete pRenderer;
		return NULL;
	}
	m_Renderers.AddTail(pRenderer);
	return pRenderer;
}

CRenderer* CDisplayMgr::FindRenderer(char *szName)
{
	if (szName)
	{
		POSITION pos = m_Renderers.GetHeadPosition();
		while (pos)
		{
			CRenderer *pRenderer = (CRenderer*)m_Renderers.GetNext(pos);
			if (pRenderer)
			{
				if (strcmp(szName, pRenderer->GetName()) == 0)
					return pRenderer;
			}
		}
	}
	return NULL;
}

BOOL CDisplayMgr::FillList(HWND hList)
{
	if (!hList)
		return FALSE;

	::SendMessage(hList, LB_RESETCONTENT, 0, 0);
	POSITION pos = m_Renderers.GetHeadPosition();
	while (pos)
	{
		CRenderer *pRenderer = (CRenderer*)m_Renderers.GetNext(pos);
		int nItem = ::SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)(LPCTSTR)pRenderer->GetListText());
		if (nItem != LB_ERR)
			::SendMessage(hList, LB_SETITEMDATA, nItem, (LPARAM)pRenderer);
	}
	if (!SelectCurRenderer(hList))
		::SendMessage(hList, LB_SETCURSEL, 0, 0);
	return TRUE;
}

BOOL CDisplayMgr::SelectCurRenderer(HWND hList)
{
	if (hList && m_pCurRenderer)
	{
		int nCount = ::SendMessage(hList, LB_GETCOUNT, 0, 0);
		if (nCount > 0)
		{
			for (int i = 0; i < nCount; i++)
			{
				LRESULT lData = ::SendMessage(hList, LB_GETITEMDATA, i, 0);
				if (lData != LB_ERR && (CRenderer*)lData == m_pCurRenderer)
				{
					::SendMessage(hList, LB_SETCURSEL, i, 0);
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

// Adds each *.REN of the directory. Retail gives AddRenderer the name without
// the directory, and does not close the search.
int CDisplayMgr::FindRenderers(char *szDir)
{
	char szPattern[256];
	struct _finddata_t fd;

	if (szDir && strlen(szDir) > 0)
	{
		if (szDir[strlen(szDir) - 1] != '\\')
			sprintf(szPattern, "%s\\*.REN", szDir);
		else
			sprintf(szPattern, "%s*.REN", szDir);
	}
	else
		strcpy(szPattern, "*.REN");

	int nFound = 0;
	long hFind = _findfirst(szPattern, &fd);
	BOOL bFound = hFind != -1;
	while (bFound)
	{
		if (AddRenderer(fd.name))
			nFound++;
		if (_findnext(hFind, &fd) == -1)
			bFound = FALSE;
	}
#ifdef KISSSRC_MODERN
	if (hFind != -1)
		_findclose(hFind);
#endif
	return nFound;
}

static inline void GetConfigValue(char *szValue, char *&p)
{
	while (*p == '\"' || *p == ' ')
		p++;
	strcpy(szValue, p);

	char *pEnd = &szValue[strlen(szValue) - 1];
	while ((*pEnd == '\"' || *pEnd == '\n') && pEnd > szValue)
		pEnd--;
	pEnd[1] = 0;
}

// Reads the current renderer, display and mode from the engine's
// autoexec.cfg.
BOOL CDisplayMgr::LoadConfig(char *szConfig)
{
	OFSTRUCT of;
	char szLine[512];
	char szRenderer[128];
	char szRenderDll[128];
	char szCardDesc[128];
	char szWidth[64];
	char szHeight[64];
	char szDepth[64];

	if (!szConfig)
		return FALSE;
	if (OpenFile(szConfig, &of, OF_EXIST) == HFILE_ERROR)
		return FALSE;
	FILE *pFile = fopen(szConfig, "r");
	if (!pFile)
		return FALSE;

	strcpy(szWidth, "640");
	strcpy(szHeight, "480");
#ifdef KISSSRC_MODERN
	strcpy(szDepth, "32");
#else
	strcpy(szDepth, "16");
#endif

	BOOL bRenderDll = FALSE;
	BOOL bRenderer = FALSE;
	BOOL bCardDesc = FALSE;
	BOOL bWidth = FALSE;
	BOOL bHeight = FALSE;
	BOOL bDepth = FALSE;

	while (fgets(szLine, 512, pFile))
	{
		char *p = szLine;
		if (szLine[0] == '\"')
			p = &szLine[1];

		if (strnicmp(p, "RenderDll", 9) == 0)
		{
			p += 9;
			GetConfigValue(szRenderDll, p);
			bRenderDll = TRUE;
		}
		else if (strnicmp(p, "Renderer", 8) == 0)
		{
			p += 8;
			GetConfigValue(szRenderer, p);
			bRenderer = TRUE;
		}
		else if (strnicmp(p, "CardDesc", 8) == 0)
		{
			p += 8;
			GetConfigValue(szCardDesc, p);
			bCardDesc = TRUE;
		}
		else if (strnicmp(p, "ScreenWidth", 11) == 0)
		{
			p += 11;
			GetConfigValue(szWidth, p);
			bWidth = TRUE;
		}
		else if (strnicmp(p, "ScreenHeight", 12) == 0)
		{
			p += 12;
			GetConfigValue(szHeight, p);
			bHeight = TRUE;
		}
		else if (strnicmp(p, "ScreenDepth", 11) == 0)
		{
			p += 11;
			GetConfigValue(szDepth, p);
			bDepth = TRUE;
		}

		if (bRenderDll && bRenderer && bCardDesc && bWidth && bHeight && bDepth)
			break;
	}

	if (bRenderDll)
	{
		m_pCurRenderer = FindRenderer(szRenderDll);
		if (m_pCurRenderer)
		{
			if (bCardDesc)
				m_pCurRenderer->SetCurDisplay(szCardDesc);
			CDisplay *pDisplay = m_pCurRenderer->m_pCurDisplay;
			if (pDisplay)
				pDisplay->SetCurMode(atoi(szWidth), atoi(szHeight), atoi(szDepth));
		}
	}
	fclose(pFile);
	return TRUE;
}

// Makes the selections of the three lists the current ones, and fills the
// lists that depend on a changed one.
BOOL CDisplayMgr::UpdateLists(HWND hRenderers, HWND hDisplays, HWND hModes)
{
	if (!hRenderers)
		return FALSE;
	if (!hDisplays)
		return FALSE;
	if (!hModes)
		return FALSE;

	BOOL bChanged = FALSE;

	CRenderer *pOldRenderer = m_pCurRenderer;
	CRenderer *pRenderer = GetSelected(hRenderers);
	if (pOldRenderer != pRenderer)
	{
		m_pCurRenderer = pRenderer;
		if (!SelectCurRenderer(hRenderers))
			return FALSE;
		if (pRenderer)
			pRenderer->FillList(hDisplays);
		bChanged = TRUE;
	}
	if (!pRenderer)
		return FALSE;

	CDisplay *pOldDisplay = pRenderer->m_pCurDisplay;
	CDisplay *pDisplay = pRenderer->GetSelected(hDisplays);
	if (pOldDisplay != pDisplay || bChanged)
	{
		pRenderer->m_pCurDisplay = pDisplay;
		if (!pRenderer->SelectCurDisplay(hDisplays))
			return FALSE;
		if (pDisplay)
			pDisplay->FillList(hModes);
		bChanged = TRUE;
	}
	if (!pDisplay)
		return FALSE;

	CDisplayMode *pOldMode = pDisplay->m_pCurMode;
	CDisplayMode *pMode = pDisplay->GetSelected(hModes);
	if (pOldMode != pMode || bChanged)
		pDisplay->m_pCurMode = pMode;
	return TRUE;
}

BOOL CDisplayMgr::FillLists(HWND hRenderers, HWND hDisplays, HWND hModes)
{
	if (!hRenderers)
		return FALSE;
	if (!hDisplays)
		return FALSE;
	if (!hModes)
		return FALSE;

	FillList(hRenderers);
	CRenderer *pRenderer = GetSelected(hRenderers);
	if (!pRenderer)
		return FALSE;

	pRenderer->FillList(hDisplays);
	CDisplay *pDisplay = pRenderer->GetSelected(hDisplays);
	if (!pDisplay)
		return FALSE;

	pDisplay->FillList(hModes);
	return TRUE;
}

// The part of the engine's command line that selects the display.
CString CDisplayMgr::GetCmdLine()
{
	if (!m_pCurRenderer)
		return "";

	CString sRenderDll = m_pCurRenderer->GetName();
	if (sRenderDll.IsEmpty())
		return "";

	CDisplay *pDisplay = m_pCurRenderer->m_pCurDisplay;
	if (!pDisplay)
		return "";

	CString sDescription = pDisplay->GetDescription();
	if (sDescription.IsEmpty())
		return "";

	CString sName = pDisplay->GetName();

	CString sCmdLine;
	sCmdLine = "++RenderDll ";
	sCmdLine += sRenderDll;
	sCmdLine += " ++CardDesc ";
	sCmdLine += sName;
	sCmdLine += " ++Renderer ";
	sCmdLine += "\"";
	sCmdLine += sDescription;
	sCmdLine += "\"";
	CDisplayMode *pMode = pDisplay->m_pCurMode;
	if (pMode)
	{
		CString sMode;
		sMode.Format(" ++screenwidth %i ++screenheight %i ++screendepth %i",
			pMode->GetWidth(), pMode->GetHeight(), pMode->GetDepth());
		sCmdLine += sMode;
	}
	return sCmdLine;
}

// Gives each display a mode of 16 bits, by preference 640x480 in hardware.
void CDisplayMgr::SetDefaults()
{
#ifdef KISSSRC_MODERN
	// M-5: the size of the desktop, and 32 bits
	for (CRenderer *pR = GetFirst(); pR; pR = GetNext())
	{
		for (CDisplay *pD = pR->GetFirst(); pD; pD = pR->GetNext())
		{
			if (!pD->m_pCurMode)
				pD->m_pCurMode = pD->FindMode(GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), 32);
			if (!pD->m_pCurMode)
				pD->m_pCurMode = pD->FindMode(640, 480, 32);
		}
	}
	return;
#endif
	for (CRenderer *pRenderer = GetFirst(); pRenderer; pRenderer = GetNext())
	{
		for (CDisplay *pDisplay = pRenderer->GetFirst(); pDisplay; pDisplay = pRenderer->GetNext())
		{
			if (!pDisplay->m_pCurMode)
			{
				CDisplayMode *pMode;
				if (!pDisplay->m_bHardware)
				{
					pMode = pDisplay->FindMode(320, 200, 16);
					if (!pMode)
						pMode = pDisplay->FindMode(320, 240, 16);
					if (!pMode)
						pMode = pDisplay->FindMode(512, 384, 16);
					if (!pMode)
						pMode = pDisplay->FindMode(640, 400, 16);
					if (!pMode)
						pMode = pDisplay->FindMode(640, 480, 16);
				}
				else
				{
					pMode = pDisplay->FindMode(640, 480, 16);
					if (!pMode)
						pMode = pDisplay->FindMode(512, 384, 16);
					if (!pMode)
						pMode = pDisplay->FindMode(800, 600, 16);
				}
				pDisplay->m_pCurMode = pMode;
			}
		}
	}
}
