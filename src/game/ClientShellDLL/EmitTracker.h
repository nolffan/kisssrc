// EmitTracker.h -- tells where a moving object must leave a particle, and how fast it moves.
//
// cshell.dll 0x2007fc70 to 0x2007ff40 and 0x200802b0 to 0x200803d0. The names
// are ours.

#ifndef __EMITTRACKER_H__
#define __EMITTRACKER_H__

#include "GameEngine.h"
#include "Interval.h"

// Gives points at equal distances on the path of an object. The size is 0x28.
class EmitTracker
{
	public:

					EmitTracker();												// 0x2007fc70
					~EmitTracker();												// 0x2007fc90
		void		Init(DVector *pPos, float fDist, float fMinTime);			// 0x2007fca0
		void		Move(DVector *pPos, float fTime);							// 0x2007fd30
		// Gives the next point, its fraction of the way and the time that is left.
		bool		GetNext(DVector *pPos, float *pFraction, float *pTimeLeft);	// 0x2007fd90

		float		m_fDist;			// +0x00
		float		m_fDistSqr;			// +0x04
		float		m_fMinTime;			// +0x08
		DVector		m_vPos;				// +0x0c: of the last point
		DVector		m_vTarget;			// +0x18
		Interval	m_Time;				// +0x24
};

// The velocity of an object, from its positions. The size is 0x18.
class VelocityTracker
{
	public:

					VelocityTracker();							// 0x200802b0
		void		Init(DVector *pPos);						// 0x200802c0
		void		Update(DVector *pPos, float fTime);			// 0x200802f0
		void		GetVelocity(DVector *pVel);					// 0x200803b0

		DVector		m_vVel;				// +0x00
		DVector		m_vPos;				// +0x0c
};

#endif  // __EMITTRACKER_H__
