// MagmaCannon.h -- the magma cannon.
//
// object.lto 0x10058cc0 to 0x10059e30. The names are ours.

#ifndef __MAGMACANNON_H__
#define __MAGMACANNON_H__

#include "PlayerWeapon.h"

// The size is 0x78.
class MagmaCannonWeapon : public PlayerWeapon
{
	public:

						MagmaCannonWeapon(CPlayerObj *pPlayer);	// 0x10059080

		virtual bool	Attack(WeaponAttack *pAttack);	// 0x100590f0

		void			Fire(CPlayerObj *pPlayer, WeaponAttack *pAttack, DBYTE nFlags, HOBJECT hIgnore);	// 0x10059580
};

#endif  // __MAGMACANNON_H__
