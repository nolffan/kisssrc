// Blood.h -- CBlood, a volume of blood.
//
// object.lto 0x10031100 to 0x10031460. The names of the functions and of the members are ours.

#ifndef __BLOOD_H__
#define __BLOOD_H__

#include "Volume.h"

// The size is 0x224.
class CBlood : public CVolume
{
	public:

						CBlood();			// 0x100312f0
		virtual			~CBlood();		// 0x10031350

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10031360
};

#endif  // __BLOOD_H__
