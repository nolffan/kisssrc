// FlyingDebris.h -- the parts of an object that breaks: they bounce and then fade.
//
// cshell.dll 0x2004fd50 to 0x20050a50. The names are ours.

#ifndef __FLYINGDEBRIS_H__
#define __FLYINGDEBRIS_H__

#include "SfxMgr.h"
#include "MovingObject.h"

#define SFX_DEBRIS			0x34

class GibTrail;

#define DEBRIS_TRAIL		0x03	// it leaves smoke
#define DEBRIS_BOUNCELOW	0x04	// 0.5
#define DEBRIS_BOUNCE		0x08	// 0.75. The bounce is 0 without these two
#define DEBRIS_MODEL		0x10	// the message gives the number of the model
#define DEBRIS_TEXTURE		0x20	// the skin is a line of TextureIndices.txt

// The size is 0x64.
class FlyingDebris : public BouncingObject, public ActiveItem
{
	public:

						FlyingDebris()								// 0x20050260
		{
			m_pTrail = 0;
			m_bDone = false;
			m_fTime = 0.0f;
			m_nFlags = 0;
			Reset();
		}
						~FlyingDebris()		{Clear();}				// 0x20050340

		virtual void	OnTouch(CollisionInfo *pInfo, float fForce);	// 0x20050850
		virtual void	UpdateDebris(float fTime);					// 0x20050740
		virtual bool	IsDone();									// 0x200507d0

		virtual void	Init()										// 0x20050310
		{
			m_pTrail = 0;
			m_bDone = false;
			m_fTime = 0.0f;
			m_nFlags = 0;
			Reset();
		}
		virtual void	Term()				{Clear();}				// 0x20050330

		void			Setup(int nType, char *pSkin, DVector *pPos, DVector *pDir, short nSpeed, float fScale, DBYTE nFlags, int nModel);	// 0x200503a0
		void			Clear();									// 0x200507f0

		bool			m_bDone;					// +0x4c
		float			m_fTime;					// +0x50
		float			m_fFadeTime;				// +0x54
		float			m_fEndTime;					// +0x58
		GibTrail		*m_pTrail;					// +0x5c
		DBYTE			m_nFlags;					// +0x60
};

class FlyingDebrisCreator : public PoolCreatorBase<FlyingDebris>
{
	public:

						FlyingDebrisCreator()	{m_pPool = new ActivePool<FlyingDebris>(128);}	// 0x2004fdc0
						~FlyingDebrisCreator()	{DeletePool();}		// 0x2004fef0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2004ff20
		virtual void	Update(float fTime);						// 0x200500a0
		// Clear: 0x200501e0
};

#endif  // __FLYINGDEBRIS_H__
