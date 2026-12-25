// DamageInfo.h -- the data of a hit. CBaseClass::Unknown20 gets it. (The names are ours.)

#ifndef __DAMAGEINFO_H__
#define __DAMAGEINFO_H__

#include "cpp_server_de.h"

// The size is 0x34.
struct DamageInfo
{
	float		m_fDamage;			// +0x00
	DVector		m_vDir;				// +0x04
	DVector		m_vPos;				// +0x10
	HOBJECT		m_hObject;			// +0x1c: the object that hits
	HOBJECT		m_hOwner;			// +0x20
	DDWORD		m_nType;			// +0x24
	DDWORD		m_Unknown28;		// +0x28
	bool		m_bKillInvulnerable;	// +0x2c
	DDWORD		m_Unknown30;		// +0x30
};

extern DVector	g_vZero;			// 0x1016ddf8

#endif  // __DAMAGEINFO_H__
