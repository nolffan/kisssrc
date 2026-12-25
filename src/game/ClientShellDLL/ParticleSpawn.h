// ParticleSpawn.h -- the arguments of the usual particles, with functions that make them.
//
// cshell.dll 0x2006c3a0 to 0x2006d4e0. The names are ours.

#ifndef __PARTICLESPAWN_H__
#define __PARTICLESPAWN_H__

#include "GameEngine.h"
#include "Motion.h"
#include "StrCopy.h"

class Canvas;
class Particle;

// A sprite with a velocity that changes. The size is 0x154.
class BlendSpawn
{
	public:

						BlendSpawn();				// 0x2006c3a0
		Particle*		Create();					// 0x2006c3f0

		DVector			m_vPos;						// +0x000
		DVector			m_vVel;						// +0x00c
		DVector			m_vEndVel;					// +0x018
		float			m_Unknown24;				// +0x024: the time of the motion
		float			m_Unknown28;				// +0x028: Create does not use it
		char			m_Filename[0x100];			// +0x02c
		bool			m_bUnknown12c;				// +0x12c: true
		DVector			m_vScale;					// +0x130
		DVector			m_vEndScale;				// +0x13c
		DDWORD			m_dwFlags;					// +0x148: 1
		float			m_fAlpha;					// +0x14c
		float			m_fEndAlpha;				// +0x150
};

// Drops of blood that fall. The size is 0x58.
class MistSpawn
{
	public:

						MistSpawn();				// 0x2006c530
		Particle*		Create(Canvas *pCanvas);	// 0x2006c590

		DVector			m_vPos;						// +0x00
		DVector			m_vVel;						// +0x0c
		DVector			m_vAccel;					// +0x18: 0, -60, 0
		char			*m_pSprite;					// +0x24
		float			m_fTime;					// +0x28
		float			m_fAlpha;					// +0x2c
		float			m_fEndAlpha;				// +0x30
		DVector			m_vScale;					// +0x34: 0.3
		DVector			m_vEndScale;				// +0x40: 0.4
		float			m_fAngle;					// +0x4c
		float			m_fSpin;					// +0x50
		DDWORD			m_dwFlags;					// +0x54
};

// Smoke that goes up. The size is 0x170.
class SmokeSpawn
{
	public:

						SmokeSpawn();				// 0x2006c720
		Particle*		Create(Canvas *pCanvas);	// 0x2006c7c0
		Particle*		Add(Canvas *pCanvas);		// 0x2006c9b0: to the canvas, or to the effects

		DVector			m_vPos;						// +0x000
		DVector			m_vVel;						// +0x00c
		DVector			m_vAccel;					// +0x018: 0, 180, 0
		DVector			m_vScale;					// +0x024: 0.4
		DVector			m_vEndScale;				// +0x030: 0.4
		FixedString<0x100>	m_Filename;				// +0x03c
		float			m_fTime;					// +0x13c
		DDWORD			m_dwFlags;					// +0x140
		DDWORD			m_Unknown144[9];			// +0x144
		MotionPathFn	m_pfnPath;					// +0x168
		void			*m_pPathUser;				// +0x16c
};

// Sparks with a strip behind them. The size is 0x38.
class SparkSpawn
{
	public:

						SparkSpawn();				// 0x2006ca00
		Particle*		Create(bool bAdd);			// 0x2006ca40

		// Turns the direction by random angles in degrees.
		void			Spread(float fYaw, float fPitch, float fRoll);		// 0x2006cb80
		void			SpreadRange(float fYawMin, float fYawMax, float fPitchMin, float fPitchMax, float fRollMin, float fRollMax);	// 0x2006ccc0

		DVector			m_vPos;						// +0x00
		DVector			m_vDir;						// +0x0c
		DVector			m_vAccel;					// +0x18: 0, -300, 0
		float			m_fTime;					// +0x24: 0.5
		float			m_fHalfWidth;				// +0x28: 1
		float			m_fSpeed;					// +0x2c: 100
		float			m_fLength;					// +0x30: 8
		char			*m_pSprite;					// +0x34
};

// A flame. The size is 0x68.
class FlameSpawn
{
	public:

						FlameSpawn();				// 0x2006cdf0
		Particle*		Create(Canvas *pCanvas);	// 0x2006ce60

		DVector			m_vPos;						// +0x00
		DVector			m_vVel;						// +0x0c
		DVector			m_vAccel;					// +0x18: 0, -180, 0
		char			*m_pSprite;					// +0x24
		float			m_fTime;					// +0x28
		float			m_fAlpha;					// +0x2c
		float			m_fEndAlpha;				// +0x30
		DVector			m_vScale;					// +0x34: 0.4
		DVector			m_vEndScale;				// +0x40: 0.4
		DDWORD			m_dwFlags;					// +0x4c
		DVector			m_vColor;					// +0x50
		DVector			m_vEndColor;				// +0x5c
};

// The parts of the two next classes. The size is 0x80.
class DriftSpawnBase
{
	public:

		DVector			m_vCenter;					// +0x00
		DVector			m_vDrift;					// +0x0c
		DVector			m_vPos;						// +0x18
		DVector			m_vVel;						// +0x24
		DVector			m_vAccel;					// +0x30: 0, -180, 0
		char			*m_pSprite;					// +0x3c
		float			m_fTime;					// +0x40
		float			m_fAlpha;					// +0x44
		float			m_fEndAlpha;				// +0x48
		DVector			m_vScale;					// +0x4c: 0.4
		DVector			m_vEndScale;				// +0x58: 0.4
		DDWORD			m_dwFlags;					// +0x64
		DVector			m_vColor;					// +0x68
		DVector			m_vEndColor;				// +0x74
};

// A flame with a CenterMotion.
class CenterFlameSpawn : public DriftSpawnBase
{
	public:

						CenterFlameSpawn();			// 0x2006d020
		Particle*		Create(Canvas *pCanvas);	// 0x2006d090
};

// A flame with a DriftMotion.
class DriftFlameSpawn : public DriftSpawnBase
{
	public:

						DriftFlameSpawn();			// 0x2006d280
		Particle*		Create(Canvas *pCanvas);	// 0x2006d2f0
};

#endif  // __PARTICLESPAWN_H__
