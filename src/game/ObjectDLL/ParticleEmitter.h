// ParticleEmitter.h -- CParticleEmitter, an object that emits sprites.
//
// object.lto 0x10049530 to 0x1004a190. The names of the functions and of the members are ours.

#ifndef __PARTICLEEMITTER_H__
#define __PARTICLEEMITTER_H__

#include "BaseClass.h"

// The size is 0x98.
class CParticleEmitter : public CBaseClass
{
	public:

						CParticleEmitter();						// 0x10049b60
		virtual			~CParticleEmitter();					// 0x10049ba0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10049bb0
		virtual void	InitialUpdate(int nType);							// 0x10049c60
		virtual void	SetOn(bool bOn);						// 0x10049530
		virtual bool	IsOn();									// 0x10049560

		char			m_Name[64];				// +0x54
		bool			m_bOn;					// +0x94
};

#endif  // __PARTICLEEMITTER_H__
