// ----------------------------------------------------------------------- //
//
// MODULE  : PICBUTTON.CPP
//
// PURPOSE : A button that is a picture (PicButton.h)
//
// NOTES   : Retail range 0x00404790..0x00404ade.
//
// ----------------------------------------------------------------------- //

#include "stdafx.h"
#include "PicButton.h"
#include "Psycho.h"

CPicButton::CPicButton()
{
}

CPicButton::~CPicButton()
{
}

void CPicButton::LoadPics(CDC *pDC, char *szNormal, char *szMouseOver, char *szUnused,
	int x, int y, int nWidth, int nHeight, CPalette *pPalette)
{
	m_x = x;
	m_y = y;
	m_nWidth = nWidth;
	m_nHeight = nHeight;
	m_Normal.Load(g_Globals.m_hInstance, pDC, szNormal, pPalette);
	m_MouseOver.Load(g_Globals.m_hInstance, pDC, szMouseOver, pPalette);
}

// Nothing calls this one, and the linker removes it. The body is a guess. What
// the retail image shows is that this object had a function that the image has
// not: the string "BACKGROUND_ACT" is between the strings of Pic.cpp and of
// this file.
void CPicButton::LoadPics(CDC *pDC, char *szNormal, char *szMouseOver, char *szUnused,
	int x, int y, int nWidth, int nHeight)
{
	m_x = x;
	m_y = y;
	m_nWidth = nWidth;
	m_nHeight = nHeight;
	m_Normal.Load(g_Globals.m_hInstance, pDC, szNormal, "BACKGROUND_ACT");
	m_MouseOver.Load(g_Globals.m_hInstance, pDC, szMouseOver, "BACKGROUND_ACT");
}

BEGIN_MESSAGE_MAP(CPicButton, CButton)
	ON_WM_QUERYNEWPALETTE()
	ON_WM_PALETTECHANGED()
	ON_WM_MOUSEMOVE()
	ON_WM_SETFOCUS()
END_MESSAGE_MAP()

void CPicButton::Draw(CDC *pDC, int x, int y, UINT nState)
{
	if (nState & ODS_FOCUS)
		m_MouseOver.Draw(pDC, x, y);
	else
		m_Normal.Draw(pDC, x, y);
}

void CPicButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CDC *pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect rc = lpDrawItemStruct->rcItem;
	Draw(pDC, rc.left, rc.top, lpDrawItemStruct->itemState);
}

BOOL CPicButton::OnQueryNewPalette()
{
	CPaintDC dc(this);

	OutputDebugString("CPicButton::OnQueryNewPalette,");
	if (GetFocus() != this)
		m_Normal.SelectPalette(&dc, FALSE);
	else
		m_MouseOver.SelectPalette(&dc, FALSE);

	return CButton::OnQueryNewPalette();
}

// Nothing calls this one, either, and the body is a guess. CDC::RealizePalette
// (0x00404ab0) is in this object, and the import of InvalidateRect is after that
// of GetFocus: the mistake of CPsychoDlg::OnPaletteChanged gives the two.
void CPicButton::UpdatePalette(CDC *pDC)
{
	if (pDC->RealizePalette)
		Invalidate();
}

void CPicButton::OnPaletteChanged(CWnd* pFocusWnd)
{
	CButton::OnPaletteChanged(pFocusWnd);
	if (pFocusWnd != this)
		OnQueryNewPalette();
}

void CPicButton::OnMouseMove(UINT nFlags, CPoint point)
{
	SetFocus();
}

void CPicButton::OnSetFocus(CWnd* pOldWnd)
{
	if (pOldWnd != this)
		PlayResSound("MOUSEOVER_WAV", FALSE);
	CButton::OnSetFocus(pOldWnd);
}
