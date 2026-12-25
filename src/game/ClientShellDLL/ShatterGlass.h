// ShatterGlass.h -- the parts of a window that breaks.
//
// cshell.dll 0x2005ab20 to 0x2005c080. The names are ours.

#ifndef __SHATTERGLASS_H__
#define __SHATTERGLASS_H__

#include "SfxMgr.h"
#include "Rotation.h"

#define SFX_SHATTER			0x4b

#define MAX_SHARDS			256

class BounceMotion;

// A corner of a shard. The size is 0x14.
struct ShardPoint
{
	// A point on the line between two others.
	void				SetBetween(ShardPoint *pPoint1, ShardPoint *pPoint2, float fFraction);

	VectorCopy			m_vPos;						// +0x00
	float				m_fU;						// +0x0c
	float				m_fV;						// +0x10
};

// A vector between two others.
class MixVector : public DVector
{
	public:

		void			SetBetween(DVector *pVec1, DVector *pVec2, float fFraction);	// 0x2005c020
};

// A triangle that falls. The size is 0x8c.
class GlassShard : public Effect
{
	public:

						GlassShard();								// 0x2005ab60
						// The deleting destructor is at 0x2005abf0.
		virtual			~GlassShard();								// 0x2005ac10
		virtual void	Update(float fTime);						// 0x2005b160
		virtual bool	IsDone();									// 0x2005b400

		bool			Setup(ShardPoint *pPoint1, ShardPoint *pPoint2, ShardPoint *pPoint3, char *pSprite, DVector *pCenter, Rotation *pRot, float fFloor);	// 0x2005acb0

		bool			IsTimeUp()
		{
			if(m_fStopTime >= 10.0f)
				return true;
			return false;
		}

		ShardPoint		m_Unknown04[3];				// +0x04: nothing uses it
		HLOCALOBJ		m_hObject;					// +0x40
		HDELINE			m_hLine;					// +0x44
		DVector			m_vAxis;					// +0x48
		float			m_fTurnSpeed;				// +0x54
		float			m_fFloor;					// +0x58
		DDWORD			m_Unknown5c;				// +0x5c: 0
		BounceMotion	*m_pMotion;					// +0x60
		bool			m_bStopped;					// +0x64
		Rotation		m_StopRot;					// +0x68
		Rotation		m_FlatRot;					// +0x78: how it is on the floor
		float			m_fStopTime;				// +0x88
};

class ShatterGlassCreator : public SfxCreator
{
	public:

						ShatterGlassCreator()						// 0x2005b450
		{
			for(int i=0; i < MAX_SHARDS; i++)
				m_pShards[i] = 0;
			m_nNext = 0;
		}

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x2005bd30
		virtual void	Update(float fTime);						// 0x2005bf50
		virtual void	OnObjectRemove(ObjectRef &object)	{}		// 0x2005bfa0
		virtual void	Clear();									// 0x2005bfb0

		void			AddShard(GlassShard *pShard);				// 0x2005b470: takes the place of the oldest
		void			AddShard(ShardPoint *pPoint1, ShardPoint *pPoint2, ShardPoint *pPoint3, char *pSprite, DVector *pCenter, Rotation *pRot, float fFloor);	// 0x2005b4d0
		// Divides the triangle until the sides are short. Each length is the side after the point.
		void			Divide(ShardPoint *pPoint1, float fLength1, ShardPoint *pPoint2, float fLength2, ShardPoint *pPoint3, float fLength3,
							char *pSprite, DVector *pCenter, Rotation *pRot, float fFloor);	// 0x2005b5d0
		void			AddTriangle(PolyVertexInfo *pVertex1, PolyVertexInfo *pVertex2, PolyVertexInfo *pVertex3, DVector *pCenter, float fFloor);	// 0x2005ba70

		GlassShard		*m_pShards[MAX_SHARDS];		// +0x004
		int				m_nNext;					// +0x404
};

// True if the texture is invisible.dtx.
bool	IsInvisibleTexture(char *pName);			// 0x2005b9f0

#endif  // __SHATTERGLASS_H__
