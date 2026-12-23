// ----------------------------------------------------------------------- //
//
// MODULE  : PICBUTTON.H
//
// PURPOSE : A button that is a picture
//
// ----------------------------------------------------------------------- //

#ifndef __PICBUTTON_H__
#define __PICBUTTON_H__

#include "Pic.h"

class CPicButton : public CButton
{
public:
	CPicButton();
	~CPicButton();

	void	LoadPics(CDC *pDC, char *szNormal, char *szMouseOver, char *szUnused,
				int x, int y, int nWidth, int nHeight, CPalette *pPalette);
	void	LoadPics(CDC *pDC, char *szNormal, char *szMouseOver, char *szUnused,
				int x, int y, int nWidth, int nHeight);

protected:
	void	UpdatePalette(CDC *pDC);
	void	Draw(CDC *pDC, int x, int y, UINT nState);

	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);

	CPic	m_Normal;		// +0x3c
	CPic	m_MouseOver;	// +0x64
	CPic	m_Unused;		// +0x8c
	CDC		m_dcUnused;		// +0xb4
	int		m_x;			// +0xc4
	int		m_y;			// +0xc8
	int		m_nWidth;		// +0xcc
	int		m_nHeight;		// +0xd0

	afx_msg BOOL OnQueryNewPalette();
	afx_msg void OnPaletteChanged(CWnd* pFocusWnd);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	DECLARE_MESSAGE_MAP()
};

#endif  // __PICBUTTON_H__
