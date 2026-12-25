// PolyStrip.h -- a strip of polygons, each with its own object (OT_LINESYSTEM). Partial.
//
// The class (cshell.dll 0x200b3770 to 0x200b5a00) belongs to another file: only
// what the effects use is here. The names are ours.

#ifndef __POLYSTRIP_H__
#define __POLYSTRIP_H__

#include "EffectObject.h"

// A corner of a polygon. The size is 0x28.
struct StripVertex
{
	DVector		m_vPos;				// +0x00
	float		m_U, m_V;			// +0x0c
	float		m_Unknown14;		// +0x14
	float		m_Color[4];			// +0x18: red, green, blue, alpha
};

// One polygon of the strip. The size is 0xf4.
struct StripPoly
{
	DDWORD		m_Unknown00[41];	// +0x00
	void		*m_pLine;			// +0xa4
	DDWORD		m_Unknowna8[13];	// +0xa8
	float		m_fLength[2];		// +0xdc
	float		m_fArea;			// +0xe4: 0 when the polygon is gone
	float		m_Unknowne8[2];		// +0xe8
	int			m_nLongSide;		// +0xf0
};

// The first bytes are a polygon: the next that AddPoly makes. The size is 0x140.
class PolyStrip
{
	public:

						PolyStrip(int nMax);								// 0x200b3770
						~PolyStrip();										// 0x200b3800

		StripPoly*		AddPoly(HLOCALOBJ hContainer, char *pSprite);		// 0x200b3d00
		StripPoly*		AddPoly(char *pSprite);								// 0x200b3cd0
		void			UpdateColors();										// 0x200b3d50
		void			Shorten(int nSides, float fDist);					// 0x200b40f0
		StripPoly*		GetFirst();											// 0x200b51f0
		void			DeletePoly(StripPoly *pPoly);						// 0x200b5260
		void			DeleteAll();										// 0x200b5480

		DDWORD			m_dwFlags;			// +0x00
		StripVertex		m_Corners[4];		// +0x04
		DDWORD			m_Unknowna4[20];	// +0xa4
		int				m_nMax;				// +0xf4
		int				m_nItems;			// +0xf8
		StripPoly		**m_pItems;			// +0xfc
		HLOCALOBJ		m_hContainer;		// +0x100
		DDWORD			m_Unknown104[15];	// +0x104
};

#endif  // __POLYSTRIP_H__
