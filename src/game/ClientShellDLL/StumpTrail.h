// StumpTrail.h -- the fire behind a ball of fire of the stump.
//
// cshell.dll 0x200428e0 to 0x20043240. The names are ours.

#ifndef __STUMPTRAIL_H__
#define __STUMPTRAIL_H__

#include "SfxMgr.h"
#include "Canvas.h"
#include "EmitTracker.h"
#include "Particle.h"

#define SFX_STUMPTRAIL		0x0d

// The size is 0x68.
class StumpTrail : public ObjectEffect
{
	public:

						StumpTrail(ObjectRef &object);				// 0x20042c10
		virtual			~StumpTrail();								// 0x20042d80
		virtual void	Update(float fTime);						// 0x20042e30
		virtual bool	IsDone()			{return false;}			// 0x20042ff0

		void			AddFire(DVector *pPos, DVector *pDir, float fSpeed);	// 0x20043000
		void			Clear();									// 0x20043160

		HLOCALOBJ		m_hBall;					// +0x08
		bool			m_bFirst;					// +0x0c
		DVector			m_vPos;						// +0x10
		float			m_fSpeed;					// +0x1c
		DVector			m_vDir;						// +0x20
		float			m_fEmitDist;				// +0x2c
		EmitTracker		m_Tracker;					// +0x30
		Canvas			*m_pCanvas;					// +0x58: if "CanvasParticles" is on
		OwnerPtrList<Particle>	m_Particles;		// +0x5c: if it is off
};

class StumpTrailCreator : public SfxCreator
{
	public:

						StumpTrailCreator()	{m_List.Create(128);}	// 0x200429a0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20042a30
		virtual void	Update(float fTime);						// 0x20042b30
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x20042b60
		virtual void	Clear()			{m_List.DeleteAll();}		// 0x20042bd0

		OwnerPtrList<StumpTrail>	m_List;			// +0x04, ~: 0x200431f0
};

#endif  // __STUMPTRAIL_H__
