// BoundingBox.h -- CBoundingBox, an invisible box that gives the damage to its owner. Not complete.
//
// object.lto 0x100d5df0. The name of the member is ours.

#ifndef __BOUNDINGBOX_H__
#define __BOUNDINGBOX_H__

#include "BaseClass.h"

class CBoundingBox : public CBaseClass
{
	public:

		static CBoundingBox*	FromHandle(HOBJECT &hObject);	// 0x100d5df0

		HOBJECT		m_hOwner;				// +0x54
};

#endif  // __BOUNDINGBOX_H__
