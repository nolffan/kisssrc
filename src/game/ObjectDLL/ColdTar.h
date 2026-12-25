// ColdTar.h -- CColdTar, a volume of cold tar. It hurts an object when the eyes are below the surface.
//
// object.lto 0x100318b0 to 0x10031da0. The names of the functions and of the members are ours.

#ifndef __COLDTAR_H__
#define __COLDTAR_H__

#include "Volume.h"

// The size is 0x224.
class CColdTar : public CVolume
{
	public:

						CColdTar();			// 0x10031aa0
		virtual			~CColdTar();		// 0x10031af0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10031b00

		virtual void	AffectPhysics(void *pData);		// 0x10031bf0
};

#endif  // __COLDTAR_H__
