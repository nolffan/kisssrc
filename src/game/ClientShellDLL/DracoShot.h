// DracoShot.h -- the dragon head that throws fire, and its flame.
//
// cshell.dll 0x20083a60 to 0x20086420. The names are ours.

#ifndef __DRACOSHOT_H__
#define __DRACOSHOT_H__

#include "ClientWeapon.h"
#include "EffectDecls.h"
#include "ShotMgr.h"

class DracoShot;

// Something that throws a flame.
class FlameSource
{
	public:

		virtual void	GetAim(DVector *pPos, DRotation *pRot) = 0;		// slot 0
		virtual void	OnShotGone() = 0;								// slot 1: the shot does not exist after this
};

// The size is 0x378.
class DracoClientWeapon : public ClientWeapon, public FlameSource
{
	public:

						DracoClientWeapon(CClientShell *pShell);		// 0x20083a60
		virtual			~DracoClientWeapon();							// 0x20083b80

		virtual bool	Select(int nWeapon, bool bSend);				// slot 4: 0x20083c20
		virtual bool	SelectReady(bool bSend);						// slot 5: 0x20083c50
		virtual bool	Attack();										// slot 6: 0x20083cf0
		virtual void	Fire(int nIndex, DVector vPos, Rotation rRot);	// slot 7: 0x20083ee0
		virtual void	HideLight();									// slot 8: 0x20083be0
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot);	// slot 10: 0x20083d00
		virtual void	Show(bool bShow);								// slot 13: 0x20084640
		virtual void	StopAttack(bool b);								// slot 14: 0x200840e0
		virtual bool	CanAttack();									// slot 15: 0x20083f40
		virtual int		OnOtherKey(int i, char **ppArgs, int nArgs);	// slot 16: 0x20084070

		virtual void	GetAim(DVector *pPos, DRotation *pRot);			// slot 0 of FlameSource: 0x20083f60
		virtual void	OnShotGone();									// slot 1 of FlameSource: 0x20084630

		void			AddMouthSmoke(Rotation rRot);					// 0x20084160
		void			AddSniffSmoke(Rotation rRot);					// 0x20084390

		bool			m_bFiring;			// +0x320
		DracoShot		*m_pShot;			// +0x324
		Rotation		m_rRot;				// +0x328: of the camera
		Timer			m_FlashTimer;		// +0x338: until the next flash of the screen
		Timer			m_SniffTimer;		// +0x34c: smoke from the nostrils
		Timer			m_MouthTimer;		// +0x360: smoke from the mouth
		bool			m_bVisible;			// +0x374
};

// A value that changes with the time. At one limit it goes on from the other limit. The size is 0x14.
class LoopValue
{
	public:

		void			Set(float fValue, float fSpeed, float fMin, float fMax);	// 0x20086380
		void			Update(float fTime);							// 0x200863b0
		float			GetValue()			{return m_fValue;}

		float			m_fValue;			// +0x00
		float			m_fSpeed;			// +0x04
		float			m_fMin;				// +0x08
		float			m_fMax;				// +0x0c
		float			m_fRange;			// +0x10
};

#define FLAME_NODES		25
#define FLAME_RINGS		24

// A point of the line of the flame, as in Draco.h of the server. The size is 0x54.
struct FlameNode
{
	DVector		m_vPos;				// +0x00
	DVector		m_vDir;				// +0x0c: to the next node, length 1
	DVector		m_vRight;			// +0x18
	DVector		m_vUp;				// +0x24
	float		m_fLength;			// +0x30
	bool		m_bHit;				// +0x34: the flame hits the world here or before here
	float		m_fHitDist;			// +0x38
	DVector		m_vHitPos;			// +0x3c
	DVector		m_vHitNormal;		// +0x48
};

// A part of the flame that moves along the line. The size is 0x1b0.
class FlameRing
{
	public:

						// The constructor of the compiler is at 0x20084760.

		void			Create(ObjectRef container);					// 0x20086320
		void			Start();										// 0x20086350
		void			Stop();											// 0x20086370

		bool			m_bActive;			// +0x000
		PolyStrip		m_Strip;			// +0x004
		StripRing		m_Start;			// +0x144
		StripRing		m_End;				// +0x174
		float			m_fUp;				// +0x1a4: random moves of this ring
		float			m_fRight;			// +0x1a8
		float			m_fSize;			// +0x1ac
};

// The size is 0x2958.
class FlameTube
{
	public:

		void			Create(ObjectRef container);					// 0x20085a20
		void			Start();										// 0x20085a70
		void			Stop();											// 0x20085b10: no new rings
		void			Update(float fTime, FlameNode *pPath, float fLength);	// 0x20085b20
		void			UpdateRings(float fTime, FlameNode *pPath, float fLength);	// 0x20085bf0
		void			MoveRings();									// 0x200861d0: each ring goes to the next node
		void			AddRing(FlameNode *pPath);						// 0x20086200
		void			Show(bool bShow);								// 0x20086310

		bool			m_bActive;			// +0x0000: it has a ring
		bool			m_bEmit;			// +0x0001
		FlameRing		*m_pRings[FLAME_RINGS];	// +0x0004: the ring at each node, or NULL
		FlameRing		m_Rings[FLAME_RINGS];	// +0x0064
		LoopValue		m_Turn;				// +0x28e4: degrees
		LoopValue		m_U;				// +0x28f8: the place of the texture
		LoopValue		m_Repeat;			// +0x290c: the repeats of the texture along the flame
		float			m_fStartRadius;		// +0x2920
		float			m_fEndRadius;		// +0x2924
		StripColor		m_StartColor;		// +0x2928
		StripColor		m_EndColor;			// +0x2938
		float			m_fRandomUp;		// +0x2948
		float			m_fRandomRight;		// +0x294c
		float			m_fRandomSize;		// +0x2950
		bool			m_bShow;			// +0x2954
};

// The size is 0x63d4.
class DracoShot : public Shot
{
	public:

						DracoShot();									// 0x20084670
		virtual			~DracoShot();									// 0x200847b0

		virtual void	Init(va_list args);								// slot 3: 0x20084870
		virtual bool	Start(bool bServer);							// slot 4: 0x20084880
		virtual void	UpdateShot(float fTime);						// slot 5: 0x20084c10
		virtual void	OnClear();										// slot 7: 0x200859e0

		void			SetSource(FlameSource *pSource);				// 0x20084a00
		void			StartFire();									// 0x20084a10
		void			StopFire();										// 0x20084bd0
		void			Remove();										// 0x20084bf0: the shot stays until the flame is gone
		void			BuildPath(DVector vPos, DRotation rRot, bool bNew);	// 0x20084d60
		void			FindHit();										// 0x20085110
		void			UpdateHit(float fTime);							// 0x200854a0
		void			Show(bool bShow);								// 0x200859f0

		bool			m_bOwn;				// +0x28: of this player: the flame is near the camera
		bool			m_bOn;				// +0x29
		FlameSource		*m_pSource;			// +0x2c
		ObjectHandle	m_hContainer;		// +0x30
		FlameTube		m_Inner;			// +0x34
		FlameTube		m_Outer;			// +0x298c
		DVector			m_vRight;			// +0x52e4
		float			m_fLength;			// +0x52f0
		FlameNode		*m_pPath;			// +0x52f4: one of m_Paths
		FlameNode		m_Paths[2][FLAME_NODES];	// +0x52f8, +0x5b2c
		bool			m_bHit;				// +0x6360
		DDWORD			m_Unknown6364;
		DVector			m_vHitPos;			// +0x6368
		DVector			m_vHitNormal;		// +0x6374
		HPOLY			m_hHitPoly;			// +0x6380
		int				m_nHitNode;			// +0x6384
		float			m_fAngle;			// +0x6388: degrees
		bool			m_bRemove;			// +0x638c
		Timer			m_MarkTimer;		// +0x6390
		Timer			m_SmokeTimer;		// +0x63a4
		DVector			m_vLastMark;		// +0x63b8
		DVector			m_vLastSmoke;		// +0x63c4
		bool			m_bShow;			// +0x63d0
};

#endif  // __DRACOSHOT_H__
