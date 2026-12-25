// BaseNightmareChild.h -- CBaseNightmareChild, the base of the parts of the Nightmare Child.
//
// object.lto 0x10008ab0 to 0x10008bf0. The name of the class is retail.

#ifndef __BASENIGHTMARECHILD_H__
#define __BASENIGHTMARECHILD_H__

#include "BaseClass.h"

// The size is 0x54.
class CBaseNightmareChild : public CBaseClass
{
	public:

						CBaseNightmareChild(DBYTE nType=OT_WORLDMODEL);	// 0x10008ba0
		virtual			~CBaseNightmareChild();	// 0x10008be0
};

#endif  // __BASENIGHTMARECHILD_H__
