// WallMark.h -- sprites on the walls: the blood, and the damage of the weapons.
//
// cshell.dll 0x20065d60 to 0x20066a00. The names are ours.

#ifndef __WALLMARK_H__
#define __WALLMARK_H__

#include "SfxMgr.h"
#include "Timer.h"

#define SFX_WALLMARK		0x02

#define MAX_WALLMARKS		500
#define NUM_WALLMARKKINDS	16

// A mark that something changes. The size is 0x08.
class WallMark
{
	public:

		virtual void	Update(float fTime)	{}						// 0x200665c0
		virtual bool	IsDone()			{return false;}			// 0x200665d0

		ObjectRef		m_Object;					// +0x04
};

// A mark that goes away after a time. The size is 0x1c.
class TimedWallMark : public WallMark
{
	public:

		virtual void	Update(float fTime);						// 0x20066730
		virtual bool	IsDone();									// 0x20066780

		Timer			m_Timer;					// +0x08
};

// A mark that becomes larger and goes away. The size is 0x24.
class GrowingMark : public WallMark
{
	public:

		virtual void	Update(float fTime);						// 0x200668f0
		virtual bool	IsDone();									// 0x20066970

		Timer			m_Timer;					// +0x08
		float			m_fScaleChange;				// +0x1c
		float			m_fScale;					// +0x20: at the start
};

class WallMarkCreator : public SfxCreator
{
	public:

						WallMarkCreator()	{m_List.Create(MAX_WALLMARKS);}	// 0x20065e30
						// ~WallMarkCreator: 0x20065da0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20065ec0
		virtual void	Update(float fTime);						// 0x20066490

		ObjectRef		CreateMark(DVector vPos, DVector vNormal, char *pSprite, HPOLY hPoly, int nKind);	// 0x200661c0

		OwnerPtrList<WallMark>	m_List;				// +0x04
};

// The kind is a line of a table with the size and the alpha.
ObjectRef		AddWallMark(DVector vPos, DVector vNormal, char *pSprite, HPOLY hPoly, int nKind);	// 0x20066560
WallMark*		AddTimedWallMark(DVector vPos, DVector vNormal, char *pSprite, HPOLY hPoly, int nKind, float fTime);	// 0x200665e0
GrowingMark*	AddGrowingMark(DVector vPos, DVector vNormal, char *pSprite, HPOLY hPoly, int nKind,
					float fTime, float fScale, float fEndScale);	// 0x20066790

#endif  // __WALLMARK_H__
