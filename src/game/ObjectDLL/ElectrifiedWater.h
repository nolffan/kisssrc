// ElectrifiedWater.h -- CElectrifiedWater, a volume of water that hurts all objects in it.
//
// object.lto 0x100320e0 to 0x10032650. The names of the functions and of the members are ours.

#ifndef __ELECTRIFIEDWATER_H__
#define __ELECTRIFIEDWATER_H__

#include "Volume.h"

// The size is 0x224.
class CElectrifiedWater : public CVolume
{
	public:

						CElectrifiedWater();			// 0x100322d0
		virtual			~CElectrifiedWater();		// 0x10032320

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10032330

		virtual void	TouchObject(ContainerPhysics *pPhysics, float fTime);	// 0x10032430
};

#endif  // __ELECTRIFIEDWATER_H__
