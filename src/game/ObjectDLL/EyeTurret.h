// EyeTurret.h -- CEyeTurret, an eye in a wall that shoots, with its CEyeBall and CEyeShot.
//
// object.lto 0x10009770 to 0x1000c0a0. The names are ours, but for the names
// of the classes and of the properties.

#ifndef __EYETURRET_H__
#define __EYETURRET_H__

#include "BaseNightmareChild.h"
#include "SafeRef.h"

enum EyeState
{
	EYE_CLOSED,
	EYE_CLOSING,
	EYE_OPEN,
	EYE_OPENING,
	EYE_ATTACK,
	EYE_DEAD
};

enum EyeMode
{
	EYEMODE_NONE,				// it does not attack
	EYEMODE_ATTACK,
	EYEMODE_BOSS				// a part of the CNightmareFetus: it does not close
};

// The size is 0x138.
class CEyeTurret : public CBaseNightmareChild
{
	public:

						CEyeTurret(DBYTE nType=OT_WORLDMODEL);		// 0x10009e20
		virtual			~CEyeTurret();								// 0x10009ee0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x10009f80
		virtual void	InitialUpdate(int nType);					// 0x1000a1e0
		virtual void	Update();									// 0x1000a4e0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);	// 0x1000b690
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1000b4c0
		virtual void	Unknown20(DamageInfo *pDamage);				// 0x1000b030
		virtual bool	Unknown22()			{return m_nState != EYE_DEAD;}

		void			StartOpening();						// 0x1000a560
		void			StartOpen();						// 0x1000a5d0
		void			StartClosing();						// 0x1000a5f0
		void			StartClosed();						// 0x1000a670
		HOBJECT			FindNearestPlayer();				// 0x1000a6d0
		void			UpdateClosed();						// 0x1000a790
		void			UpdateClosing();					// 0x1000a890
		void			UpdateOpen();						// 0x1000a920
		void			UpdateOpening();					// 0x1000aba0
		void			UpdateAttack();						// 0x1000ac50
		void			HideCover();						// 0x1000ae00
		void			ShowCover();						// 0x1000ae40
		void			StartAttack(HOBJECT hTarget);		// 0x1000ae80
		void			Shoot();							// 0x1000af60
		void			FindFetus();						// 0x1000b370

		int				m_nState;				// +0x54: an EyeState
		int				m_nMode;				// +0x58: an EyeMode
		float			m_fHealth;				// +0x5c
		float			m_fTime;				// +0x60
		float			m_fDelta;				// +0x64
		float			m_fEndTime;				// +0x68: the end of the state
		DVector			m_vForward;				// +0x6c
		DVector			m_vAim;					// +0x78
		float			m_fTurnRate;			// +0x84
		float			m_fNextAttack;			// +0x88
		float			m_fMinAttackTime;		// +0x8c
		float			m_fMaxAttackTime;		// +0x90
		float			m_fFadeTime;			// +0x94
		bool			m_bFade;				// +0x98: the glow of the cover changes
		float			m_fAimLag;				// +0x9c: no code uses it
		float			m_fAttackRadius;		// +0xa0
		float			m_fOpenRadius;			// +0xa4
		SafeRef			m_hTarget;				// +0xa8
		HOBJECT			m_hEyeBall;				// +0xac
		HOBJECT			m_hCover;				// +0xb0
		SafeRef			m_hFetus;				// +0xb4
		char			m_DeathScript[127];		// +0xb8
};

// The size is 0x54.
class CEyeBall : public CBaseClass
{
	public:

						CEyeBall() : CBaseClass(OT_NORMAL)	{}

		DECLARE_CLASSHANDLE(CEyeBall)
		static CEyeBall*	FromHandle(HOBJECT &hObject);				// 0x10009be0
		static CEyeBall*	Create(ObjectCreateStruct *pStruct);		// 0x10009c60
		static CEyeBall*	Spawn(DVector *pPos, DRotation *pRot);		// 0x1000b9d0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1000ba40
		virtual void	InitialUpdate(int nType)	{}

		void			TurnToPoint(DVector *pPoint, float fRate, float fTime, DVector *pDir);	// 0x1000b8c0
		void			SetRotation(DRotation *pRot);									// 0x1000bae0
		void			TurnToRotation(DRotation *pRot, float fRate, float fTime);		// 0x1000bb40
};

// The size is 0x60.
class CEyeShot : public CBaseClass
{
	public:

						CEyeShot();									// 0x1000bc00
		virtual			~CEyeShot();								// 0x1000bc50

		static CEyeShot*	Create(ObjectCreateStruct *pStruct);		// 0x10009da0
		static CEyeShot*	Spawn(HOBJECT hOwner, HOBJECT hOwner2, DVector *pPos, DVector *pDir,
								float fSpeed, float fDamage);			// 0x1000bc60

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x1000bd00
		virtual void	InitialUpdate(int nType);					// 0x1000bda0
		virtual void	TouchNotify(ObjectRef hObject, float fForce);	// 0x1000be40

		HOBJECT			m_hOwner;				// +0x54
		HOBJECT			m_hOwner2;				// +0x58: the damage comes from this object
		float			m_fDamage;				// +0x5c
};

#endif  // __EYETURRET_H__
