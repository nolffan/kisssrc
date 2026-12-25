// MagmaCannonShot.h -- the magma cannon of the Demon, and the lines of its shots.
//
// cshell.dll 0x20089000 to 0x2008aa80. The names are ours.

#ifndef __MAGMACANNONSHOT_H__
#define __MAGMACANNONSHOT_H__

#include "ClientWeapon.h"
#include "ShotMgr.h"

#define MAX_MAGMA_SHOTS		20

// The size is 0x330.
class MagmaCannonWeapon : public ClientWeapon
{
	public:

						MagmaCannonWeapon(CClientShell *pShell);		// 0x20089000
		virtual			~MagmaCannonWeapon();							// 0x20089090

		virtual void	HideMuzzle();									// slot 3: 0x20089110
		virtual bool	SelectReady(bool bSend);						// slot 5: 0x20089150
		virtual bool	Attack();										// slot 6: 0x20089210
		virtual void	Fire(int nIndex, DVector vPos, Rotation rRot);	// slot 7: 0x200894d0
		virtual void	HideLight();									// slot 8: 0x200890e0
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot);	// slot 10: 0x20089250
		virtual void	UpdateAlways(float fTime);						// slot 11: 0x20089450
		virtual void	Show(bool bShow);								// slot 13: 0x20089790
		virtual void	WriteAttack(HMESSAGEWRITE hWrite);				// slot 20: 0x200895a0

		void			AddSmoke(int nExhaust, bool bStop);				// 0x200895c0

		float			m_fHeat;			// +0x31c: it makes the smoke of the two exhausts
		float			m_fLastHeat;		// +0x320
		HSOUNDDE		m_hSmokeSound;		// +0x324: SOUND_FAILED if the sound does not play
		bool			m_bSmoke;			// +0x328
		Canvas			*m_pCanvas;			// +0x32c
};

// The size is 0x17c.
class MagmaCannonShot : public Shot
{
	public:

						MagmaCannonShot();								// 0x200897c0
		virtual			~MagmaCannonShot();								// 0x20089840

		virtual void	Init(va_list args);								// slot 3: 0x200898d0
		virtual bool	Start(bool bServer);							// slot 4: 0x20089a10
		virtual void	UpdateShot(float fTime);						// slot 5: 0x20089f60

		void			Remove();										// 0x20089890
		void			AddMarks(DVector vPos, DVector vNormal, HPOLY hPoly);	// 0x2008a0c0

		DDWORD			m_Unknown28;
		DVector			m_vStart;			// +0x2c
		DVector			m_vEnd;				// +0x38
		DVector			m_vNormal;			// +0x44
		HPOLY			m_hPoly;			// +0x50
		char			m_nHitFlags;		// +0x54: 1 = a character, 2 = a surface without an impact
		WeaponType		*m_pType;			// +0x58
		DVector			m_vDir;				// +0x5c
		DVector			m_vLine;			// +0x68
		float			m_fLength;			// +0x74
		float			m_fDist;			// +0x78
		float			m_fTime;			// +0x7c
		float			m_fLeft;			// +0x80
		DDWORD			m_Unknown84;
		StripPoly		m_Poly;				// +0x88
};

// All shots of one attack of a player. The seed gives the same spread as on the server.
void	FireMagmaBlast(int nID, DVector vPos, DVector vDir, int nSeed);	// 0x2008a280
void	FireMagmaShot(DBYTE nID, AimFrame frame);								// 0x2008a690

#endif  // __MAGMACANNONSHOT_H__
