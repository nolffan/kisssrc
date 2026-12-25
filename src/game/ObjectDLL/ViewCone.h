// ViewCone.h -- the part of the level that something can see.
//
// object.lto 0x100d74f0 to 0x100d7d80. The names are ours.

#ifndef __VIEWCONE_H__
#define __VIEWCONE_H__

#include "cpp_server_de.h"

// The size is 0x64.
class ViewCone
{
	public:

						ViewCone();						// 0x100d74f0
						~ViewCone();					// 0x100d7500

		virtual void	Set(DVector vPos, DVector vDir, float fFOV, float fTop, float fTopFar, float fRange, float fDepth);	// 0x100d7690
		virtual bool	IsPointIn(DVector *pPos, float fRadius, bool bCenterOnly);	// 0x100d7810
		virtual bool	IsObjectIn(HOBJECT hObject, bool bCenterOnly);	// 0x100d7a40
		virtual void	Save(HMESSAGEWRITE hWrite);						// 0x100d7b80
		virtual void	Load(HMESSAGEREAD hRead);						// 0x100d7c90

		void			MakePlane(DPlane *pPlane, DVector *p1, DVector *p2);	// 0x100d7510
		void			MakeSide(DVector *pNormal, DPlane *pPlane, DVector *pPos, DVector *pEnd, float fNear, float fFar);	// 0x100d75f0

		DVector			GetDir()			{return m_vDir;}

		HOBJECT			m_hObject;			// +0x04
		DVector			m_vPos;				// +0x08
		DVector			m_vDir;				// +0x14
		float			m_fFOV;				// +0x20
		float			m_fTop;				// +0x24: the half of the height at the start
		float			m_fTopFar;			// +0x28: the half of the height at the end
		float			m_fRange;			// +0x2c
		float			m_fDepth;			// +0x30
		DVector			m_vFlatDir;			// +0x34: the direction without the height
		DPlane			m_Top;				// +0x40
		DPlane			m_Bottom;			// +0x50
		float			m_fCos;				// +0x60: of the half of the field of view
};

#endif  // __VIEWCONE_H__
