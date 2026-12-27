// UniBoss.h -- the effects of the fight with the unipsycho boss: his fire, and the fire of the pipes.
//
// cshell.dll 0x20047f10 to 0x2004a4d0. The names are ours.

#ifndef __UNIBOSS_H__
#define __UNIBOSS_H__

#include "SfxMgr.h"
#include "EmitTracker.h"
#include "FirePillar.h"
#include "Interval.h"
#include "WheelTracker.h"

#define SFX_UNIBOSS			0x55

#define NUM_BOSS_PIPES		8

// What the message tells.
enum UniBossMessage
{
	UNIBOSS_POSITIONS		= 0,	// of the pipes and the center
	UNIBOSS_RIDER			= 1,
	UNIBOSS_PIPE			= 2,	// the object of a pipe
	UNIBOSS_CENTER			= 3,	// the object of the center
	UNIBOSS_EXPLODE			= 4
};

// The fire and the wheel of the boss. The size is 0xdc.
class BossRider : public ObjectEffect
{
	public:

						BossRider(ObjectRef &object);				// 0x20048680
						// The deleting destructor is at 0x20048850.
		virtual			~BossRider();								// 0x20048870
		virtual void	Update(float fTime);						// 0x20048da0
		virtual bool	IsDone();									// 0x20049480

		bool			Create(HMESSAGEREAD hMessage);				// 0x200489b0
		void			CreateWheel();								// 0x20048a40
		void			UpdateWheel();								// 0x20048c60
		bool			IsHurt();									// 0x20048d80
		void			AddHandFire(DVector *pPos, DVector *pHand, float fLeft);	// 0x20049230
		void			GetHeadPos(DVector *pPos, DRotation *pRot);	// 0x20049490
		void			GetNodePos(DVector *pPos, char *pNode);		// 0x200494f0

		EmitTracker		m_HeadTracker;				// +0x08
		EmitTracker		m_RightTracker;				// +0x30
		EmitTracker		m_LeftTracker;				// +0x58
		VelocityTracker	m_Velocity;					// +0x80
		WheelTracker	m_WheelTracker;				// +0x98
		ObjectRef		m_Wheel;					// +0xb0
		float			m_fWheelAngle;				// +0xb4
		DVector			m_vLeftHand;				// +0xb8
		DVector			m_vRightHand;				// +0xc4
		OwnerPtrList<Effect>	m_Fires;			// +0xd0
};

// The fire that comes out of a pipe. The size is 0x20.
class PipeFire : public ObjectEffect
{
	public:

						PipeFire(ObjectRef &object, int nPipe);		// 0x20049560
						// The deleting destructor is at 0x200495c0.
		virtual			~PipeFire();								// 0x200495e0
		virtual void	Update(float fTime);						// 0x20049660
		virtual bool	IsDone();									// 0x20049960

		bool			Create(HMESSAGEREAD hMessage);				// 0x200495f0

		bool			m_bOn;						// +0x08
		int				m_nPipe;					// +0x0c
		DVector			m_vDir;						// +0x10
		Interval		m_Time;						// +0x1c
};

// The fire and the explosion at the center. The size is 0x20.
class CenterFire : public ObjectEffect
{
	public:

						CenterFire(ObjectRef &object);				// 0x20049ac0
						// The deleting destructor is at 0x20049b30.
		virtual			~CenterFire();								// 0x20049b50
		virtual void	Update(float fTime);						// 0x20049c00
		virtual bool	IsDone();									// 0x2004a440

		bool			Create(HMESSAGEREAD hMessage);				// 0x20049bf0

		Interval		m_RingTime;					// +0x08
		Interval		m_FireTime;					// +0x0c
		ObjectRef		m_Ball;						// +0x10
		FirePillar		*m_pLowPillar;				// +0x14
		FirePillar		*m_pHighPillar;				// +0x18
		float			m_fBallTime;				// +0x1c
};

class UniBossCreator : public SfxCreator
{
	public:

						UniBossCreator()							// 0x20048010
		{
			m_Riders.Create(2);
			memset(m_pPipes, 0, sizeof(m_pPipes));
			m_pCenter = 0;
		}
						// ~UniBossCreator: 0x20047f50

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x200480b0
		virtual void	Update(float fTime);						// 0x20048550
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x20048480
		virtual void	Clear();									// 0x200485b0

		OwnerPtrList<BossRider>	m_Riders;			// +0x04, ~: 0x2004a450
		PipeFire		*m_pPipes[NUM_BOSS_PIPES];	// +0x10
		CenterFire		*m_pCenter;					// +0x30
};

#endif  // __UNIBOSS_H__
