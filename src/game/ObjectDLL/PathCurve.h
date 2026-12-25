// PathCurve.h -- PathCurve, a smooth motion through the points of a path. It is a CameraCurve
// with a constant speed and without rotations.
//
// object.lto 0x10103380 to 0x10103940. The names are ours.

#ifndef __PATHCURVE_H__
#define __PATHCURVE_H__

#include "cpp_server_de.h"
#include "CameraCurve.h"

// The size is 0x18.
struct PathPoint
{
	void			Save(HMESSAGEWRITE hWrite);						// 0x101038e0
	void			Load(HMESSAGEREAD hRead);						// 0x10103910

	DVector			m_vPos;					// +0x00
	DVector			m_vVel;					// +0x0c
};

// The object knows three points: the start and the end of the motion, and the point after
// that. The size is 0x4c.
class PathCurve
{
	public:

						PathCurve();							// 0x10103380
						~PathCurve();							// 0x101033b0

		// Next goes to the next part of the path. The parameter gives a new third point.
		// A speed of less than 1 becomes 1.
		void			Start(float fSpeed, DVector *pPos1, DVector *pPos2, DVector *pPos3);	// 0x10103400
		void			Next(float fSpeed, DVector *pPos);		// 0x10103660
		float			GetLength();							// 0x101037e0
		void			GetPos(float fTime, DVector *pPos);		// 0x10101d10

		void			Save(HMESSAGEWRITE hWrite);				// 0x101037f0
		void			Load(HMESSAGEREAD hRead);				// 0x10103870

		PathPoint		*m_pPoint1;				// +0x00
		float			m_fTime1;				// +0x04: from the first point to the second
		float			m_fLength1;				// +0x08
		PathPoint		*m_pPoint2;				// +0x0c
		float			m_fTime2;				// +0x10
		float			m_fLength2;				// +0x14
		PathPoint		*m_pPoint3;				// +0x18
		Cubic3			m_Pos;					// +0x1c
};

#endif  // __PATHCURVE_H__
