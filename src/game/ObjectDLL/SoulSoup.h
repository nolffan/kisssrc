// SoulSoup.h -- CSoulSoup, a volume of souls.
//
// object.lto 0x10033620 to 0x10033960. The names of the functions and of the members are ours.

#ifndef __SOULSOUP_H__
#define __SOULSOUP_H__

#include "Volume.h"

// The size is 0x224.
class CSoulSoup : public CVolume
{
	public:

						CSoulSoup();			// 0x10033810
		virtual			~CSoulSoup();		// 0x10033870

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10033880
};

#endif  // __SOULSOUP_H__
