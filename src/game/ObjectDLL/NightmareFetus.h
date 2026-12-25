// NightmareFetus.h -- CNightmareFetus, the fetus of the Nightmare Child.
//
// object.lto 0x1000c0a0 to 0x1000fa20. The names are ours, but for the names
// of the class and of the properties.

#ifndef __NIGHTMAREFETUS_H__
#define __NIGHTMAREFETUS_H__

#include <string.h>
#include "BossAI.h"
#include "SafeRef.h"

// Counts the eyes by name of their class or group. The size is 0x88.
struct EyeCount
{
						EyeCount(char *pName)
	{
		m_Name[0] = 0;
		m_nCount = 0;
		m_pNext = 0;
		strncpy(m_Name, pName, sizeof(m_Name)-1);
		m_Name[sizeof(m_Name)-1] = 0;
	}

		char			m_Name[127];
		int				m_nCount;				// +0x80
		EyeCount		*m_pNext;				// +0x84
};

class EyeCountList
{
	public:

						EyeCountList()		{m_pFirst = 0;}
						~EyeCountList()		{Clear();}

		void			Clear()					// 0x1000c600
		{
			EyeCount *pCount = m_pFirst;
			while(pCount)
			{
				EyeCount *pNext = pCount->m_pNext;
				delete pCount;
				pCount = pNext;
			}
			m_pFirst = 0;
		}

		EyeCount*		Add(char *pName);		// 0x1000b430: finds it, or makes it

		EyeCount*		Find(char *pName)
		{
			EyeCount *pCount = m_pFirst;
			while(pCount)
			{
				if(stricmp(pCount->m_Name, pName) == 0)
					break;
				pCount = pCount->m_pNext;
			}
			return pCount;
		}

		void			Remove(char *pName)
		{
			EyeCount *pCount = m_pFirst;
			EyeCount *pPrev = 0;
			while(pCount)
			{
				EyeCount *pNext = pCount->m_pNext;
				if(stricmp(pCount->m_Name, pName) == 0)
				{
					delete pCount;
					if(pPrev)
						pPrev->m_pNext = pNext;
					else
						m_pFirst = pNext;
					break;
				}
				pPrev = pCount;
				pCount = pNext;
			}
		}

		EyeCount		*m_pFirst;
};

// CNightmareFetus::m_nMode.
enum FetusMode
{
	FETUS_FIGHT,
	FETUS_DYING,
	FETUS_NONE,
	FETUS_EXIT				// comes out after the last eye is dead
};

// CNightmareFetus::m_nExitStage.
enum FetusExit
{
	EXIT_START,
	EXIT_AWAKEN,
	EXIT_MOVE				// goes to the object WombExit
};

// The size is 0x2e0. The parent in the class data is CBaseNightmareChild.
class CNightmareFetus : public BossAI
{
	public:

						CNightmareFetus(DBYTE nType=OT_MODEL);			// 0x1000c4f0
						~CNightmareFetus();								// 0x1000c650

		DECLARE_GAMECLASS(CNightmareFetus)								// 0x1000c440

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1000c720
		virtual void	InitialUpdate(int nType);						// 0x1000c880
		virtual void	Update();										// 0x1000cb00
		virtual void	ModelStringKey(void *pData);					// 0x1000ccb0
		virtual void	Unknown20(DamageInfo *pDamage);					// 0x1000cd80
		virtual bool	Unknown22();									// 0x1000ce60
		virtual void	Think();										// 0x1000ce90
		virtual void	SetAnim(char *pName, bool bLoop);				// 0x1000d320
		virtual void	Move();											// 0x1000ddb0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1000f960
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1000f9a0

		bool			IsPart(HOBJECT hObject);						// 0x1000ce70
		bool			IsTargetDead();									// 0x1000ced0
		void			UpdateNone();									// 0x1009c0e0
		void			UpdateFight();									// 0x1000cf00
		void			OnShotAdded();									// 0x1000d360
		void			OnShotRemoved();								// 0x1000d370
		bool			IsBusy();										// 0x1000d380
		bool			InRange(HOBJECT hObject);						// 0x1000d3a0
		bool			CanAttack();									// 0x1000d430
		void			SelectAttack();									// 0x1000d470
		void			StartShoot();									// 0x1000d4a0
		void			Shoot();										// 0x1000d590
		void			StopShoot();									// 0x1000d690
		void			StartCharge();									// 0x1000d6a0
		void			Charge();										// 0x1000d710
		void			EndCharge();									// 0x1000d800
		void			StopCharge();									// 0x1000d840
		void			Melee();										// 0x1000d870
		void			UpdateMovement_Fight();							// 0x1000ddf0
		void			UpdateMovement_Stop();							// 0x1000e2e0
		bool			ShouldStrafe();									// 0x1000e3c0
		void			StartStrafe();									// 0x1000e510
		void			StopStrafe();									// 0x1000e560
		void			SetNextStrafe();								// 0x1000e580
		void			Strafe(DVector *pVel);							// 0x1000e5c0
		void			UpdateStrafe();									// 0x1000e660
		void			UpdateHeight();									// 0x1000e6a0
		void			MoveToHeight(DVector *pVel);					// 0x1000ecf0
		void			OnEyesDead();									// 0x1000ed50: the last eye of the last group is dead
		void			UpdateExit();									// 0x1000edb0
		void			UpdateMovement_Exit();							// 0x1000f150
		void			StartDeath();									// 0x1000f2d0
		void			UpdateDeath();									// 0x1000f310
		void			Explode();										// 0x1000f330

		int				m_nMode;					// +0x160: a FetusMode
		int				m_nStage;					// +0x164: 1 = the eyes are dead, and it can get damage
		float			m_fMaxHealth;				// +0x168
		float			m_fHealth;					// +0x16c
		EyeCountList	m_Eyes;						// +0x170
		HOBJECT			m_hHead;					// +0x174
		HATTACHMENT		m_hHeadAttachment;			// +0x178
		char			m_EndStage1ScriptObject[127];	// +0x17c
		char			m_EndStage2ScriptObject[127];	// +0x1fb
		SafeRef			m_hTarget;					// +0x27c
		float			m_fNextAttack;				// +0x280
		float			m_fEndAttack;				// +0x284
		float			m_fMinWait;					// +0x288
		float			m_fMaxWait;					// +0x28c
		float			m_fShotTurnRate;			// +0x290
		float			m_fShotSpeed;				// +0x294
		float			m_fShotDamage;				// +0x298
		int				m_nShots;					// +0x29c
		bool			m_bEndCharge;				// +0x2a0
		float			m_fChargeDamage;			// +0x2a4
		bool			m_bShooting;				// +0x2a8
		bool			m_bCharging;				// +0x2a9
		bool			m_bStartCharge;				// +0x2aa
		bool			m_bSlowDown;				// +0x2ab
		float			m_fChargeStart;				// +0x2ac
		float			m_fChargeEnd;				// +0x2b0
		int				m_nStrafe;					// +0x2b4: a StrafeDir
		float			m_fNextStrafe;				// +0x2b8
		float			m_fEndStrafe;				// +0x2bc
		DVector			m_vCharge;					// +0x2c0: the direction
		float			m_fChargeSpeed;				// +0x2cc: times 400
		float			m_fNextHeight;				// +0x2d0
		float			m_fHeight;					// +0x2d4
		float			m_fModeTime;				// +0x2d8
		int				m_nExitStage;				// +0x2dc: a FetusExit
};

#endif  // __NIGHTMAREFETUS_H__
