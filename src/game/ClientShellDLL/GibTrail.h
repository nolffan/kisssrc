// GibTrail.h -- the drops that a part of a body, or a part of an object, leaves behind.
//
// cshell.dll 0x200656f0 to 0x20065d00. The names are ours.

#ifndef __GIBTRAIL_H__
#define __GIBTRAIL_H__

#include "EffectObject.h"
#include "EmitTracker.h"

enum GibTrailType
{
	GIBTRAIL_BLOOD		= 0,
	GIBTRAIL_SMOKE		= 1,
	GIBTRAIL_THICKBLOOD	= 2,
	GIBTRAIL_GREEN		= 3
};

// The size is 0x50.
class GibTrail
{
	public:

						GibTrail(HLOCALOBJ hObject);				// 0x200656f0
						~GibTrail();								// 0x20065760

		virtual void	Update(float fTime);						// 0x20065770
		virtual bool	IsStopped();								// 0x20065a30
		virtual void	AddDrop(DVector vPos);						// 0x20065aa0

		DVector			m_vPos;						// +0x04
		DVector			m_vLastPos;					// +0x10: nothing here sets it
		HLOCALOBJ		m_hObject;					// +0x1c
		bool			m_bFirst;					// +0x20
		int				m_nType;					// +0x24
		EmitTracker		m_Tracker;					// +0x28
};

#endif  // __GIBTRAIL_H__
