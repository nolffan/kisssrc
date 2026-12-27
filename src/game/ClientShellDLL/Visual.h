// Visual.h -- how a particle looks.
//
// cshell.dll 0x20067d50 to 0x2006a2d0 and 0x2006bf40 to 0x2006bf70. The names
// are ours.

#ifndef __VISUAL_H__
#define __VISUAL_H__

#include "EffectObject.h"
#include "EffectPool.h"
#include "ObjectCreate.h"
#include "PolyStrip.h"
#include "PtrList.h"
#include "Rotation.h"
#include "VectorNorm.h"

class Canvas;
class CanvasSprite;

// The size is 4.
class Visual
{
	public:

		virtual			~Visual();																// 0x2006bf40
		virtual void	Update(float fTime, DVector *pPos, DRotation *pRot) = 0;
		// The same for a sprite of a canvas.
		virtual void	UpdateSprite(CanvasSprite *pSprite, float fTime, DVector *pPos, DRotation *pRot)	{}		// 0x2006bf50
		virtual bool	IsDone()						{return false;}								// 0x2006bf60
		virtual ObjectRef	GetObject()					{return ObjectRef();}						// 0x20067dc0
		virtual bool	CanDelete()						{return true;}								// 0x20067dd0
		virtual void	Release()						{}											// 0x20067de0: in place of a delete
};


// The arguments of a TrailVisual. The size is 0x2c.
class TrailVisualInfo
{
	public:

						TrailVisualInfo();			// 0x20067d50

		DVector			m_vPos;						// +0x00
		DVector			m_vDir;						// +0x0c
		float			m_fTime;					// +0x18
		float			m_fHalfWidth;				// +0x1c
		float			m_fShrink;					// +0x20: the speed of the end
		float			m_fLength;					// +0x24: of a polygon. 0
		char			*m_pSprite;					// +0x28
};

// A strip of polygons that a particle leaves. The size is 0x188.
class TrailVisual : public Visual
{
	public:

						TrailVisual();											// 0x20067d70
		virtual			~TrailVisual();											// 0x20067e30
		virtual void	Update(float fTime, DVector *pPos, DRotation *pRot);	// 0x200681a0

		ObjectRef		m_Object;					// +0x04
		PolyStrip		m_Strip;					// +0x08
		DVector			m_vLastPos;					// +0x148
		DVector			m_vLastSide;				// +0x154
		float			m_fTime;					// +0x160
		float			m_fShrink;					// +0x164
		float			m_fHalfWidth;				// +0x168
		float			m_fLength;					// +0x16c
		DVector			m_vPolyPos;					// +0x170
		float			m_fPolyTime;				// +0x17c
		char			*m_pSprite;					// +0x180
		float			m_fLeft;					// +0x184
};

TrailVisual*	CreateTrailVisual(TrailVisualInfo *pInfo);			// 0x20067ed0


// The name of a sprite file: a structure, because the copy of a SpriteInfo
// copies it as one block (0x2006d510).
struct SpriteName
{
				operator char*()	{return m_Text;}

	char		m_Text[0x100];
};

// The sprite of a visual. The size is 0x114.
class SpriteInfo
{
	public:

						SpriteInfo();				// 0x2006d4e0

		void			SetFilename(char *pName)
		{
			if(pName && pName[0])
			{
				strncpy(m_Filename, pName, sizeof(m_Filename)-1);
				m_Filename[sizeof(m_Filename)-1] = 0;
			}
			else
				m_Filename[0] = 0;
		}

		void			Fill(ObjectCreate *pCreate);			// 0x2006d570
		void			Apply(ObjectRef *pObject);				// 0x2006d5e0

		VectorObject	m_vScale;					// +0x000: 1, 1, 1
		SpriteName		m_Filename;					// +0x00c
		bool			m_bLoop;					// +0x10c: true
		bool			m_bRandomFrame;				// +0x10d
		DDWORD			m_dwFlags;					// +0x110: 0x201
};

// The size is 0x120.
class SpriteVisualInfo : public SpriteInfo
{
	public:

						SpriteVisualInfo();			// 0x2006a0d0

		DVector			m_vPos;						// +0x114
};

// A sprite. The size is 8.
class SpriteVisual : public Visual
{
	public:

						SpriteVisual();											// 0x2006a0e0
		virtual			~SpriteVisual();										// 0x2006a110
		virtual void	Update(float fTime, DVector *pPos, DRotation *pRot);	// 0x2006a2b0
		virtual ObjectRef	GetObject()		{return m_Object;}					// 0x200686d0

		ObjectRef		m_Object;					// +0x04
};

SpriteVisual*	CreateSpriteVisual(SpriteVisualInfo *pInfo);		// 0x2006a1a0


// The arguments of a FadeVisual. The size is 0x148.
class FadeVisualInfo : public SpriteInfo
{
	public:

						FadeVisualInfo();			// 0x20068620

		DVector			m_vEndScale;				// +0x114
		DVector			m_vPos;						// +0x120
		float			m_fAlpha;					// +0x12c
		float			m_fEndAlpha;				// +0x130
		float			m_fTime;					// +0x134
		float			m_fAngle;					// +0x138
		float			m_fSpin;					// +0x13c
		Canvas			*m_pCanvas;					// +0x140: 0 makes an object
		CanvasSprite	*m_pSprite;					// +0x144
};

// A sprite with a size and an alpha that change. The size is 0x54.
class FadeVisual : public SpriteVisual, public EffectItem
{
	public:

						FadeVisual();											// 0x20068670
		// The destructor is at 0x20068740.
		virtual void	Update(float fTime, DVector *pPos, DRotation *pRot);	// 0x20068ae0
		virtual void	UpdateSprite(CanvasSprite *pSprite, float fTime, DVector *pPos, DRotation *pRot);	// 0x20068c10

		virtual void	Init();													// 0x200686e0
		virtual void	Term();													// 0x20068710

		float			m_fAlpha;					// +0x14
		float			m_fEndAlpha;				// +0x18
		float			m_fTime;					// +0x1c
		float			m_fAge;						// +0x20
		float			m_fAlphaChange;				// +0x24
		DVector			m_vScale;					// +0x28
		DVector			m_vEndScale;				// +0x34
		DVector			m_vScaleChange;				// +0x40
		float			m_fAngle;					// +0x4c
		float			m_fSpin;					// +0x50
};

FadeVisual*		CreateFadeVisual(FadeVisualInfo *pInfo);			// 0x20068750


// The arguments of a ColorVisual. The size is 0x158.
class ColorVisualInfo : public SpriteInfo
{
	public:

						ColorVisualInfo();			// 0x20068cc0

		DVector			m_vEndScale;				// +0x114
		DVector			m_vPos;						// +0x120
		float			m_fAlpha;					// +0x12c
		float			m_fEndAlpha;				// +0x130
		float			m_fTime;					// +0x134
		DVector			m_vColor;					// +0x138
		DVector			m_vEndColor;				// +0x144
		Canvas			*m_pCanvas;					// +0x150: 0 makes an object
		CanvasSprite	*m_pSprite;					// +0x154
};

// A sprite with a size, a color and an alpha that change. The size is 0x64.
class ColorVisual : public SpriteVisual
{
	public:

						ColorVisual();											// 0x20068d10
		// The destructor is at 0x20068d70.
		virtual void	Update(float fTime, DVector *pPos, DRotation *pRot);	// 0x20069130
		virtual void	UpdateSprite(CanvasSprite *pSprite, float fTime, DVector *pPos, DRotation *pRot);	// 0x20069220

		float			m_fAlpha;					// +0x08
		float			m_fEndAlpha;				// +0x0c
		float			m_fTime;					// +0x10
		float			m_fAge;						// +0x14
		float			m_fAlphaChange;				// +0x18
		DVector			m_vScale;					// +0x1c
		DVector			m_vEndScale;				// +0x28
		DVector			m_vScaleChange;				// +0x34
		DVector			m_vColorChange;				// +0x40
		DVector			m_vColor;					// +0x4c
		DVector			m_vEndColor;				// +0x58
};

ColorVisual*	CreateColorVisual(ColorVisualInfo *pInfo);			// 0x20068d80


// A group of sprites of a SwarmVisual. The size is 0x12c.
class SwarmGroup : public SpriteInfo
{
	public:

						SwarmGroup();				// 0x200692f0

		int				m_nSprites;					// +0x114: 1 to 200
		float			m_fAlpha;					// +0x118
		float			m_fRadius;					// +0x11c
		float			m_fRadiusRange;				// +0x120
		float			m_fSpeed;					// +0x124
		float			m_fSpeedRange;				// +0x128
};

// The arguments of a SwarmVisual. The size is 0x264.
class SwarmVisualInfo
{
	public:

						SwarmVisualInfo();			// 0x20069340

		DVector			m_vPos;						// +0x000
		SwarmGroup		m_First;					// +0x00c
		SwarmGroup		m_Second;					// +0x138
};

// Two groups of sprites that turn around the particle. The size is 0x10.
class SwarmVisual : public Visual
{
	public:

						SwarmVisual();											// 0x20069370
		virtual			~SwarmVisual();											// 0x200693b0
		virtual void	Update(float fTime, DVector *pPos, DRotation *pRot);	// 0x200696c0

		OwnerPtrList<Visual>	m_Items;			// +0x04
};

SwarmVisual*	CreateSwarmVisual(SwarmVisualInfo *pInfo);			// 0x20069450


// A sprite that plays one time. The size is 0xc.
class PlayOnceVisual : public SpriteVisual
{
	public:

						PlayOnceVisual();										// 0x20069700
		virtual			~PlayOnceVisual();										// 0x20069740
		virtual bool	IsDone();												// 0x200698d0

		DDWORD			m_nLastFrame;				// +0x08
};

PlayOnceVisual*	CreatePlayOnceVisual(SpriteVisualInfo *pInfo);		// 0x20069750


// The arguments of an OrbitVisual. The size is 0x138.
class OrbitVisualInfo : public SpriteInfo
{
	public:

						OrbitVisualInfo();			// 0x20069c60

		float			m_fRadius;					// +0x114: 16
		DVector			m_vAxis;					// +0x118: 1, 0, 0
		DVector			m_vPos;						// +0x124
		float			m_fSpeed;					// +0x130: 2 pi in a second
		float			m_fAlpha;					// +0x134
};

// A sprite that turns around the particle. The size is 0x24.
class OrbitVisual : public Visual
{
	public:

						OrbitVisual();											// 0x20069cc0
		virtual			~OrbitVisual();											// 0x20069d00
		virtual void	Update(float fTime, DVector *pPos, DRotation *pRot);	// 0x20069f60
		virtual bool	IsDone();												// 0x2006a070

		void			SetRadius(float fRadius);								// 0x2006a080
		void			SetCenter(DVector *pPos);								// 0x2006a090
		void			SetSpeed(float fSpeed);									// 0x2006a0b0

		ObjectRef		m_Object;					// +0x04
		DVector			m_vCenter;					// +0x08
		float			m_fRadius;					// +0x14
		DBYTE			m_nAxis;					// +0x18: in the tables of the orbits
		float			m_fAngle;					// +0x1c: 0 to 256
		float			m_fSpeed;					// +0x20
};

OrbitVisual*	CreateOrbitVisual(OrbitVisualInfo *pInfo);			// 0x20069d90

#endif  // __VISUAL_H__
