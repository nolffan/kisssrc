// StargazeShot.h -- the star weapon of the Starbearer, and the stars that fall on its targets.
//
// cshell.dll 0x20090340 to 0x200933c0. The names are ours.

#ifndef __STARGAZESHOT_H__
#define __STARGAZESHOT_H__

#include "ClientWeapon.h"
#include "Ribbon.h"
#include "ShotMgr.h"

#define MAX_HAND_STARS		32

class StargazeWeapon;

// The second base class of the weapon. Nothing calls its function.
class StargazeBase
{
	public:

		virtual void	Unknown0(int p1)	{}							// 0x20090420
};

// A star that flies around the hand of the player, with a ribbon. The size is 0xb84.
class HandStar : public RibbonSource
{
	public:

						HandStar(StargazeWeapon *pWeapon);				// 0x200912a0
						~HandStar();									// 0x200914a0

		virtual void	GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2);	// slot 0: 0x20091720

		bool			Update(float fTime);							// 0x20091500: false at the end

		Timer			m_Timer;			// +0x04
		StargazeWeapon	*m_pWeapon;			// +0x18
		float			m_fScale;			// +0x1c: of the model of the weapon
		FadeRibbon		m_Ribbon;			// +0x20
		float			m_fSpeed;			// +0xb50: 1, and more during an attack
		float			m_fWaveStart;		// +0xb54
		float			m_fWaveEnd;			// +0xb58
		float			m_fWaveSize;		// +0xb5c
		float			m_fWaves;			// +0xb60
		float			m_fForward;			// +0xb64
		float			m_fUp;				// +0xb68
		float			m_fWidth;			// +0xb6c
		float			m_fAngleX;			// +0xb70
		float			m_fAngleY;			// +0xb74
		float			m_fRightPos;		// +0xb78: the middle of the path
		float			m_fUpPos;			// +0xb7c
		float			m_fForwardPos;		// +0xb80
};

// The size is 0x504.
class StargazeWeapon : public ClientWeapon, public StargazeBase
{
	public:

						StargazeWeapon(CClientShell *pShell);			// 0x20090340
		virtual			~StargazeWeapon();								// 0x20090450

		virtual bool	Select(int nWeapon, bool bSend);				// slot 4: 0x200904e0
		virtual bool	SelectReady(bool bSend);						// slot 5: 0x20090510
		virtual bool	Attack();										// slot 6: 0x20090700
		virtual void	Fire(int nIndex, DVector vPos, Rotation rRot);	// slot 7: 0x20090f70
		virtual void	HideLight();									// slot 8: 0x200904b0
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot);	// slot 10: 0x20090730
		virtual void	Show(bool bShow);								// slot 13: 0x20091040
		virtual int		OnOtherKey(int i, char **ppArgs, int nArgs);	// slot 16: 0x200911f0
		virtual void	OnAnimEnd();									// slot 18: 0x200910c0

		void			UpdateGlow(float fTime);						// 0x20090790
		void			UpdateStars(float fTime);						// 0x20090dc0
		void			RemoveAll();									// 0x20091140

		float			m_Unknown320;		// 0
		float			m_Unknown324;		// 2
		Timer			m_ShrinkTimer;		// +0x328: the glow becomes small
		Timer			m_ShowTimer;		// +0x33c: the glow and the stars become visible
		bool			m_bFast;			// +0x350: during an attack
		StripPoly		m_Glow;				// +0x354
		ObjectHandle	m_hContainer;		// +0x448
		DVector			m_vAngles;			// +0x44c: of the glow
		DVector			m_vPhase;			// +0x458
		Timer			m_AttackTimer;		// +0x464
		float			m_fNextStar;		// +0x478
		int				m_nStars;			// +0x47c
		HandStar		*m_pStars[MAX_HAND_STARS];	// +0x480
		bool			m_bShowStars;		// +0x500
};

enum
{
	STAR_FLY,				// to the target
	STAR_HOLD,				// above the target. It is not known if the game uses it
	STAR_FALL,				// through the target
	STAR_END
};

// The size is 0x1c0.
class FlyingStar
{
	public:

						FlyingStar(DVector vPos, DVector vDir, ObjectRef target);	// 0x20091ef0
						~FlyingStar();									// 0x200921c0

		bool			Update(float fTime);							// 0x20092210: false at the end
		void			UpdateFly(float fTime);							// 0x200923a0
		void			UpdateHold(float fTime);						// 0x20092700
		void			UpdateFall(float fTime);						// 0x200927a0
		void			UpdatePoly();									// 0x20092840
		bool			IsHit();										// 0x20092c10
		void			SetState(int nState);							// 0x20092c20

		DVector			m_vPos;				// +0x00
		ObjectRef		m_hTarget;			// +0x0c
		ObjectRef		m_hContainer;		// +0x10
		float			m_fRoll;			// +0x14: degrees in this frame
		Rotation		m_rRot;				// +0x18
		float			m_fSin1;			// +0x28
		float			m_fSin2;			// +0x2c
		float			m_fPhase1;			// +0x30
		float			m_fPhase2;			// +0x34
		float			m_fDist;			// +0x38: from the player to the target
		float			m_fDistPart;		// +0x3c: of the maximum distance
		float			m_fAlpha;			// +0x40
		float			m_fTop;				// +0x44: of the target
		float			m_fHeight;			// +0x48
		float			m_fSize;			// +0x4c
		Timer			m_FallTimer;		// +0x50
		Timer			m_HoldTimer;		// +0x64
		bool			m_bHit;				// +0x78
		DVector			m_vVel;				// +0x7c
		AimFrame		m_Frame;			// +0x88
		int				m_nState;			// +0xc8: STAR_
		StripPoly		m_Poly;				// +0xcc
};

// The light around the target. The size is 0x224.
class StarHit
{
	public:

						StarHit(DVector vPos, ObjectRef target);		// 0x20092c90
						~StarHit();										// 0x20093040

		bool			Update(float fTime);							// 0x200930f0: false at the end

		DVector			m_vPos;				// +0x00
		DVector			m_vStart;			// +0x0c
		HLOCALOBJ		m_hTarget;			// +0x18
		PolyStrip		m_Strip;			// +0x1c
		Timer			m_Timer;			// +0x15c
		StripRing		m_Top;				// +0x170
		StripRing		m_Bottom;			// +0x1a0
		float			m_fWidth;			// +0x1d0
		DVector			m_vBase;			// +0x1d4: the lowest point of the target
		float			m_fHeight;			// +0x1e0
		DVector			m_vTopPos;			// +0x1e4
		DVector			m_vBottomPos;		// +0x1f0
		DVector			m_vUp;				// +0x1fc
		DVector			m_vRight;			// +0x208
		DVector			m_vForward;			// +0x214
		HLOCALOBJ		m_hContainer;		// +0x220
};

// One target. The size is 0x4c.
class StargazeShot : public Shot
{
	public:

						StargazeShot();									// 0x20091bc0
		virtual			~StargazeShot();								// 0x20091c10

		virtual void	Init(va_list args);								// slot 3: 0x20091cb0
		virtual bool	Start(bool bServer);							// slot 4: 0x20091d00
		virtual void	UpdateShot(float fTime);						// slot 5: 0x20091da0

		void			RemoveStar();									// 0x20091e90
		void			RemoveHit();									// 0x20091ec0

		DVector			m_vPos;				// +0x28
		DVector			m_vDir;				// +0x34
		ObjectRef		m_hTarget;			// +0x40
		FlyingStar		*m_pStar;			// +0x44
		StarHit			*m_pHit;			// +0x48
};

#endif  // __STARGAZESHOT_H__
