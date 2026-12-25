// Damage.h -- the data of a hit on an object. (The names are ours.)

#ifndef __DAMAGE_H__
#define __DAMAGE_H__

#include "cpp_server_de.h"

// CBaseClass::Unknown20 gets a pointer to this. The size is 0x34.
struct DamageInfo
{
				DamageInfo(float fDamage, DVector vDir, DVector vPos, HOBJECT hInflictor, HOBJECT hAttacker,
					int n24, int n28, bool b2c=false, DDWORD n30=0)
	{
		m_fDamage = fDamage;
		m_vDir = vDir;
		m_vPos = vPos;
		m_hInflictor = hInflictor;
		m_hAttacker = hAttacker;
		m_Unknown24 = n24;
		m_Unknown28 = n28;
		m_Unknown2c = b2c;
		m_Unknown30 = n30;
	}

	float		m_fDamage;			// +0x00
	DVector		m_vDir;				// +0x04
	DVector		m_vPos;				// +0x10
	HOBJECT		m_hInflictor;		// +0x1c: the projectile
	HOBJECT		m_hAttacker;		// +0x20: the owner of the projectile
	int			m_Unknown24;		// +0x24
	int			m_Unknown28;		// +0x28
	bool		m_Unknown2c;		// +0x2c
	DDWORD		m_Unknown30;		// +0x30
};

#endif  // __DAMAGE_H__
