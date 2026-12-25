// Headless.h -- CHeadless, a monster without a head.
//
// object.lto 0x1008bb60 to 0x1008ede0. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __HEADLESS_H__
#define __HEADLESS_H__

#include "BaseMonster.h"

void	LoadHeadlessData();						// 0x1008bf80

// The size is 0x2f0.
class CHeadless : public CBaseMonster
{
	public:

						CHeadless(DBYTE nType=OT_MODEL);				// 0x1008c240
						~CHeadless();									// 0x1008c460

		DECLARE_GAMECLASS(CHeadless)									// 0x1008bc00

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1008c890
		virtual void	InitialUpdate(int nType);						// 0x1008ce70
		virtual void	Update()			{CBaseMonster::Update();}	// 0x10064ce0
		virtual void	ModelStringKey(void *pData);					// 0x1008cbf0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1008eb20
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1008ea60
		virtual void	Unknown20(DamageInfo *pDamage);					// 0x1008d300
		virtual void	Think()				{CBaseMonster::Think();}	// 0x10080ff0
		virtual void	Move()				{CBaseMonster::Move();}		// 0x1008ca60
		virtual void	InitAnims();									// 0x1008c530
		virtual bool	DamageLimb(DamageInfo damage, float fMin, float fMinDead, int nChance, bool bGib);	// 0x1008d0d0
		virtual void	Unknown45();									// 0x1008d670: the sound when it sees an enemy
		virtual void	Unknown47();									// 0x1008d6d0: the sound of the death
		virtual void	PlayPainSound();								// 0x1008d720
		virtual void	PlayAmbientSound();								// 0x1008d770
		virtual void	Gib(DamageInfo *pDamage);						// 0x10079cf0
		virtual void	Unknown54();									// 0x1008db50: starts an attack
		virtual bool	CanShoot(HOBJECT hObject)	{return false;}		// 0x1008dc90
		virtual bool	CanShootEnemy()				{return false;}
		virtual bool	CanHit(HOBJECT hObject);						// 0x1008dbb0
		virtual bool	CanHitEnemy();									// 0x1008dc50
		virtual void	SetDifficulty(int nDifficulty);					// 0x1008e9b0
		virtual void	UpdateAI_Aggressive();							// 0x1008df30
		virtual void	UpdateMovement_Aggressive();					// 0x1008e620
		virtual void	UpdateAI_Dead();								// 0x1007b540

		void			PlayScrapeSound(bool bLeft);					// 0x1008ca70
		void			PlayStepSound(bool bLeft);						// 0x1008cb30
		void			PlayDanceSound();								// 0x1008d7c0
		void			MeleeAttack();									// 0x1008d810
		void			DoSpecialMove();								// 0x1008dca0

		float			m_fAttackRange;			// +0x2dc
		float			m_fNextSpecial;			// +0x2e0
		float			m_fHopEnd;				// +0x2e4
		DBYTE			m_bHopping;				// +0x2e8
		bool			m_bNoLeftArm;			// +0x2e9
		bool			m_bNoRightArm;			// +0x2ea
		DBYTE			m_bCanAttack;			// +0x2eb: it has an arm
		DBYTE			m_bFar;					// +0x2ec: the last enemy was not in the range
};

#endif  // __HEADLESS_H__
