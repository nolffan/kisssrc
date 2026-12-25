// MarkerList.h -- the list at 0x1016de70. Not complete.
//
// The vtable functions 35 of the monsters and the function 0x100d90b0 use the list.
// The names are ours.

#ifndef __MARKERLIST_H__
#define __MARKERLIST_H__

#include "ObjectGroup.h"

struct Marker
{
	DDWORD		m_Unknown00;
};

class MarkerList : public OwnerPtrList<Marker>
{
	public:

					MarkerList() : OwnerPtrList<Marker>(16)	{}
					~MarkerList()						{DeleteAll();}
};

extern MarkerList	*g_pMarkerList;		// 0x1016de70

#endif  // __MARKERLIST_H__
