// Barrel.h -- CBarrel. Not complete: only what the bosses use.

#ifndef __BARREL_H__
#define __BARREL_H__

#include "BaseClass.h"

class CBarrel : public CBaseClass
{
	public:

		static CBarrel*	FromHandle(HOBJECT &hObject);	// 0x1003a4b0
};

#endif  // __BARREL_H__
