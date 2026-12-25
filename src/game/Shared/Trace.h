// Trace.h -- a ray from one point to a second point. (The names are ours.)
//
// object.lto. The functions are inline, and a copy of them is in many functions.

#ifndef __TRACE_H__
#define __TRACE_H__

#include <math.h>
#include <string.h>
#include "GameEngine.h"
#include "Intersect.h"

// What a ray hit. The size is 0x30.
class TraceInfo
{
	public:

					TraceInfo()			{memset(this, 0, sizeof(*this));}
					~TraceInfo()		{}

		// From a point to a point. (0x1000eb20)
		void		Trace(DVector vFrom, DVector vTo, DDWORD dwFlags, ObjectFilterFn pFilter,
						void *pUserData, D_WORD wClipToFlags)
		{
			RayQuery query;
			RayInfo info;

			DVector vLine;
			VEC_SUB(vLine, vTo, vFrom);
			float fLength = VEC_MAG(vLine);
			query.m_From = vFrom;
			query.m_To = vTo;
			Intersect(query, info, vFrom, fLength, dwFlags, pFilter, pUserData, wClipToFlags);
		}

		// From a point in a direction.
		void		TraceDir(DVector vFrom, DVector vDir, float fLength, DDWORD dwFlags,
						ObjectFilterFn pFilter, void *pUserData, D_WORD wClipToFlags)
		{
			if(fLength == 0.0f)
			{
				memset(this, 0, sizeof(*this));
				return;
			}

			RayQuery query;
			RayInfo info;

			query.m_From = vFrom;
			VEC_MULSCALAR(query.m_To, vDir, fLength);
			VEC_ADD(query.m_To, query.m_To, vFrom);
			Intersect(query, info, vFrom, fLength, dwFlags, pFilter, pUserData, wClipToFlags);
		}

		__forceinline void	Intersect(RayQuery &query, RayInfo &info, DVector &vFrom, float fLength, DDWORD dwFlags,
						ObjectFilterFn pFilter, void *pUserData, D_WORD wClipToFlags)
		{
			query.m_Flags = dwFlags;
			query.m_FilterFn = pFilter;
			query.m_pUserData = pUserData;
			query.m_ClipToFlags = wClipToFlags;

			if(g_pGameDE->IntersectSegment(query, &info) == DTRUE)
			{
				DVector vHit;
				VEC_SUB(vHit, info.m_Point, vFrom);
				m_vPoint = info.m_Point;
				m_Plane = info.m_Plane;
				m_hObject = info.m_hObject;
				m_hPoly = info.m_hPoly;
				m_SurfaceFlags = info.m_SurfaceFlags;
				float fDist = VEC_MAG(vHit);
				if(fLength < 0.0001f)
					m_fFraction = 0.0f;
				else
					m_fFraction = fDist / fLength;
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

		float		m_fFraction;			// +0x00: the part of the line that is free
		DDWORD		m_SurfaceFlags;			// +0x04
		HPOLY		m_hPoly;				// +0x08
		DPlane		m_Plane;				// +0x0c
		HOBJECT		m_hObject;				// +0x1c
		DVector		m_vPoint;				// +0x20
		float		m_fDist;				// +0x2c
};

// The filters of the rays. The user data is a handle, or NULL.
DBOOL	FilterObject(HOBJECT hObject, void *pUserData);			// 0x10102730, 0x200e2020: all objects but this one
DBOOL	TraceFilterWorld(HOBJECT hObject, void *pUserData);		// 0x10102750, 0x200e20c0: the world models only
DBOOL	FilterWorld(HOBJECT hObject, void *pUserData);			// 0x10102770, 0x200e2110: the world and the solid world models

#ifdef CLIENTSHELL
DBOOL	FilterNotContainer(HOBJECT hObject, void *pUserData);	// 0x200e2040: all objects but this one and the containers
DBOOL	FilterNotContainer2(HOBJECT hObject, void *pUserData);	// 0x200e2080
DBOOL	FilterOtherWorld(HOBJECT hObject, void *pUserData);		// 0x200e20e0: the world models but this one
#endif

// Tells if a line between the two objects is free.
bool	CanSee(HOBJECT hFrom, HOBJECT hTo);						// 0x100f88f0

#endif  // __TRACE_H__
