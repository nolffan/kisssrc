// Water.h -- CWater, a volume of water.
//
// object.lto 0x100365d0 to 0x10036980. The names of the functions and of the members are ours.

#ifndef __WATER_H__
#define __WATER_H__

#include "Volume.h"

// The size is 0x224.
class CWater : public CVolume
{
	public:

						CWater();			// 0x100367d0
		virtual			~CWater();		// 0x10036860

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10036870
};

#endif  // __WATER_H__
