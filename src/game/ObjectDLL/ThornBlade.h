// ThornBlade.h -- the sword of the Starbearer.
//
// object.lto 0x1005e040 to 0x1005ed50. The names are ours.

#ifndef __THORNBLADE_H__
#define __THORNBLADE_H__

#include "PlayerWeapon.h"

// The size is 0x15c.
class ThornBladeWeapon : public PlayerWeapon
{
	public:

						ThornBladeWeapon(CPlayerObj *pPlayer);	// 0x1005e360

		virtual bool	SelectReady(bool bSend);	// 0x1005a1b0
		virtual bool	Attack(WeaponAttack *pAttack);	// 0x1005e3c0
		virtual void	Update(float fTime);	// 0x1005e450

		void			Swing(float fTime);	// 0x1005e480
		bool			Hit(AimFrame aim, int nDepth);	// 0x1005e630

		bool		m_bSwing;		// +0x78
		float		m_fSwingLeft;		// +0x7c: seconds
		float		m_fNextStep;		// +0x80: seconds
		bool		m_bSide;		// +0x84: the direction of the swing
		float		m_fAngle;		// +0x88: degrees
		int		m_nHits;		// +0x8c
		CBaseClass		*m_pHits[MAX_SWING_HITS];		// +0x90: the objects that this swing hit
		bool		m_bWallSound;		// +0x158: this swing hit a wall
};

#endif  // __THORNBLADE_H__
