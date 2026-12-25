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
#include "StrCopy.h"
#include "Timer.h"
#include "canvas_de.h"

class CanvasSprite;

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

void	SetRemoveBiased(bool bRemove);								// 0x20080290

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
void	OnSfxObjectRemove(ObjectRef object, bool bKeepItems);		// 0x20080180
void	SetRemoveHidden(bool bRemove);								// 0x20080290

#endif  // __SFXMGR_H__


#include "PolyStrip.h"


#include "TrigTable.h"


#ifndef __PARTICLESPAWN_H__
#define __PARTICLESPAWN_H__

class Canvas;
class Particle;

// Gives a point that moves.
typedef void (*MotionPathFn)(DVector *pPos);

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
		void			Spread(float fYaw, float fPitch, float fRoll);		// 0x2006cb80

		DVector			m_vPos;						// +0x00
		DVector			m_vDir;						// +0x0c
		DVector			m_vAccel;					// +0x18: 0, -300, 0
		float			m_fTime;					// +0x24: 0.5
		float			m_fHalfWidth;				// +0x28: 1
		float			m_fSpeed;					// +0x2c: 100
		float			m_fLength;					// +0x30: 8
		char			*m_pSprite;					// +0x34
};

#endif  // __PARTICLESPAWN_H__


#ifndef __VISUAL_H__
#define __VISUAL_H__

// How a particle looks. The size is 4.
class Visual
{
	public:

		virtual			~Visual();																// 0x2006bf40
		virtual void	Update(float fTime, DVector *pPos, DRotation *pRot) = 0;
		virtual void	UpdateSprite(CanvasSprite *pSprite, float fTime, DVector *pPos, DRotation *pRot)	{}		// 0x2006bf50
		virtual bool	IsDone()						{return false;}								// 0x2006bf60
		virtual ObjectRef	GetObject()					{return ObjectRef();}						// 0x20067dc0
};

// The arguments of a FadeVisual. The size is 0x148. The effects have the first part as a base class.
class FadeVisualInfo
{
	public:

						FadeVisualInfo();			// 0x20068620

		DVector			m_vScale;					// +0x000: 1, 1, 1
		char			m_Filename[0x100];			// +0x00c
		bool			m_bLoop;					// +0x10c: true
		bool			m_bRandomFrame;				// +0x10d
		DDWORD			m_dwFlags;					// +0x110: 0x201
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

class FadeVisual;

FadeVisual*		CreateFadeVisual(FadeVisualInfo *pInfo);			// 0x20068750

#endif  // __VISUAL_H__


#ifndef __MOTION_H__
#define __MOTION_H__

// How a particle moves. The size is 4.
class Motion
{
	public:

		virtual			~Motion();										// 0x2006bf10
		virtual void	Update(float fTime) = 0;
		virtual bool	IsDone() = 0;
		virtual void	GetPos(DVector *pPos, DRotation *pRot) = 0;		// not all motions give a rotation
		virtual bool	CanDelete()			{return true;}				// 0x2006a350
		virtual void	Release()			{}							// 0x2006a360: in place of a delete
};

// The arguments of a PoolFallMotion. The size is 0x54.
class FallMotionInfo
{
	public:

						FallMotionInfo();			// 0x2006a2d0, 0x2006a760

		DVector			m_vPos;						// +0x00
		DVector			m_vVel;						// +0x0c
		DVector			m_vAccel;					// +0x18: 0, -1200, 0
		float			m_fTime;					// +0x24
		DVector			m_vUnknown28[3];			// +0x28
		MotionPathFn	m_pfnPath;					// +0x4c
		void			*m_pPathUser;				// +0x50
};

// A motion with a constant acceleration, that also follows a point.
class PoolFallMotion : public Motion
{
};

PoolFallMotion*	CreatePoolFallMotion(FallMotionInfo *pInfo);			// 0x2006a3a0

#endif  // __MOTION_H__


#ifndef __PARTICLE_H__
#define __PARTICLE_H__

class Trail;

// The size is 0x10.
class Particle : public Effect
{
	public:

						Particle();												// 0x2006bf80
		virtual			~Particle();											// 0x2006bfc0
		virtual void	Update(float fTime);									// 0x2006c080
		virtual bool	IsDone();												// 0x2006c120

		Motion			*m_pMotion;					// +0x04
		Visual			*m_pVisual;					// +0x08
		Trail			*m_pTrail;					// +0x0c
};

#endif  // __PARTICLE_H__


#ifndef __CANVAS_H__
#define __CANVAS_H__

// A sprite of a canvas, and the particle that moves it. The size is 0x58.
class CanvasParticle : public Particle
{
	public:

		virtual			~CanvasParticle();								// 0x2006da50
		virtual void	Update(float fTime);							// 0x2006d680
		virtual void	Reset();										// 0x2006d720
		virtual void	Release();										// 0x2006d770

		void			SetColor(float r, float g, float b, float a)
		{
			m_vColor.x = r;
			m_vColor.y = g;
			m_vColor.z = b;
			m_fAlpha = a;
		}

		DVector			m_vPos;						// +0x10
		Rotation		m_Rot;						// +0x1c
		float			m_fAngle;					// +0x2c
		DVector			m_vScale;					// +0x30
		DVector			m_vColor;					// +0x3c
		float			m_fAlpha;					// +0x48
		DDWORD			m_dwFlags;					// +0x4c
		HCANVASSPRITE	m_hSprite;					// +0x50
		Canvas			*m_pCanvas;					// +0x54
};

// The second base class of CanvasSprite is not here.
class CanvasSprite : public CanvasParticle
{
};

// An object that draws many sprites itself. The size is 0xc.
class Canvas
{
	public:

						Canvas(int nMax);								// 0x2006d890
						~Canvas();										// 0x2006dbe0

		virtual CanvasSprite*	Alloc();								// 0x2006deb0
		virtual bool	Remove(CanvasSprite *pSprite);					// 0x2006def0
		virtual bool	Add(CanvasSprite *pSprite);						// 0x2006e050
		virtual void	Update(float fTime);							// 0x2006e2c0
		virtual void	Move(DVector *pPos, DRotation *pRot, float fTime);	// 0x2006e100
		virtual void	DrawAll(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser);	// 0x2006e460
		virtual void	Draw(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser);		// 0x2006e480
		virtual void	DrawSame(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser);	// 0x2006e520
		virtual int		GetCount();										// 0x2006db30
		virtual CanvasSprite*	GetFirst();								// 0x2006db40
		virtual void	Clear();										// 0x2006db50

		ObjectRef		m_Object;					// +0x04
		void			*m_pSprites;				// +0x08
};

// pUser is the Canvas.
void	DrawCanvas(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser);			// 0x2006f590

Canvas*	CreateCanvas(DVector *pPos, DRotation *pRot, char *pSprite, DDWORD dwFlags, CanvasDrawFn pfnDraw, int nMax);	// 0x2006dc50

#endif  // __CANVAS_H__


#ifndef __WALLMARK_H__
#define __WALLMARK_H__

// A mark on the world that goes away. The size is 0x1c. The effects have no name for it yet.
class WallMark
{
	public:

		virtual void	Unknown0(int p1);								// 0x200665c0
		virtual bool	Unknown1();										// 0x200665d0

		HLOCALOBJ		m_hObject;			// +0x04
		Timer			m_Timer;			// +0x08
};

// nKind: 0 to 2. It is not known what it does.
ObjectRef	AddWallMark(DVector vPos, DVector vNormal, char *pSprite, HPOLY hPoly, int nKind);					// 0x20066560
WallMark*	AddTimedWallMark(DVector vPos, DVector vNormal, char *pSprite, HPOLY hPoly, int nKind, float fTime);	// 0x200665e0

// A sprite on the world that becomes larger and goes away. The size is 0x24.
class GrowingMark : public Effect
{
	public:

		virtual void	Update(float fTime);							// 0x200668f0
		virtual bool	IsDone();										// 0x20066970

		HLOCALOBJ		m_hObject;			// +0x04
		Timer			m_Timer;			// +0x08
		float			m_fGrow;			// +0x1c
		float			m_fScale;			// +0x20: at the start
};

GrowingMark*	AddGrowingMark(DVector vPos, DVector vNormal, char *pSprite, HPOLY hPoly, int nKind,
							float fTime, float fScale, float fEndScale);				// 0x20066790

#endif  // __WALLMARK_H__


#ifndef __LIGHTNING_H__
#define __LIGHTNING_H__

// A flash of lightning between two points. The size is 0x1e4.
class Lightning
{
	public:

						Lightning();						// 0x200041f0
						~Lightning();						// 0x200043b0

		bool			Create(DVector *pStart, DVector *pEnd);	// 0x20004580
		void			Remove();							// 0x20004b30
		void			Update(float fTime, DVector *pStart, DVector *pEnd);	// 0x200051b0
		void			Show(bool bShow);					// 0x20005e30
		void			SetOffset(float fMin, float fMax)	{m_fMinOffset = fMin; m_fMaxOffset = fMax;}

		void			SetSprite(char *pSprite, int nWidth, int nHeight)
		{
			if(!pSprite)
				return;
			CopyPathName(m_Sprite, pSprite);
			m_nWidth = nWidth;
			m_nHeight = nHeight;
			m_fMinUV = 1.0f / nWidth;
			m_fMaxUV = 1.0f - 1.0f / nWidth;
		}

		char			m_Sprite[0x80];			// +0x00
		int				m_nWidth;				// +0x80: of the texture. Not sure
		int				m_nHeight;				// +0x84: not sure
		float			m_fMinUV;				// +0x88
		float			m_fMaxUV;				// +0x8c
		float			m_fWidth;				// +0x90: half of the width of the line
		float			m_fMinLength;			// +0x94: of a segment
		float			m_fMinOffset;			// +0x98: for a length of 1
		float			m_fMaxOffset;			// +0x9c
		DBYTE			m_Unknowna0[0x3c];
		bool			m_bStartFlare;			// +0xdc
		bool			m_bEndFlare;			// +0xdd
		DBYTE			m_Unknownde[0x106];
};

#endif  // __LIGHTNING_H__


#ifndef __STRIPSPHERE_H__
#define __STRIPSPHERE_H__

#define MAX_SPHERE_STRIPS		25

// A sphere of polygons, one strip for each ring. The size is 0xe4.
class StripSphere
{
	public:

						StripSphere();						// 0x200b6760
						~StripSphere();						// 0x200b67e0

		void			Create(int nSegments, int nStrips, char *pSprite);	// 0x200b67f0
		void			Update(DVector vPos, DVector vDir, DVector vScale);	// 0x200b68d0
		void			Update(AimFrame frame, DVector vScale);	// 0x200b6ab0
		void			DeletePolys();						// 0x200b7250
		void			Remove();							// 0x200b7280

		ObjectHandle	m_hObject;				// +0x00
		bool			m_bOwner;				// +0x04
		PolyStrip		*m_pStrips[MAX_SPHERE_STRIPS];	// +0x08
		int				m_nStrips;				// +0x6c
		int				m_nSegments;			// +0x70
		float			m_fStripAngle;			// +0x74
		StripColor		m_Color;				// +0x78
		float			m_fU;					// +0x88
		float			m_fV;					// +0x8c
		float			m_fRepeatU;				// +0x90
		float			m_fRepeatV;				// +0x94
		float			m_fTurn;				// +0x98: degrees
		float			m_fStart;				// +0x9c: 0 to 1
		float			m_fEnd;					// +0xa0
		AimFrame		m_Frame;				// +0xa4
};

#endif  // __STRIPSPHERE_H__


#ifndef __NODESPRITE_H__
#define __NODESPRITE_H__

#define SFX_NODESPRITE			0x1c

// A sprite on a node of a model: it fades when the camera cannot see it. The size is 0x44.
class NodeSprite
{
	public:

						NodeSprite();								// 0x20056cd0
						~NodeSprite();								// 0x20056d30

		virtual void	Init();										// 0x20056d40
		virtual void	Term();										// 0x20056d80
		virtual void	Update(float fTime);						// 0x20056f70
		virtual bool	IsDone();									// 0x200574d0

		// nSprite is a line of SpriteIndices.txt, and nNode of NodeIndices.txt.
		bool			Setup(HLOCALOBJ hModel, DBYTE nId, DBYTE nNode, DBYTE nSprite, float fEndTime, float fTime);	// 0x20056d90

		void			SetFadeInTime(float fTime)
		{
			m_fFadeInTime = fTime;
			m_fInRate = m_fAlpha / fTime;
		}
		void			SetFadeOutTime(float fTime)
		{
			m_fFadeOutTime = fTime;
			m_fOutRate = m_fAlpha / fTime;
		}
		void			SetAlpha(float fAlpha)
		{
			m_fAlpha = fAlpha;
			SetFadeInTime(m_fFadeInTime);
			SetFadeOutTime(m_fFadeOutTime);
		}

		DDWORD			m_Unknown04[3];
		HLOCALOBJ		m_hObject;					// +0x10
		HLOCALOBJ		m_hModel;					// +0x14
		float			m_fInterval;				// +0x18: between two tests
		float			m_fTimer;					// +0x1c
		bool			m_bVisible;					// +0x20
		int				m_nState;					// +0x24
		DBYTE			m_nId;						// +0x28
		DBYTE			m_nNode;					// +0x29
		float			m_fEndTime;					// +0x2c
		float			m_fFadeInTime;				// +0x30
		float			m_fInRate;					// +0x34
		float			m_fFadeOutTime;				// +0x38
		float			m_fOutRate;					// +0x3c
		float			m_fAlpha;					// +0x40: when the camera sees it
};

#endif  // __NODESPRITE_H__


#ifndef __EFFECTPOOL_H__
#define __EFFECTPOOL_H__

// An item of a pool of the client. Each file has its own copies of the two functions.
class EffectItem
{
	public:

						EffectItem()		{m_bUsed = false; m_pNextFree = 0;}

		virtual void	Init()				{}
		virtual void	Term()				{}

		bool			m_bUsed;			// +0x04
		EffectItem		*m_pNextFree;		// +0x08
};

// An item that can be in the list of an ActivePool.
class ActiveItem : public EffectItem
{
	public:

						ActiveItem()		{m_pNextActive = 0;}

		ActiveItem		*m_pNextActive;		// +0x0c
};

#endif  // __EFFECTPOOL_H__


#ifndef __BEAMTRAIL_H__
#define __BEAMTRAIL_H__

// The two ends of the edge of a trail.
struct TrailEdge
{
	DVector			m_vLeft;
	DVector			m_vRight;
};

class TrailSegment;

// A trail of polygons behind an object that moves. The size is 0xa4.
class BeamTrail
{
	public:

						BeamTrail(int nMax);							// 0x2006fd90
						~BeamTrail();									// 0x2006ff60

		void			Update(DVector *pPos, TrailEdge *pEdge, float fTime);	// 0x200703d0
		void			Clear();										// 0x20070f00
		void			SetSprite(char *pSprite)
		{
			unsigned int i, j;
			for(i=0, j=0; i < PATHNAME_LEN-1; i++, j++)
			{
				if(!pSprite[i])
				{
					if(i < PATHNAME_LEN-1)
					{
						m_Sprite[j] = 0;
						return;
					}
					break;
				}
				if(pSprite[i] == '\\')
				{
					m_Sprite[j] = '/';
					if(pSprite[i+1] == '\\')
						i++;
				}
				else
					m_Sprite[j] = pSprite[i];
			}
			m_Sprite[PATHNAME_LEN-1] = 0;
		}

		void			*m_pSegments;				// +0x00
		int				m_nMax;						// +0x04
		HLOCALOBJ		m_hLines;					// +0x08
		float			m_fShrink;					// +0x0c: the length that goes away in one second
		float			m_fSegmentLength;			// +0x10
		float			m_fAlpha;					// +0x14
		float			m_fMaxLength;				// +0x18: 0 if m_fShrink is used
		float			m_fLength;					// +0x1c
		bool			m_bUnlit;					// +0x20: the line flag 2
		bool			m_bNarrow;					// +0x21: the first segment is half as wide
		bool			m_bAdditive;				// +0x22
		char			m_Sprite[PATHNAME_LEN];		// +0x23
};

#endif  // __BEAMTRAIL_H__


#ifndef __GRINDERBLAST_H__
#define __GRINDERBLAST_H__

// The pillar and the lightning where the grinder hits.
class GrinderBlastCreator : public SfxCreator
{
	public:

		virtual void	CreateBlast(HLOCALOBJ hObject, DVector *pPos, DBYTE nSprite);	// 0x2003ec10

		void			*m_pPool;			// +0x04
};

extern GrinderBlastCreator	g_GrinderBlasts;	// 0x20128788

#endif  // __GRINDERBLAST_H__


#ifndef __GIBCLOUD_H__
#define __GIBCLOUD_H__

class GibCloud;

// The parts of a body that fly. The effects have no name for it yet.
class GibCloudCreator : public SfxCreator
{
	public:

		// pMin and pMax are the box of the body. The function changes the three vectors.
		virtual void	CreateCloud(DVector *pPos, DVector *pMin, DVector *pMax, float fScale);	// 0x20060540

		OwnerPtrList<GibCloud>	m_List;		// +0x04
};

extern GibCloudCreator	g_GibClouds;		// 0x201a0f10

#endif  // __GIBCLOUD_H__

#endif  // __EFFECTDECLS_H__
