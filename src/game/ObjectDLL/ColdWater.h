// ColdWater.h -- CColdWater, a volume of cold water.
//
// object.lto 0x10031db0 to 0x100320d0. The names of the functions and of the members are ours.

#ifndef __COLDWATER_H__
#define __COLDWATER_H__

#include "Volume.h"

// The size is 0x224.
class CColdWater : public CVolume
{
	public:

						CColdWater();			// 0x10031fa0
		virtual			~CColdWater();		// 0x10031ff0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10032000
};

#endif  // __COLDWATER_H__
