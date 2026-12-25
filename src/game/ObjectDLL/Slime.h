// Slime.h -- CSlime, a volume of slime.
//
// object.lto 0x100332b0 to 0x10033610. The names of the functions and of the members are ours.

#ifndef __SLIME_H__
#define __SLIME_H__

#include "Volume.h"

// The size is 0x224.
class CSlime : public CVolume
{
	public:

						CSlime();			// 0x100334a0
		virtual			~CSlime();		// 0x10033500

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10033510
};

#endif  // __SLIME_H__
