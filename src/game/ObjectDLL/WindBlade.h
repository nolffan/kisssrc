// WindBlade.h -- the missile weapon.
//
// object.lto 0x10060590 to 0x100622a0. The names are ours.

#ifndef __WINDBLADE_H__
#define __WINDBLADE_H__

#include "PlayerWeapon.h"

// The size is 0x154.
class WindBladeWeapon : public PlayerWeapon
{
	public:

						WindBladeWeapon(CPlayerObj *pPlayer);	// 0x10060920

		virtual bool	Attack(WeaponAttack *pAttack);	// 0x10060a80

		DBYTE		m_Unknown78[0xc];		// +0x78
		float		m_Unknown84;		// +0x84
		DBYTE		m_Unknown88[0xc8];		// +0x88
		DDWORD		m_Unknown150;		// +0x150
};

#endif  // __WINDBLADE_H__
