// CinematicPoint.h -- CCinematicPoint, a point with a name and a number.
//
// Not complete: only what the bosses use. The names are ours, but for the
// name of the class.

#ifndef __CINEMATICPOINT_H__
#define __CINEMATICPOINT_H__

#include "BaseClass.h"

class CCinematicPoint : public CBaseClass
{
	public:

		DVector*		GetPos();						// 0x100c36b0: in one of 5 buffers

		char			m_PointName[16];				// +0x54
		int				m_nNumber;						// +0x64
		CCinematicPoint	*m_pNextPoint;					// +0x68: in the order of the names and the numbers
};

CCinematicPoint*	FindCinematicPoint(char *pName, int nNumber);	// 0x100c38b0: NULL if there is none

#endif  // __CINEMATICPOINT_H__
