// Gasbag.h -- CGasbag, who flies and shoots balls of acid (CAcidBall).
//
// object.lto 0x100832b0 to 0x10086e50. The name of the class is in the retail
// binary. The other names are ours.

#ifndef __GASBAG_H__
#define __GASBAG_H__

#include "BaseMonster.h"
#include "Sound.h"

// The size is 0x450.
class CGasbag : public CBaseMonster
{
	public:

						CGasbag(DBYTE nType=OT_MODEL);					// 0x10083a60
						~CGasbag();										// 0x10083c90

		DECLARE_GAMECLASS(CGasbag)										// 0x10083430

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100840c0
		virtual void	InitialUpdate(int nType);					// 0x10084330
		virtual void	Update()		{CBaseMonster::Update();}	// 0x10064ce0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x100691d0
		virtual void	ModelStringKey(void *pData);				// 0x10084260
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x10086cd0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10086bc0
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x100844b0
		virtual void	Think()			{CBaseMonster::Think();}	// 0x10080ff0
		virtual void	Move()			{CBaseMonster::Move();}		// 0x1008ca60
		virtual void	InitAnims();								// 0x10083d60
		virtual void	UpdateSpecial()	{UpdateDeflate();}			// 0x10086470
		virtual void	Unknown45();								// 0x10084640: the sound when it sees an enemy
		virtual void	PlayPainSound();							// 0x100846a0
		virtual void	PlayAmbientSound();							// 0x100846f0
		virtual void	Unknown53();								// 0x10084ad0: starts a shot
		virtual void	Unknown54();								// 0x1007a320: starts a hit
		virtual bool	CanShootEnemy();							// 0x10081d90
		virtual bool	CanHitEnemy();								// 0x10084a80
		virtual void	SetDifficulty(int nDifficulty);				// 0x100863c0
		virtual void	UpdateAI_Aggressive();						// 0x10084d50
		virtual void	UpdateMovement_Aggressive();				// 0x100853a0
		virtual void	UpdateAI_Dead();							// 0x10085920
		virtual void	UpdateMovement_Dead();						// 0x10092000
		virtual void	UpdateMovement_Pain();						// 0x100ae150

		void			MeleeAttack();								// 0x10084740
		void			Shoot();									// 0x10084af0
		void			SetNextShot(bool bShort);					// 0x10084d10
		void			Die(float fDamage);							// 0x10085930
		void			StartPop();									// 0x10085980: the animation, then Pop
		void			Pop();										// 0x100859d0
		void			SelectHeight();								// 0x10085f70
		void			FlyToHeight(DVector *pVel);					// 0x100927e0
		bool			IsEnemyHidden();							// 0x10091330
		void			StartDeflate();								// 0x10086480: the gas pushes the body for some seconds
		void			UpdateDeflate();							// 0x10086790
		int				GetJetSide(int nNode);						// 0x100868f0
		void			MoveByJet(int nNode, DRotation *pRot, DVector *pUp, DVector *pRight, DVector *pForward, float fTime);	// 0x10086920
		void			GetJetAngles(DVector *pMove, DVector *pOffset, DVector *pAngles);	// 0x10086b00
		float			GetHypotenuse(float f1, float f2);			// 0x10086ba0

		float			m_fAttackRange;			// +0x2dc
		float			m_fNextShot;			// +0x2e0
		DBYTE			m_bAttacking;			// +0x2e4
		float			m_fNextHeight;			// +0x2e8
		float			m_fHeight;				// +0x2ec
		int				m_nDeath;				// +0x2f0: 1: it deflates, 2: it does nothing
		float			m_fDeflateEnd;			// +0x2f4
		float			m_fDeflateTime;			// +0x2f8
		float			m_fJetSpeed;			// +0x2fc
		int				m_nJets[3];				// +0x300: the nodes that lose gas
		int				m_nNumJets;				// +0x30c
		SoundPlayer		m_Sound;				// +0x310
};

#endif  // __GASBAG_H__
