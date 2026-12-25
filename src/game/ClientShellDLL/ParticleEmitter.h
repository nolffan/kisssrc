// ParticleEmitter.h -- an object of the level that emits sprites.
//
// cshell.dll 0x200575f0 to 0x20058540. The names are ours.

#ifndef __PARTICLEEMITTER_H__
#define __PARTICLEEMITTER_H__

#include <string.h>
#include "SfxMgr.h"
#include "Rotation.h"

#define SFX_PARTICLEEMITTER		0x37

class Canvas;

// The size is 0xf0.
class ParticleEmitter : public ActiveItem
{
	public:

						ParticleEmitter()							// 0x20057790
		{
			Init();
		}
						~ParticleEmitter()							// 0x200577d0
		{
			Term();
			m_hObject = 0;
		}

		virtual void	Init();										// 0x20057de0
		virtual void	Term();										// 0x20057df0

		void			AddCanvas();								// 0x20057ba0
		void			Setup(HLOCALOBJ hObject, char *pSprite, float fStartScale, float fEndScale, DBYTE bBlend, float fLifetime,
							float fMinTime, float fMaxTime, float fSpread, float fMinVel, float fMaxVel, DVector *pDir, DVector *pGravity,
							DBYTE bOriented, float fRadius, float fStartAlpha, float fEndAlpha);	// 0x20057ca0
		void			Update(float fTime);						// 0x20057e20
		void			DeleteCanvas();

		HLOCALOBJ		m_hObject;					// +0x10
		char			m_Sprite[0x80];				// +0x14
		float			m_fStartScale;				// +0x94
		float			m_fEndScale;				// +0x98
		DBYTE			m_bBlend;					// +0x9c
		float			m_fLifetime;				// +0xa0
		float			m_fMinTime;					// +0xa4
		float			m_fMaxTime;					// +0xa8
		float			m_fSpread;					// +0xac
		float			m_fMinVel;					// +0xb0
		float			m_fMaxVel;					// +0xb4
		float			m_fRadius;					// +0xb8
		float			m_fEndAlpha;				// +0xbc
		float			m_fStartAlpha;				// +0xc0
		Rotation		m_Rot;						// +0xc4
		DVector			m_vGravity;					// +0xd4
		DBYTE			m_bOriented;				// +0xe0
		float			m_fInterval;				// +0xe4: until the next sprite
		float			m_fTime;					// +0xe8
		Canvas			*m_pCanvas;					// +0xec: only with the variable CanvasParticles
};

class ParticleEmitterCreator : public SfxPoolCreator<ParticleEmitter>
{
	public:

						ParticleEmitterCreator()	{m_pPool = new ActivePool<ParticleEmitter>(256);}	// 0x20057660
						~ParticleEmitterCreator()	{DeletePool();}	// 0x200577f0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20057820
		// Update: 0x20057a10
		// OnObjectRemove: 0x20057a40
		// Clear: 0x20057b30
};

#endif  // __PARTICLEEMITTER_H__
