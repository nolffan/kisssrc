// AxisRotation.h -- a rotation around a line of the level.
//
// object.lto 0x101027e0 to 0x10102bd0. The names are ours.

#ifndef __AXISROTATION_H__
#define __AXISROTATION_H__

#include "cpp_server_de.h"

// The size is 0x30.
class AxisRotation
{
	public:

					AxisRotation();										// 0x101027e0

		void		Setup(DVector *pPoint1, DVector *pPoint2);			// 0x10102810: two points of the line
		void		RotatePoint(DVector *pPoint, float fAngle, DVector *pResult);	// 0x10102a00
		void		GetRotation(float fAngle, DRotation *pRot);			// 0x10102b10
		void		Save(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x10102b30
		void		Load(HMESSAGEREAD hRead, DDWORD dwParam);			// 0x10102b80

		DVector		m_vPoint;			// +0x00
		DVector		m_vUnknown0c;		// +0x0c: this and the next are normal to the line
		DVector		m_vUnknown18;		// +0x18
		DVector		m_vAxis;			// +0x24
};

#endif  // __AXISROTATION_H__
