// OrbitTrail.h -- a trail of polygons that goes around a line.
//
// cshell.dll 0x2007a3d0 to 0x2007a9d0. The names are ours. Only one effect
// (cshell.dll 0x2005c1f0) uses it.

#ifndef __ORBITTRAIL_H__
#define __ORBITTRAIL_H__

#include "EffectDecls.h"

// The size is 0xb8.
class OrbitTrail : public ActiveItem
{
	public:

						OrbitTrail()		{m_pTrail = new BeamTrail(64); Init();}		// 0x2007a3d0
						~OrbitTrail()		{Term(); if(m_pTrail) {delete m_pTrail; m_pTrail = 0;}}	// 0x2007a450

		virtual void	Init();										// 0x2007a490
		virtual void	Term();										// 0x2007a4b0

		// The point moves on the line in the direction pDir. fRadius and
		// fAngle change with a speed and an acceleration. It is not known what p19 does.
		void			Setup(HLOCALOBJ hObject, char *pSprite, DVector *pPos, DVector *pOffset, DVector *pDir,	// 0x2007a4c0
							float fRadius, float fRadiusSpeed, float fRadiusAccel, float fSpeed, float fAccel,
							float fAngle, float fAngleSpeed, float fAngleAccel, float fTime,
							float fFadeInStart, float fFadeInTime, float fFadeOutStart, float fFadeOutTime,
							float p19, float fSegmentLength, float fMaxLength, float fWidth);
		void			Update(float fTime);						// 0x2007a6a0
		bool			IsDone();									// 0x2007a970
		void			Clear();									// 0x2007a990

		DDWORD			m_Unknown10;
		HLOCALOBJ		m_hObject;					// +0x14: m_vPos is its position
		DVector			m_vPos;						// +0x18
		DVector			m_vOffset;					// +0x24
		float			m_fDist;					// +0x30: on the line
		float			m_fSpeed;					// +0x34
		float			m_fAccel;					// +0x38
		float			m_fRadius;					// +0x3c
		float			m_fRadiusSpeed;				// +0x40
		float			m_fRadiusAccel;				// +0x44
		float			m_fAngle;					// +0x48: radians
		float			m_fAngleSpeed;				// +0x4c
		float			m_fAngleAccel;				// +0x50
		float			m_fTime;					// +0x54
		float			m_fFadeInTime;				// +0x58
		float			m_fFadeInStart;				// +0x5c
		float			m_fFadeOutTime;				// +0x60
		float			m_fFadeOutStart;			// +0x64
		float			m_fWidth;					// +0x68
		DDWORD			m_Unknown6c[4];
		DVector			m_vForward;					// +0x7c
		DVector			m_vUp;						// +0x88
		DVector			m_vRight;					// +0x94
		void			GetPos(DVector *pPos)		{VEC_COPY(*pPos, m_vTrailPos);}	// 0x2005cb80

		DVector			m_vTrailPos;				// +0xa0
		BeamTrail		*m_pTrail;					// +0xac
		HLOCALOBJ		m_hSprite;					// +0xb0: no function makes it
		float			m_fAge;						// +0xb4
};

#endif  // __ORBITTRAIL_H__
