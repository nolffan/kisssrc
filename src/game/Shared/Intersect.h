// Intersect.h -- the query and the result of a ray. (The names are ours.)
//
// object.lto. The first copy of the constructors is in the code of the bosses
// (0x10003a50, 0x10003a60). The query of the SDK header has a constructor
// that sets the clip flags. The game's does not: thus we have this type.

#ifndef __INTERSECT_H__
#define __INTERSECT_H__

#include "GameEngine.h"

class RayQueryBase
{
	public:

						RayQueryBase()	{m_Flags = 0; m_FilterFn = 0;}	// 0x10003a60

		DVector			m_From;
		DVector			m_To;				// +0x0c
		DVector			m_Direction;		// +0x18
		DDWORD			m_Flags;			// +0x24
		ObjectFilterFn	m_FilterFn;			// +0x28
		void			*m_pUserData;		// +0x2c
		unsigned short	m_ClipToFlags;		// +0x30
};

class RayQuery : public RayQueryBase
{
	public:

						RayQuery()	{}
};

class RayInfo : public IntersectInfo
{
	public:

						RayInfo()	{}	// 0x10003a50
};

#endif  // __INTERSECT_H__
