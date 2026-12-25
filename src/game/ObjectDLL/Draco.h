// Draco.h -- the flame weapon of the Demon.
//
// object.lto 0x10054c80 to 0x10056170. The names are ours, but for
// dracoFlameFx_t.

#ifndef __DRACO_H__
#define __DRACO_H__

#include "PlayerWeapon.h"

// Gives the position and the direction of a weapon to its effect.
class AimSource
{
	public:

		virtual void	GetAim(DVector *pPos, DRotation *pRot)=0;
};

#define FLAME_NODES		25

// The size is 0x54.
struct FlameNode
{
	DVector		m_vPos;				// +0x00
	DVector		m_vDir;				// +0x0c: to the next node, length 1
	DVector		m_vRight;			// +0x18
	DVector		m_vUp;				// +0x24
	float		m_fLength;			// +0x30
	bool		m_bHit;				// +0x34: the flame hits the world here or before here
	float		m_fHitDist;			// +0x38
	DVector		m_vHitPos;			// +0x3c
	DVector		m_vHitNormal;		// +0x48
};

// The flame. The size is 0x1128.
class dracoFlameFx_t : public CBaseClass
{
	public:

						dracoFlameFx_t();					// 0x10055440
		virtual			~dracoFlameFx_t();					// 0x100554c0

		DECLARE_GAMECLASS(dracoFlameFx_t)

		virtual void	Update();							// 0x100555a0

		static dracoFlameFx_t*	Make(CPlayerObj *pPlayer);	// 0x100553d0
		void			SetSource(AimSource *pSource);		// 0x100554d0
		void			Start();							// 0x100554e0
		void			Stop();								// 0x10055590
		void			Remove();							// 0x10056160
		void			BuildPath(DVector vPos, DRotation rRot, bool bNew);	// 0x10055710
		void			DamageObjects(float fTime);			// 0x10055a90
		void			Unknown_1009c0e0();					// empty

		bool			m_bOn;				// +0x54
		CPlayerObj		*m_pPlayer;			// +0x58
		PlayerWeapon	*m_pWeapon;			// +0x5c
		AimSource		*m_pSource;			// +0x60
		DVector			m_vRight;			// +0x64
		float			m_fLength;			// +0x70
		FlameNode		*m_pPath;			// +0x74: one of m_Paths
		FlameNode		m_Paths[2][FLAME_NODES];	// +0x78, +0x8ac
		bool			m_bHit;				// +0x10e0
		DBYTE			m_Unknown10e1[0x4];
		DVector			m_vHitPos;			// +0x10e8
		DVector			m_vHitNormal;		// +0x10f4
		HPOLY			m_hHitPoly;			// +0x1100
		int				m_nHitNode;			// +0x1104
		float			m_fAngle;			// +0x1108: degrees
		bool			m_bRemove;			// +0x110c
		Timer			m_ShotTimer;		// +0x1110: each 0.5 seconds are one shot for the statistics
		float			m_fLastTime;		// +0x1124
};

// The size is 0x160.
class DracoWeapon : public PlayerWeapon, public AimSource
{
	public:

						DracoWeapon(CPlayerObj *pPlayer);	// 0x10055000

		virtual void	Unknown0();							// 0x10055070
		virtual bool	Select(int nWeapon, bool bSend);	// 0x10055090
		virtual bool	SelectReady(bool bSend);			// 0x100550c0
		virtual bool	Attack(WeaponAttack *pAttack);		// 0x10055120
		virtual void	StopAttack();						// 0x10055160
		virtual void	Update(float fTime);				// 0x10055180
		virtual void	GetAim(DVector *pPos, DRotation *pRot);		// 0x10055240

		bool			m_bFire;			// +0x7c
		DBYTE			m_Unknown80[8];
		float			m_fAmmo;			// +0x88: the ammo of the flame, less than one
		DBYTE			m_Unknown8c[0xd0];
		dracoFlameFx_t	*m_pFlame;			// +0x15c
};

#endif  // __DRACO_H__
