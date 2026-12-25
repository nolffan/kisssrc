// Ribbon.h -- a strip of polygons that follows a part of a model, for example a claw or a blade.
//
// cshell.dll 0x2009b7c0 to 0x2009c980. The names are ours.

#ifndef __RIBBON_H__
#define __RIBBON_H__

#include "EffectDecls.h"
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

						Ribbon();									// 0x2009b7c0

		virtual bool	Create();									// slot 0: 0x2009b800
		virtual void	Remove();									// slot 1: 0x2009b9c0
		virtual void	Start();									// slot 2: 0x2009ba10
		virtual void	Stop();										// slot 3: 0x2009ba50: no new polygons
		virtual float	Update(float fTime) = 0;					// slot 4: 1 if the ribbon is gone
		virtual bool	IsActive();									// slot 5: 0x2009c2a0

		StripPoly*		AddQuad(DVector v1, DVector v2, DVector v3, DVector v4);	// 0x2009ba60
		void			ReadEdge();									// 0x2009bb00
		void			UpdatePolys();								// 0x2009bce0
		void			RemoveFirstPoint();							// 0x2009c1d0
		void			Show(bool bShow);							// 0x2009c240

		RibbonSource	*m_pSource;			// +0x04
		ObjectRef		m_hParent;			// +0x08: the ribbon moves with this object. It can be 0
		char			*m_pSprite;			// +0x0c
		float			m_fSpeed;			// +0x10
		bool			m_bActive;			// +0x14
		ObjectHandle	m_Object;			// +0x18
		DVector			m_vPos1;			// +0x1c: the ends of the edge
		DVector			m_vPos2;			// +0x28
		DVector			m_vLast1;			// +0x34: the ends in the last update
		DVector			m_vLast2;			// +0x40
		float			m_fForward[MAX_RIBBON_POLYS+1][2];	// +0x04c: the edges relative to m_hParent
		float			m_fRight[MAX_RIBBON_POLYS+1][2];	// +0x374
		float			m_fUp[MAX_RIBBON_POLYS+1][2];		// +0x69c
		int				m_nPoints;			// +0x9c4
		int				m_nEdges;			// +0x9c8: the calls of ReadEdge since the start
		bool			m_bEmit;			// +0x9cc
		PolyStrip		m_Strip;			// +0x9d0
		float			m_fLength;			// +0xb10
		DDWORD			m_Unknownb14;
};

// The full ribbon becomes shorter in m_fDuration seconds. The size is 0xb30.
class FadeRibbon : public Ribbon
{
	public:

		virtual void	Remove();									// slot 1: 0x2009c510
		virtual void	Start();									// slot 2: 0x2009c2b0
		virtual float	Update(float fTime);						// slot 4: 0x2009c2d0
		virtual bool	IsActive();									// slot 5: 0x2009c4f0

		float			m_fDuration;		// +0xb18
		Timer			m_Timer;			// +0xb1c
};

// Each part of the ribbon goes away after m_fLife seconds. The size is 0xcec.
class TimedRibbon : public Ribbon
{
	public:

						TimedRibbon();								// 0x2009c530

		virtual void	Start();									// slot 2: 0x2009c5b0
		virtual float	Update(float fTime);						// slot 4: 0x2009c610

		void			EndLife()		{m_LifeTimer.m_fLeft = 0.0001f;}	// 0x2009c970

		float			m_fLife;			// +0xb18
		float			m_fMinStep;			// +0xb1c: seconds between two edges
		float			m_fEmitTime;		// +0xb20: 0 = no limit
		Timer			m_LifeTimer;		// +0xb24
		Timer			m_EmitTimer;		// +0xb38
		bool			m_bShorten;			// +0xb4c
		float			m_fLastTime;		// +0xb50
		float			m_fTotal;			// +0xb54: the seconds of all parts
		float			m_fLeft;			// +0xb58
		float			m_fTimes[MAX_RIBBON_POLYS];		// +0xb5c
};

#endif  // __RIBBON_H__
