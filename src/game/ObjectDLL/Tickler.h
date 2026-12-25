// Tickler.h -- CTickler, who flies, shoots a cone of energy and rams its enemy.
//
// object.lto 0x100aa430 to 0x100aeb50. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __TICKLER_H__
#define __TICKLER_H__

#include "BaseMonster.h"
#include "ViewCone.h"

// The size is 0x394.
class CTickler : public CBaseMonster
{
	public:

						CTickler(DBYTE nType=OT_MODEL);					// 0x100aac20
						~CTickler();									// 0x100aae80

		DECLARE_GAMECLASS(CTickler)										// 0x100aa550

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100ab2e0
		virtual void	InitialUpdate(int nType);					// 0x100ab720
		virtual void	Update();									// 0x100ab4a0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100abdd0
		virtual void	ModelStringKey(void *pData);				// 0x100ab680
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100ae9b0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100ae7e0
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x100abb60
		virtual void	Think()			{CBaseMonster::Think();}	// 0x10080ff0
		virtual void	Move()			{CBaseMonster::Move();}		// 0x1008ca60
		virtual void	InitAnims();								// 0x100aaf50
		virtual void	Unknown45();								// 0x100abe00: the sound when it sees an enemy
		virtual void	Unknown47();								// 0x100abe60: the sound of the death
		virtual void	PlayPainSound();							// 0x100abeb0
		virtual void	PlayAmbientSound();							// 0x100abf00
		virtual void	Gib(DamageInfo *pDamage);					// 0x100ab8b0
		virtual void	Unknown53();								// 0x100ac730: starts a shot
		virtual void	Unknown54();								// 0x100abf50: starts a hit
		virtual bool	CanShootEnemy();							// 0x100ace20
		virtual bool	CanHit(HOBJECT hObject);					// 0x100ac340
		virtual bool	CanHitEnemy();								// 0x100ac440
		virtual void	SetDifficulty(int nDifficulty);				// 0x100ae730
		virtual void	UpdateAI_Aggressive();						// 0x100ad1c0
		virtual void	UpdateMovement_Aggressive();				// 0x100ada70
		virtual void	UpdateAI_Dead()	{CBaseMonster::UpdateAI_Dead();}	// 0x100ae100
		virtual void	UpdateMovement_Dead();						// 0x10092000
		virtual void	UpdateMovement_Pain();						// 0x100ae150
		virtual void	StartPain(DamageInfo *pDamage);				// 0x100ae130

		void			MeleeAttack();								// 0x100abf80
		void			StopHit();									// 0x100ac470
		void			DamageByCone(HOBJECT hObject, float fTime);	// 0x100ac480
		void			UpdateCone();								// 0x100ac5f0: damages all that is in the cone
		void			UpdateAim();								// 0x100ac680
		void			Shoot();									// 0x100ac820
		void			SetNextShot(bool bShort);					// 0x100acdb0
		void			StopShot();									// 0x100acdf0
		bool			IsBusy();									// 0x100ace60
		void			SetNextCharge(bool bShort);					// 0x100acea0
		bool			CanCharge();								// 0x100acee0
		void			StartCharge();								// 0x100ad020
		void			Charge();									// 0x100ad050
		void			EndCharge();								// 0x100ad140
		void			ResetCharge();								// 0x100ad190
		void			StopAttacks(float fDamage);					// 0x100ae110
		void			SelectHeight();								// 0x100ae2e0
		void			FlyToHeight(DVector *pVel);					// 0x100927e0
		bool			IsEnemyHidden();							// 0x10091330

		float			m_fAttackRange;			// +0x2dc
		float			m_fNextShot;			// +0x2e0
		DBYTE			m_bAttacking;			// +0x2e4
		DBYTE			m_bShooting;			// +0x2e5
		float			m_fNextHeight;			// +0x2e8
		float			m_fHeight;				// +0x2ec
		float			m_fYawRate;				// +0x2f0: the turn rate when it does not shoot
		DVector			m_vAim;					// +0x2f4
		float			m_fShotTime;			// +0x300
		float			m_fNextAim;				// +0x304
		ViewCone		m_Cone;					// +0x308
		float			m_fConeEnd;				// +0x36c
		DBYTE			m_bCone;				// +0x370
		DBYTE			m_bCharging;			// +0x371
		DVector			m_vChargeDir;			// +0x374
		float			m_fChargeEnd;			// +0x380
		float			m_fChargeStart;			// +0x384
		DBYTE			m_bPreparing;			// +0x388: before the charge
		DBYTE			m_bChargeDone;			// +0x389
		float			m_fNextCharge;			// +0x38c
		DBYTE			m_bNear;				// +0x390: the charge started near the enemy
};

#endif  // __TICKLER_H__
