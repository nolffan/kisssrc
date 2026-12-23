// PickupItem.h -- pickupItem_t, the base of the items. Not complete.
//
// object.lto 0x100cb490 to 0x100ccb00.

#ifndef __PICKUPITEM_H__
#define __PICKUPITEM_H__

#include "BaseClass.h"

// The data of a type of item. (Name ours.)
struct ItemType
{
	DBYTE		m_Unknown00[0x18];
	DBYTE		m_Unknown18;		// +0x18
	DBYTE		m_Pad[3];
	DDWORD		m_Flags;			// +0x1c
};

// The size is 0xe8.
class pickupItem_t : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(pickupItem_t)		// 0x100cb5a0

		ItemType	*m_pType;				// +0x54
		DBYTE		m_Unknown58[0x90];
};

#endif  // __PICKUPITEM_H__
