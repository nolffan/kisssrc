// BallBuster.h -- CBallBuster, who shoots balls (CCannonBall).
//
// object.lto 0x10067bd0 to 0x1006b390. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __BALLBUSTER_H__
#define __BALLBUSTER_H__

#include "BaseMonster.h"
#include "WeaponAttack.h"

void	LoadBallBusterData();					// 0x100680f0

// The size is 0x2f0.
class CBallBuster : public CBaseMonster
{
	public:

						CBallBuster(DBYTE nType=OT_MODEL);				// 0x100683b0
						~CBallBuster();									// 0x10068590

		DECLARE_GAMECLASS(CBallBuster)									// 0x10067d10

		static CBallBuster*	FromObject(CBaseClass *pObject);			// 0x10067d90: 0 if it is an other class

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100689b0
		virtual void	InitialUpdate(int nType);						// 0x10068e80
		virtual void	Update()			{CBaseMonster::Update();}	// 0x10064ce0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100691d0
		virtual void	ModelStringKey(void *pData);					// 0x10068bd0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1006b2d0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1006b240
		virtual void	Unknown20(DamageInfo *pDamage);					// 0x10068f00
		virtual void	Think();										// 0x10068bb0
		virtual void	Move()				{CBaseMonster::Move();}		// 0x1008ca60
		virtual void	InitAnims();									// 0x10068650
		virtual void	Unknown45();									// 0x10069210: the sound when it sees an enemy
		virtual void	Unknown46();									// 0x10069270: the sound when it turns a shot back
		virtual void	Unknown47();									// 0x100692c0: the sound of the death
		virtual void	PlayPainSound();								// 0x10069310
		virtual void	PlayAmbientSound();								// 0x10069360
		virtual void	Gib(DamageInfo *pDamage);						// 0x1006a710
		virtual void	Unknown53()			{StartShot();}				// 0x10069790
		virtual void	Unknown54();									// 0x100693b0: starts a hit
		virtual bool	CanShootEnemy();								// 0x10081d90
		virtual void	SetDifficulty(int nDifficulty);					// 0x1006ab80
		virtual void	UpdateAI_Aggressive();							// 0x10069b20
		virtual void	UpdateMovement_Aggressive();					// 0x1006a310
		virtual void	UpdateAI_Dead();								// 0x1007b540
		virtual void	StartPain(DamageInfo *pDamage);					// 0x1006b210

		void			MeleeAttack();									// 0x100693f0
		void			StartShot();									// 0x100697a0
		void			Shoot();										// 0x100697d0
		void			SetNextShot();									// 0x10069ad0
		void			EndAttack();									// 0x10069b00

		// Gives the shot that goes back. False: the monster does not turn the shot back.
		bool			ReflectShot(AimFrame *pAim);					// 0x1006ac30

		float			m_fAttackRange;			// +0x2dc
		float			m_fNextShot;			// +0x2e0
		DBYTE			m_bAttacking;			// +0x2e4
		float			m_fDeflectEnd;			// +0x2e8: it turns a shot back until this time
		float			m_fLastShot;			// +0x2ec
};

#endif  // __BALLBUSTER_H__
