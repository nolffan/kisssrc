// Lava.h -- CLava, a volume of lava.
//
// object.lto 0x100329c0 to 0x10032f50. The names of the functions and of the members are ours.

#ifndef __LAVA_H__
#define __LAVA_H__

#include "Volume.h"

// The size is 0x224.
class CLava : public CVolume
{
	public:

						CLava();			// 0x10032bb0
		virtual			~CLava();		// 0x10032c10

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10032c20

		virtual void	TouchObject(ContainerPhysics *pPhysics, float fTime);	// 0x10032d30
};

#endif  // __LAVA_H__
