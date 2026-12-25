// Strongman.h -- CStrongman, the strong man of the circus.
//
// object.lto 0x1009c980 to 0x1009fe20. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __STRONGMAN_H__
#define __STRONGMAN_H__

#include "BaseMonster.h"

void	LoadStrongmanData();					// 0x1009ce20

// The size is 0x2ec.
class CStrongman : public CBaseMonster
{
	public:

						CStrongman(DBYTE nType=OT_MODEL);				// 0x1009d0e0
						~CStrongman();									// 0x1009d2c0

		DECLARE_GAMECLASS(CStrongman)									// 0x1009caa0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1009d6e0
		virtual void	InitialUpdate(int nType);						// 0x1009db70
		virtual void	Update()			{CBaseMonster::Update();}	// 0x10064ce0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x1009dfb0
		virtual void	ModelStringKey(void *pData);					// 0x1009d8f0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1009fce0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1009fc70
		virtual void	Unknown20(DamageInfo *pDamage);					// 0x1009dcf0
		virtual void	Think()				{CBaseMonster::Think();}	// 0x10080ff0
		virtual void	Move()				{CBaseMonster::Move();}		// 0x1008ca60
		virtual void	InitAnims();									// 0x1009d380
		virtual void	Unknown45();									// 0x1009dfe0: the sound when it sees an enemy
		virtual void	Unknown47();									// 0x1009e040: the sound of the death
		virtual void	PlayPainSound();								// 0x1009e090
		virtual void	PlayAmbientSound();								// 0x1009e0e0
		virtual void	Gib(DamageInfo *pDamage);						// 0x1009f730
		virtual void	Unknown53()			{StartPound();}				// 0x1009e5f0
		virtual void	Unknown54();									// 0x1009e130: starts a hit
		virtual bool	CanShootEnemy();								// 0x1009eb30
		virtual bool	CanHitEnemy();									// 0x1009e5a0
		virtual void	SetDifficulty(int nDifficulty);					// 0x1009fba0
		virtual void	UpdateAI_Aggressive();							// 0x1009ebb0
		virtual void	UpdateMovement_Aggressive();					// 0x1009f3a0
		virtual void	UpdateAI_Dead();								// 0x1007b540
		virtual void	StartPain(DamageInfo *pDamage)	{CBaseMonster::StartPain(pDamage);}	// 0x1008aa90

		void			MeleeAttack();									// 0x1009e1a0
		void			EndHit();										// 0x1009e5e0
		void			StartPound();									// 0x1009e600
		void			Pound();										// 0x1009e660
		void			SetNextPound(bool bFirst);						// 0x1009eae0
		void			EndPound();										// 0x1009eb20
		bool			IsBusy();										// 0x1009eb80

		float			m_fAttackRange;			// +0x2dc
		DBYTE			m_bHitting;				// +0x2e0
		float			m_fNextPound;			// +0x2e4
		DBYTE			m_bPounding;			// +0x2e8
};

#endif  // __STRONGMAN_H__
