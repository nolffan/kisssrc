// PolyStrip.h -- a strip of polygons, each a line of a line system (OT_LINESYSTEM).
//
// cshell.dll 0x200b36e0 to 0x200b6760. The effects make trails, cylinders and
// lightnings with it. The names are ours.

#ifndef __POLYSTRIP_H__
#define __POLYSTRIP_H__

#include "ClientGlobals.h"
#include "ShellParts.h"
#include "VecMath.h"

#ifndef __AIMFRAME_H__
#define __AIMFRAME_H__
// A position with a direction: AimFrame.h of the weapons. The size is 0x40.
struct AimFrame
{
				AimFrame()			{}
				AimFrame(DVector *pPos, DRotation *pRot)
	{
		g_pGameDE->GetRotationVectors(pRot, &m_vUp, &m_vRight, &m_vForward);
		m_vPos = *pPos;
		m_rRot = *(Rotation*)pRot;
	}

	DVector		m_vPos;				// +0x00
	Rotation	m_rRot;				// +0x0c
	DVector		m_vForward;			// +0x1c
	DVector		m_vRight;			// +0x28
	DVector		m_vUp;				// +0x34
};
#endif  // __AIMFRAME_H__

// Red, green, blue, alpha. The size is 0x10.
class StripColor
{
	public:

					StripColor()			{}

					// A colour that is more than 1 goes from 0 to 255.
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
	void		SetColor(const StripColor &color)				{m_Color = color;}

	DVector		m_vPos;				// +0x00
	DVector		m_vUV;				// +0x0c: the place of the texture. z is not known.
	StripColor	m_Color;			// +0x18
};

// The same data as a DELine. The size is 0xa4.
struct StripQuad
{
				StripQuad()							{m_dwFlags = 0;}
	void		operator=(const StripQuad &other)
				{
					m_dwFlags = other.m_dwFlags;
					m_Corners[0] = other.m_Corners[0];
					m_Corners[1] = other.m_Corners[1];
					m_Corners[2] = other.m_Corners[2];
					m_Corners[3] = other.m_Corners[3];
				}

	DDWORD		m_dwFlags;			// +0x00: 1 is usual
	StripVertex	m_Corners[4];		// +0x04: 0 and 1 are the start, 2 and 3 the end; 0 and 2 are one long side
};

// A line system. pSprite can be NULL.
inline HLOCALOBJ MakeLineSystem(DDWORD dwFlags, char *pSprite)
{
	ObjectCreateStruct create;
	INIT_OBJECTCREATESTRUCT(create);
	create.m_ObjectType = OT_LINESYSTEM;
	create.m_Flags = dwFlags | FLAG_VISIBLE;
	create.m_Flags2 = 0x10;
	if(pSprite)
	{
		create.m_Flags |= FLAG_LINESYSTEMSPRITE;
		strcpy(create.m_SkinName, pSprite);
	}
	return MakeObject(&create);
}

// Which corners a function moves.
enum
{
	CORNER_START0	= 0x01,
	CORNER_START1	= 0x02,
	CORNER_END0		= 0x04,
	CORNER_END1		= 0x08,
	CORNERS_START	= 0x03,
	CORNERS_END		= 0x0c,
	CORNERS_SIDE0	= 0x05,
	CORNERS_SIDE1	= 0x0a,
	CORNERS_ALL		= 0x0f
};

// One polygon of the strip. The size is 0xf4.
struct StripPoly : public StripQuad
{
				StripPoly();										// 0x200b5a10

	StripQuad*	Create(HLOCALOBJ hContainer);						// 0x200b5b40
	StripQuad*	Create(HLOCALOBJ hContainer, char *pSprite);		// 0x200b5d10
	void		Remove();											// 0x200b5d40
	void		MoveContainer();									// 0x200b5d80: to the camera, so that the engine draws it
	void		CalcSides();										// 0x200b5e60
	void		Shorten(int nCorners, float fDist);					// 0x200b6160: moves corners along the long sides
	void		ShortenStart(int nCorners, float fDist);			// 0x200b63a0: fDist is for the short side
	void		Widen(int nCorners, float fDist);					// 0x200b6420: moves corners along the start and the end
	void		Move(int nCorners, DVector *pMove);					// 0x200b6530
	void		SetSpriteFlags(DDWORD dwFlags);						// 0x200b6650
	DDWORD		GetSpriteFlags();									// 0x200b6670
	void		SetSpriteFrame(DDWORD nFrame);						// 0x200b6690
	DDWORD		GetSpriteFrame();									// 0x200b66b0
	void		SetSprite(char *pSprite);							// 0x200b66d0: of the polygon of the engine

	StripQuad	*m_pLine;			// +0xa4: the data of the engine
	ObjectRef	m_Container;		// +0xa8
	DVector		m_vSide[2];			// +0xac: the direction of the long sides
	DVector		m_vAcross[2];		// +0xc4: the direction of the start and of the end
	float		m_fLength[2];		// +0xdc: of the long sides
	float		m_fMidLength;		// +0xe4
	float		m_fShortLength;		// +0xe8
	float		m_fLongLength;		// +0xec
	int			m_nShortSide;		// +0xf0
};

// A circle or an ellipse in space, for AddCylinder. The size is 0x30.
struct StripRing
{
				StripRing()			{m_fAngle = 0.0f; m_fHeight = 10.0f; m_fWidth = 10.0f;}

	void		Set(DVector vPos, DVector vDir, float fHeight, float fWidth, float fAngle);	// 0x200b57b0
	void		Set(AimFrame frame, float fRadius, float fAngle);						// 0x200b58f0
	void		Set(AimFrame frame, float fHeight, float fWidth, float fAngle);			// 0x200b5950

	DVector		GetPoint(float fSin, float fCos)
				{
					return m_vUp * fSin * m_fHeight + (m_vRight * fCos * m_fWidth + m_vCenter);
				}

	DVector		m_vCenter;			// +0x00
	DVector		m_vUp;				// +0x0c
	float		m_fHeight;			// +0x18
	DVector		m_vRight;			// +0x1c
	float		m_fWidth;			// +0x28
	float		m_fAngle;			// +0x2c: degrees, where the ring starts
};

// The polygons of a strip. It owns them.
class StripPolyList
{
	public:

					StripPolyList()			{m_nMax = 0; m_nItems = 0; m_pItems = 0;}
					~StripPolyList()								// 0x200b59b0
					{
						for(int i=0; i < m_nItems; i++)
						{
							if(m_pItems[i])
							{
								delete m_pItems[i];
								m_pItems[i] = 0;
							}
						}
						m_nItems = 0;
						if(m_pItems)
						{
							delete[] m_pItems;
							m_pItems = 0;
						}
					}

		void SetSize(int nMax)
		{
			if(!m_nMax)
			{
				if(nMax < 1)
					nMax = 1;
				else if(nMax > 10000)
					nMax = 10000;
				m_nMax = nMax;
				if(m_pItems)
				{
					delete[] m_pItems;
					m_pItems = 0;
				}
				m_pItems = new StripPoly*[m_nMax];
				memset(m_pItems, 0, m_nMax * sizeof(StripPoly*));
				m_nItems = 0;
			}
			else
			{
				if(nMax < 1)
					nMax = 1;
				else if(nMax > 10000)
					nMax = 10000;
				m_nMax = nMax;
				StripPoly **pNew = new StripPoly*[m_nMax];
				memset(pNew, 0, m_nMax * sizeof(StripPoly*));

				int i = 0;
				while(i < m_nItems && i < m_nMax)
				{
					pNew[i] = m_pItems[i];
					i++;
				}
				if(m_pItems)
				{
					delete[] m_pItems;
					m_pItems = 0;
				}
				m_pItems = pNew;
				m_nItems = i;
			}
		}

		StripPoly*	Get(int i)
		{
			if(i >= 0 && i < m_nItems)
				return m_pItems[i];
			return 0;
		}

		int Find(StripPoly *pPoly)
		{
			for(int i=0; i < m_nItems; i++)
			{
				if(pPoly == m_pItems[i])
					return i;
			}
			return -1;
		}

		void Add(StripPoly *pPoly)
		{
			if(m_nItems < m_nMax)
			{
				m_pItems[m_nItems] = pPoly;
				m_nItems++;
			}
		}

		// RETAIL BUG: the loop starts with 0 and not with i. When i is not 0,
		// the list loses its first item.
		void Delete(int i)
		{
			if(i >= 0 && i < m_nItems)
			{
				if(m_pItems[i])
				{
					delete m_pItems[i];
					m_pItems[i] = 0;
				}
				for(int j=0; j < m_nItems-1; j++)
					m_pItems[j] = m_pItems[j+1];
				m_nItems--;
			}
		}

		// The last item goes to the place of the deleted item.
		void DeleteFast(int i)
		{
			if(i < m_nItems)
			{
				if(m_pItems[i])
				{
					delete m_pItems[i];
					m_pItems[i] = 0;
				}
				m_pItems[i] = m_pItems[m_nItems-1];
				m_nItems--;
			}
		}

		int			m_nMax;				// +0x00
		int			m_nItems;			// +0x04
		StripPoly	**m_pItems;			// +0x08
};

// The first bytes are a polygon: the next that AddPoly makes. The size is 0x140.
class PolyStrip : public StripPoly, public StripPolyList
{
	public:

						PolyStrip();										// 0x200b36e0: SetMax must follow
						PolyStrip(int nMax);								// 0x200b3770
						~PolyStrip();										// 0x200b3800

		void			SetMax(int nMax);									// 0x200b38a0
		void			Reset();											// 0x200b39f0: the lengths and the texture
		StripPoly*		AddPoly();											// 0x200b3a30
		StripPoly*		AddPoly(HLOCALOBJ hContainer);						// 0x200b3a60
		StripPoly*		AddPoly(char *pSprite);								// 0x200b3cd0
		StripPoly*		AddPoly(HLOCALOBJ hContainer, char *pSprite);		// 0x200b3d00
		void			SetSprite(char *pSprite);							// 0x200b3d30
		void			UpdateColors();										// 0x200b3d50
		void			UpdateGradient();									// 0x200b3d60
		void			Shorten(int nCorners, float fDist);					// 0x200b40f0
		void			ShortenStart(int nCorners, float fDist);			// 0x200b42b0
		void			ShortenStart(float fDist);							// 0x200b4330: can delete polygons
		void			Widen(int nCorners, float fDist);					// 0x200b43b0
		void			Move(int nCorners, DVector *pMove);					// 0x200b4400
		void			MoveContainers();									// 0x200b4450
		// m_nMax polygons between two rings.
		void			AddCylinder(StripRing *pStart, StripRing *pEnd);	// 0x200b4490
		// The same with a star of ten points. It needs room for ten polygons.
		void			AddStar(StripRing *pStart, StripRing *pEnd);		// 0x200b4c70
		StripPoly*		GetLast();											// 0x200b51d0
		StripPoly*		GetFirst();											// 0x200b51f0
		StripPoly*		GetPoly(int i);										// 0x200b5210
		StripQuad*		GetLine(int i);										// 0x200b5240
		void			DeletePoly(StripPoly *pPoly);						// 0x200b5260
		void			DeletePoly(int i);									// 0x200b5370
		void			DeleteAll();										// 0x200b5480
		void			Clear();											// 0x200b5510: DeleteAll and DeleteContainer
		void			SetContainer(ObjectRef container);					// 0x200b5530
		void			CreateContainer(char *pSprite);						// 0x200b5550
		void			DeleteContainer();									// 0x200b56f0
		void			Show(bool bShow);									// 0x200b5750
		void			SetColorMode(int nMode);							// 0x200b57a0

		HLOCALOBJ		m_hStrip;			// +0x100: the line system of the strip
		bool			m_bOwner;			// +0x104: the strip made m_hStrip
		DDWORD			m_dwObjectFlags;	// +0x108: for CreateContainer
		float			m_fTotal[2];		// +0x10c: the lengths of the two long sides
		float			m_fMidTotal;		// +0x114
		float			m_fShortTotal;		// +0x118
		float			m_fLongTotal;		// +0x11c
		int				m_nShortTotalSide;	// +0x120
		int				m_nMaxPolys;		// +0x124
		float			m_fU;				// +0x128: the place of the texture
		float			m_fV;				// +0x12c
		float			m_fScaleU;			// +0x130
		float			m_fScaleV;			// +0x134
		int				m_nColorMode;		// +0x138: 1 makes UpdateColors work
		char			*m_pSprite;			// +0x13c
};

#endif  // __POLYSTRIP_H__
