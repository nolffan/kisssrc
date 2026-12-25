// StripSphere.h -- a sphere of polygons, one strip for each ring.
//
// cshell.dll 0x200b6760 to 0x200b72d0. The names are ours.

#ifndef __STRIPSPHERE_H__
#define __STRIPSPHERE_H__

#include "PolyStrip.h"

#define MAX_SPHERE_STRIPS		25

// The size is 0xe4.
class StripSphere
{
	public:

						StripSphere();						// 0x200b6760
						~StripSphere();						// 0x200b67e0

		void			Create(int nStrips, int nSegments, char *pSprite);	// 0x200b67f0
		void			Update(DVector vPos, DVector vDir, DVector vScale);	// 0x200b68d0
		void			Update(AimFrame frame, DVector vScale);	// 0x200b6ab0
		void			CreateObject(char *pSprite);		// 0x200b7070
		void			DeleteObject();						// 0x200b7200
		void			DeletePolys();						// 0x200b7250
		void			Remove();							// 0x200b7280

		HLOCALOBJ		m_hObject;				// +0x00
		bool			m_bOwner;				// +0x04
		PolyStrip		*m_pStrips[MAX_SPHERE_STRIPS];	// +0x08
		int				m_nStrips;				// +0x6c
		int				m_nSegments;			// +0x70
		float			m_fStripAngle;			// +0x74: degrees
		StripColor		m_Color;				// +0x78
		float			m_fU;					// +0x88
		float			m_fV;					// +0x8c
		float			m_fRepeatU;				// +0x90
		float			m_fRepeatV;				// +0x94
		float			m_fTurn;				// +0x98: degrees
		float			m_fStart;				// +0x9c: 0 to 1, the part of the sphere
		float			m_fEnd;					// +0xa0
		AimFrame		m_Frame;				// +0xa4
};

#endif  // __STRIPSPHERE_H__
