// GalaxionShot.h -- the vortex weapon of the Celestial, and its vortex.
//
// cshell.dll 0x20086c10 to 0x20088c10. The names are ours.

#ifndef __GALAXIONSHOT_H__
#define __GALAXIONSHOT_H__

#include "ClientWeapon.h"
#include "ShotMgr.h"

// The size is 0x31c.
class GalaxionWeapon : public ClientWeapon
{
	public:

						GalaxionWeapon(CClientShell *pShell);			// 0x20086c10
		virtual			~GalaxionWeapon();								// 0x20086cf0

		virtual void	Fire(int nIndex, DVector vPos, Rotation rRot);	// slot 7: 0x20086d40
		virtual void	WriteAttack(HMESSAGEWRITE hWrite);				// slot 20: 0x20086da0
};

// The tunnel from the weapon to the vortex. The size is 0x19c.
class GalaxionBeam
{
	public:

						GalaxionBeam(AimFrame frame, float fLength, float fRadius);	// 0x20087490
						~GalaxionBeam();								// 0x200875a0

		bool			Update(float fTime);							// 0x200875f0: false if the beam is gone

		AimFrame		m_Frame;			// +0x00
		float			m_fLength;			// +0x40
		Timer			m_Timer;			// +0x44
		PolyStrip		m_Strip;			// +0x58
		float			m_fAngle;			// +0x198
};

// A particle that flies out of the vortex, or into it. The size is 0x90.
class VortexParticle
{
	public:

						VortexParticle(AimFrame frame, float fRadius, float fTime);	// 0x20088490
						~VortexParticle();								// 0x20088770

		bool			Update(float fTime, float fPart, int nState);	// 0x200887b0: false if it is gone
		void			SetScale(float fScale);							// 0x20088be0

		ObjectHandle	m_Object;			// +0x00
		AimFrame		m_Frame;			// +0x04
		float			m_fRadius;			// +0x44
		Timer			m_Timer;			// +0x48
		float			m_fAngle;			// +0x5c
		float			m_fSpeed;			// +0x60
		float			m_fDist;			// +0x64
		DVector			m_vOffset;			// +0x68
		Rotation		m_Unknown74;
		float			m_Unknown84[3];		// random numbers
};

#define MAX_VORTEX_PARTICLES	128
#define NUM_VORTEX_ENDS			3

enum VortexState
{
	VORTEX_OPENS,
	VORTEX_OPEN,
	VORTEX_CLOSES
};

// The size is 0x2a4.
class GalaxionVortex
{
	public:

						GalaxionVortex(AimFrame frame, float fLength, float fRadius);	// 0x20087830
						~GalaxionVortex();								// 0x20087e20

		bool			Update(float fTime);							// 0x20087f40: false if the vortex is gone
		void			UpdateParticles(float fTime);					// 0x200882f0

		AimFrame		m_Frame;			// +0x00
		float			m_fLength;			// +0x40
		Timer			m_Timer;			// +0x44
		int				m_nState;			// +0x58: a VortexState
		float			m_fRadius;			// +0x5c
		int				m_nParticles;		// +0x60
		VortexParticle	*m_pParticles[MAX_VORTEX_PARTICLES];	// +0x64
		float			m_fNextParticle;	// +0x264
		ObjectHandle	m_Ends[NUM_VORTEX_ENDS];	// +0x268: sprites
		Rotation		m_rEnds[NUM_VORTEX_ENDS];	// +0x274
};

// The size is 0xf4.
class GalaxionShot : public Shot
{
	public:

						GalaxionShot(ObjectRef &object);	// 0x20086e20
		virtual			~GalaxionShot();					// 0x20086ed0

		virtual void	Init(va_list args);					// slot 3: 0x20086f70
		virtual bool	Start(bool bServer);				// slot 4: 0x20086fd0
		virtual void	UpdateShot(float fTime);			// slot 5: 0x20087360

		DVector			m_vStart;			// +0x28
		DVector			m_vEnd;				// +0x34
		DVector			m_vNormal;			// +0x40
		float			m_fVortexLength;	// +0x4c
		float			m_fRadius;			// +0x50
		Timer			m_DelayTimer;		// +0x54
		AimFrame		m_EndFrame;			// +0x68
		AimFrame		m_StartFrame;		// +0xa8
		float			m_fLength;			// +0xe8
		GalaxionBeam	*m_pBeam;			// +0xec
		GalaxionVortex	*m_pVortex;			// +0xf0
};

#endif  // __GALAXIONSHOT_H__
