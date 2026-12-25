// PolyStrip.h -- a strip of polygons, each with its own object (OT_LINESYSTEM). Partial.
//
// The class (cshell.dll 0x200b36e0 to 0x200b6760) belongs to another file: only
// what the effects use is here. The names are ours.

#ifndef __POLYSTRIP_H__
#define __POLYSTRIP_H__

#include "EffectObject.h"

// Red, green, blue, alpha. The size is 0x10.
class StripColor
{
	public:

					StripColor()			{}

					// A color that is more than 1 goes from 0 to 255.
					StripColor(float r, float g, float b, float a)		// 0x2004cf80
					{
						m_Color[0] = (r > 1.0f) ? r * (1.0f/255.0f) : r;
						m_Color[1] = (g > 1.0f) ? g * (1.0f/255.0f) : g;
						m_Color[2] = (b > 1.0f) ? b * (1.0f/255.0f) : b;
						m_Color[3] = a;
					}
		void		operator=(const StripColor &other)					// 0x2004d010
					{
						m_Color[0] = other.m_Color[0];
						m_Color[1] = other.m_Color[1];
						m_Color[2] = other.m_Color[2];
						m_Color[3] = other.m_Color[3];
					}
		void		Set(float r, float g, float b, float a)
					{
						m_Color[0] = r;
						m_Color[1] = g;
						m_Color[2] = b;
						m_Color[3] = a;
					}

		float		m_Color[4];
};

// A corner of a polygon. The size is 0x28.
struct StripVertex
{
				StripVertex()						{}				// 0x20005f30
	void		SetColor(float r, float g, float b, float a)	{m_Color.Set(r, g, b, a);}

	DVector		m_vPos;				// +0x00
	DVector		m_vUV;				// +0x0c: the place of the texture. z is not known.
	StripColor	m_Color;			// +0x18
};

// The same data as a DELine. The size is 0xa4.
struct StripQuad
{
	DDWORD		m_dwFlags;			// +0x00: 1 is usual
	StripVertex	m_Corners[4];		// +0x04: 0 and 1 are the start, 2 and 3 the end
};

// One polygon of the strip. The size is 0xf4.
struct StripPoly : public StripQuad
{
	StripQuad	*m_pLine;			// +0xa4: the data of the engine
	ObjectRef	m_Container;		// +0xa8
	DVector		m_vSide[2];			// +0xac
	DVector		m_vAcross[2];		// +0xc4
	float		m_fLength[2];		// +0xdc
	float		m_fArea;			// +0xe4: 0 when the polygon is gone
	float		m_fShortLength;		// +0xe8
	float		m_fLongLength;		// +0xec
	int			m_nShortSide;		// +0xf0
};

// The first bytes are a polygon: the next that AddPoly makes. The size is 0x140.
class PolyStrip : public StripPoly
{
	public:

						PolyStrip();										// 0x200b36e0: SetMax must follow
						PolyStrip(int nMax);								// 0x200b3770
						~PolyStrip();										// 0x200b3800

		void			SetMax(int nMax);									// 0x200b38a0
		StripPoly*		AddPoly(char *pSprite);								// 0x200b3cd0
		StripPoly*		AddPoly(HLOCALOBJ hContainer, char *pSprite);		// 0x200b3d00
		void			UpdateColors();										// 0x200b3d50
		void			Shorten(int nSides, float fDist);					// 0x200b40f0
		StripPoly*		GetFirst();											// 0x200b51f0
		StripPoly*		GetPoly(int i);										// 0x200b5210
		StripQuad*		GetLine(int i);										// 0x200b5240
		void			DeletePoly(StripPoly *pPoly);						// 0x200b5260
		void			DeleteAll();										// 0x200b5480
		void			Clear();											// 0x200b5510
		void			SetColorMode(int nMode);							// 0x200b57a0

		int				m_nMax;				// +0xf4
		int				m_nItems;			// +0xf8
		StripPoly		**m_pItems;			// +0xfc
		HLOCALOBJ		m_hStrip;			// +0x100
		bool			m_bOwner;			// +0x104
		DDWORD			m_dwObjectFlags;	// +0x108
		DDWORD			m_Unknown10c[10];	// +0x10c
		float			m_fScaleV;			// +0x134
		int				m_nColorMode;		// +0x138
		char			*m_pSprite;			// +0x13c
};

#endif  // __POLYSTRIP_H__
