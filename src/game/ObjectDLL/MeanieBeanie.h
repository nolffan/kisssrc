// MeanieBeanie.h -- CMeanieBeanie, who flies and throws pins (CMeaniePin).
//
// object.lto 0x1008f540 to 0x10092ca0. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __MEANIEBEANIE_H__
#define __MEANIEBEANIE_H__

#include "BaseMonster.h"

// The size is 0x300.
class CMeanieBeanie : public CBaseMonster
{
	public:

						CMeanieBeanie(DBYTE nType=OT_MODEL);			// 0x1008fc40
						~CMeanieBeanie();								// 0x1008fe40

		DECLARE_GAMECLASS(CMeanieBeanie)								// 0x1008f8c0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10090240
		virtual void	InitialUpdate(int nType);					// 0x100904e0
		virtual void	Update()		{CBaseMonster::Update();}	// 0x10064ce0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100691d0
		virtual void	ModelStringKey(void *pData);				// 0x10090440
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10092be0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10092b00
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x100909c0
		virtual void	Think()			{CBaseMonster::Think();}	// 0x10080ff0
		virtual void	Move()			{CBaseMonster::Move();}		// 0x1008ca60
		virtual void	InitAnims();								// 0x1008ff00
		virtual bool	DamageLimb(DamageInfo damage, float fMin, float fMinDead, int nChance, bool bGib);	// 0x100906e0
		virtual void	Unknown45();								// 0x10090bd0: the sound when it sees an enemy
		virtual void	Unknown47();								// 0x10090c30: the sound of the death
		virtual void	PlayPainSound();							// 0x10090c80
		virtual void	PlayAmbientSound();							// 0x10090cd0
		virtual void	Gib(DamageInfo *pDamage);					// 0x10079cf0
		virtual void	Unknown53();								// 0x100910e0: starts a shot
		virtual void	Unknown54();								// 0x10090d20: starts a hit
		virtual bool	CanShootEnemy();							// 0x10081d90
		virtual bool	CanHitEnemy();								// 0x100910a0
		virtual void	SetDifficulty(int nDifficulty);				// 0x10092840
		virtual void	UpdateAI_Aggressive();						// 0x100913a0
		virtual void	UpdateMovement_Aggressive();				// 0x10091a60
		virtual void	UpdateMovement_Dead();						// 0x10092000
		virtual void	UpdateMovement_Pain();						// 0x100ae150

		void			StartEffects();								// 0x10090670: the sound of the rotor
		void			StopEffects();								// 0x10090900
		void			MeleeAttack();								// 0x10090d50
		void			Shoot();									// 0x10091100
		void			SetNextShot(bool bSoon);					// 0x100912f0
		bool			IsEnemyHidden();							// 0x10091330
		void			Die(DamageInfo *pDamage);					// 0x100921a0
		void			FallEffects();								// 0x100921f0
		void			Fall();										// 0x100922b0
		void			SelectHeight();								// 0x10092390
		void			FlyToHeight(DVector *pVel);					// 0x100927e0
		bool			CanStrafe();								// 0x100928f0
		void			StartStrafe();								// 0x10092970
		void			StopStrafe();								// 0x100929c0
		void			SetNextStrafe();							// 0x100929e0
		void			Strafe(DVector *pVel);						// 0x10092a20
		void			UpdateStrafe();								// 0x10092ac0

		float			m_fAttackRange;			// +0x2dc
		float			m_fNextShot;			// +0x2e0
		DBYTE			m_bAttacking;			// +0x2e4
		float			m_fNextHeight;			// +0x2e8
		float			m_fHeight;				// +0x2ec: it goes to this height
		int				m_nStrafe;				// +0x2f0: 0 = no, 1 = to the right, 2 = to the left
		float			m_fNextStrafe;			// +0x2f4
		float			m_fStrafeEnd;			// +0x2f8
		DBYTE			m_bCanHit;				// +0x2fc: false if it has no foot
};

#endif  // __MEANIEBEANIE_H__
