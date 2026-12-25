// Punisher.h -- the axe of the Demon.
//
// object.lto 0x10059e30 to 0x1005aad0. The names are ours.

#ifndef __PUNISHER_H__
#define __PUNISHER_H__

#include "PlayerWeapon.h"

// The size is 0x15c.
class PunisherWeapon : public PlayerWeapon
{
	public:

						PunisherWeapon(CPlayerObj *pPlayer);	// 0x1005a150

		virtual bool	SelectReady(bool bSend);	// 0x1005a1b0
		virtual bool	Attack(WeaponAttack *pAttack);	// 0x1005a1d0
		virtual void	Update(float fTime);	// 0x1005a230

		void			Swing(float fTime);	// 0x1005a260
		bool			Hit(AimFrame aim, int nDepth);	// 0x1005a3f0

		bool		m_bSwing;		// +0x78
		float		m_fSwingLeft;		// +0x7c: seconds
		float		m_fNextStep;		// +0x80: seconds
		bool		m_bSide;		// +0x84: the direction of the swing
		float		m_fAngle;		// +0x88: degrees
		int		m_nHits;		// +0x8c
		CBaseClass		*m_pHits[MAX_SWING_HITS];		// +0x90: the objects that this swing hit
		bool		m_bWallSound;		// +0x158: this swing hit a wall
};

#endif  // __PUNISHER_H__
