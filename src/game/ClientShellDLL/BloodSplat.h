// BloodSplat.h -- a splash of blood that turns and becomes larger.
//
// cshell.dll 0x2005e1b0 to 0x2005eb70. The names are ours.

#ifndef __BLOODSPLAT_H__
#define __BLOODSPLAT_H__

#include "Random.h"
#include "SfxMgr.h"

#define SFX_BLOODSPLAT1		0x06
#define SFX_BLOODSPLAT2		0x07
#define SFX_BLOODSPLAT3		0x18

// The size is 0x38.
class BloodSplat : public ActiveItem
{
	public:

						BloodSplat()								// 0x2005e5e0
		{
			Init();
		}
						~BloodSplat();								// 0x2005e6c0

		virtual void	Init();										// 0x2005e650
		virtual void	Term();										// 0x2005e6b0

		void			Clear();									// 0x2005e6d0
		// Nothing calls it.
		void			Setup(DVector *pPos, DVector *pDir, DVector *pVel);	// 0x2005e6f0
		void			Update(float fTime);						// 0x2005e910
		bool			IsDone();									// 0x2005e190

		HLOCALOBJ		m_hObject;					// +0x10
		DVector			m_vVel;						// +0x14
		float			m_fTimeLeft;				// +0x20
		float			m_fDuration;				// +0x24
		float			m_fTurnSpeed;				// +0x28
		float			m_fEndScale;				// +0x2c
		DDWORD			m_Unknown30[2];
};

class BloodSplatCreator : public SfxTimedPoolCreator<BloodSplat>
{
	public:

						BloodSplatCreator()		{m_pPool = new ActivePool<BloodSplat>(32);}	// 0x2005e280
						~BloodSplatCreator()	{DeletePool();}		// 0x2005e3a0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2005e3d0
		// Update: 0x2005e4c0
		virtual void	OnObjectRemove(ObjectRef &object)	{}		// 0x2005e5c0
		virtual void	Clear()				{}						// 0x2005e5d0
};

inline void BloodSplat::Init()
{
	m_hObject = 0;
	m_fTimeLeft = 0.0f;
	m_fDuration = Random(0.4f, 1.0f);
	m_fTurnSpeed = Random(0.0f, 2.0f) * MATH_PI - MATH_PI;
	m_fEndScale = Random(1.5f, 3.0f);
}

#endif  // __BLOODSPLAT_H__
