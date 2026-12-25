// Stargaze.h -- the star weapon of the Starbearer.
//
// object.lto 0x1005c840 to 0x1005e040. The names are ours.

#ifndef __STARGAZE_H__
#define __STARGAZE_H__

#include "PlayerWeapon.h"

// The size is 0x78.
class StargazeWeapon : public PlayerWeapon
{
	public:

						StargazeWeapon(CPlayerObj *pPlayer);	// 0x1005cbd0

		virtual bool	Attack(WeaponAttack *pAttack);	// 0x1005cc80
};

#endif  // __STARGAZE_H__
