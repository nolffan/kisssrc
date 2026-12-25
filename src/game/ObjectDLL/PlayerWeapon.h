// PlayerWeapon.h -- the base class of the weapons of a player.
//
// object.lto 0x1005fbd0 to 0x10060590. The names are ours.

#ifndef __PLAYERWEAPON_H__
#define __PLAYERWEAPON_H__

#include "BaseClass.h"
#include "Damage.h"
#include "Timer.h"
#include "WeaponAttack.h"
#include "WeaponType.h"

class CPlayerObj;

// The sum of the damage that a shot with many rays does to one object. The size is 0x3c.
struct DamageEntry
{
	CBaseClass	*m_pObject;			// +0x00
	DamageInfo	m_Damage;			// +0x04
	int			m_nHits;			// +0x38
};

// The size is 0x0c.
class DamageList
{
	public:

					DamageList()	{m_nMax = m_nCount = 0;}
					~DamageList()	{delete[] m_pEntries;}

		void		SetSize(int nMax)	{m_pEntries = new DamageEntry[nMax]; m_nMax = nMax;}
		void		Clear();										// 0x10060250
		void		Add(CBaseClass *pObject, DamageInfo *pDamage);	// 0x100602e0
		void		Send();											// 0x100603a0

		int			m_nMax;				// +0x00
		int			m_nCount;			// +0x04
		DamageEntry	*m_pEntries;		// +0x08
};

// Counts the shots and the hits for the statistics of the level. The size is 0x18.
class ShotCounter
{
	public:

					ShotCounter();								// 0x10060420
		void		Reset();									// 0x10060440
		void		Start();									// 0x10060460
		void		Stop();										// 0x10060490
		void		AddShots(int nShots);						// 0x100604d0
		void		OnHit(CBaseClass *pObject);					// 0x100604f0
		void		AddHits(int nHits);							// 0x10060570

		float		m_fShots;			// +0x00
		float		m_fHits;			// +0x04
		bool		m_bOn;				// +0x08
		CBaseClass	*m_pHit;			// +0x0c
		bool		m_bHit;				// +0x10
		HOBJECT		m_hWorld;			// +0x14
};

// The size is 0x78.
class PlayerWeapon
{
	public:

						PlayerWeapon();							// 0x1005fbd0
						~PlayerWeapon()		{}					// 0x1005fc10

		virtual void	Unknown0()			{}					// slot 0: 0x1009c0e0
		virtual bool	Select(int nWeapon, bool bSend);		// slot 1: 0x1005fc50
		virtual bool	SelectReady(bool bSend);				// slot 2: 0x1005fc90
		virtual bool	Attack(WeaponAttack *pAttack);			// slot 3: 0x1005fcc0
		virtual void	StopAttack();							// slot 4: 0x1005fe30
		virtual void	Update(float fTime);					// slot 5: 0x1005fe40

		void			SetPlayer(CPlayerObj *pPlayer);			// 0x1005fc30
		bool			IsOutOfAmmo();							// 0x1005fe50
		CBaseClass*		Launch(CPlayerObj *pPlayer, WeaponAttack *pAttack, DBYTE nFlags);	// 0x1005fe90: LAUNCH_
		void			DoDamage(CBaseClass *pObject, DamageInfo *pDamage);	// 0x1005ff50
		void			AddChaosHeart(DamageInfo *pDamage);		// 0x10060060
		void			SetDamageList(int nMax);				// 0x100600a0
		int				UseAmmo(int nCount);					// 0x10060130
		int				GetAmmo();								// 0x10060170
		void			SendSelect(DBYTE nWeapon);				// 0x10060190

		CPlayerObj		*m_pPlayer;			// +0x04
		WeaponType		*m_pType;			// +0x08
		DDWORD			m_Unknown0c;
		int				m_Unknown10;
		int				m_Unknown14;
		bool			m_bDamageList;		// +0x18
		DamageList		m_DamageList;		// +0x1c
		ShotCounter		m_Counter;			// +0x28
		DDWORD			m_Unknown40;
		Timer			m_RefireTimer;		// +0x44
		DVector			m_Unknown58;		// from MID_WEAPON_ATTACK
		DVector			m_Unknown64;		// from MID_WEAPON_ATTACK
		bool			m_Unknown70;
		int				m_nSeed;			// +0x74: for the spread; the client has the same
};

// Sends the instant effect of an explosion.
void	SendExplosion(DBYTE nType, DVector vPos, DVector vNormal);	// 0x100601e0

extern bool		g_bFreeAmmo;							// 0x10156784
extern float	g_fShoulderplateMultiplier;				// 0x10133520

// Each function makes the projectile of a weapon.
CBaseClass*	LaunchZeroCannon(CPlayerObj *pPlayer, WeaponAttack *pAttack, DBYTE nFlags, HOBJECT hOwner);	// 0x100625c0
CBaseClass*	LaunchWindBlade(CPlayerObj *pPlayer, WeaponAttack *pAttack, DBYTE nFlags);		// 0x10060e90
CBaseClass*	LaunchStargaze(CPlayerObj *pPlayer, WeaponAttack *pAttack, DBYTE nFlags);		// 0x1005cf40
CBaseClass*	LaunchGalaxion(CPlayerObj *pPlayer, WeaponAttack *pAttack, DBYTE nFlags);		// 0x10057020

#endif  // __PLAYERWEAPON_H__
