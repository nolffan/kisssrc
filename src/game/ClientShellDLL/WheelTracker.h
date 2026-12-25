// WheelTracker.h -- how far an object rolls.
//
// cshell.dll 0x200e2650 to 0x200e2720: the source belongs to the client shell.
// The names are ours.

#ifndef __WHEELTRACKER_H__
#define __WHEELTRACKER_H__

#include "Rotation.h"

// Gives the distance along the direction of the last update. The size is 0x18.
class WheelTracker
{
	public:

						WheelTracker();									// 0x200e2650
		float			Update(DVector *pPos, Rotation *pRot);			// 0x200e2670
		float			Update(DVector *pPos, DVector *pForward);		// 0x200e26d0

		DVector			m_vPos;				// +0x00
		DVector			m_vForward;			// +0x0c: 0, 0, 1
};

#endif  // __WHEELTRACKER_H__
