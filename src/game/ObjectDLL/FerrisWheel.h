// FerrisWheel.h -- CFerrisWheel, a wheel that turns.
//
// object.lto 0x10043c40 to 0x10044120. The names of the functions and of the members are ours.

#ifndef __FERRISWHEEL_H__
#define __FERRISWHEEL_H__

#include "BaseClass.h"
#include "AxisRotation.h"

// The size is 0x6c.
class CFerrisWheel : public CBaseClass
{
	public:

						CFerrisWheel();							// 0x10043cb0
		virtual			~CFerrisWheel();						// 0x10043d50

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10043dc0
		virtual void	InitialUpdate(int nType);							// 0x10043f10
		virtual void	Update();											// 0x10043f50
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x100440c0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10044060

		void			SetAngle(float fAngle);					// 0x10043fd0

		float			m_fSpeed;				// +0x54: radians per second
		AxisRotation	*m_pAxis;				// +0x58
		DVector			m_vPos;					// +0x5c
		float			m_fAngle;				// +0x68
};

#endif  // __FERRISWHEEL_H__
