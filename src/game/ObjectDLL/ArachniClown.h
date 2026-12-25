// ArachniClown.h -- CArachniClown, who attacks with lightning from the hands.
//
// object.lto 0x10063f20 to 0x10066d80. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __ARACHNICLOWN_H__
#define __ARACHNICLOWN_H__

#include "BaseMonster.h"
#include "Trace.h"

// The size is 0x324.
class CArachniClown : public CBaseMonster
{
	public:

						CArachniClown(DBYTE nType=OT_MODEL);			// 0x10064580
						~CArachniClown();								// 0x10064750

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10064b70
		virtual void	InitialUpdate(int nType);					// 0x10064f20
		virtual void	Update()		{CBaseMonster::Update();}	// 0x10064ce0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100691d0
		virtual void	ModelStringKey(void *pData);				// 0x10064cf0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10066c50
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10066b50
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x10065220
		virtual void	Think()			{CBaseMonster::Think();}	// 0x10080ff0
		virtual void	Move()			{CBaseMonster::Move();}		// 0x1008ca60
		virtual void	InitAnims();								// 0x10064810
		virtual void	Unknown45();								// 0x10064f60: the sound when it sees an enemy
		virtual void	Unknown47();								// 0x10064fc0: the sound of the death
		virtual void	PlayPainSound();							// 0x10065010
		virtual void	PlayAmbientSound();							// 0x10065060
		virtual void	Gib(DamageInfo *pDamage);					// 0x100650b0
		virtual void	Unknown53()		{StartShot();}				// 0x10065670
		virtual void	Unknown54()		{StartHit();}				// 0x10065530
		virtual bool	CanShootEnemy();							// 0x10081d90
		virtual bool	CanHitEnemy();								// 0x100654f0
		virtual void	SetDifficulty(int nDifficulty);				// 0x10066aa0
		virtual void	UpdateAI_Aggressive();						// 0x10066170
		virtual void	UpdateMovement_Aggressive();				// 0x100b1190
		virtual void	UpdateAI_Dead();							// 0x1007b540

		void			StartShot();								// 0x10065680
		void			StartHit();									// 0x10065540

		void			EndMelee();									// 0x10065610
		void			StartRightBeam();							// 0x10065630
		void			EndShot();									// 0x100657f0
		void			HitWithBeam(TraceInfo *pTrace, int nHand, float fDamage);	// 0x10065810
		void			ShootBeam(int nHand, float fDamage);		// 0x10065b70
		void			ShootRight(bool bSound, bool bAim, float fDamage);	// 0x10065c10
		void			ShootLeft(bool bSound, bool bAim, float fDamage);	// 0x10065e80
		void			StartBothBeams();							// 0x100660f0
		void			SetNextShot();								// 0x10066140

		float			m_fAttackRange;			// +0x2dc
		float			m_fNextShot;			// +0x2e0
		DBYTE			m_bAttacking;			// +0x2e4
		int				m_nEnemyPose;			// +0x2e8: 0: the enemy is not high, 2: not known
		DBYTE			m_bBeam;				// +0x2ec: the beam hits all the time
		DBYTE			m_bMelee;				// +0x2ed: only the right hand
		DVector			m_vRightPos;			// +0x2f0
		DVector			m_vRightDir;			// +0x2fc
		DVector			m_vLeftPos;				// +0x308
		DVector			m_vLeftDir;				// +0x314
		float			m_fBeamEnd;				// +0x320
};

#endif  // __ARACHNICLOWN_H__
