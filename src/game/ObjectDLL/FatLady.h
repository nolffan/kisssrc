// FatLady.h -- CFatLady, who throws gubs (CFatGub).
//
// object.lto 0x10080090 to 0x100832b0. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __FATLADY_H__
#define __FATLADY_H__

#include "BaseMonster.h"
#include "SafeRef.h"

void	LoadFatLadyData();						// 0x10080530

// The size is 0x2ec.
class CFatLady : public CBaseMonster
{
	public:

						CFatLady(DBYTE nType=OT_MODEL);					// 0x10080820
						~CFatLady();									// 0x100809e0

		DECLARE_GAMECLASS(CFatLady)										// 0x100801b0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10080e30
		virtual void	InitialUpdate(int nType);						// 0x100812a0
		virtual void	Update()			{CBaseMonster::Update();}	// 0x10064ce0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100691d0
		virtual void	ModelStringKey(void *pData);					// 0x10081000
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10083140
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100830d0
		virtual void	Unknown20(DamageInfo *pDamage);					// 0x10081300
		virtual void	Think()				{CBaseMonster::Think();}	// 0x10080ff0
		virtual void	Move()				{CBaseMonster::Move();}		// 0x1008ca60
		virtual void	InitAnims();									// 0x10080ad0
		virtual void	SetAnim(int nAnim, bool bLoop);				// 0x10081500
		virtual void	Unknown45();									// 0x10081550: the sound when it sees an enemy
		virtual void	Unknown47();									// 0x100815b0: the sound of the death
		virtual void	PlayPainSound();								// 0x10081600
		virtual void	PlayAmbientSound();								// 0x10081650
		virtual void	Gib(DamageInfo *pDamage);						// 0x10082a30
		virtual void	Unknown53();									// 0x10081be0: starts a throw
		virtual void	Unknown54();									// 0x100b01b0: starts a hit
		virtual bool	CanShootEnemy();								// 0x10081d90
		virtual bool	CanHitEnemy();									// 0x100819e0
		virtual void	SetDifficulty(int nDifficulty);					// 0x10082ff0
		virtual void	UpdateAI_Aggressive();							// 0x10081dd0
		virtual void	UpdateMovement_Aggressive();					// 0x100825a0
		virtual void	UpdateAI_Dead();								// 0x10082930
		virtual void	StartPain(DamageInfo *pDamage);					// 0x100830a0

		void			MeleeAttack();									// 0x100816a0
		void			CreateGub();									// 0x10081a10
		void			RemoveGub();									// 0x10081ba0
		void			ThrowGub();										// 0x10081c10
		void			SetNextShot();									// 0x10081d60

		float			m_fAttackRange;			// +0x2dc
		float			m_fNextShot;			// +0x2e0
		DBYTE			m_bAttacking;			// +0x2e4
		SafeRef			m_hGub;					// +0x2e8: the CFatGub in the hand
};

#endif  // __FATLADY_H__
