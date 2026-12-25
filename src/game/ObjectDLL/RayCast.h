// RayCast.h -- a ray with a result, and the test for a free line.
//
// object.lto 0x10053b20 and 0x10053cb0. The names are ours.

#ifndef __RAYCAST_H__
#define __RAYCAST_H__

#include "cpp_server_de.h"

// The size is 0x30.
class RayHit
{
	public:

					// 0x10053cb0. If the ray hits nothing, m_hObject is NULL
					// and m_vPos is the end of the ray.
					RayHit(DVector vFrom, DVector vDir, float fLength, DDWORD dwFlags,
						ObjectFilterFn pFilter, void *pUserData, D_WORD nClipTo);

		float		m_fFraction;			// +0x00: 0 to 1, a part of the length
		HPOLY		m_hPoly;				// +0x04
		DDWORD		m_nSurface;				// +0x08
		DPlane		m_Plane;				// +0x0c
		HOBJECT		m_hObject;				// +0x1c
		DVector		m_vPos;					// +0x20
		float		m_fDistance;			// +0x2c
};

#endif  // __RAYCAST_H__
