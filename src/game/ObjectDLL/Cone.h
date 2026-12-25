// Cone.h -- a cone that tests if objects are in it.
//
// object.lto 0x100d74f0 to 0x100d7d00. The names are ours. This header
// only declares the class: another part of the source must have its
// functions.

#ifndef __CONE_H__
#define __CONE_H__

#include "cpp_server_de.h"

// The size is 0x64.
class Cone
{
	public:

						Cone();							// 0x100d74f0
						~Cone();						// 0x100d7500

		virtual void	Set(DVector vPos, DVector vDir, float fAngle, float fNearRadius,
							float fFarRadius, float fDist, float fUnknown);	// 0x100d7690
		virtual bool	IsSphereInside(DVector *pPos, float fRadius, bool bUnknown);	// 0x100d7810
		virtual bool	IsObjectInside(HOBJECT hObject, bool bUnknown);	// 0x100d7a40
		virtual void	Save(HMESSAGEWRITE hWrite);
		virtual void	Load(HMESSAGEREAD hRead);

		DVector			GetDir()						{return m_vDir;}

		int				m_Unknown4;						// +0x04
		DVector			m_vPos;							// +0x08
		DVector			m_vDir;							// +0x14
		float			m_fAngle;						// +0x20
		float			m_fNearRadius;					// +0x24
		float			m_fFarRadius;					// +0x28
		float			m_fDist;						// +0x2c
		float			m_Unknown30;					// +0x30
		DVector			m_vFlatDir;						// +0x34: the direction without the height
		float			m_LeftPlane[4];					// +0x40
		float			m_RightPlane[4];				// +0x50
		float			m_fCos;							// +0x60: of the half of the angle
};

#endif  // __CONE_H__
