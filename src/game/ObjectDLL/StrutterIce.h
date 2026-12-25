// StrutterIce.h -- CStrutterIce, who shoots its spikes with ice.
//
// object.lto 0x100a35f0 to 0x100a6930. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __STRUTTERICE_H__
#define __STRUTTERICE_H__

#include "BaseMonster.h"
#include "Sound.h"

#ifndef __STRUTTERSPECIAL_DEFINED__
#define __STRUTTERSPECIAL_DEFINED__

enum StrutterSpecial
{
	STSP_NONE,
	STSP_TAUNT			// (the name is ours)
};

#endif

// The size is 0x444.
class CStrutterIce : public CBaseMonster
{
	public:

						CStrutterIce(DBYTE nType=OT_MODEL);				// 0x100a3c40
						~CStrutterIce();								// 0x100a3e90

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100a42d0
		virtual void	InitialUpdate(int nType);					// 0x100a45e0
		virtual void	Update();									// 0x100a4440
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100a6470
		virtual void	ModelStringKey(void *pData);				// 0x100a44b0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100a6760
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100a6650
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x100a4810
		virtual void	Think()			{CBaseMonster::Think();}	// 0x10080ff0
		virtual void	Move()			{CBaseMonster::Move();}		// 0x1008ca60
		virtual void	InitAnims();								// 0x100a3f70
		virtual void	UpdateSpecial();							// 0x100a6540
		virtual void	Unknown45();								// 0x100a4ae0: the sound when it sees an enemy
		virtual void	Unknown47();								// 0x100a4b40: the sound of the death
		virtual void	PlayPainSound();							// 0x100a4b90
		virtual void	PlayAmbientSound();							// 0x100a4be0
		virtual void	Gib(DamageInfo *pDamage);					// 0x10079cf0
		virtual void	Unknown53();								// 0x100a5860: starts a shot
		virtual void	Unknown54();								// 0x100a5110: starts a hit
		virtual bool	CanShootEnemy();							// 0x100a5910
		virtual bool	CanHitEnemy();								// 0x100a18f0
		virtual void	SetDifficulty(int nDifficulty);				// 0x100a65a0
		virtual void	UpdateAI_Aggressive();						// 0x100a5c00
		virtual void	UpdateMovement_Aggressive();				// 0x100a2d70
		virtual void	UpdateAI_Dead();							// 0x1007b540
		virtual void	EndPain();									// 0x100a64a0

		void			PlayScrapeSound(bool bLeft);				// 0x100a4c30
		void			PlayStepSound(bool bLeft);					// 0x100a4cf0
		void			MeleeAttack();								// 0x100a4db0
		void			SetNextMove();								// 0x100a1930
		void			ShootSpike();								// 0x100a5140
		void			StartSpikes();								// 0x100a57d0
		void			ShowSpikes();								// 0x100a5820
		void			SetNextShot();								// 0x100a58e0
		void			StopAttack();								// 0x100a5970
		bool			IsBusy();									// 0x100a2300
		void			DoSpecialMove();							// 0x100a59d0
		void			StartSpecial(int nSpecial);					// 0x100a64c0

		DBYTE			m_bHitting;				// +0x2dc
		float			m_fNextShot;			// +0x2e0
		DBYTE			m_bAiming;				// +0x2e4
		DBYTE			m_bShooting;			// +0x2e5
		float			m_fNextSpike;			// +0x2e8
		float			m_fAttackRange;			// +0x2ec
		float			m_fNextMoveTime;		// +0x2f0: the next move to the side
		float			m_fSpecialEnd;			// +0x2f4
		int				m_nSpike;				// +0x2f8: the next spike that it shoots
		float			m_fYawRate;				// +0x2fc
		int				m_nSpecial;				// +0x300: a StrutterSpecial
		SoundPlayer		m_Sound;				// +0x304
};

#endif  // __STRUTTERICE_H__
