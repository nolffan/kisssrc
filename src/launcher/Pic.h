// ----------------------------------------------------------------------- //
//
// MODULE  : PIC.H
//
// PURPOSE : A bitmap with its palette
//
// ----------------------------------------------------------------------- //

#ifndef __PIC_H__
#define __PIC_H__

#define PIC_PALETTE_COLORS	236

class CPic : public CBitmap
{
public:
	CPic();
	~CPic();

	BOOL		SelectInto(CDC *pDC, CDC *pMemDC);
	void		Draw(CDC *pDC, int x, int y);
	void		Load(HINSTANCE hInstance, CDC *pDC, char *szBitmap, char *szPalette);
	void		Load(HINSTANCE hInstance, CDC *pDC, char *szBitmap, CPalette *pPalette);
	CPalette*	SelectPalette(CDC *pDC, BOOL bForceBackground);
	CPalette*	GetPalette()	{ return !m_bPalette ? NULL : &m_Palette; }

protected:
	BOOL		LoadPalette(HINSTANCE hInstance, char *szPalette);

	HBITMAP		m_hBitmap;		// +0x08: never set but to NULL
	int			m_nWidth;		// +0x0c
	int			m_nHeight;		// +0x10
	BOOL		m_bPalette;		// +0x14: m_Palette is loaded
	CPalette	m_Palette;		// +0x18
	DWORD		m_dwUnknown20;	// +0x20: no reference
	CPalette*	m_pPalette;		// +0x24: another picture's palette
};

#endif  // __PIC_H__
