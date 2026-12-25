// WeaponEffectParts.h -- small parts of classes that the weapon effects use, and that other files must have.
//
// The guards are those of the full headers, so that a source file gets only one
// of the two. Remove a part from this file when its own header is in the tree.
// The names are ours.

#ifndef __WEAPONEFFECTPARTS_H__
#define __WEAPONEFFECTPARTS_H__

#include "ClientGlobals.h"
#include "Rotation.h"
#include "Timer.h"

#ifndef __CLIENTOBJECT_H__
#define __CLIENTOBJECT_H__

// A handle that a function takes by value. The size is 4.
class ObjectRef
{
	public:

					ObjectRef()							{m_hObject = 0;}
					ObjectRef(HLOCALOBJ hObject)		{m_hObject = hObject;}	// 0x2007b5e0

		HLOCALOBJ	m_hObject;			// +0x00
};

// A handle that is a member of a class. The size is 4.
class ObjectHandle
{
	public:

					ObjectHandle()						{m_hObject = 0;}	// 0x200b98f0
					ObjectHandle(HLOCALOBJ hObject)		{m_hObject = hObject;}
					operator HLOCALOBJ()				{return m_hObject;}

		char*		FindNode(char *pName);				// 0x200b96c0: the name in the model, or NULL

		HLOCALOBJ	m_hObject;			// +0x00
};

// Something that must know when the client deletes an object. Only slot 0 is known.
class ObjectHook
{
	public:

		virtual void	OnDelete(ObjectRef object) = 0;
};

extern ObjectHook	*g_pObjectHook;		// 0x201c5d64

inline void SetObjectScale(HLOCALOBJ hObject, float x, float y, float z)
{
	DVector vScale(x, y, z);
	g_pClientDE->SetObjectScale(hObject, &vScale);
}

#endif  // __CLIENTOBJECT_H__


#ifndef __AIMFRAME_H__
#define __AIMFRAME_H__

// A position with a direction. The size is 0x40.
struct AimFrame
{
				AimFrame()			{}
				AimFrame(DVector *pPos, DRotation *pRot)
	{
		g_pClientDE->GetRotationVectors(pRot, &m_vUp, &m_vRight, &m_vForward);
		m_vPos = *pPos;
		m_rRot = *(Rotation*)pRot;
	}
	void		Set(DVector *pPos, DRotation *pRot)
	{
		g_pClientDE->GetRotationVectors(pRot, &m_vUp, &m_vRight, &m_vForward);
		m_vPos = *pPos;
		m_rRot = *(Rotation*)pRot;
	}

	DVector		m_vPos;				// +0x00
	Rotation	m_rRot;				// +0x0c
	DVector		m_vForward;			// +0x1c
	DVector		m_vRight;			// +0x28
	DVector		m_vUp;				// +0x34
};

#endif  // __AIMFRAME_H__


#ifndef __POLYSTRIP_H__
#define __POLYSTRIP_H__

// Red, green, blue, alpha. The size is 0x10.
class StripColor
{
	public:

					StripColor()	{}
					StripColor(float r, float g, float b, float a)
					{
						m_Color[0] = (r > 1.0f) ? r * (1.0f/255.0f) : r;
						m_Color[1] = (g > 1.0f) ? g * (1.0f/255.0f) : g;
						m_Color[2] = (b > 1.0f) ? b * (1.0f/255.0f) : b;
						m_Color[3] = a;
					}
		void		operator=(const StripColor &other)					// 0x2004d010
					{
						m_Color[0] = other.m_Color[0];
						m_Color[1] = other.m_Color[1];
						m_Color[2] = other.m_Color[2];
						m_Color[3] = other.m_Color[3];
					}

		float		m_Color[4];
};

// A corner of a polygon. The size is 0x28.
struct StripVertex
{
	void		SetColor(float r, float g, float b, float a)	{m_Color[0] = r; m_Color[1] = g; m_Color[2] = b; m_Color[3] = a;}
	void		SetColor(const StripColor &color)				{*(StripColor*)m_Color = color;}

	DVector		m_vPos;				// +0x00
	float		m_U, m_V;			// +0x0c
	float		m_Unknown14;
	float		m_Color[4];			// +0x18: red, green, blue, alpha
};

// The size is 0xa4.
struct StripQuad
{
	DDWORD		m_dwFlags;			// +0x00
	StripVertex	m_Corners[4];		// +0x04
};

// One polygon. The size is 0xf4.
struct StripPoly : public StripQuad
{
				StripPoly();								// 0x200b5a10

	StripQuad*	Create(HLOCALOBJ hContainer);				// 0x200b5b40
	void		Remove();									// 0x200b5d40

	DBYTE		m_Unknowna4[0x50];
};

// The size is 0x140.
class PolyStrip : public StripPoly
{
	public:

						~PolyStrip();						// 0x200b3800

		DBYTE			m_Unknownf4[0x4c];
};

#endif  // __POLYSTRIP_H__


#ifndef __STRIPSPHERE_H__
#define __STRIPSPHERE_H__

// A sphere of polygons. The size is 0xe4.
class StripSphere
{
	public:

						StripSphere();						// 0x200b6760
						~StripSphere();						// 0x200b67e0

		void			Create(int nStrips, int nSegments, char *pSprite);	// 0x200b67f0
		void			Update(AimFrame frame, DVector vScale);	// 0x200b6ab0
		void			DeletePolys();						// 0x200b7250
		void			Remove();							// 0x200b7280

		HLOCALOBJ		m_hObject;				// +0x00
		DBYTE			m_Unknown04[0x74];
		StripColor		m_Color;				// +0x78
		float			m_fU;					// +0x88
		float			m_fV;					// +0x8c
		float			m_fRepeatU;				// +0x90
		float			m_fRepeatV;				// +0x94
		float			m_fTurn;				// +0x98: degrees
		float			m_fStart;				// +0x9c: 0 to 1, the part of the sphere
		DBYTE			m_Unknowna0[0x44];
};

#endif  // __STRIPSPHERE_H__


#ifndef __RIBBON_H__
#define __RIBBON_H__

class Ribbon;

// Something that has ribbons: it gives the two ends of the edge.
class RibbonSource
{
	public:

		virtual void	GetEdge(Ribbon *pRibbon, DVector *pPos1, DVector *pPos2) = 0;	// slot 0
};

// The size is 0xb18.
class Ribbon
{
	public:

						Ribbon();									// 0x2009b7c0

		virtual bool	Create();									// slot 0: 0x2009b800
		virtual void	Remove();									// slot 1: 0x2009b9c0
		virtual void	Start();									// slot 2: 0x2009ba10
		virtual void	Stop();										// slot 3: 0x2009ba50: no new polygons
		virtual float	Update(float fTime) = 0;					// slot 4: 1 if the ribbon is gone
		virtual bool	IsActive();									// slot 5: 0x2009c2a0

		void			Show(bool bShow);							// 0x2009c240

		RibbonSource	*m_pSource;			// +0x04
		HLOCALOBJ		m_hParent;			// +0x08: the ribbon moves with this object
		char			*m_pSprite;			// +0x0c
		float			m_fSpeed;			// +0x10
		bool			m_bActive;			// +0x14
		HLOCALOBJ		m_Object;			// +0x18
		DBYTE			m_Unknown01c[0x9b4];
		PolyStrip		m_Strip;			// +0x9d0
		DBYTE			m_Unknownb10[0x8];
};

// Each part of the ribbon goes away after m_fLife seconds. The size is 0xcec.
class TimedRibbon : public Ribbon
{
	public:

						TimedRibbon();								// 0x2009c530

		virtual void	Start();									// slot 2: 0x2009c5b0
		virtual float	Update(float fTime);						// slot 4: 0x2009c610

		float			m_fLife;			// +0xb18
		float			m_fMinStep;			// +0xb1c: seconds between two edges
		float			m_fEmitTime;		// +0xb20: 0 = no limit
		DBYTE			m_Unknownb24[0x1c8];
};

#endif  // __RIBBON_H__


#ifndef __DRACOSHOT_H__
#define __DRACOSHOT_H__

// Something that has a flame: it gives the place and the direction.
class FlameSource
{
	public:

		virtual void	GetAim(DVector *pPos, DRotation *pRot) = 0;		// slot 0
		virtual void	OnShotGone() = 0;								// slot 1: the shot does not exist after this
};

// The size is 0x63d4.
class DracoShot
{
	public:

		void			SetSource(FlameSource *pSource);				// 0x20084a00
		void			StartFire();									// 0x20084a10
		void			StopFire();										// 0x20084bd0
		void			Remove();										// 0x20084bf0: the shot stays until the flame is gone
};

#endif  // __DRACOSHOT_H__


#ifndef __SHOTMGR_H__
#define __SHOTMGR_H__

#define NO_SHOT_ID			-1
#define SHOT_DRACO			6

class Shot;

// The size is 0x14.
class ShotMgr
{
	public:

		static Shot*	AddShot(ShotMgr *pMgr, ObjectRef owner, int nType, bool bServer, char nID, ...);	// 0x2009d1f0
};

extern ShotMgr			g_ShotMgr;			// 0x201c0f00

#endif  // __SHOTMGR_H__


#ifndef __FLAMECOLUMN_H__
#define __FLAMECOLUMN_H__

// The effect of a column of flames. The callers put the address 0x201a0fbc in ecx:
// thus the function is a member.
class FlameColumnCreator
{
	public:

		void			Add(DVector *pPos, DVector *pDir, char *pSprite, float fTime, float fScale);	// 0x200622e0
};

extern FlameColumnCreator	g_FlameColumns;		// 0x201a0fbc

#endif  // __FLAMECOLUMN_H__

#endif  // __WEAPONEFFECTPARTS_H__
