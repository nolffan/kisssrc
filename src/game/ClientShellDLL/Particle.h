// Particle.h -- a particle: a motion, a visual, and a trail of other particles.
//
// cshell.dll 0x2006bd70 to 0x2006c3a0. The names are ours.

#ifndef __PARTICLE_H__
#define __PARTICLE_H__

#include "Effect.h"
#include "EmitTracker.h"
#include "Motion.h"
#include "Visual.h"
#include "ParticleSpawn.h"

class Canvas;
class CanvasSprite;

// Makes other particles on the way of a particle. The size is 4.
class Trail
{
	public:

		virtual			~Trail();												// 0x2006bf70
		virtual void	Update(float fTime, DVector *pPos, DRotation *pRot) = 0;
		virtual bool	CanDelete()			{return true;}						// 0x2006bdf0
		virtual void	Release()			{}									// 0x2006be00: in place of a delete
};

// Leaves smoke. The size is 0x19c.
class SmokeTrail : public Trail
{
	public:

						SmokeTrail(DVector *pPos, float fTime, float fDist);	// 0x2006bd70
		// The destructor is at 0x2006be30.
		virtual void	Update(float fTime, DVector *pPos, DRotation *pRot);	// 0x2006beb0

		SmokeSpawn*		GetSmoke();												// 0x2006bea0

		EmitTracker		m_Tracker;					// +0x04
		SmokeSpawn		m_Smoke;					// +0x2c
};

// The size is 0x10.
class Particle : public Effect
{
	public:

						Particle();												// 0x2006bf80
		virtual			~Particle();											// 0x2006bfc0
		virtual void	Update(float fTime);									// 0x2006c080
		virtual bool	IsDone();												// 0x2006c120

		void			GetPos(DVector *pPos, DRotation *pRot);					// 0x2006c2f0

		Motion			*m_pMotion;					// +0x04
		Visual			*m_pVisual;					// +0x08
		Trail			*m_pTrail;					// +0x0c
};

template<class T>
inline void ReleasePart(T* &pPart)
{
	if(pPart)
	{
		if(pPart->CanDelete() == true)
		{
			SAFE_DELETE(pPart);
		}
		else
		{
			pPart->Release();
			pPart = 0;
		}
	}
}

// Makes a particle. It owns the parts, and deletes them if it can not make it.
Particle*	CreateParticle(Motion *pMotion, Visual *pVisual, Trail *pTrail);		// 0x2006c190
// Uses pSprite if there is a canvas.
Particle*	CreateCanvasParticle(Motion *pMotion, Visual *pVisual, Trail *pTrail, Canvas *pCanvas, CanvasSprite *pSprite);	// 0x2006c310

#endif  // __PARTICLE_H__
