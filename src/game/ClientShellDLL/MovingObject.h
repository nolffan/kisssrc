// MovingObject.h -- an object of the client that moves with the physics.
//
// cshell.dll 0x200d7030 to 0x200d7420 (MovingObject) and 0x200b7ec0 to
// 0x200b8150 (BouncingObject). The names are ours.

#ifndef __MOVINGOBJECT_H__
#define __MOVINGOBJECT_H__

#include "ClientGlobals.h"
#include "ShellParts.h"

#define CLIENT_GRAVITY		(-1200.0f)

// The size is 0x34.
class MovingObject
{
	public:

						MovingObject();									// 0x200d7050
						~MovingObject();								// 0x200d70c0

		void			MoveTo(DVector *pPos, bool bTeleport);			// 0x200d70d0

		virtual void	Update(float fTime);							// slot 0: 0x200d7130
		virtual void	OnTouch(CollisionInfo *pInfo, float fForce);	// slot 1: 0x200d73e0
		virtual void	Reset()											// slot 2: 0x200d7090
		{
			m_fGravity = CLIENT_GRAVITY;
			m_bStopped = false;
			m_Unknown20 = false;
			m_fIdleTime = 0.0f;
			VEC_INIT(m_vTurnSpeed);
			VEC_INIT(m_vTurn);
			m_Unknown24 = 0.0f;
			m_Unknown2c = 0.0f;
		}

		void			SetMoving(MovingObject *pObject);				// 0x200d73d0: for the touch function

		ObjectRef		m_Object;					// +0x04
		DVector			m_vTurnSpeed;				// +0x08
		DVector			m_vTurn;					// +0x14
		bool			m_Unknown20;				// +0x20
		bool			m_bStopped;					// +0x21
		float			m_Unknown24;				// +0x24
		float			m_fGravity;					// +0x28
		float			m_Unknown2c;				// +0x2c
		float			m_fIdleTime;				// +0x30: the time that a small movement collects
};

// It turns back from a surface. The size is 0x3c.
class BouncingObject : public MovingObject
{
	public:

						BouncingObject();								// 0x200b7ec0
						~BouncingObject();								// 0x200b7f10

		virtual void	Update(float fTime);							// slot 0: 0x200b7f20
		virtual void	OnTouch(CollisionInfo *pInfo, float fForce);	// slot 1: 0x200b7f30
		virtual void	Reset()											// slot 2: 0x200502d0
		{
			m_fGravity = CLIENT_GRAVITY;
			m_bStopped = false;
			m_Unknown20 = false;
			m_fIdleTime = 0.0f;
			VEC_INIT(m_vTurnSpeed);
			VEC_INIT(m_vTurn);
			m_Unknown24 = 0.0f;
			m_Unknown2c = 0.0f;
			m_fBounce = 0.75f;
			m_bTouched = false;
		}

		float			m_fBounce;					// +0x34: the part of the speed that stays
		bool			m_bTouched;					// +0x38
};

#endif  // __MOVINGOBJECT_H__
