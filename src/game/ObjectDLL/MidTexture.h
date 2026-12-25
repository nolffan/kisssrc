// MidTexture.h -- MidTexture, a brush with a texture that has holes.
//
// object.lto 0x10049270 to 0x10049410. The names of the functions and of the members are ours.

#ifndef __MIDTEXTURE_H__
#define __MIDTEXTURE_H__

#include "BaseClass.h"

// The size is 0x54.
class MidTexture : public CBaseClass
{
	public:

						MidTexture(DBYTE nType=OT_WORLDMODEL);	// 0x100492e0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10049300
		virtual void	InitialUpdate(int nType);							// 0x10049380
};

#endif  // __MIDTEXTURE_H__
