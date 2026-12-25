// Unipsycho.h -- CUnipsycho, a clown on one wheel who shoots balls of fire.
//
// object.lto 0x100aec30 to 0x100b2460. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __UNIPSYCHO_H__
#define __UNIPSYCHO_H__

#include "Attractor.h"
#include "BaseMonster.h"
#include "ObjectCreate.h"
#include "Sound.h"

// The size is 0x568.
class CUnipsycho : public CBaseMonster
{
	public:

						CUnipsycho(DBYTE nType=OT_MODEL);				// 0x100af370
						~CUnipsycho();									// 0x100af590

		DECLARE_GAMECLASS(CUnipsycho)									// 0x100aed00

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100af9d0
		virtual void	InitialUpdate(int nType);					// 0x100afd50
		virtual void	Update()		{CBaseMonster::Update();}	// 0x10064ce0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100691d0
		virtual void	ModelStringKey(void *pData);				// 0x100afc20
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100b1670
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100b15f0
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x100afe50
		virtual void	Think()			{CBaseMonster::Think();}	// 0x10080ff0
		virtual void	Move()			{CBaseMonster::Move();}		// 0x1008ca60
		virtual void	InitAnims();								// 0x100af670
		virtual void	SetAnim(int nAnim, bool bLoop);				// 0x100afbd0
		virtual void	SetAnim(char *pName, bool bLoop);			// 0x100afb70
		virtual void	Unknown45();								// 0x100b0060: the sound when it sees an enemy
		virtual void	Unknown47();								// 0x100b00c0: the sound of the death
		virtual void	PlayPainSound();							// 0x100b0110
		virtual void	PlayAmbientSound();							// 0x100b0160
		virtual void	Gib(DamageInfo *pDamage);					// 0x100afe10
		virtual void	Unknown53();								// 0x100b0950: starts a shot
		virtual void	Unknown54();								// 0x100b01b0: starts a hit
		virtual bool	CanShootEnemy();							// 0x10081d90
		virtual bool	CanHitEnemy();								// 0x100b0560
		virtual void	SetDifficulty(int nDifficulty);				// 0x100b1520
		virtual void	UpdateAI_Aggressive();						// 0x100b09b0
		virtual void	UpdateMovement_Aggressive();				// 0x100b1190
		virtual void	UpdateAI_Dead();							// 0x1007b540

		void			MeleeAttack(int nHand);						// 0x100b01e0
		void			Shoot(int nHand, bool bSound);				// 0x100b05a0: 0: two balls, 1: the left hand, 2: the right hand
		void			SetNextShot();								// 0x100b0980

		float			m_fAttackRange;			// +0x2dc
		float			m_fNextShot;			// +0x2e0
		DBYTE			m_bAttacking;			// +0x2e4
		SoundPlayer		m_Sound;				// +0x2e8
		SoundPlayer		m_Sound2;				// +0x428
};

// A ball of fire that moves around a CUnipsychoSeeker. The size is 0x1c0.
class CUnipsychoFireball : public COrbiter
{
	public:

						CUnipsychoFireball(DBYTE nType=OT_MODEL);		// 0x100b1960
						~CUnipsychoFireball();							// 0x100b19e0

		static CUnipsychoFireball*	Create(ObjectCreateStruct *pStruct);	// 0x100b18c0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100b1a40
		virtual void	InitialUpdate(int nType);						// 0x100b1a70
		virtual void	Update()				{COrbiter::Update();}	// 0x100b1b80
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100b1b90
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100b1e80
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100b1e40

		float			m_fDamage;			// +0x7c
		SoundPlayer		m_Sound;			// +0x80
};

// It follows an enemy, and its balls of fire move around it. The size is 0x78.
class CUnipsychoSeeker : public CAttractor
{
	public:

						CUnipsychoSeeker(DBYTE nType=OT_NORMAL);		// 0x100b1ec0
						~CUnipsychoSeeker();							// 0x100b1f00

		static CUnipsychoSeeker*	Create(ObjectCreateStruct *pStruct);	// 0x100b1910

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100b1f70
		virtual void	InitialUpdate(int nType);						// 0x100b1f90
		virtual void	Update();										// 0x100b1fe0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x100b23e0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100b2390
		virtual void	RemoveOrbiters();								// 0x100b21b0

		void			ExplodeFireball(HOBJECT hObject);				// 0x100b2220

		// It and all its balls of fire do not hit this object.
		void			SetOwner(HOBJECT hObject)
		{
			m_hOwner.Set(hObject);
			for(int i=0; i < m_nOrbiters; i++)
				m_pOrbiters[i]->m_hOwner.Set(hObject);
		}

		SafeRef			m_hTarget;			// +0x6c
		float			m_fSpeed;			// +0x70
		float			m_fEndTime;			// +0x74
};

#endif  // __UNIPSYCHO_H__
