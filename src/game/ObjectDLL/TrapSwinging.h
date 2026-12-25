// TrapSwinging.h -- CTrapSwinging, a trap that swings.
//
// object.lto 0x1004d930 to 0x1004df90. The names of the functions and of the members are ours.

#ifndef __TRAPSWINGING_H__
#define __TRAPSWINGING_H__

#include "Trap.h"

// The size is 0xa0.
class CTrapSwinging : public CTrap
{
	public:

						CTrapSwinging(DBYTE nType=OT_WORLDMODEL);	// 0x1004d9a0
		virtual			~CTrapSwinging();						// 0x1004d9e0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1004d9f0
		virtual void	InitialUpdate(int nType);							// 0x1004daf0
		virtual void	Update();											// 0x1004dd10
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1004def0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1004de50

		DVector			m_vPivot;				// +0x58
		DVector			m_vBottom;				// +0x64: the position when it hangs down
		DVector			m_vEnd;					// +0x70: the end of the swing
		float			m_fPeriod;				// +0x7c: seconds
		DVector			m_vAxis;				// +0x80
		DVector			m_vSide;				// +0x8c: normal to the axis, horizontal
		float			m_fMaxAngle;			// +0x98
		float			m_fLength;				// +0x9c
};

#endif  // __TRAPSWINGING_H__
