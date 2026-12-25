// NullObject.h -- CNullObject, an object without a function.
//
// object.lto 0x10049490 to 0x10049530. The names of the functions and of the members are ours.

#ifndef __NULLOBJECT_H__
#define __NULLOBJECT_H__

#include "BaseClass.h"

// The size is 0x54.
class CNullObject : public CBaseClass
{
	public:

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10049510
};

#endif  // __NULLOBJECT_H__
