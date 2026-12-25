// BossWalker.h -- BossWalker, which moves the body of a boss to a position.
//
// object.lto 0x10019a00 to 0x1001a370. The class has no name in the binary.
// All names are ours.

#ifndef __BOSSWALKER_H__
#define __BOSSWALKER_H__

#include "BaseClass.h"
#include "BossCommon.h"

// The size is 0x60.
class BossWalker
{
	public:

							BossWalker();							// 0x10019a00
		virtual				~BossWalker();

		static BossWalker*	Create(CBaseClass *pObject);						// 0x10019a70

		virtual void		Update(float fTime);								// 0x10019af0
		virtual bool		IsArrived();										// 0x10019ee0

		void				SetParams(float fSpeed, float fTurnRate, float fUnknown54, float fAccel);	// 0x10019ac0
		void				SetGravity(bool bGravity);							// 0x10019ae0
		void				SetGoal(DVector *pGoal);							// 0x10019ef0
		void				LookAt(DVector *pPos);								// 0x1001a100
		bool				IsOnGround();										// 0x1001a120
		void				Save(HMESSAGEWRITE hWrite);							// 0x1001a160
		void				Load(HMESSAGEREAD hRead);							// 0x1001a260

		CBaseClass			*m_pObject;				// +0x04
		bool				m_bTurnFirst;			// +0x08: the body turns, and then it moves
		DVector				m_vGoal;				// +0x0c
		DPlane				m_GoalPlane;			// +0x18: the body arrives when it is behind the plane
		Direction			m_vVel;					// +0x28
		float				m_fTime;				// +0x34
		bool				m_bArrived;				// +0x38
		bool				m_bLookAt;				// +0x39
		DVector				m_vLookAt;				// +0x3c
		bool				m_bGravity;				// +0x48
		float				m_fSpeed;				// +0x4c
		float				m_fTurnRate;			// +0x50: radians in one second
		float				m_fUnknown54;			// +0x54: for the distance that lets the body turn first
		float				m_fAccel;				// +0x58
		bool				m_bUnknown5c;			// +0x5c
};

#endif  // __BOSSWALKER_H__
