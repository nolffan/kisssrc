// Motion.h -- how a particle moves.
//
// cshell.dll 0x2006a2d0 to 0x2006bd70 and 0x2006bf10 to 0x2006bf40. The names
// are ours.

#ifndef __MOTION_H__
#define __MOTION_H__

#include "EffectObject.h"
#include "EffectPool.h"
#include "Rotation.h"

// Gives a point that moves. The motion follows the point.
typedef void (*MotionPathFn)(DVector *pPos);

// The size is 4.
class Motion
{
	public:

		virtual			~Motion();										// 0x2006bf10
		virtual void	Update(float fTime) = 0;
		virtual bool	IsDone() = 0;
		virtual void	GetPos(DVector *pPos, DRotation *pRot) = 0;		// not all motions give a rotation
		virtual bool	CanDelete()			{return true;}				// 0x2006a350
		virtual void	Release()			{}							// 0x2006a360: in place of a delete
};


// The arguments of a PoolFallMotion. The size is 0x54.
class PoolFallMotionInfo
{
	public:

						PoolFallMotionInfo();			// 0x2006a2d0

		DVector			m_vPos;						// +0x00
		DVector			m_vVel;						// +0x0c
		DVector			m_vAccel;					// +0x18: 0, -1200, 0
		float			m_fTime;					// +0x24
		DVector			m_vUnknown28[3];			// +0x28
		MotionPathFn	m_pfnPath;					// +0x4c
		void			*m_pPathUser;				// +0x50
};

// The arguments of a FallMotion: the same. The size is 0x54.
class FallMotionInfo
{
	public:

						FallMotionInfo();			// 0x2006a760

		DVector			m_vPos;						// +0x00
		DVector			m_vVel;						// +0x0c
		DVector			m_vAccel;					// +0x18: 0, -1200, 0
		float			m_fTime;					// +0x24
		DVector			m_vUnknown28[3];			// +0x28
		MotionPathFn	m_pfnPath;					// +0x4c
		void			*m_pPathUser;				// +0x50
};

// A motion with a constant acceleration, that also follows a point. The size is 0x68.
class PoolFallMotion : public Motion, public EffectItem
{
	public:

						PoolFallMotion();								// 0x2006a300
		virtual			~PoolFallMotion();								// 0x2006a390
		virtual void	Update(float fTime);							// 0x2006a510
		virtual bool	IsDone();										// 0x2006a720
		virtual void	GetPos(DVector *pPos, DRotation *pRot);			// 0x2006a740

		DVector			m_vPos;						// +0x10
		DVector			m_vVel;						// +0x1c
		DVector			m_vAccel;					// +0x28
		float			m_fTime;					// +0x34
		float			m_fLeft;					// +0x38
		DVector			m_vPath;					// +0x3c
		DVector			m_vLastPath;				// +0x48
		DVector			m_vPathStart;				// +0x54
		MotionPathFn	m_pfnPath;					// +0x60
		void			*m_pPathUser;				// +0x64
};

PoolFallMotion*	CreatePoolFallMotion(PoolFallMotionInfo *pInfo);			// 0x2006a3a0

// The same, but it is not for a pool. The size is 0x5c.
class FallMotion : public Motion
{
	public:

						FallMotion();									// 0x2006a790
		virtual			~FallMotion();									// 0x2006a7e0
		virtual void	Update(float fTime);							// 0x2006a8c0
		virtual bool	IsDone();										// 0x2006aad0
		virtual void	GetPos(DVector *pPos, DRotation *pRot);			// 0x2006aaf0

		DVector			m_vPos;						// +0x04
		DVector			m_vVel;						// +0x10
		DVector			m_vAccel;					// +0x1c
		float			m_fTime;					// +0x28
		float			m_fLeft;					// +0x2c
		DVector			m_vPath;					// +0x30
		DVector			m_vLastPath;				// +0x3c
		DVector			m_vPathStart;				// +0x48
		MotionPathFn	m_pfnPath;					// +0x54
		void			*m_pPathUser;				// +0x58
};

FallMotion*		CreateFallMotion(FallMotionInfo *pInfo);				// 0x2006a7f0


// Falls to a height and then ends. The size is 0x20.
class DropMotion : public Motion
{
	public:

						DropMotion(DVector *pPos, DVector *pVel, float fFloor);		// 0x2006ab10
		virtual			~DropMotion();									// 0x2006ab80
		virtual void	Update(float fTime);							// 0x2006ab90
		virtual bool	IsDone();										// 0x2006abf0
		virtual void	GetPos(DVector *pPos, DRotation *pRot);			// 0x2006ac20

		DVector			m_vPos;						// +0x04
		DVector			m_vVel;						// +0x10
		float			m_fFloor;					// +0x1c
};

// Bounces some times on the floor. The size is 0x24.
class BounceMotion : public DropMotion
{
	public:

						BounceMotion(DVector *pPos, DVector *pVel, float fFloor, int nBounces);	// 0x2006ac40
		virtual			~BounceMotion();								// 0x2006acb0
		virtual void	Update(float fTime);							// 0x2006acc0

		int				m_nBounces;					// +0x20: 0 to 10
};


// The arguments of a DriftMotion. The size is 0x40.
class DriftMotionInfo
{
	public:

						DriftMotionInfo();			// 0x2006ad20

		DVector			m_vCenter;					// +0x00
		DVector			m_vDrift;					// +0x0c
		DVector			m_vPos;						// +0x18
		DVector			m_vVel;						// +0x24
		DVector			m_vAccel;					// +0x30: 0, -1200, 0
		float			m_fTime;					// +0x3c
};

// An acceleration, a velocity, and a second velocity that does not change. The size is 0x3c.
class DriftMotion : public Motion
{
	public:

						DriftMotion();									// 0x2006ad50
		virtual			~DriftMotion();									// 0x2006adb0
		virtual void	Update(float fTime);							// 0x2006ae40
		virtual bool	IsDone();										// 0x2006af30
		virtual void	GetPos(DVector *pPos, DRotation *pRot);			// 0x2006af50

		DVector			m_vPos;						// +0x04
		DVector			m_vVel;						// +0x10
		DVector			m_vAccel;					// +0x1c
		DVector			m_vDrift;					// +0x28
		float			m_fTime;					// +0x34
		float			m_fLeft;					// +0x38
};

DriftMotion*	CreateDriftMotion(DriftMotionInfo *pInfo);				// 0x2006adc0


// The arguments of an ObjectMotion. The size is 4.
class ObjectMotionInfo
{
	public:

						ObjectMotionInfo();			// 0x2006af70

		ObjectRef		m_Object;					// +0x00
};

// Follows an object. It has the place of the object. The size is 8.
class ObjectMotion : public Motion
{
	public:

						ObjectMotion();									// 0x2006af80
		virtual			~ObjectMotion();								// 0x2006afb0
		virtual void	Update(float fTime);							// 0x2006b070
		virtual bool	IsDone();										// 0x2006b080: true when the object is gone
		virtual void	GetPos(DVector *pPos, DRotation *pRot);			// 0x2006b090

		void			ClearObject();									// 0x2006b0d0

		ObjectRef		m_Object;					// +0x04
};

ObjectMotion*	CreateObjectMotion(ObjectMotionInfo *pInfo);			// 0x2006b010


// The arguments of a BlendMotion. The size is 0x28.
class BlendMotionInfo
{
	public:

						BlendMotionInfo();			// 0x2006b330

		DVector			m_vPos;						// +0x00
		DVector			m_vVel;						// +0x0c
		DVector			m_vEndVel;					// +0x18
		float			m_fTime;					// +0x24: 1
};

// The velocity changes from one value to another. The size is 0x30.
class BlendMotion : public Motion
{
	public:

						BlendMotion();									// 0x2006b340
		virtual			~BlendMotion();									// 0x2006b370
		virtual void	Update(float fTime);							// 0x2006b400
		virtual bool	IsDone();										// 0x2006b490
		virtual void	GetPos(DVector *pPos, DRotation *pRot);			// 0x2006b4b0

		DVector			m_vPos;						// +0x04
		DVector			m_vVel;						// +0x10
		DVector			m_vEndVel;					// +0x1c
		float			m_fTime;					// +0x28
		float			m_fLeft;					// +0x2c
};

BlendMotion*	CreateBlendMotion(BlendMotionInfo *pInfo);				// 0x2006b380


// Stays at one place, and never ends. The size is 0x20.
class StaticMotion : public Motion
{
	public:

						StaticMotion();									// 0x2006b4d0
		virtual			~StaticMotion();								// 0x2006b510
		virtual void	Update(float fTime);							// 0x2006b580
		virtual bool	IsDone();										// 0x2006b590
		virtual void	GetPos(DVector *pPos, DRotation *pRot);			// 0x2006b5a0

		DVector			m_vPos;						// +0x04
		Rotation		m_Rot;						// +0x10
};

StaticMotion*	CreateStaticMotion(DVector *pPos, DRotation *pRot);		// 0x2006b520

// Stays at one place for a time. The size is 0x24.
class TimedMotion : public StaticMotion
{
	public:

						TimedMotion();									// 0x2006b5e0
		virtual			~TimedMotion();									// 0x2006b620
		virtual void	Update(float fTime);							// 0x2006b6c0
		virtual bool	IsDone();										// 0x2006b6e0

		float			m_fLeft;					// +0x20
};

TimedMotion*	CreateTimedMotion(DVector *pPos, DRotation *pRot, float fTime);	// 0x2006b630


// The arguments of a CenterMotion. The size is 0x40.
class CenterMotionInfo
{
	public:

						CenterMotionInfo();			// 0x2006b700

		DVector			m_vCenter;					// +0x00
		DVector			m_vDrift;					// +0x0c
		DVector			m_vPos;						// +0x18
		DVector			m_vVel;						// +0x24
		DVector			m_vAccel;					// +0x30: 0, -1200, 0
		float			m_fTime;					// +0x3c
};


// A DriftMotion that is relative to a center. The size is 0x54.
class CenterMotion : public Motion
{
	public:

						CenterMotion();									// 0x2006b730
		virtual			~CenterMotion();								// 0x2006b790
		virtual void	Update(float fTime);							// 0x2006b850
		virtual bool	IsDone();										// 0x2006b980
		virtual void	GetPos(DVector *pPos, DRotation *pRot);			// 0x2006b9a0

		DVector			m_vPos;						// +0x04
		DVector			m_vVel;						// +0x10
		DVector			m_vAccel;					// +0x1c
		DVector			m_vDrift;					// +0x28
		DVector			m_vOffset;					// +0x34
		DVector			m_vCenter;					// +0x40
		float			m_fTime;					// +0x4c
		float			m_fLeft;					// +0x50
};

CenterMotion*	CreateCenterMotion(CenterMotionInfo *pInfo);				// 0x2006b7a0


// Adds an offset to a motion. The offset goes to a point that another object
// owns. The size is 0x1c.
class OffsetMotion : public Motion
{
	public:

						OffsetMotion();									// 0x2006b9c0
		virtual			~OffsetMotion();								// 0x2006ba00
		virtual void	Update(float fTime);							// 0x2006ba60
		virtual bool	IsDone();										// 0x2006ba70
		virtual void	GetPos(DVector *pPos, DRotation *pRot);			// 0x2006ba80

		Motion			*m_pMotion;					// +0x04
		DVector			m_vOffset;					// +0x08
		DVector			*m_pTarget;					// +0x14
		float			m_fFraction;				// +0x18: 0 is the offset, 1 is the target
};

OffsetMotion*	CreateOffsetMotion(Motion *pMotion, DVector *pOffset, DVector *pTarget, float fFraction);	// 0x2006bb20


// The arguments of an AccelMotion. The size is 0x2c.
class AccelMotionInfo
{
	public:

						AccelMotionInfo();			// 0x2006bbb0

		DVector			m_vPos;						// +0x00
		DVector			m_vDir;						// +0x0c
		DVector			m_vAccel;					// +0x18
		float			m_fTime;					// +0x24
		float			m_fSpeed;					// +0x28
};

// The size is 0x34.
class AccelMotion : public Motion
{
	public:

						AccelMotion();									// 0x2006bbc0
		virtual			~AccelMotion();									// 0x2006bbf0
		virtual void	Update(float fTime);							// 0x2006bca0
		virtual bool	IsDone();										// 0x2006bd30
		virtual void	GetPos(DVector *pPos, DRotation *pRot);			// 0x2006bd50

		DVector			m_vPos;						// +0x04
		DVector			m_vVel;						// +0x10
		DVector			m_vAccel;					// +0x1c
		float			m_fTime;					// +0x28
		float			m_Unknown2c;				// +0x2c
		float			m_fLeft;					// +0x30
};

AccelMotion*	CreateAccelMotion(AccelMotionInfo *pInfo);				// 0x2006bc00

#endif  // __MOTION_H__
