// Stump.h -- CStump, who throws fireballs (CStumpFireball) and jumps on its enemy.
//
// object.lto 0x100a6930 to 0x100a9b90. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __STUMP_H__
#define __STUMP_H__

#include "BaseMonster.h"

// The size is 0x304.
class CStump : public CBaseMonster
{
	public:

						CStump(DBYTE nType=OT_MODEL);					// 0x100a70f0
						~CStump();										// 0x100a7320

		DECLARE_GAMECLASS(CStump)										// 0x100a69f0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100a7750
		virtual void	InitialUpdate(int nType);					// 0x100a7ab0
		virtual void	Update()		{CBaseMonster::Update();}	// 0x10064ce0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100a97d0
		virtual void	ModelStringKey(void *pData);				// 0x100a78c0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100a9a20
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100a9910
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x100a7d30
		virtual void	Think()			{CBaseMonster::Think();}	// 0x10080ff0
		virtual void	Move()			{CBaseMonster::Move();}		// 0x1008ca60
		virtual void	InitAnims();								// 0x100a73f0
		virtual void	SetAnim(int nAnim, bool bLoop)	{CBaseMonster::SetAnim(nAnim, bLoop);}	// 0x100a9820
		virtual void	Unknown45();								// 0x100a8030: the sound when it sees an enemy
		virtual void	Unknown47();								// 0x100a8090: the sound of the death
		virtual void	PlayPainSound();							// 0x100a80e0
		virtual void	PlayAmbientSound();							// 0x100a8130
		virtual void	Gib(DamageInfo *pDamage);					// 0x10079cf0
		virtual void	Unknown53();								// 0x100a88d0: starts a shot
		virtual void	Unknown54();								// 0x100a8500: starts a hit
		virtual bool	CanShootEnemy();							// 0x100a8940
		virtual bool	CanHitEnemy();								// 0x100a8540
		virtual void	SetDifficulty(int nDifficulty);				// 0x100a9840
		virtual void	UpdateAI_Aggressive();						// 0x100a8bd0
		virtual void	UpdateMovement_Aggressive();				// 0x100a9450
		virtual void	UpdateAI_Dead();							// 0x1007b540

		void			MeleeAttack();								// 0x100a8180
		void			SetNextHit();								// 0x100a8580
		void			Jump();										// 0x100a85b0
		bool			CanJump();									// 0x100a8630
		void			SetNextJump();								// 0x100a86f0
		void			StopJumps();								// 0x100a8720
		void			Shoot();									// 0x100a8750
		void			SetNextShot();								// 0x100a8910
		void			StopAttack();								// 0x100a8980
		void			DoSpecialMove();							// 0x100a89b0

		float			m_fNextShot;			// +0x2dc
		float			m_fNextHit;				// +0x2e0
		float			m_fNextJump;			// +0x2e4
		float			m_fAttackRange;			// +0x2e8
		float			m_fNextSpecial;			// +0x2ec
		float			m_Unknown2f0;			// +0x2f0
		DBYTE			m_bJumping;				// +0x2f4: it does a group of jumps
		DBYTE			m_bInAir;				// +0x2f5
		DBYTE			m_bJumpDone;			// +0x2f6: a jump hit the enemy, or it was the last jump
		int				m_nJumps;				// +0x2f8
		int				m_nMaxJumps;			// +0x2fc
		DBYTE			m_bShooting;			// +0x300
};

#endif  // __STUMP_H__
