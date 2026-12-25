// RotatingObject.h -- CRotatingObject, the base class of the brushes that turn.
//
// object.lto 0x1004b410 to 0x1004b510. The names of the functions and of the members are ours.

#ifndef __ROTATINGOBJECT_H__
#define __ROTATINGOBJECT_H__

#include "BaseClass.h"

// The size is 0x54.
class CRotatingObject : public CBaseClass
{
	public:

						CRotatingObject(DBYTE nType=OT_WORLDMODEL);	// 0x1004b480
		virtual			~CRotatingObject();						// 0x1004b4c0

		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1004b4f0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1004b4d0
};

#endif  // __ROTATINGOBJECT_H__
