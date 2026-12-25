// BossEffectBattlePoint.h -- CBossEffectBattlePoint, an effect on all clients in the battle with a boss.
//
// object.lto 0x100137c0 to 0x10013a80. The names are ours, but for the name of the class.

#ifndef __BOSSEFFECTBATTLEPOINT_H__
#define __BOSSEFFECTBATTLEPOINT_H__

#include "Boss.h"

// The size is 0x54.
class CBossEffectBattlePoint : public CBossEffect
{
	public:

						CBossEffectBattlePoint();					// 0x100138f0
		virtual			~CBossEffectBattlePoint();					// 0x10013930

		static CBossEffectBattlePoint*	Create(ObjectCreateStruct *pStruct);	// 0x100138a0
		static CBossEffectBattlePoint*	Spawn(DBYTE nEffect, DBYTE nVal);		// 0x10013940

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10021570
		virtual void	InitialUpdate(int nType);					// 0x100139a0
};

#endif  // __BOSSEFFECTBATTLEPOINT_H__
