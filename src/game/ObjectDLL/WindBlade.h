// WindBlade.h -- the missile weapon.
//
// object.lto 0x10060590 to 0x100622a0. The names are ours.

#ifndef __WINDBLADE_H__
#define __WINDBLADE_H__

#include "BaseClass.h"
#include "PlayerWeapon.h"
#include "Timer.h"
#include "WeaponAttack.h"

// The size is 0x154.
class WindBladeWeapon : public PlayerWeapon
{
	public:

						WindBladeWeapon(CPlayerObj *pPlayer);	// 0x10060920

		virtual bool	Attack(WeaponAttack *pAttack);	// 0x10060a80

		DBYTE		m_Unknown78[0xc];		// +0x78
		float		m_Unknown84;		// +0x84
		DBYTE		m_Unknown88[0xc8];		// +0x88
		DDWORD		m_Unknown150;		// +0x150
};

// The missile. The size is 0xe4.
class windbladeProjectile_t : public CBaseClass
{
	public:

						windbladeProjectile_t();			// 0x10060ce0
		virtual			~windbladeProjectile_t();			// 0x10060d70

		DECLARE_GAMECLASS(windbladeProjectile_t)

		virtual void	InitialUpdate(int nType);							// 0x10061150
		virtual void	Update();											// 0x100611d0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);		// 0x10061340
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x100621b0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10062100

		ObjectRef		m_hOwner;			// +0x54
		AimFrame		m_Aim;				// +0x58
		bool			m_bExplode;			// +0x98: the destructor makes the explosion
		DVector			m_vPos;				// +0x9c: at the last update
		DVector			m_vDir;				// +0xa8: at the last update
		DVector			m_vStart;			// +0xb4
		Timer			m_SpeedTimer;		// +0xc0: until the maximum velocity
		PlayerWeapon	*m_pWeapon;			// +0xd4
		bool			m_bNearOwner;		// +0xd8: does not touch its owner
		float			m_fLastTime;		// +0xdc
		HSOUNDDE		m_hSound;			// +0xe0
};

#endif  // __WINDBLADE_H__
