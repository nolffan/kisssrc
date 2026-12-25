// DoorRotatingStayOpenAxis.h -- CDoorRotatingStayOpenAxis, a door that turns around a line and stays open.
//
// object.lto 0x1002b2a0 to 0x1002b6e0. The names of the functions and of the members are ours.

#ifndef __DOORROTATINGSTAYOPENAXIS_H__
#define __DOORROTATINGSTAYOPENAXIS_H__

#include "AxisRotation.h"
#include "DoorRotatingStayOpen.h"

// The size is 0x2ec.
class CDoorRotatingStayOpenAxis : public CDoorRotatingStayOpen
{
	public:

						CDoorRotatingStayOpenAxis();		// 0x1002b420
		virtual			~CDoorRotatingStayOpenAxis();		// 0x1002b4b0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1002b520
		virtual void	InitialUpdate(int nType);							// 0x1002b5a0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1002b6a0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1002b660
		virtual void	SetAngle(float fAngle);								// 0x1002b5d0

		DVector			m_vPos;					// +0x2dc
		AxisRotation	*m_pAxis;				// +0x2e8
};

#endif  // __DOORROTATINGSTAYOPENAXIS_H__
