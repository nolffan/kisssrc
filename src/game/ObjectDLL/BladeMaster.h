// BladeMaster.h -- CBladeMaster, who throws discs (CBladeDisc) and jumps.
//
// object.lto 0x100788f0 to 0x1007c5b0. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __BLADEMASTER_H__
#define __BLADEMASTER_H__

#include "BaseMonster.h"
#include "JumpList.h"

// The size is 0x314.
class CBladeMaster : public CBaseMonster
{
	public:

						CBladeMaster(DBYTE nType=OT_MODEL);				// 0x10079020
						~CBladeMaster();								// 0x10079230

		DECLARE_GAMECLASS(CBladeMaster)									// 0x10078960

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10079650
		virtual void	InitialUpdate(int nType);					// 0x10079ac0
		virtual void	Update()		{CBaseMonster::Update();}	// 0x10064ce0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x1007a110
		virtual void	ModelStringKey(void *pData);				// 0x100797f0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1007c2a0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1007c160
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x10079e60
		virtual void	Think()			{CBaseMonster::Think();}	// 0x10080ff0
		virtual void	Move()			{CBaseMonster::Move();}		// 0x1008ca60
		virtual void	InitAnims();								// 0x100792f0
		virtual void	UpdateSpecial();							// 0x1007be30
		virtual void	Unknown45();								// 0x10079ba0: the sound when it sees an enemy
		virtual void	Unknown47();								// 0x10079c00: the sound of the death
		virtual void	PlayPainSound();							// 0x10079c50
		virtual void	PlayAmbientSound();							// 0x10079ca0
		virtual void	Gib(DamageInfo *pDamage);					// 0x10079cf0
		virtual void	Unknown53();								// 0x1007a690: starts a shot
		virtual void	Unknown54();								// 0x1007a320: starts a hit
		virtual bool	CanShootEnemy();							// 0x10081d90
		virtual void	SetDifficulty(int nDifficulty);				// 0x1007bd80
		virtual void	UpdateAI_Aggressive();						// 0x1007a940
		virtual void	UpdateMovement_Aggressive();				// 0x1007b190
		virtual void	UpdateAI_Dead();							// 0x1007b540

		void			MeleeAttack();								// 0x1007a350
		void			EndShot();									// 0x1007a750
		void			SetNextShot(bool bShort);					// 0x1007a770
		void			Shoot();									// 0x1007a7b0
		void			FindJumps(DVector *pPos, float fRadius, JumpList *pList);	// 0x1007b570
		bool			StartJump();								// 0x1007b7d0
		void			SetNextJump();								// 0x1007bd60

		float			m_fAttackRange;			// +0x2dc
		float			m_fNextShot;			// +0x2e0
		DBYTE			m_bAttacking;			// +0x2e4
		DBYTE			m_bShooting;			// +0x2e5
		float			m_fNextJump;			// +0x2e8
		float			m_fJumpEnd;				// +0x2ec
		float			m_Unknown2f0;			// +0x2f0
		DVector			m_vJumpTarget;			// +0x2f4
		float			m_fSameJumpTime;		// +0x300: before this time it does not jump to the same target again
		DBYTE			m_bDoubleJump;			// +0x304: it jumps again when it is at the target
		float			m_fLandAnimTime;		// +0x308
		DBYTE			m_bBackflip;			// +0x30c
		DBYTE			m_bLanded;				// +0x30d
		float			m_fLandEnd;				// +0x310
};

#endif  // __BLADEMASTER_H__
