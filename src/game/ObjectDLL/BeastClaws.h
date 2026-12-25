// BeastClaws.h -- the claws of the Beast King.
//
// object.lto 0x10053f40 to 0x10054c80. The names are ours.

#ifndef __BEASTCLAWS_H__
#define __BEASTCLAWS_H__

#include "PlayerWeapon.h"

#define MAX_CLAW_HITS	50

// The size is 0x15c.
class BeastClawsWeapon : public PlayerWeapon
{
	public:

						BeastClawsWeapon(CPlayerObj *pPlayer);	// 0x10054260

		virtual bool	SelectReady(bool bSend);				// 0x100542c0
		virtual bool	Attack(WeaponAttack *pAttack);			// 0x100542f0
		virtual void	Update(float fTime);					// 0x10054380

		void			Swing(float fTime);						// 0x100543b0
		bool			Hit(AimFrame aim, int nDepth);			// 0x10054560

		bool			m_bSwing;			// +0x78
		float			m_fSwingLeft;		// +0x7c: seconds
		float			m_fNextStep;		// +0x80: seconds
		bool			m_bSide;			// +0x84: the direction of the swing
		float			m_fAngle;			// +0x88: 30 to -30, or -30 to 30
		int				m_nHits;			// +0x8c
		CBaseClass		*m_pHits[MAX_CLAW_HITS];	// +0x90: the objects that this swing hit
		bool			m_bWallSound;		// +0x158: this swing hit a wall
};

#endif  // __BEASTCLAWS_H__
