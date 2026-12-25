// BaseSpawner.h -- CBaseSpawner, which makes monsters. Not complete.
//
// object.lto 0x10093990, 0x100d4400 to 0x100d6000. The names of the members are ours.

#ifndef __BASESPAWNER_H__
#define __BASESPAWNER_H__

#include "BaseClass.h"

class CBaseSpawner : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(CBaseSpawner)			// 0x10093990

		void		OnMonsterDead(HOBJECT hObject);		// 0x10093df0
};

#endif  // __BASESPAWNER_H__
