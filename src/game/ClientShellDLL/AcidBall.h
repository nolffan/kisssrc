// AcidBall.h -- a ball of acid, with a trail of particles.
//
// cshell.dll 0x2003d6a0 to 0x2003df80. The names are ours.

#ifndef __ACIDBALL_H__
#define __ACIDBALL_H__

#include "SfxMgr.h"
#include "EmitTracker.h"
#include "Particle.h"

#define SFX_ACIDBALL		0x14

// The size is 0x68.
class AcidBall : public ObjectEffect
{
	public:

						AcidBall(ObjectRef &object);				// 0x2003d9c0
		virtual			~AcidBall();								// 0x2003dac0
		virtual void	Update(float fTime);						// 0x2003db70
		virtual bool	IsDone()			{return false;}			// 0x2003dd80

		void			AddAcid(DVector *pPos);						// 0x2003dd90
		void			Clear();									// 0x2003dea0

		HLOCALOBJ		m_hBall;						// +0x08
		bool			m_bFirst;					// +0x0c
		DVector			m_vPos;						// +0x10
		EmitTracker		m_Tracker;					// +0x1c
		VelocityTracker	m_Velocity;					// +0x44
		OwnerPtrList<Particle>	m_Particles;		// +0x5c, ~: 0x2003dee0
};

class AcidBallCreator : public SfxCreator
{
	public:

						AcidBallCreator()	{m_List.Create(128);}	// 0x2003d760

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2003d7f0
		virtual void	Update(float fTime);						// 0x2003d8e0
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x2003d910
		virtual void	Clear()			{m_List.DeleteAll();}		// 0x2003d980

		OwnerPtrList<AcidBall>	m_List;			// +0x04, ~: 0x2003df30
};

#endif  // __ACIDBALL_H__
