// EffectDecls.h -- what the weapons and the HUD use of the special effects.
//
// The classes belong to the files Effect.h, SfxMgr.h and PolyStrip.h of the
// effects, which have all of their functions. This file has the same guards,
// so that a source file gets only one of the two. The names are ours.

#ifndef __EFFECTDECLS_H__
#define __EFFECTDECLS_H__

#include "AimFrame.h"
#include "ClientObject.h"
#include "PtrList.h"

#ifndef __EFFECT_H__
#define __EFFECT_H__

// Something that changes with the time and then ends. The size is 4.
class Effect
{
	public:

		virtual			~Effect();							// 0x20071b40
		virtual void	Update(float fTime) = 0;
		virtual bool	IsDone() = 0;
};

// An effect that owns an object of the client. The size is 8.
class ObjectEffect : public Effect
{
	public:

						ObjectEffect(ObjectRef &object);	// 0x20075950
		virtual			~ObjectEffect();					// 0x200759c0

		void			SetObject(ObjectRef &object);		// 0x20075a10
		void			DeleteObject();						// 0x20075a20

		ObjectRef		m_Object;			// +0x04
};

#endif  // __EFFECT_H__


#ifndef __SFXMGR_H__
#define __SFXMGR_H__

class SfxCreator
{
	public:

		// A new object, or a message without an object.
		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)		{}	// 0x200801f0
		// A message for an effect that is there.
		virtual void	OnMessage(DBYTE nId, HMESSAGEREAD hMessage)						{}	// 0x20080200
		virtual void	Update(float fTime)												{}	// 0x20080210
		virtual void	OnObjectRemove(ObjectRef &object)								{}	// 0x20080220
		virtual void	Clear()															{}	// 0x20080230
};

// A static object of this class registers a creator.
class SfxRegister
{
	public:

				SfxRegister(DBYTE nId, SfxCreator *pCreator);	// 0x2007ff90
};

bool	AddEffect(Effect *pEffect);									// 0x200800d0
void	SetRemoveHidden(bool bRemove);								// 0x20080290

#endif  // __SFXMGR_H__


#ifndef __POLYSTRIP_H__
#define __POLYSTRIP_H__

// A corner of a polygon. The size is 0x28.
struct StripVertex
{
	void		SetColor(float r, float g, float b, float a)	{m_Color[0] = r; m_Color[1] = g; m_Color[2] = b; m_Color[3] = a;}

	DVector		m_vPos;				// +0x00
	float		m_U, m_V;			// +0x0c
	float		m_Unknown14;		// +0x14
	float		m_Color[4];			// +0x18: red, green, blue, alpha
};

struct StripPoly;

// A circle or an ellipse in space, for AddCylinder. The size is 0x30.
struct StripRing
{
				StripRing()			{m_fAngle = 0.0f; m_fHeight = 10.0f; m_fWidth = 10.0f;}

	void		Set(DVector vPos, DVector vDir, float fRadius, float fAngle);			// 0x200b57b0
	void		Set(AimFrame frame, float fRadius, float fAngle);						// 0x200b58f0
	void		Set(AimFrame frame, float fWidth, float fHeight, float fAngle);			// 0x200b5950

	DVector		m_vCenter;			// +0x00
	DVector		m_vUp;				// +0x0c
	float		m_fHeight;			// +0x18
	DVector		m_vRight;			// +0x1c
	float		m_fWidth;			// +0x28
	float		m_fAngle;			// +0x2c: degrees, where the ring starts
};

// The first bytes are a polygon: the next that AddPoly makes. The size is 0x140.
class PolyStrip
{
	public:

						PolyStrip(int nMax);								// 0x200b3770
						~PolyStrip();										// 0x200b3800

		StripPoly*		AddPoly();											// 0x200b3a30
		StripPoly*		AddPoly(HLOCALOBJ hContainer, char *pSprite);		// 0x200b3d00
		StripPoly*		AddPoly(char *pSprite);								// 0x200b3cd0
		void			SetSprite(char *pSprite);							// 0x200b3d30
		void			UpdateColors();										// 0x200b3d50
		void			Shorten(int nSides, float fDist);					// 0x200b40f0
		// m_nMax polygons between two rings.
		void			AddCylinder(StripRing *pStart, StripRing *pEnd);	// 0x200b4490
		StripPoly*		GetFirst();											// 0x200b51f0
		void			DeletePoly(StripPoly *pPoly);						// 0x200b5260
		void			DeleteAll();										// 0x200b5480
		void			Clear();											// 0x200b5510: DeleteAll and DeleteContainer
		void			SetContainer(HLOCALOBJ hContainer);					// 0x200b5530
		void			CreateContainer(char *pSprite);						// 0x200b5550
		void			DeleteContainer();									// 0x200b56f0
		void			Show(bool bShow);									// 0x200b5750
		void			SetColorMode(int nMode);							// 0x200b57a0

		DDWORD			m_dwFlags;			// +0x00
		StripVertex		m_Corners[4];		// +0x04
		DDWORD			m_Unknowna4[20];	// +0xa4
		int				m_nMax;				// +0xf4
		int				m_nItems;			// +0xf8
		StripPoly		**m_pItems;			// +0xfc
		HLOCALOBJ		m_hContainer;		// +0x100
		bool			m_Unknown104;
		DDWORD			m_Unknown108;
		float			m_fLength[2];		// +0x10c: of the two long sides
		float			m_fMidLength;		// +0x114
		float			m_Unknown118[2];
		int				m_nLongSide;		// +0x120
		int				m_nMaxPolys;		// +0x124
		float			m_fU;				// +0x128: the place of the texture
		float			m_fV;				// +0x12c
		float			m_fScaleU;			// +0x130
		float			m_fScaleV;			// +0x134
		int				m_nColorMode;		// +0x138: 1 makes UpdateColors work
		char			*m_pSprite;			// +0x13c
};

#endif  // __POLYSTRIP_H__


#ifndef __TRIGTABLE_H__
#define __TRIGTABLE_H__

float	SinDegrees(int nAngle);				// 0x200dc3c0
float	CosDegrees(int nAngle);				// 0x200dc3e0
float	SinDegrees(float fAngle);			// 0x200dc420
float	CosDegrees(float fAngle);			// 0x200dc440

#endif  // __TRIGTABLE_H__

#endif  // __EFFECTDECLS_H__
