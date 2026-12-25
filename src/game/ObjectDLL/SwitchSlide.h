// SwitchSlide.h -- CSwitchSlide, a switch that moves along a line.
//
// object.lto 0x10045990 to 0x10045e90. The names of the functions and of the members are ours.

#ifndef __SWITCHSLIDE_H__
#define __SWITCHSLIDE_H__

#include "Switch.h"

// The size is 0x1ec.
class CSwitchSlide : public CSwitch
{
	public:

						CSwitchSlide();							// 0x10045a00
		virtual			~CSwitchSlide();						// 0x10045a50

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10045a60
		virtual void	InitialUpdate(int nType);							// 0x10045bd0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10045e10
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10045d90
		virtual void	Move(float fTime);						// 0x10045c00
		virtual void	EndOff();								// 0x10045d10

		void			SetDist(float fDist);					// 0x10045d20

		DVector			m_vPos;					// +0x1c8
		DVector			m_vDir;					// +0x1d4
		float			m_fOnDist;				// +0x1e0
		float			m_fSpeed;				// +0x1e4
		float			m_fDist;				// +0x1e8
};

#endif  // __SWITCHSLIDE_H__
