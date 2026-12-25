// ContainerEffects.h -- what the player sees and hears in water, lava and other containers.
//
// cshell.dll 0x200b99b0 to 0x200ba5a0. The names are ours.

#ifndef __CONTAINEREFFECTS_H__
#define __CONTAINEREFFECTS_H__

#include "ClientGlobals.h"
#include "ContainerCodes.h"
#include "FogMgr.h"

#define NUM_CONTAINER_CODES		0x1b	// codes 0 to 0x1a have effects
#define MAX_CAMERA_CONTAINERS	8

// What occurred to a container code in the last update.
enum ContainerState
{
	CONTAINER_OUT,
	CONTAINER_IN,
	CONTAINER_ENTER,
	CONTAINER_LEAVE
};

// The size is 0x1c8.
class ContainerEffects
{
	public:

					ContainerEffects();						// 0x200b99b0
		void		Reset();								// 0x200b99d0

		// The containers at the position of the camera. pAdd and pScale get the
		// colors of the camera.
		void		Update(HLOCALOBJ *pObjects, int nObjects, DVector *pAdd, DVector *pScale);	// 0x200b9a10

		// The values for one code.
		void		GetEffects(int nCode, DVector *pAdd, DVector *pScale, FogSettings *pFog);	// 0x200b9cc0
		void		UpdateShake(int nCode);					// 0x200ba150
		void		UpdateSound(int nCode);					// 0x200ba330
		void		StartColdShake();						// 0x200ba460
		void		StartElectricShake();					// 0x200ba4e0

		bool		m_bIn[NUM_CONTAINER_CODES];				// +0x000
		float		m_fEnterTimes[NUM_CONTAINER_CODES];		// +0x01c
		float		m_fLeaveTimes[NUM_CONTAINER_CODES];		// +0x088
		int			m_nStates[NUM_CONTAINER_CODES];			// +0x0f4: CONTAINER_
		int			m_nCodes[MAX_CAMERA_CONTAINERS];		// +0x160
		bool		m_bEffects;			// +0x180: a container has effects
		bool		m_bAdd;				// +0x181: pAdd is not black
		bool		m_bScale;			// +0x182: pScale is not black
		float		m_fNextSound;		// +0x184: a time
		float		m_fShakeSize;		// +0x188
		float		m_fShakeStart;		// +0x18c: a time
		float		m_fShakeEnd;		// +0x190: a time
		float		m_fShakeTime;		// +0x194
		DDWORD		m_nShaking;			// +0x198: 0, or the bits of 1.0f
		bool		m_bFog;				// +0x19c: m_Fog replaces the fog of the world
		FogSettings	m_Fog;				// +0x1a0
};

#endif  // __CONTAINEREFFECTS_H__
