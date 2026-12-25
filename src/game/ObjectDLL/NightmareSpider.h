// NightmareSpider.h -- CNightmareSpider, the spider of the Nightmare Child.
//
// object.lto 0x1000ff50 to 0x10013010. The names are ours, but for the names
// of the class and of the properties.

#ifndef __NIGHTMARESPIDER_H__
#define __NIGHTMARESPIDER_H__

#include "BossAI.h"
#include "SafeRef.h"

// CNightmareSpider::m_nMode.
enum SpiderMode
{
	SPIDER_WAIT,
	SPIDER_FIGHT,
	SPIDER_DYING,
	SPIDER_DEAD,
	SPIDER_SPROUT,
	SPIDER_PAUSE
};

// CNightmareSpider::m_nSproutStage.
enum SproutStage
{
	SPROUT_WAIT,
	SPROUT_AWAKEN,
	SPROUT_END
};

// The size is 0x300. The parent in the class data is CBaseNightmareChild.
class CNightmareSpider : public BossAI
{
	public:

						CNightmareSpider();								// 0x10010070
						~CNightmareSpider();							// 0x10010180

		DECLARE_GAMECLASS(CNightmareSpider)								// 0x1000ffc0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100101f0
		virtual void	InitialUpdate(int nType);						// 0x10010350
		virtual void	Update();										// 0x10010650
		virtual void	ModelStringKey(void *pData);					// 0x10010ca0
		virtual bool	Unknown22();									// 0x10010d70
		virtual void	Unknown20(DamageInfo *pDamage);					// 0x10010d80
		virtual void	Think();										// 0x10010e10
		virtual void	Move();											// 0x10012030
		virtual void	SetAnim(char *pName, bool bLoop);				// 0x10012f70

		bool			IsTargetDead();									// 0x10010fb0
		void			UpdateFight();									// 0x10010fe0
		void			UpdateDeath();									// 0x10011420
		void			UpdateSprout();									// 0x10011490
		void			UpdatePause();									// 0x10011670
		bool			IsBusy();										// 0x100116a0
		bool			InRange(HOBJECT hObject);						// 0x100116c0
		bool			CanAttack();									// 0x10011750
		void			SelectAttack();									// 0x10011790
		void			StartShoot();									// 0x100117c0
		void			Shoot();										// 0x10011860
		void			StopShoot();									// 0x100118c0
		void			StartLeap();									// 0x100118d0
		void			Leap();											// 0x10011950
		void			EndLeap();										// 0x10011b30
		void			StopLeap();										// 0x10011ba0
		void			Melee();										// 0x10011bc0
		void			UpdateMovement_Fight();							// 0x10012050
		void			UpdateMovement_Stop();							// 0x10012480
		bool			ShouldStrafe();									// 0x10012560
		void			StartStrafe();									// 0x100126a0
		void			StopStrafe();									// 0x100126f0
		void			SetNextStrafe();								// 0x10012710
		void			Strafe(DVector *pVel);							// 0x10012750
		void			UpdateStrafe();									// 0x100127f0
		void			StartCamera(DVector *pCenter, DVector *pOffset, float fAngle);	// 0x10012830
		void			EndCamera();									// 0x100128b0
		void			UpdateCamera(float fRate, float fUpRate, float fDist);	// 0x100128d0
		void			StartDeath();									// 0x10012e00
		void			Sprout(float fWait, float fSproutWait);			// 0x10012eb0

		int				m_nMode;										// +0x160: a SpiderMode
		float			m_fMaxHealth;									// +0x164
		float			m_fHealth;										// +0x168
		SafeRef			m_hTarget;										// +0x16c
		float			m_fNextAttack;									// +0x170
		float			m_fEndAttack;									// +0x174
		float			m_fMinWait;										// +0x178
		float			m_fMaxWait;										// +0x17c
		bool			m_bShooting;									// +0x180
		float			m_fLeapDamage;									// +0x184
		float			m_Unknown188;									// +0x188: the difficulty changes it, but no code sets it or uses it
		float			m_Unknown18c;									// +0x18c: the same
		float			m_fShotSpeed;									// +0x190
		float			m_fShotTurnRate;								// +0x194
		float			m_fShotDamage;									// +0x198
		char			m_SproutScriptObject[127];						// +0x19c: no code uses it
		char			m_DeathScriptObject[127];						// +0x21b
		int				m_nSproutStage;									// +0x29c: a SproutStage
		float			m_fSproutTime;									// +0x2a0: also the end of the death
		float			m_fCameraLast;									// +0x2a4: the time of the last update
		float			m_fCameraTime;									// +0x2a8
		DVector			m_vCameraCenter;								// +0x2ac
		DVector			m_vCameraOffset;								// +0x2b8
		float			m_fCameraAngle;									// +0x2c4
		int				m_nStrafe;										// +0x2c8: a StrafeDir
		float			m_fNextStrafe;									// +0x2cc
		float			m_fEndStrafe;									// +0x2d0
		bool			m_Unknown2d4;									// +0x2d4: true from the start to the death
		int				m_nNextMode;									// +0x2d8: after the pause
		float			m_fModeTime;									// +0x2dc: the end of the pause
		bool			m_bLeaping;										// +0x2e0
		bool			m_bStartLeap;									// +0x2e1
		bool			m_bEndLeap;										// +0x2e2
		float			m_fLeapStart;									// +0x2e4
		float			m_fLeapEnd;										// +0x2e8
		float			m_fLeapFinish;									// +0x2ec
		float			m_fTailTime;									// +0x2f0
		bool			m_bTailBeams;									// +0x2f4
		float			m_fSproutWait;									// +0x2f8
		float			m_fNextKill;									// +0x2fc
};

#endif  // __NIGHTMARESPIDER_H__
