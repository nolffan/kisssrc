// RayCast.h -- a ray with a direction and a length. (The names are ours.)
//
// object.lto 0x10053cb0. The function is inline: large functions have a copy of it.

#ifndef __RAYCAST_H__
#define __RAYCAST_H__

#include "Trace.h"

// The filters of the rays. The user data is a handle, or NULL.
DBOOL	FilterObject(HOBJECT hObject, void *pUserData);			// 0x10102730: all objects but this one
DBOOL	FilterWorld(HOBJECT hObject, void *pUserData);			// 0x10102770: the world and the solid world models

class RayHit : public TraceInfo
{
	public:

		// If the ray hits nothing, m_hObject is NULL and m_vPoint is the end of the ray.
		void		Cast(DVector vFrom, DVector vDir, float fLength, DDWORD dwFlags,
						ObjectFilterFn pFilter, void *pUserData, D_WORD nClipTo)	// 0x10053cb0
		{
			RayQuery query;
			RayInfo info;

			if(fLength == 0.0f)
			{
				memset(this, 0, sizeof(*this));
				return;
			}

			query.m_From = vFrom;
			query.m_Direction = vDir * fLength;
			query.m_To = vFrom + query.m_Direction;
			query.m_Flags = dwFlags;
			query.m_FilterFn = pFilter;
			query.m_pUserData = pUserData;
			query.m_ClipToFlags = nClipTo;

			if(g_pServerDE->IntersectSegment(query, &info) == DTRUE)
			{
				DVector vHit;
				VEC_SUB(vHit, info.m_Point, vFrom);
				m_vPoint = info.m_Point;
				m_Plane = info.m_Plane;
				m_hObject = info.m_hObject;
				m_hPoly = info.m_hPoly;
				m_SurfaceFlags = info.m_SurfaceFlags;
				if(fLength < 0.0001f)
					m_fFraction = 0.0f;
				else
					m_fFraction = VEC_MAG(vHit) / fLength;
				m_fDist = m_fFraction * fLength;
			}
			else
			{
				m_vPoint = query.m_To;
				m_Plane.m_Normal.Init();
				m_Plane.m_Dist = 0.0f;
				m_SurfaceFlags = 0;
				m_hPoly = (HPOLY)INVALID_HPOLY;
				m_hObject = 0;
				m_fFraction = 1.0f;
				m_fDist = fLength;
			}
		}
};

#endif  // __RAYCAST_H__
