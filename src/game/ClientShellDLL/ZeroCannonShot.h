// ZeroCannonShot.h -- the ice gun, and its shot.
//
// cshell.dll 0x20098dc0 to 0x2009b7c0. The names are ours.

#ifndef __ZEROCANNONSHOT_H__
#define __ZEROCANNONSHOT_H__

#include "ClientWeapon.h"
#include "EffectDecls.h"
#include "ShotMgr.h"

// The size is 0x3c0.
class ZeroCannonClientWeapon : public ClientWeapon
{
	public:

						ZeroCannonClientWeapon(CClientShell *pShell);	// 0x20098dc0
		virtual			~ZeroCannonClientWeapon();						// 0x20098e90

		virtual bool	Create();										// slot 1: 0x20098f80
		virtual void	HideMuzzle();									// slot 3: 0x20098f50
		virtual bool	Select(int nWeapon, bool bSend);				// slot 4: 0x20099150
		virtual bool	SelectReady(bool bSend);						// slot 5: 0x20099180
		virtual bool	Attack();										// slot 6: 0x20099290
		virtual void	Fire(int nIndex, DVector vPos, Rotation rRot);	// slot 7: 0x200996c0
		virtual void	HideLight();									// slot 8: 0x20098ee0
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot);	// slot 10: 0x20099340
		virtual void	UpdateAlways(float fTime);						// slot 11: 0x200994e0
		virtual void	Show(bool bShow);								// slot 13: 0x20099560
		virtual void	StopAttack(bool b);								// slot 14: 0x200995e0
		virtual void	OnAnimEnd();									// slot 18: 0x20099590

		void			UpdateSmoke();									// 0x20099cc0
		void			AddBarrelSmoke(DVector vPos, Rotation rRot);	// 0x20099e90
		void			AddNodeSmoke(DVector vPos, Rotation rRot, int nNode);	// 0x2009a050
		// The rays of the server, in this client: the ray can go back from the world.
		void			FireRays(AimFrame *pAim);						// 0x2009b200

		DDWORD			m_Unknown31c;
		DDWORD			m_Unknown320;
		float			m_fGlow;			// +0x324: 0 to 1
		float			m_fGlowSpeed;		// +0x328
		Timer			m_LoopTimer;		// +0x32c: until the animation of the attack does not loop
		Timer			m_IdleTimer;		// +0x340
		Timer			m_SteamTimer;		// +0x354
		Timer			m_AimTimer;			// +0x368: after an attack, the first rays do not go straight
		bool			m_bSmoke;			// +0x37c
		float			m_fKick;			// +0x380: degrees
		Timer			m_Unknown384;
		Timer			m_Unknown398;
		float			m_Unknown3ac;
		DDWORD			m_Unknown3b0;
		float			m_fSmokeTime;		// +0x3b4
		bool			m_bFirstShot;		// +0x3b8
		Canvas			*m_pCanvas;			// +0x3bc
};

// The size is 0x180.
class ZeroCannonShot : public Shot
{
	public:

						ZeroCannonShot();								// 0x2009a1d0
		virtual			~ZeroCannonShot();								// 0x2009a260

		virtual void	Init(va_list args);								// slot 3: 0x2009a320
		virtual bool	Start(bool bServer);							// slot 4: 0x2009a4e0
		virtual void	UpdateShot(float fTime);						// slot 5: 0x2009af60

		void			CreateLine(bool bLast);							// 0x2009a620
		void			CreatePieces();									// 0x2009a9e0
		void			AddPiece(DVector vPos, DVector vDir);			// 0x2009acf0
		void			UpdateLine(float fPart);						// 0x2009b010
		void			AddMark(DVector vPos, DVector vNormal, HPOLY hPoly);	// 0x2009b160

		DDWORD			m_Unknown28;
		DVector			m_vStart;			// +0x2c
		DVector			m_vEnd;				// +0x38
		DVector			m_vNormal;			// +0x44
		HPOLY			m_hPoly;			// +0x50
		DBYTE			m_nHitFlags;		// +0x54
		WeaponType		*m_pType;			// +0x58
		DVector			m_vDir;				// +0x5c
		DVector			m_vLine;			// +0x68: m_vEnd - m_vStart
		float			m_fLength;			// +0x74
		float			m_fDist;			// +0x78
		int				m_nPieces;			// +0x7c: the calls of CreatePieces
		bool			m_bLast;			// +0x80: the ray does not go back from the world
		float			m_fWidth;			// +0x84
		StripPoly		m_Poly;				// +0x88
		Canvas			*m_pCanvas;			// +0x17c
};

#endif  // __ZEROCANNONSHOT_H__
