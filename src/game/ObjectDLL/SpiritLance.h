// SpiritLance.h -- the lance of the Beast King.
//
// object.lto 0x1005b550 to 0x1005c840. The names are ours.

#ifndef __SPIRITLANCE_H__
#define __SPIRITLANCE_H__

#include "PlayerWeapon.h"

// The size is 0x150.
class SpiritLanceWeapon : public PlayerWeapon
{
	public:

						SpiritLanceWeapon(CPlayerObj *pPlayer);	// 0x1005b8d0

		virtual bool	Attack(WeaponAttack *pAttack);	// 0x1005b990

		void			Fire(AimFrame *pAim, HOBJECT hIgnore);	// 0x1005b9d0
		void			Explode(DVector vPos, HOBJECT hIgnore);	// 0x1005c380

		DBYTE		m_Unknown78[8];		// +0x78
		float		m_Unknown80;		// +0x80
		DBYTE		m_Unknown84[0xc8];		// +0x84
		DDWORD		m_Unknown14c;		// +0x14c
};

#endif  // __SPIRITLANCE_H__
