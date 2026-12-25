// Grinder.h -- CGrinder, who shoots a beam all the time at its enemy.
//
// object.lto 0x10087f00 to 0x1008aba0. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __GRINDER_H__
#define __GRINDER_H__

#include "BaseMonster.h"
#include "Sound.h"

// The size is 0x430.
class CGrinder : public CBaseMonster
{
	public:

						CGrinder(DBYTE nType=OT_MODEL);					// 0x10088560
						~CGrinder();									// 0x10088780

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10088bb0
		virtual void	InitialUpdate(int nType);					// 0x10088fb0
		virtual void	Update();									// 0x10088d80
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100893a0
		virtual void	ModelStringKey(void *pData);				// 0x10088e70
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1008ab50
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1008aaa0
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x10089020
		virtual void	Think()			{CBaseMonster::Think();}	// 0x10080ff0
		virtual void	Move()			{CBaseMonster::Move();}		// 0x1008ca60
		virtual void	InitAnims();								// 0x10088850
		virtual void	Unknown45();								// 0x100893d0: the sound when it sees an enemy
		virtual void	Unknown47();								// 0x10089430: the sound of the death
		virtual void	PlayPainSound();							// 0x10089480
		virtual void	PlayAmbientSound();							// 0x100894d0
		virtual void	Unknown53()		{StartShot();}				// 0x10089560: starts a shot
		virtual void	Unknown54();								// 0x100693b0: starts a hit
		virtual bool	CanShoot(HOBJECT hObject);					// 0x10089bc0
		virtual bool	CanShootEnemy();							// 0x10089cb0
		virtual bool	CanHitEnemy();								// 0x10089520
		virtual void	SetDifficulty(int nDifficulty);				// 0x1008a940
		virtual void	UpdateAI_Aggressive();						// 0x10089d80
		virtual void	UpdateMovement_Aggressive();				// 0x1008a5a0
		virtual void	UpdateAI_Dead();							// 0x1008a9f0
		virtual void	StartPain(DamageInfo *pDamage)	{CBaseMonster::StartPain(pDamage);}	// 0x1008aa90

		void			StartShot();								// 0x10089570
		void			Shoot();									// 0x100895c0
		void			SetNextShot();								// 0x10089b90
		void			StopShot();									// 0x10089d00
		bool			IsBusy();									// 0x10089d50

		float			m_fAttackRange;			// +0x2dc
		float			m_fNextShot;			// +0x2e0
		DBYTE			m_bAttacking;			// +0x2e4
		DBYTE			m_bShooting;			// +0x2e5
		float			m_fNextBeam;			// +0x2e8: the beam hits each quarter of a second
		float			m_fNextCheck;			// +0x2ec
		SoundPlayer		m_Sound;				// +0x2f0
};

#endif  // __GRINDER_H__
