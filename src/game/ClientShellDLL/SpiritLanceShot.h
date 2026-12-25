// SpiritLanceShot.h -- the lance of the Beast King, and its beam.
//
// cshell.dll 0x2008e990 to 0x2008ffa0. The names are ours.

#ifndef __SPIRITLANCESHOT_H__
#define __SPIRITLANCESHOT_H__

#include "ClientWeapon.h"
#include "ShotMgr.h"

// The size is 0x31c.
class SpiritLanceWeapon : public ClientWeapon
{
	public:

						SpiritLanceWeapon(CClientShell *pShell);		// 0x2008e990
		virtual			~SpiritLanceWeapon();							// 0x2008ea20

		virtual void	Fire(int nIndex, DVector vPos, Rotation rRot);	// slot 7: 0x2008ea90
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot);	// slot 10: 0x2008ea70
		virtual int		OnOtherKey(int i, char **ppArgs, int nArgs);	// slot 16: 0x2008ebb0
};

// The beam from the player to the end of the shot. The size is 0x1a4.
class LanceBeam
{
	public:

						LanceBeam(AimFrame frame, float fLength, float f3);	// 0x2008f440
						~LanceBeam();									// 0x2008f6d0

		bool			Update(float fTime);							// 0x2008f770: false at the end

		AimFrame		m_Frame;			// +0x00
		float			m_fLength;			// +0x40
		ObjectHandle	m_hContainer;		// +0x44
		Timer			m_Timer;			// +0x48
		PolyStrip		m_Strip;			// +0x5c
		float			m_fAngle;			// +0x19c: random, and not used
		float			m_Unknown1a0;		// 30
};

// The ring at the end of the shot. The size is 0x204.
class LanceRing
{
	public:

						LanceRing(DVector vPos, DVector vNormal);		// 0x2008f970
						~LanceRing();									// 0x2008fe00

		bool			Update(float fTime);							// 0x2008fe50: false at the end

		AimFrame		m_Frame;			// +0x00
		HLOCALOBJ		m_hContainer;		// +0x40
		Timer			m_Timer;			// +0x44
		PolyStrip		m_Strip;			// +0x58
		float			m_fAngle;			// +0x198: random, and not used
		DDWORD			m_Unknown19c[2];
		StripRing		m_Inner;			// +0x1a4
		StripRing		m_Outer;			// +0x1d4
};

// The size is 0xb0.
class SpiritLanceShot : public Shot
{
	public:

						SpiritLanceShot();								// 0x2008ebf0
		virtual			~SpiritLanceShot();								// 0x2008ec80

		virtual void	Init(va_list args);								// slot 3: 0x2008ed10
		virtual bool	Start(bool bServer);							// slot 4: 0x2008ed50
		virtual void	UpdateShot(float fTime);						// slot 5: 0x2008f3b0

		DVector			m_vPos;				// +0x28
		DVector			m_vDir;				// +0x34
		DVector			m_Unknown40;
		float			m_fLength;			// +0x4c
		DDWORD			m_Unknown50;
		LanceBeam		*m_pBeam;			// +0x54
		LanceRing		*m_pRing;			// +0x58
		Timer			m_ShowTimer;		// +0x5c
		AimFrame		m_Frame;			// +0x70
};

#endif  // __SPIRITLANCESHOT_H__
