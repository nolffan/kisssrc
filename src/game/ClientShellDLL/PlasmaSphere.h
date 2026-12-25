// PlasmaSphere.h -- a ball of rays that go in and out.
//
// cshell.dll 0x2007e900 to 0x2007fc70. The names are ours, but the name of the
// class comes from the counter of its ticks.

#ifndef __PLASMASPHERE_H__
#define __PLASMASPHERE_H__

#include "ClientGlobals.h"
#include "PolyStrip.h"

#define MAX_PLASMARAYS		42

// The size is 0xd8.
class PlasmaRay
{
	public:

						PlasmaRay()			{m_Quad.m_dwFlags = 0; m_hLine = 0; m_bTurned = false;}	// 0x2007ebc0
						~PlasmaRay()		{m_hLine = 0;}			// 0x2007ebd0

		void			Create(HLOCALOBJ hObject, DVector *pPos, float fLength, float fAlpha);	// 0x2007f7d0
		void			Place(DVector *pPos, float fLength, float fScale);	// 0x2007fa20
		void			PlaceTurned(DVector *pPos, float fLength);	// 0x2007fb50

		void			Update(DVector *pPos, float fTime, float fScale);

		HDELINE			m_hLine;					// +0x00
		StripQuad		m_Quad;						// +0x04
		float			m_fLength;					// +0xa8
		DVector			m_vDir;						// +0xac
		DVector			m_vTurnedDir;				// +0xb8
		bool			m_bTurned;					// +0xc4: m_vTurnedDir is the direction
		float			m_fHalfWidth;				// +0xc8
		float			m_fPulse;					// +0xcc: the length that changes
		float			m_fPhase;					// +0xd0: in the table of sines
		int				m_nSpeed;					// +0xd4

		StripQuad*		GetQuad()			{return &m_Quad;}
};

// The size is 0x23a0.
class PlasmaSphere
{
	public:

						PlasmaSphere();							// 0x2007eb70
						~PlasmaSphere();						// 0x2007ec10

		// nRays has no effect: there are always 20 rays.
		virtual void	Create(char *pSprite, DVector *pPos, int nRays, float fUnknown237c, float fLength, float fAlpha, int nUnknown);	// 0x2007ecc0
		virtual void	Clear();									// 0x2007eec0
		virtual void	Reset()										// 0x2007ebe0
		{
			m_fScale = 1.0f;
			m_hObject = 0;
			m_fAlpha = 0.95f;
			m_bNewAlpha = false;
		}
		virtual void	Update(DVector *pPos, float fTime);			// 0x2007ef20
		virtual void	Update(DVector *pPos, DRotation *pRot, float fTime);	// 0x2007f100

		bool			IsDone()
		{
			if(m_fAge >= m_Unknown237c)
				return true;
			return false;
		}
		float			GetFraction()		{return m_fAge / m_Unknown237c;}
		void			SetAlpha(float fAlpha)
		{
			if(fAlpha != m_fAlpha)
			{
				m_fAlpha = fAlpha;
				m_bNewAlpha = true;
			}
		}

		void			SetGridDirs(int nSteps);					// 0x2007f5d0
		void			SetIcosahedronDirs();						// 0x2007f690
		void			SetDodecahedronDirs();						// 0x2007f730

		PlasmaRay		m_Rays[MAX_PLASMARAYS];		// +0x0004
		HLOCALOBJ		m_hObject;					// +0x2374
		int				m_nRays;					// +0x2378
		float			m_Unknown237c;				// +0x237c
		float			m_fAge;						// +0x2380
		float			m_fLength;					// +0x2384
		float			m_fAlpha;					// +0x2388
		bool			m_bNewAlpha;				// +0x238c
		float			m_fScale;					// +0x2390
		DVector			m_vPos;						// +0x2394
};

// Makes a matrix. pPos can be NULL. It also corrects a bad rotation.
void	MakeMatrix(DVector *pPos, DRotation *pRot, DVector *pScale, float *pMatrix);	// 0x2007f380

#endif  // __PLASMASPHERE_H__
