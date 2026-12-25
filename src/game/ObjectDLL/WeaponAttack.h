// WeaponAttack.h -- the data of a shot.
//
// object.lto 0x10059df0 and 0x10059e10. ServerShell::OnMessage (0x100fe3a0)
// makes a WeaponAttack from MID_WEAPON_ATTACK. The names are ours.

#ifndef __WEAPONATTACK_H__
#define __WEAPONATTACK_H__

#include "cpp_server_de.h"
#include "Rotation.h"

extern ServerDE	*g_pServerDE;

// A position with a direction. The size is 0x40.
struct AimFrame
{
				AimFrame()			{}						// 0x10059df0
				AimFrame(DVector *pPos, DRotation *pRot)
	{
		g_pServerDE->GetRotationVectors(pRot, &m_vUp, &m_vRight, &m_vForward);
		m_vPos = *pPos;
		m_rRot = *(Rotation*)pRot;
	}
	void		Set(DVector *pPos, DRotation *pRot)
	{
		g_pServerDE->GetRotationVectors(pRot, &m_vUp, &m_vRight, &m_vForward);
		m_vPos = *pPos;
		m_rRot = *(Rotation*)pRot;
	}
	void		Save(HMESSAGEWRITE hWrite)
	{
		g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
		g_pServerDE->WriteToMessageRotation(hWrite, &m_rRot);
	}
	void		Load(HMESSAGEREAD hRead)
	{
		g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
		g_pServerDE->ReadFromMessageRotation(hRead, &m_rRot);
		g_pServerDE->GetRotationVectors(&m_rRot, &m_vUp, &m_vRight, &m_vForward);
	}
	void		Move(DVector vMove)	{m_vPos += vMove;}		// 0x10059e10

	DVector		m_vPos;				// +0x00
	Rotation	m_rRot;				// +0x0c
	DVector		m_vForward;			// +0x1c
	DVector		m_vRight;			// +0x28
	DVector		m_vUp;				// +0x34
};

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
