// DynamicLight.h -- CDynamicLight, a light that the clients make.
//
// object.lto 0x100391e0 to 0x100394a0. The names of the functions and of the members are ours.

#ifndef __DYNAMICLIGHT_H__
#define __DYNAMICLIGHT_H__

#include "BaseClass.h"

// The size is 0x54.
class CDynamicLight : public CBaseClass
{
	public:

						CDynamicLight(DBYTE nType=OT_NORMAL);	// 0x10039250
		virtual			~CDynamicLight()	{}

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10039270
		virtual void	InitialUpdate(int nType);							// 0x10039290
};

#endif  // __DYNAMICLIGHT_H__
