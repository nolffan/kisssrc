// QuickSand.h -- CQuickSand, a volume of quicksand. It hurts an object when the eyes are below the surface.
//
// object.lto 0x10032f60 to 0x100332a0, and 0x10031bf0. The names of the functions and of the members are ours.

#ifndef __QUICKSAND_H__
#define __QUICKSAND_H__

#include "Volume.h"

// The size is 0x224.
class CQuickSand : public CVolume
{
	public:

						CQuickSand();			// 0x10033150
		virtual			~CQuickSand();		// 0x100331a0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100331b0

		virtual void	AffectPhysics(void *pData);		// 0x10031bf0
};

#endif  // __QUICKSAND_H__
