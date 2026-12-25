// Twister.h -- the lightning weapon of the Celestial.
//
// object.lto 0x1005ed50 to 0x1005fbd0. The names are ours.

#ifndef __TWISTER_H__
#define __TWISTER_H__

#include "PlayerWeapon.h"
#include "SafeRef.h"

#define MAX_TWISTER_TARGETS	5

// An object in front of the player. The size is 0x20.
struct TwisterTarget
{
	DVector		m_vPos;				// +0x00
	float		m_fDist;			// +0x0c
	DVector		m_vDir;				// +0x10
	CBaseClass	*m_pObject;			// +0x1c
};

// The size is 0x144.
class TwisterWeapon : public PlayerWeapon
{
	public:

						TwisterWeapon(CPlayerObj *pPlayer);	// 0x1005f070

		virtual void	Unknown0();	// 0x1005f140
		virtual bool	Select(int nWeapon, bool bSend);	// 0x10055090
		virtual bool	SelectReady(bool bSend);	// 0x1005f160
		virtual bool	Attack(WeaponAttack *pAttack);	// 0x1005f1b0
		virtual void	StopAttack();	// 0x1005f1f0
		virtual void	Update(float fTime);	// 0x1005f200

		void			DamageTargets(float fTime);	// 0x1005f2a0
		void			ReleaseTargets();	// 0x1005fac0

		bool		m_bFire;		// +0x78
		bool		m_bFired;		// +0x79
		Timer		m_ShotTimer;		// +0x7c: each 0.5 seconds are one shot for the statistics
		TwisterTarget	m_Targets[MAX_TWISTER_TARGETS];		// +0x90: the nearest is the first
		SafeRef		m_hTargets[MAX_TWISTER_TARGETS];		// +0x130: the targets of the last update
};

#endif  // __TWISTER_H__
