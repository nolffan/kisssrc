// Galaxion.h -- the vortex weapon of the Celestial.
//
// object.lto 0x10056970 to 0x10058cc0. The names are ours.

#ifndef __GALAXION_H__
#define __GALAXION_H__

#include "PlayerWeapon.h"

// The size is 0x154.
class GalaxionWeapon : public PlayerWeapon
{
	public:

						GalaxionWeapon(CPlayerObj *pPlayer);	// 0x10056d00

		virtual bool	Attack(WeaponAttack *pAttack);	// 0x1005cc80

		DBYTE		m_Unknown78[0xc];		// +0x78
		float		m_Unknown84;		// +0x84
		DBYTE		m_Unknown88[0xc8];		// +0x88
		DDWORD		m_Unknown150;		// +0x150
};

#endif  // __GALAXION_H__
