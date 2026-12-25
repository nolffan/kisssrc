// Fists.h -- the fists.
//
// object.lto 0x10056170 to 0x10056970. The names are ours.

#ifndef __FISTS_H__
#define __FISTS_H__

#include "PlayerWeapon.h"

// The size is 0x154.
class FistsWeapon : public PlayerWeapon
{
	public:

						FistsWeapon(CPlayerObj *pPlayer);		// 0x10056490

		virtual bool	Attack(WeaponAttack *pAttack);			// 0x10056500

		DBYTE			m_Unknown78[0xd8];
		int				m_nAttacks;			// +0x150
};

#endif  // __FISTS_H__
