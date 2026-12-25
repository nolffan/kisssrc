// OrbitTrail.h -- a trail of polygons that goes around a line. Partial.
//
// The class (cshell.dll 0x2007a3d0 to 0x2007a9d0) belongs to another part: only
// what the effects use is here. The names are ours.

#ifndef __ORBITTRAIL_H__
#define __ORBITTRAIL_H__

#include "EffectPool.h"

// The size is 0xb8.
class OrbitTrail : public ActiveItem
{
	public:

						OrbitTrail();								// 0x2007a3d0
						~OrbitTrail();								// 0x2007a450

		virtual void	Init();										// 0x2007a490
		virtual void	Term();										// 0x2007a4b0

		void			Setup(HLOCALOBJ hObject, char *pSprite, DVector *pPos, DVector *pOffset, DVector *pDir,	// 0x2007a4c0
							float fRadius, float fRadiusSpeed, float fRadiusAccel, float fSpeed, float fAccel,
							float fAngle, float fAngleSpeed, float fAngleAccel, float fTime,
							float fFadeInStart, float fFadeInTime, float fFadeOutStart, float fFadeOutTime,
							float p19, float fSegmentLength, float fMaxLength, float fWidth);
		void			Update(float fTime);						// 0x2007a6a0
		bool			IsDone();									// 0x2007a970
		void			Clear();									// 0x2007a990
		void			GetPos(DVector *pPos)		{*pPos = m_vTrailPos;}	// 0x2005cb80

		DDWORD			m_Unknown10[36];
		DVector			m_vTrailPos;				// +0xa0
		DDWORD			m_Unknownac[3];
};

#endif  // __ORBITTRAIL_H__
