// WeaponAttack.h -- what a player's shot needs. Not complete.
//
// ServerShell::OnMessage (0x100fe3a0) makes it from MID_WEAPON_ATTACK. The names are ours.

#ifndef __WEAPONATTACK_H__
#define __WEAPONATTACK_H__

#include "cpp_server_de.h"

// A position with a direction. The size is 0x40.
struct AimFrame
{
	DVector		m_vPos;				// +0x00
	DRotation	m_rRot;				// +0x0c
	DVector		m_vForward;			// +0x1c
	DVector		m_vRight;			// +0x28
	DVector		m_vUp;				// +0x34
};

enum
{
	ATTACK_ALTERNATE	= 0x10,		// a word follows: PlayerWeapon +0x74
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

class PlayerWeapon
{
	public:

		virtual void	Destroy()=0;						// the real name is not known
		virtual void	Select(int nWeapon, int nUnused)=0;	// slot 1
		virtual void	SelectReady(int nUnused)=0;			// slot 2
		virtual void	Attack(WeaponAttack *pAttack)=0;	// slot 3
		virtual void	StopAttack()=0;						// slot 4

		DBYTE		m_Unknown04[0x54];
		DVector		m_Unknown58;
		DVector		m_Unknown64;
		DDWORD		m_Unknown70;
		int			m_Unknown74;
};

class PlayerInventory
{
	public:

		void			Add(int nItem, int nCount, int nUnused);	// 0x101025f0
};

class PlayerCamera
{
	public:

		void			Toggle(HCLIENT hClient);		// 0x100fc750: "Toggling debug camera..."
		void			FindTarget(HCLIENT hClient);	// 0x100fc8e0: "Reacquiring camera target..."
};

#endif  // __WEAPONATTACK_H__
