// BatSwarm.h -- bats that fly around an object. The user flags of the object are the number of the bats.
//
// cshell.dll 0x20071b70 to 0x20072ac0. The names are ours.

#ifndef __BATSWARM_H__
#define __BATSWARM_H__

#include "SfxMgr.h"
#include "EmitTracker.h"
#include "Rotation.h"

#define SFX_BATSWARM		0x51

#define MAX_BATS			100

// The size is 0x10.
class Bat
{
	public:

		ObjectRef		m_Object;					// +0x00
		float			m_fNextAnim;				// +0x04: the time until the animation starts again
		bool			m_bDead;					// +0x08
		float			m_fDeadTime;				// +0x0c
};

// The size is 0x66c.
class BatSwarm : public ObjectEffect
{
	public:

						BatSwarm(ObjectRef &object);				// 0x20071d30
						// The deleting destructor is at 0x20071e50.
		virtual			~BatSwarm();								// 0x20071e70
		virtual void	Update(float fTime);						// 0x20071fd0
		virtual bool	IsDone();									// 0x20072420

		bool			Read(HMESSAGEREAD hMessage);				// 0x20071f40
		void			PlaceBats(DVector *pPos);					// 0x20072090
		void			UpdateAnims(float fTime);					// 0x20072180
		void			KillBats(int nBats);						// 0x200721f0: until nBats are left
		void			DeleteDeadBats(float fTime);				// 0x200723a0
		void			AddBat(int i);								// 0x20072430
		void			PlaceBat(int i, DVector *pPos, DVector *pDir, Rotation *pRot);	// 0x20072600

		float			m_fAngle;					// +0x008: it grows with the time
		ObjectRef		m_Flare;					// +0x00c: nothing makes it
		Bat				m_Bats[MAX_BATS];			// +0x010
		int				m_nBats;					// +0x650
		VelocityTracker	m_Velocity;					// +0x654
};

// The constructor: 0x20072780
// The destructor: 0x20071bb0
// Create: 0x20072860
// Update: 0x20072950
// OnObjectRemove: 0x20072980
// Clear: 0x20072a00
typedef SfxObjectCreator<BatSwarm, 40> BatSwarmCreator;	// ~OwnerPtrList<BatSwarm>: 0x20072810

#endif  // __BATSWARM_H__
