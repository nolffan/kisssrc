// ParticleSystem.h -- CParticleSystem, an object that emits particles.
//
// object.lto 0x1004a190 to 0x1004ad10. The names of the functions and of the members are ours.

#ifndef __PARTICLESYSTEM_H__
#define __PARTICLESYSTEM_H__

#include "BaseClass.h"
#include "StrCopy.h"

// The size is 0x19c.
class CParticleSystem : public CBaseClass
{
	public:

						CParticleSystem();						// 0x1004a750
		virtual			~CParticleSystem();						// 0x1004a7f0

		static CParticleSystem*	Find(char *pName);				// 0x1004a6c0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1004a800
		virtual void	InitialUpdate(int nType);							// 0x1004aa20
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1004ac20
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1004abf0

		void			Stop();									// 0x1004abb0
		void			Start();								// 0x1004abd0

		DBYTE			m_bOn;					// +0x54
		long			m_nFlags;				// +0x58
		float			m_fBurstWait;			// +0x5c
		float			m_fPerSecond;			// +0x60
		float			m_fEmissionRadius;		// +0x64
		float			m_fMinVel;				// +0x68
		float			m_fMaxVel;				// +0x6c
		float			m_fVelOffset;			// +0x70
		float			m_fLifetime;			// +0x74
		float			m_fRadius;				// +0x78
		float			m_fGravity;				// +0x7c
		float			m_fRotationVel;			// +0x80
		char			m_Texture[0x80];		// +0x84
		DVector			m_vColor1;				// +0x104
		DVector			m_vColor2;				// +0x110
		char			m_Name[0x7f];			// +0x11c
};

#endif  // __PARTICLESYSTEM_H__
