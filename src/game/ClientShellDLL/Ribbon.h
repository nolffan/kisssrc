// Ribbon.h -- a strip of polygons that follows a part of a model. Partial.
//
// The classes (cshell.dll 0x2009b7c0 to 0x2009c980) belong to the weapons: only
// what the effects use is here. The names are ours.

#ifndef __RIBBON_H__
#define __RIBBON_H__

#include "PolyStrip.h"
#include "Timer.h"

#define MAX_RIBBON_POLYS	100

class Ribbon;

// Something that has ribbons: it gives the two ends of the edge.
class RibbonSource
{
	public:

		virtual void	GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2) = 0;	// slot 0
};

// The size is 0xb18.
class Ribbon
{
	public:

		virtual bool	Create();									// slot 0: 0x2009b800
		virtual void	Remove();									// slot 1: 0x2009b9c0
		virtual void	Start();									// slot 2: 0x2009ba10
		virtual void	Stop();										// slot 3: 0x2009ba50: no new polygons
		virtual float	Update(float fTime) = 0;					// slot 4: 1 if the ribbon is gone
		virtual bool	IsActive();									// slot 5: 0x2009c2a0

		RibbonSource	*m_pSource;			// +0x04
		HLOCALOBJ		m_hParent;			// +0x08
		char			*m_pSprite;			// +0x0c
		DDWORD			m_Unknown10[624];	// +0x10
		PolyStrip		m_Strip;			// +0x9d0
		float			m_fLength;			// +0xb10
		DDWORD			m_Unknownb14;
};

// Each part of the ribbon goes away after m_fLife seconds. The size is 0xcec.
class TimedRibbon : public Ribbon
{
	public:

						TimedRibbon();								// 0x2009c530

		virtual void	Start();									// slot 2: 0x2009c5b0
		virtual float	Update(float fTime);						// slot 4: 0x2009c610

		float			m_fLife;			// +0xb18
		float			m_fMinStep;			// +0xb1c
		float			m_fEmitTime;		// +0xb20
		Timer			m_LifeTimer;		// +0xb24
		Timer			m_EmitTimer;		// +0xb38
		bool			m_bShorten;			// +0xb4c
		float			m_fLastTime;		// +0xb50
		float			m_fTotal;			// +0xb54
		float			m_fLeft;			// +0xb58
		float			m_fTimes[MAX_RIBBON_POLYS];		// +0xb5c
};

#endif  // __RIBBON_H__
