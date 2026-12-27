// Stargaze.h -- the star weapon of the Starbearer.
//
// object.lto 0x1005c840 to 0x1005e040. The names are ours.

#ifndef __STARGAZE_H__
#define __STARGAZE_H__

#include "BaseClass.h"
#include "PlayerWeapon.h"
#include "SafeRef.h"
#include "Timer.h"
#include "WeaponAttack.h"

// The size is 0x78.
class StargazeWeapon : public PlayerWeapon
{
	public:

						StargazeWeapon(CPlayerObj *pPlayer);	// 0x1005cbd0

		virtual bool	Attack(WeaponAttack *pAttack);	// 0x1005cc80
};

#define MAX_STARGAZE_TARGETS	20

// An object that the stars fall on. The size is 0x10.
struct StargazeTarget
{
				StargazeTarget()				// 0x1005ce80
	{
		m_bLate = false;
		m_bKeep = false;
		m_fDist = 99999.0f;
		m_fScale = 1.0f;
	}

	SafeRef		m_hObject;			// +0x00
	float		m_fDist;			// +0x04
	bool		m_bLate;			// +0x08: from the second search
	bool		m_bKeep;			// +0x09: the second search found it
	float		m_fScale;			// +0x0c: a factor for the damage
};

// The attack. The size is 0x210.
class stargazeProjectile_t : public CBaseClass
{
	public:

						stargazeProjectile_t();				// 0x1005cdf0
						~stargazeProjectile_t();	// 0x1005cee0

		DECLARE_GAMECLASS(stargazeProjectile_t)

		virtual void	Update();											// 0x1005d970
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1005df00
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1005de30

		void			FindTargets(bool bSecond);							// 0x1005d080

		AimFrame		m_Aim;				// +0x54
		Timer			m_Timer;			// +0x94
		PlayerWeapon	*m_pWeapon;			// +0xa8
		ObjectRef		m_hOwner;			// +0xac
		int				m_nSent;			// +0xb0: the objects in the message to the clients
		int				m_nTargets;			// +0xb4
		StargazeTarget	m_Targets[MAX_STARGAZE_TARGETS];	// +0xb8
		Timer			m_AimTimer;			// +0x1f8: until the second search
		float			m_fLastTime;		// +0x20c
};

#endif  // __STARGAZE_H__
