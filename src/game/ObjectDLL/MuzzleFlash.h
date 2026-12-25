// MuzzleFlash.h -- CMuzzleFlash, the flash and the light of a gun of a monster.
//
// object.lto 0x100942d0 to 0x10094830. The names of the members are ours.

#ifndef __MUZZLEFLASH_H__
#define __MUZZLEFLASH_H__

#include "BaseClass.h"

// The size is 0x6c.
class CMuzzleFlash : public CBaseClass
{
	public:

						CMuzzleFlash(DBYTE nType=OT_MODEL) : CBaseClass(nType)	{}	// 0x10094340

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10094360
		virtual void	InitialUpdate(int nType);						// 0x10094420
		virtual void	Update();										// 0x100945d0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100947d0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10094770

		float			m_fStartTime;		// +0x54
		DVector			m_vAxis;			// +0x58
		float			m_fAngle;			// +0x64
		HOBJECT			m_hLight;			// +0x68
};

#endif  // __MUZZLEFLASH_H__
