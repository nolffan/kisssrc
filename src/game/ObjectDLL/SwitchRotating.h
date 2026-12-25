// SwitchRotating.h -- CSwitchRotating, a switch that turns around a line.
//
// object.lto 0x100452b0 to 0x10045880. The names of the functions and of the members are ours.

#ifndef __SWITCHROTATING_H__
#define __SWITCHROTATING_H__

#include "AxisRotation.h"
#include "Switch.h"

// The size is 0x1e4.
class CSwitchRotating : public CSwitch
{
	public:

						CSwitchRotating();						// 0x10045320
		virtual			~CSwitchRotating();						// 0x100453e0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10045450
		virtual void	InitialUpdate(int nType);							// 0x10045570
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10045800
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10045780
		virtual void	Move(float fTime);						// 0x100455b0
		virtual void	EndOff();								// 0x10045650

		void			LimitAngle(float *pAngle);				// 0x10045660
		void			SetAngle(float fAngle);					// 0x100456e0

		AxisRotation	*m_pAxis;				// +0x1c8
		float			m_fOnAngle;				// +0x1cc
		float			m_fSpeed;				// +0x1d0
		DVector			m_vPos;					// +0x1d4
		float			m_fAngle;				// +0x1e0
};

#endif  // __SWITCHROTATING_H__
