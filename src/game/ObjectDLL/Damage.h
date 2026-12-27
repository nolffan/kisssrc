// Damage.h -- the data of a hit on an object. (The names are ours.)

#ifndef __DAMAGE_H__
#define __DAMAGE_H__

#include "cpp_server_de.h"

// CBaseClass::Unknown20 gets a pointer to this. The size is 0x34.
struct DamageInfo
{
				DamageInfo()						// 0x1008b4f0
	{
		m_vDir.x = m_vDir.y = m_vDir.z = 0.0f;
		m_vPos.x = m_vPos.y = m_vPos.z = 0.0f;
		m_fDamage = 0.0f;
		m_nType = 0;
		m_hInflictor = m_hAttacker = 0;
		m_Unknown28 = 0;
		m_bKillInvulnerable = false;
		m_Unknown30 = 0;
	}

	void		Clear()
	{
		m_vDir.x = m_vDir.y = m_vDir.z = 0.0f;
		m_vPos.x = m_vPos.y = m_vPos.z = 0.0f;
		m_nType = 0;
		m_hAttacker = 0;
		m_hInflictor = 0;
		m_Unknown28 = 0;
		m_bKillInvulnerable = false;
		m_Unknown30 = 0;
	}

	// The same, and the damage also.
	void		Reset()
	{
		m_vDir.x = m_vDir.y = m_vDir.z = 0.0f;
		m_vPos.x = m_vPos.y = m_vPos.z = 0.0f;
		m_fDamage = 0.0f;
		m_nType = 0;
		m_hInflictor = 0;
		m_hAttacker = 0;
		m_Unknown28 = 0;
		m_bKillInvulnerable = false;
		m_Unknown30 = 0;
	}

				DamageInfo(float fDamage, DVector &vDir, DVector &vPos, HOBJECT hInflictor, HOBJECT hAttacker,
					int n24, int n28)				// 0x1003af60
	{
		m_fDamage = fDamage;
		VEC_COPY(m_vDir, vDir);
		VEC_COPY(m_vPos, vPos);
		m_hInflictor = hInflictor;
		m_hAttacker = hAttacker;
		m_nType = n24;
		m_Unknown28 = n28;
		m_bKillInvulnerable = false;
		m_Unknown30 = 0;
	}

				DamageInfo(float fDamage, DVector &vDir, DVector &vPos, HOBJECT hInflictor, HOBJECT hAttacker,
					int n24, int n28, bool b2c, DDWORD n30=0)
	{
		m_fDamage = fDamage;
		m_vDir = vDir;
		m_vPos = vPos;
		m_hInflictor = hInflictor;
		m_hAttacker = hAttacker;
		m_nType = n24;
		m_Unknown28 = n28;
		m_bKillInvulnerable = b2c;
		m_Unknown30 = n30;
	}

				// The same, but with no copies of the vectors.
				DamageInfo(float fDamage, DVector *pDir, DVector *pPos, HOBJECT hInflictor, HOBJECT hAttacker,
					int n24, int n28, bool b2c=false, DDWORD n30=0)
	{
		m_fDamage = fDamage;
		m_vDir = *pDir;
		m_vPos = *pPos;
		m_hInflictor = hInflictor;
		m_hAttacker = hAttacker;
		m_nType = n24;
		m_Unknown28 = n28;
		m_bKillInvulnerable = b2c;
		m_Unknown30 = n30;
	}

				DamageInfo(HOBJECT hAttacker, HOBJECT hInflictor)
	{
		m_vDir.x = m_vDir.y = m_vDir.z = 0.0f;
		m_vPos.x = m_vPos.y = m_vPos.z = 0.0f;
		m_fDamage = 0.0f;
		m_hAttacker = hAttacker;
		m_hInflictor = hInflictor;
		m_nType = 0;
		m_Unknown28 = 0;
		m_bKillInvulnerable = false;
		m_Unknown30 = 0;
	}

	float		m_fDamage;			// +0x00
	DVector		m_vDir;				// +0x04
	DVector		m_vPos;				// +0x10
	HOBJECT		m_hInflictor;		// +0x1c: the projectile
	HOBJECT		m_hAttacker;		// +0x20: the owner of the projectile
	DDWORD		m_nType;			// +0x24
	DDWORD		m_Unknown28;		// +0x28
	bool		m_bKillInvulnerable;	// +0x2c
	DDWORD		m_Unknown30;		// +0x30
};

#endif  // __DAMAGE_H__
