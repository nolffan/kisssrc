// ScourgeShot.h -- the whip, which also pulls the player, and its rays.
//
// cshell.dll 0x2008baa0 to 0x2008e5c0. The names are ours.

#ifndef __SCOURGESHOT_H__
#define __SCOURGESHOT_H__

#include "ClientWeapon.h"
#include "ShotMgr.h"

// What the whip does.
enum
{
	SCOURGE_IDLE,
	SCOURGE_FLY,			// it goes to the target
	SCOURGE_PULL,			// it pulls the player
	SCOURGE_HOLD			// the player is at the target
};

// The size is 0x4a8.
class ScourgeWeapon : public ClientWeapon
{
	public:

						ScourgeWeapon(CClientShell *pShell);			// 0x2008baa0
		virtual			~ScourgeWeapon();								// 0x2008bb70

		virtual bool	Select(int nWeapon, bool bSend);				// slot 4: 0x2008bbf0
		virtual bool	SelectReady(bool bSend);						// slot 5: 0x2008bc50
		virtual bool	Attack();										// slot 6: 0x2008bc80
		virtual void	Fire(int nIndex, DVector vPos, Rotation rRot);	// slot 7: 0x2008bcb0
		virtual void	HideLight();									// slot 8: 0x2008bbd0
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot);	// slot 10: 0x2008c0f0
		virtual void	Show(bool bShow);								// slot 13: 0x2008c1c0
		virtual bool	CanAttack();									// slot 15: 0x2008c190
		virtual void	OnAnimEnd();									// slot 18: 0x2008c240
		virtual bool	CanIdle();										// slot 24: 0x2008d6d0

		void			UpdateChain();									// 0x2008c290
		void			UpdateIdleChain();								// 0x2008c310: along the nodes of the model
		void			UpdateFlyingChain();							// 0x2008c5c0: to the target
		void			AddLink(DVector v1, DVector v2, DVector v3, DVector v4, float fAlpha);	// 0x2008ca10
		bool			CreateChain();									// 0x2008d0d0
		void			RemoveChain();									// 0x2008d280
		bool			TryGrapple(DVector vPos);						// 0x2008d2e0: true if the whip has a target
		void			SendGrapple();									// 0x2008d5e0
		void			SendRelease();									// 0x2008d620
		void			Grapple(DVector vTarget);						// 0x2008d660
		void			Release();										// 0x2008d6b0

		ObjectHandle	m_hContainer;		// +0x31c
		PolyStrip		m_Chain;			// +0x320
		DDWORD			m_Unknown460;
		int				m_nState;			// +0x464: SCOURGE_
		float			m_fLength;			// +0x468: of the chain
		float			m_Unknown46c;		// the length when the whip gets a target
		DVector			m_vTarget;			// +0x470
		Timer			m_GrappleTimer;		// +0x47c
		Timer			m_FireTimer;		// +0x490
		int				m_nNextAnim;		// +0x4a4: or NO_ANIM
};

// The size is 0x1d0.
class ScourgeShot : public Shot
{
	public:

						ScourgeShot();									// 0x2008d6e0
		// The compiler makes the destructor.								// 0x2008d770

		virtual void	Init(va_list args);								// slot 3: 0x2008d7c0
		virtual bool	Start(bool bServer);							// slot 4: 0x2008d890
		virtual void	UpdateShot(float fTime);						// slot 5: 0x2008e230

		void			AddPolys(float fRoll);							// 0x2008d9f0

		DDWORD			m_Unknown28;
		DVector			m_vStart;			// +0x2c
		DVector			m_vEnd;				// +0x38
		DVector			m_vNormal;			// +0x44
		HPOLY			m_hPoly;			// +0x50
		char			m_nHitFlags;		// +0x54: 1 = a character, 2 = a surface without an impact
		WeaponType		*m_pType;			// +0x58
		PolyStrip		m_Strip;			// +0x5c
		Timer			m_ShowTimer;		// +0x19c
		Timer			m_FadeTimer;		// +0x1b0
		float			m_Unknown1c4;
		float			m_Unknown1c8;		// 30 for each second
		bool			m_bFirst;			// +0x1cc
		bool			m_bFade;			// +0x1cd
};

// The sound while the whip pulls a player. The size is 0x30.
class ScourgeGlowShot : public Shot
{
	public:

						ScourgeGlowShot();								// 0x2008e370
		virtual			~ScourgeGlowShot();								// 0x2008e3b0

		virtual void	Init(va_list args);								// slot 3: 0x2008e3c0
		virtual bool	Start(bool bServer);							// slot 4: 0x2008e3d0
		virtual void	UpdateShot(float fTime);						// slot 5: 0x2008e4b0

		void			End();											// 0x2008e5a0

		char			m_nIndex;			// +0x28: the number of the player
		HSOUNDDE		m_hSound;			// +0x2c
};

#endif  // __SCOURGESHOT_H__
