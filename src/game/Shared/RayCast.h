// RayCast.h -- a ray with a direction and a length. (The names are ours.)
//
// object.lto 0x10053cb0. The function is inline: large functions have a copy of it.

#ifndef __RAYCAST_H__
#define __RAYCAST_H__

#include "Trace.h"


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
			VEC_MULSCALAR(query.m_To, vDir, fLength);
			VEC_ADD(query.m_To, query.m_To, vFrom);
			query.m_Flags = dwFlags;
			query.m_FilterFn = pFilter;
			query.m_pUserData = pUserData;
			query.m_ClipToFlags = nClipTo;

			if(g_pGameDE->IntersectSegment(query, &info) == DTRUE)
			{
				DVector vHit;
				VEC_SUB(vHit, info.m_Point, vFrom);
				VEC_COPY(m_vPoint, info.m_Point);
				m_SurfaceFlags = info.m_SurfaceFlags;
				m_Plane = info.m_Plane;
				m_hPoly = info.m_hPoly;
				m_hObject = info.m_hObject;
				m_fFraction = (fLength < 0.0001f) ? 0.0f : VEC_MAG(vHit) / fLength;
				m_fDist = m_fFraction * fLength;
			}
			else
			{
				VEC_COPY(m_vPoint, query.m_To);
				m_SurfaceFlags = 0;
				memset(&m_Plane, 0, sizeof(m_Plane));
				m_hPoly = (HPOLY)INVALID_HPOLY;
				m_hObject = 0;
				m_fFraction = 1.0f;
				m_fDist = fLength;
			}
		}

		// From a point to a point. (cshell.dll 0x200a8520)
		void		CastTo(DVector vFrom, DVector vTo, DDWORD dwFlags,
						ObjectFilterFn pFilter, void *pUserData, D_WORD nClipTo)
		{
			RayQuery query;
			RayInfo info;

			DVector vLine;
			VEC_SUB(vLine, vTo, vFrom);
			query.m_From = vFrom;
			query.m_To = vTo;
			query.m_Flags = dwFlags;
			query.m_FilterFn = pFilter;
			query.m_pUserData = pUserData;
			query.m_ClipToFlags = nClipTo;
			float fLength = VEC_MAG(vLine);

			if(g_pGameDE->IntersectSegment(query, &info) == DTRUE)
			{
				DVector vHit;
				VEC_SUB(vHit, info.m_Point, vFrom);
				VEC_COPY(m_vPoint, info.m_Point);
				m_SurfaceFlags = info.m_SurfaceFlags;
				m_Plane = info.m_Plane;
				m_hPoly = info.m_hPoly;
				m_hObject = info.m_hObject;
				m_fFraction = (fLength < 0.0001f) ? 0.0f : VEC_MAG(vHit) / fLength;
				m_fDist = m_fFraction * fLength;
			}
			else
			{
				VEC_COPY(m_vPoint, query.m_To);
				m_SurfaceFlags = 0;
				memset(&m_Plane, 0, sizeof(m_Plane));
				m_hPoly = (HPOLY)INVALID_HPOLY;
				m_hObject = 0;
				m_fFraction = 1.0f;
				m_fDist = fLength;
			}
		}
};

#endif  // __RAYCAST_H__
