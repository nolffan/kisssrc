// BoilingTar.h -- CBoilingTar, a volume of hot tar. It hurts all objects in it, not only a player and a monster.
//
// object.lto 0x10031490 to 0x100317e0, and 0x10032430. The names of the functions and of the members are ours.

#ifndef __BOILINGTAR_H__
#define __BOILINGTAR_H__

#include "Volume.h"

// The size is 0x224.
class CBoilingTar : public CVolume
{
	public:

						CBoilingTar();			// 0x10031680
		virtual			~CBoilingTar();		// 0x100316e0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100316f0

		virtual void	TouchObject(ContainerPhysics *pPhysics, float fTime);	// 0x10032430
};

#endif  // __BOILINGTAR_H__
