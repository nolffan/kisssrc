// ----------------------------------------------------------------------- //
//
// MODULE  : PIC.CPP
//
// PURPOSE : A bitmap with its palette (Pic.h)
//
// NOTES   : Retail range 0x00404230..0x0040478c.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "Pic.h"

CPic::CPic()
{
	m_bPalette = FALSE;
	m_pPalette = NULL;
	m_nWidth = 0;
	m_nHeight = 0;
	m_hBitmap = NULL;
}

CPic::~CPic()
{
	if (m_hBitmap)
		::DeleteObject(m_hBitmap);
}

// Nothing calls this one, and the linker removes it. The body is a guess: in
// the retail image, the import of CreateCompatibleDC is before Draw's others.
BOOL CPic::SelectInto(CDC *pDC, CDC *pMemDC)
{
	pMemDC->CreateCompatibleDC(pDC);
	return pMemDC->SelectObject(this) != NULL;
}

void CPic::Draw(CDC *pDC, int x, int y)
{
	CPalette *pOldPalette = NULL;
	DIBSECTION ds;

	if (m_bPalette == TRUE || m_pPalette)
	{
		pOldPalette = SelectPalette(pDC, FALSE);
		UINT nColors = pDC->RealizePalette();

		char szMsg[1024];
		_snprintf(szMsg, 1023, "CPic::RealizePalette %i, ", nColors);
		OutputDebugString(szMsg);
	}

	GetObject(sizeof(ds), &ds);

	CDC dcMem;
	dcMem.CreateCompatibleDC(pDC);
	CBitmap *pOldBitmap = dcMem.SelectObject(this);
	pDC->BitBlt(x, y, ds.dsBm.bmWidth, ds.dsBm.bmHeight, &dcMem, 0, 0, SRCCOPY);
	dcMem.SelectObject(pOldBitmap);

	if (m_bPalette == TRUE || m_pPalette)
	{
		if (pOldPalette)
			pDC->SelectPalette(pOldPalette, FALSE);
	}
}

void CPic::Load(HINSTANCE hInstance, CDC *pDC, char *szBitmap, char *szPalette)
{
	HBITMAP hBitmap = (HBITMAP)LoadImage(hInstance, szBitmap, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);
	if (!hBitmap)
	{
		GetLastError();
		return;
	}

	Attach(hBitmap);

	DIBSECTION ds;
	GetObject(sizeof(ds), &ds);
	m_nWidth = ds.dsBm.bmWidth;
	m_nHeight = ds.dsBm.bmHeight;

	if (pDC->GetDeviceCaps(RASTERCAPS) & RC_PALETTE)
		LoadPalette(hInstance, szPalette);
}

void CPic::Load(HINSTANCE hInstance, CDC *pDC, char *szBitmap, CPalette *pPalette)
{
	HBITMAP hBitmap = (HBITMAP)LoadImage(hInstance, szBitmap, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);
	if (!hBitmap)
	{
		GetLastError();
		return;
	}

	Attach(hBitmap);

	DIBSECTION ds;
	GetObject(sizeof(ds), &ds);
	m_nWidth = ds.dsBm.bmWidth;
	m_nHeight = ds.dsBm.bmHeight;

	if (pDC->GetDeviceCaps(RASTERCAPS) & RC_PALETTE)
		m_pPalette = pPalette;
}

BOOL CPic::LoadPalette(HINSTANCE hInstance, char *szPalette)
{
	struct
	{
		WORD			palVersion;
		WORD			palNumEntries;
		PALETTEENTRY	palPalEntry[PIC_PALETTE_COLORS];
	} pal;

	if (!hInstance)
		return FALSE;

	HRSRC hRes = FindResource(hInstance, szPalette, "RAW_PALETTE");
	if (!hRes)
		return FALSE;

	HGLOBAL hGlobal = LoadResource(hInstance, hRes);
	if (!hGlobal)
		return FALSE;

	BYTE *pData = (BYTE*)LockResource(hGlobal);
	if (!pData)
		return FALSE;

	pal.palVersion = 0x300;
	pal.palNumEntries = PIC_PALETTE_COLORS;
	for (int i = 0; i < PIC_PALETTE_COLORS; i++)
	{
		pal.palPalEntry[i].peRed = *pData++;
		pal.palPalEntry[i].peGreen = *pData++;
		pal.palPalEntry[i].peBlue = *pData++;
		pal.palPalEntry[i].peFlags = 0;
	}
	m_Palette.CreatePalette((LOGPALETTE*)&pal);
	m_bPalette = TRUE;
	return TRUE;
}

CPalette* CPic::SelectPalette(CDC *pDC, BOOL bForceBackground)
{
	if (m_pPalette)
		return pDC->SelectPalette(m_pPalette, bForceBackground);
	else
		return pDC->SelectPalette(&m_Palette, bForceBackground);
}
