// ParticleSystem.h -- an object of the level that has particles of the engine.
//
// cshell.dll 0x20058540 to 0x20059110. The names are ours.

#ifndef __PARTICLESYSTEM_H__
#define __PARTICLESYSTEM_H__

#include "SfxMgr.h"
#include "Rotation.h"

#define SFX_PARTICLESYSTEM		0x26

#define PARTICLESYSTEM_ON		2		// the user flags of the object of the server

// The size is 0xdc.
class ParticleSystem : public ActiveItem
{
	public:

						ParticleSystem()	{Init();}				// 0x20058b20
						~ParticleSystem()	{Term();}				// 0x20058b40

		virtual void	Init();										// 0x20058b50
		virtual void	Term();										// 0x20058c10
		virtual void	Update(float fTime);						// 0x20058dc0
		virtual bool	IsDone();									// 0x20059000

		bool			Setup(ObjectRef &object, DVector *pPos, DRotation *pRot);	// 0x20058c20
		void			Clear();									// 0x20059010

		HLOCALOBJ		m_hSystem;					// +0x10
		HLOCALOBJ		m_hObject;					// +0x14: of the server
		bool			m_bFirst;					// +0x18
		float			m_fInterval;				// +0x1c
		float			m_fLastTime;				// +0x20
		DVector			m_vMinOffset;				// +0x24
		DVector			m_vMaxOffset;				// +0x30
		DVector			m_vMinVel;					// +0x3c
		DVector			m_vMaxVel;					// +0x48
		DDWORD			m_nUserFlags;				// +0x54
		char			*m_pTexture;				// +0x58
		float			m_fGravity;					// +0x5c: -500
		float			m_fRadius;					// +0x60: 500
		float			m_Unknown64;				// 1
		DVector			m_Unknown68;
		DRotation		m_Unknown74;
		DVector			m_Unknown84;
		DVector			m_Unknown90;
		DVector			m_vColor1;					// +0x9c
		DVector			m_vColor2;					// +0xa8
		DDWORD			m_nFlags;					// +0xb4
		float			m_fBurstWait;				// +0xb8
		float			m_fPerSecond;				// +0xbc
		float			m_fEmissionRadius;			// +0xc0
		float			m_fMinVelY;					// +0xc4
		float			m_fMaxVelY;					// +0xc8
		float			m_fVelOffset;				// +0xcc
		float			m_fLifetime;				// +0xd0
		float			m_fUnknownD4;				// +0xd4: the server sends a radius here
		float			m_fRotationVel;				// +0xd8
};

class ParticleSystemCreator : public SfxTimedObjectPoolCreator<ParticleSystem>
{
	public:

						ParticleSystemCreator()	{m_pPool = new ActivePool<ParticleSystem>(64);}	// 0x20058590

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x200586b0
		virtual void	Update(float fTime);						// 0x20058990
		// OnObjectRemove: 0x20058a20
		// Clear: 0x20058ab0
};

#endif  // __PARTICLESYSTEM_H__
