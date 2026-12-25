// ZeroCannon.h -- the ice gun.
//
// object.lto 0x100622a0 to 0x100634e0. The names are ours.

#ifndef __ZEROCANNON_H__
#define __ZEROCANNON_H__

#include "PlayerWeapon.h"

// The size is 0x78.
class ZeroCannonWeapon : public PlayerWeapon
{
	public:

						ZeroCannonWeapon(CPlayerObj *pPlayer);	// 0x10062560

		virtual bool	Attack(WeaponAttack *pAttack);	// 0x1005cc80
};

#endif  // __ZEROCANNON_H__
