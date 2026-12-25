// BaseMonster.h -- CBaseAI and CBaseMonster. Not complete: only what the objects of the levels use.

#ifndef __BASEMONSTER_H__
#define __BASEMONSTER_H__

#include "BaseClass.h"

class CBaseAI : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(CBaseAI)			// 0x1006b440
};

class CBaseMonster : public CBaseAI
{
	public:

		DECLARE_GAMECLASS(CBaseMonster)		// 0x1006d910
};

#endif  // __BASEMONSTER_H__
