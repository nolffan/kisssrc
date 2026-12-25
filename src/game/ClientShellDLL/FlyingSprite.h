// FlyingSprite.h -- a sprite that moves with the physics and then goes away.
//
// cshell.dll 0x20071260 to 0x20071b40. The names are ours.

#ifndef __FLYINGSPRITE_H__
#define __FLYINGSPRITE_H__

#include "MovingObject.h"
#include "EffectPool.h"

class BeamTrail;

// The size is 0x6c.
class FlyingSprite : public BouncingObject, public ActiveItem
{
	public:

						FlyingSprite();									// 0x20071260
						~FlyingSprite();								// 0x200712e0

		// The functions of BouncingObject
		virtual void	Setup(char *pSprite, DVector *pPos, float fTime, float fAlpha, float fInStart, float fInTime, float fOutStart, float fOutTime, float fScale, float fBounce, bool bAdditive);	// 0x20071340
		virtual void	Clear();										// 0x20071550
		virtual void	UpdateEffect(float fTime);						// 0x20071670: Update of MovingObject is a different function
		virtual bool	IsDone();										// 0x200716d0

		// The functions of ActiveItem
		virtual void	Init()											// 0x2005c4d0
		{
			m_fAge = 0.0f;
			m_fAlpha = 1.0f;
			m_fTime = 1.0f;
			m_fInStart = 0.0f;
			m_fInTime = 0.5f;
			m_fOutStart = 0.5f;
			m_fOutTime = 0.5f;
			m_bFading = false;
			Reset();
		}
		virtual void	Term()			{Clear();}						// 0x2005c500

		void			UpdateAlpha();									// 0x20071590

		float			m_fTime;					// +0x4c
		float			m_fAge;						// +0x50
		float			m_fAlpha;					// +0x54
		float			m_fInStart;					// +0x58
		float			m_fInTime;					// +0x5c
		float			m_fOutStart;				// +0x60
		float			m_fOutTime;					// +0x64
		bool			m_bFading;					// +0x68: the sprite touched something
};

// The same with a trail. The size is 0x74.
class TrailSprite : public FlyingSprite
{
	public:

						TrailSprite();									// 0x20071720
						~TrailSprite();									// 0x200717f0

		virtual void	Setup(char *pSprite, DVector *pPos, float fTime, float fAlpha, float fInStart, float fInTime, float fOutStart, float fOutTime, float fScale, float fBounce, bool bAdditive);	// 0x20071870
		virtual void	Clear();										// 0x200719d0
		virtual void	UpdateEffect(float fTime);						// 0x200719f0
		virtual bool	IsDone();										// 0x20071ae0
		virtual void	SetTrail(char *pSprite, float fHalfWidth, float fAlpha, float fSegmentLength, float fMaxLength, float fShrink, bool bUnlit, bool bAdditive);	// 0x20071930

		virtual void	Init()			{FlyingSprite::Init();}			// 0x200717a0
		virtual void	Term()			{Clear(); FlyingSprite::Term();}	// 0x200717d0

		BeamTrail		*m_pTrail;					// +0x6c
		float			m_fHalfWidth;				// +0x70
};

#endif  // __FLYINGSPRITE_H__
