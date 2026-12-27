// Explosion.h -- the explosions, and the effects of the hits of some weapons.
//
// cshell.dll 0x200775a0 to 0x2007a3d0. The names are ours. The server sends
// an explosion with SendExplosion. The program does not use FreezeRing and
// WindBolt.

#ifndef __EXPLOSION_H__
#define __EXPLOSION_H__

#include <stdarg.h>
#include "EffectDecls.h"

#define SFX_EXPLOSION			0x42

#define MAX_EXPLOSIONS			50

enum ExplosionType
{
	EXPLOSION_FIREBALL,		// retail makes a smoke explosion also
	EXPLOSION_SMOKE,
	EXPLOSION_2,			// nothing
	EXPLOSION_WIND
};

// An effect that ends after a time. The size is 0x1c.
class TimedEffect
{
	public:

						TimedEffect();							// 0x20077b30
		virtual			~TimedEffect();							// 0x20077b70
		virtual bool	Update(float fTime);						// 0x20077b80: false at the end

		ObjectHandle		m_hObject;					// +0x04
		Timer			m_Timer;					// +0x08
};

// A sprite of fire. The size is 0x20.
class Fireball : public TimedEffect
{
	public:

						Fireball(DVector vPos, DVector vNormal);	// 0x20077cc0
		virtual			~Fireball();								// 0x20077ef0
		virtual bool	Update(float fTime);						// 0x20077f60

		float			m_fScale;					// +0x1c
};

// Smoke, a light, sparks and a fireball. The size is 0x28.
class SmokeExplosion : public TimedEffect
{
	public:

						SmokeExplosion(DVector vPos, DVector vNormal);	// 0x20077fc0
		virtual			~SmokeExplosion();							// 0x200785a0
		virtual bool	Update(float fTime);						// 0x20078660

		bool			m_bLit;						// +0x1c: the light was there for one update
		ObjectHandle		m_hLight;					// +0x20
		Fireball		*m_pFireball;				// +0x24
};

#define NUM_FREEZE_SPRITES		16

// A sprite of a FreezeRing. The size is 0xc.
class FreezeSprite
{
	public:

						FreezeSprite()		{}

		void			SetObject(ObjectRef object)	{m_hObject = object.m_hObject;}		// 0x200789c0
		void			Update(DVector vPos, float fSize, float fTime, float fFraction);	// 0x20078af0

		ObjectHandle		m_hObject;					// +0x00
		float			m_fPitch;					// +0x04: degrees
		float			m_fYaw;						// +0x08
};

// A ring of ice around a point. The program does not use it. The size is 0xec.
class FreezeRing : public TimedEffect
{
	public:

						FreezeRing(DVector vPos, DVector vNormal, float fSize);	// 0x200787b0
		virtual			~FreezeRing();								// 0x200789f0
		virtual bool	Update(float fTime);						// 0x20078a80

		DVector			m_vPos;						// +0x1c
		float			m_fSize;					// +0x28
		FreezeSprite	m_Sprites[NUM_FREEZE_SPRITES];	// +0x2c
};

// Only the constructor uses it. The size is 0x40.
struct WindRingUnknown
{
					WindRingUnknown()	{memset(m_Unknown00, 0, sizeof(m_Unknown00));}

	DDWORD			m_Unknown00[16];
};

// A ring of polygons that becomes larger. The size is 0x1b8.
class WindRing
{
	public:

						WindRing(DVector vPos, DVector vNormal, float fRadius);	// 0x200792f0
						~WindRing();								// 0x200793c0
		bool			Update(float fTime);						// 0x20079410

		DVector			m_vPos;						// +0x00
		DVector			m_vNormal;					// +0x0c
		float			m_fRadius;					// +0x18
		DDWORD			m_Unknown1c;
		WindRingUnknown	m_Unknown20;				// +0x20
		Timer			m_Timer;					// +0x60
		float			m_fAngle;					// +0x74: degrees
		PolyStrip		m_Strip;					// +0x78
};

// A sprite that turns around a direction and goes away from a point. The
// program does not use it. The size is 0xa4.
class WindBolt
{
	public:

						WindBolt(float fTime, DVector vPos, DVector vNormal, float fDist);	// 0x20079db0
						~WindBolt();								// 0x2007a000
		bool			Update(float fTime, float fFraction);		// 0x2007a060

		ObjectHandle		m_hObject;					// +0x00
		Timer			m_Timer;					// +0x04
		Timer			m_MoveTimer;				// +0x18
		DVector			m_vPos;						// +0x2c
		DVector			m_vNormal;					// +0x38
		float			m_fDist;					// +0x44
		float			m_fAngle;					// +0x48: degrees
		float			m_fTilt;					// +0x4c
		DDWORD			m_Unknown50;
		DDWORD			m_Unknown54;				// +0x54: 0
		Rotation		m_Rot;						// +0x58
		DVector			m_vForward;					// +0x68
		DVector			m_vUp;						// +0x74
		DVector			m_vRight;					// +0x80
		Lightning		*m_pLightning;				// +0x8c
		Timer			m_LightningTimer;			// +0x90
};

#define NUM_SPHERE_BOLTS		4

// A line of lightning from the center of a WindSphere. The size is 0x24.
struct SphereBolt
{
	Lightning			*m_pLightning;				// +0x00
	Timer				m_Timer;					// +0x04
	DVector				m_vEnd;						// +0x18
};

// Two spheres of polygons, and lightning. The size is 0x298.
class WindSphere
{
	public:

						WindSphere(DVector vPos, DVector vNormal, float fRadius);	// 0x20079660
						~WindSphere();								// 0x20079830
		bool			Update(float fTime);						// 0x20079920

		DVector			m_vPos;						// +0x000
		DVector			m_vNormal;					// +0x00c
		float			m_fRadius;					// +0x018
		DDWORD			m_Unknown1c;				// +0x01c: 0
		OwnerPtrList<WindBolt>	m_Bolts;			// +0x020: always empty, ~: 0x2007a370
		Timer			m_Timer;					// +0x02c
		StripSphere		m_Outer;					// +0x040
		StripSphere		m_Inner;					// +0x124
		SphereBolt		m_SphereBolts[NUM_SPHERE_BOLTS];	// +0x208
};

enum WindPart
{
	WINDPART_LIGHT,
	WINDPART_RING,
	WINDPART_SPHERE,
	NUM_WIND_PARTS
};

// The explosion of the missile of the wind blade. The size is 0x48.
class WindExplosion : public TimedEffect
{
	public:

						WindExplosion(DVector vPos, DVector vNormal);	// 0x20078cc0
		virtual			~WindExplosion();							// 0x20078e10
		virtual bool	Update(float fTime);						// 0x20078ec0

		// These give false at the end.
		bool			UpdateLight(float fTime);					// 0x20078f20
		bool			UpdateRing(float fTime);					// 0x20079110
		bool			UpdateSphere(float fTime);					// 0x20079200

		DVector			m_vPos;						// +0x1c
		DVector			m_vNormal;					// +0x28
		bool			m_bActive[NUM_WIND_PARTS];	// +0x34
		ObjectHandle		m_hLight;					// +0x38
		bool			m_bLit;						// +0x3c: the light was there for one update
		WindSphere		*m_pSphere;					// +0x40
		WindRing		*m_pRing;					// +0x44
};

class ExplosionCreator : public SfxCreator
{
	public:

						ExplosionCreator()		{m_List.Create(MAX_EXPLOSIONS);}	// 0x20077610
						~ExplosionCreator();	// 0x200776a0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20077700
		virtual void	Update(float fTime);						// 0x20077aa0
		virtual void	OnObjectRemove(ObjectRef &object)	{}		// 0x20077b10
		virtual void	Clear()								{}		// 0x20077b20
		// The arguments are the type (a char), the position and the normal.
		virtual void	Add(ObjectRef &object, DBYTE nId, ...);		// 0x200777f0

		void			Create(char nType, DVector vPos, DVector vNormal);	// 0x200777ac

		OwnerPtrList<TimedEffect>	m_List;			// +0x04, ~: 0x2007a320
};

#endif  // __EXPLOSION_H__
