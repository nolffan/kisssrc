// PortalBrush.h -- PortalBrush, a brush that can turn.
//
// object.lto 0x1004af50 to 0x1004b390. The names of the functions and of the members are ours.

#ifndef __PORTALBRUSH_H__
#define __PORTALBRUSH_H__

#include "BaseClass.h"

// The size is 0x6c.
class PortalBrush : public CBaseClass
{
	public:

						PortalBrush(DBYTE nType=OT_WORLDMODEL);	// 0x1004afc0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x1004b000
		virtual void	InitialUpdate(int nType);							// 0x1004b0e0
		virtual void	Update();											// 0x1004b180
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x1004b300
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x1004b270

		// The speeds are radians per second.
		bool			m_bRotateX;				// +0x54
		float			m_fSpeedX;				// +0x58
		bool			m_bRotateY;				// +0x5c
		float			m_fSpeedY;				// +0x60
		bool			m_bRotateZ;				// +0x64
		float			m_fSpeedZ;				// +0x68
};

#endif  // __PORTALBRUSH_H__
