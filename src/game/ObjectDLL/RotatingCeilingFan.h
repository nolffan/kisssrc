// RotatingCeilingFan.h -- CRotatingCeilingFan, a fan on a ceiling.
//
// object.lto 0x1004b630 to 0x1004bba0. The names of the functions and of the members are ours.

#ifndef __ROTATINGCEILINGFAN_H__
#define __ROTATINGCEILINGFAN_H__

#include "RotatingObject.h"
#include "AxisRotation.h"

// The size is 0x84.
class CRotatingCeilingFan : public CRotatingObject
{
	public:

						CRotatingCeilingFan();					// 0x1004b6a0
		virtual			~CRotatingCeilingFan();					// 0x1004b740

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1004b7b0
		virtual void	InitialUpdate(int nType);							// 0x1004b970
		virtual void	Update();											// 0x1004b9d0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1004bb30
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1004bac0

		AxisRotation	*m_pAxis;				// +0x54
		DVector			m_vPos;					// +0x58
		float			m_fSpeed;				// +0x64: radians per second
		float			m_fAngle;				// +0x68
		DVector			m_vPoint1;				// +0x6c: the fan turns around the line
		DVector			m_vPoint2;				// +0x78
};

#endif  // __ROTATINGCEILINGFAN_H__
