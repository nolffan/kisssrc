// WeaponAttack.h -- the data of a shot.
//
// ServerShell::OnMessage (0x100fe3a0)
// makes a WeaponAttack from MID_WEAPON_ATTACK. The names are ours.

#ifndef __WEAPONATTACK_H__
#define __WEAPONATTACK_H__

#include "cpp_server_de.h"
#include "AimFrame.h"

enum
{
	LAUNCH_NOFLASH		= 0x04,		// no effect at the weapon
	LAUNCH_NOSTATS		= 0x08,		// do not count the shot
	ATTACK_ALTERNATE	= 0x10,		// a word follows: PlayerWeapon::m_nSeed
	ATTACK_VECTORS		= 0x20,		// two vectors follow: PlayerWeapon +0x58 and +0x64
	ATTACK_CHARGE		= 0x40,		// a word follows
	ATTACK_OBJECT		= 0x80		// the object that the player aims at follows
};

// The size is 0x48.
struct WeaponAttack
{
	AimFrame	m_Aim;				// +0x00
	DBYTE		m_nWeapon;			// +0x40
	DBYTE		m_nFlags;			// +0x41
	HOBJECT		m_hTarget;			// +0x44
};

#endif  // __WEAPONATTACK_H__
