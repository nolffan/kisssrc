// BaseStargrave.h -- CBaseStargrave, the base of the objects of the Stargrave boss.
//
// object.lto 0x10001000 to 0x10001140.

#ifndef __BASESTARGRAVE_H__
#define __BASESTARGRAVE_H__

#include "BaseClass.h"

// The size is 0x54.
class CBaseStargrave : public CBaseClass
{
	public:

						CBaseStargrave(DBYTE nType=OT_WORLDMODEL);	// 0x100010f0
		virtual			~CBaseStargrave();	// 0x10001130
};

#endif  // __BASESTARGRAVE_H__
