// Starburst.h -- CStarburst, a projectile that follows its target.
//
// object.lto 0x10001aa0 to 0x10002120. The names are ours, but for the name of the class.

#ifndef __STARBURST_H__
#define __STARBURST_H__

#include "BaseClass.h"
#include "SafeRef.h"

// The size is 0x6c.
class CStarburst : public CBaseClass
{
	public:

						CStarburst();								// 0x10001ba0
		virtual			~CStarburst();								// 0x10001c70

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10001d00
		virtual void	InitialUpdate(int nType);					// 0x10001d30
		virtual void	Update();									// 0x10001d80
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x10001f20

		SafeRef			m_hOwner;				// +0x54
		SafeRef			m_hTarget;				// +0x58
		float			m_fSpeed;				// +0x5c
		float			m_fEndTime;				// +0x60
		float			m_fDamage;				// +0x64
		float			m_fLastTime;			// +0x68
};

#endif  // __STARBURST_H__
