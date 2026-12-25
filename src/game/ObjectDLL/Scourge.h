// Scourge.h -- the whip.
//
// object.lto 0x1005aad0 to 0x1005b550. The names are ours.

#ifndef __SCOURGE_H__
#define __SCOURGE_H__

#include "PlayerWeapon.h"

// The size is 0x78.
class ScourgeWeapon : public PlayerWeapon
{
	public:

						ScourgeWeapon(CPlayerObj *pPlayer);	// 0x1005adf0

		virtual bool	Attack(WeaponAttack *pAttack);	// 0x1005ae70

		void			Lash(WeaponAttack *pAttack, HOBJECT hOwner);	// 0x1005aea0
};

#endif  // __SCOURGE_H__
