// Trace.h -- a ray from one point to a second point. (The names are ours.)
//
// object.lto. The functions are inline, and a copy of them is in many functions.

#ifndef __TRACE_H__
#define __TRACE_H__

#include <math.h>
#include <string.h>
#include "BaseClass.h"
#include "Intersect.h"

// What a ray hit. The size is 0x30.
class TraceInfo
{
	public:

					TraceInfo()			{memset(this, 0, sizeof(*this));}
					~TraceInfo()		{}

		float		m_fFraction;			// +0x00: the part of the line that is free
		DDWORD		m_SurfaceFlags;			// +0x04
		HPOLY		m_hPoly;				// +0x08
		DPlane		m_Plane;				// +0x0c
		HOBJECT		m_hObject;				// +0x1c
		DVector		m_vPoint;				// +0x20
		float		m_fDist;				// +0x2c
};

DBOOL	TraceFilterWorld(HOBJECT hObject, void *pUserData);		// 0x10102750: the world models only
DBOOL	TraceFilterObject(HOBJECT hObject, void *pUserData);	// 0x10102730: all, but not pUserData

inline void TraceLine(DVector vFrom, DVector vTo, DDWORD dwFlags, ObjectFilterFn pFilter,
	void *pUserData, D_WORD wClipToFlags, TraceInfo *pTrace)
{
	RayQuery query;
	RayInfo info;

	DVector vLine;
	VEC_SUB(vLine, vTo, vFrom);
	float fLength = VEC_MAG(vLine);
	query.m_From = vFrom;
	query.m_To = vTo;
	query.m_Flags = dwFlags;
	query.m_FilterFn = pFilter;
	query.m_pUserData = pUserData;
	query.m_ClipToFlags = wClipToFlags;

	if(g_pServerDE->IntersectSegment(query, &info) == DTRUE)
	{
		DVector vHit;
		VEC_SUB(vHit, info.m_Point, vFrom);
		pTrace->m_vPoint = info.m_Point;
		pTrace->m_Plane = info.m_Plane;
		pTrace->m_hObject = info.m_hObject;
		pTrace->m_hPoly = info.m_hPoly;
		pTrace->m_SurfaceFlags = info.m_SurfaceFlags;
		float fDist = VEC_MAG(vHit);
		if(fLength < 0.0001f)
			pTrace->m_fFraction = 0.0f;
		else
			pTrace->m_fFraction = fDist / fLength;
		pTrace->m_fDist = pTrace->m_fFraction * fLength;
	}
	else
	{
		pTrace->m_vPoint = query.m_To;
		pTrace->m_Plane.m_Normal.Init();
		pTrace->m_Plane.m_Dist = 0.0f;
		pTrace->m_SurfaceFlags = 0;
		pTrace->m_hPoly = (HPOLY)INVALID_HPOLY;
		pTrace->m_hObject = 0;
		pTrace->m_fFraction = 1.0f;
		pTrace->m_fDist = fLength;
	}
}

// The same, with a direction and a length.
inline void TraceDir(DVector vFrom, DVector vDir, float fLength, DDWORD dwFlags, ObjectFilterFn pFilter,
	void *pUserData, D_WORD wClipToFlags, TraceInfo *pTrace)
{
	RayQuery query;
	RayInfo info;

	if(fLength == 0.0f)
	{
		memset(pTrace, 0, sizeof(*pTrace));
		return;
	}

	query.m_From = vFrom;
	VEC_ADDSCALED(query.m_To, vFrom, vDir, fLength);
	query.m_Flags = dwFlags;
	query.m_FilterFn = pFilter;
	query.m_pUserData = pUserData;
	query.m_ClipToFlags = wClipToFlags;

	if(g_pServerDE->IntersectSegment(query, &info) == DTRUE)
	{
		DVector vHit;
		VEC_SUB(vHit, info.m_Point, vFrom);
		pTrace->m_vPoint = info.m_Point;
		pTrace->m_Plane = info.m_Plane;
		pTrace->m_hObject = info.m_hObject;
		pTrace->m_hPoly = info.m_hPoly;
		pTrace->m_SurfaceFlags = info.m_SurfaceFlags;
		float fDist = VEC_MAG(vHit);
		if(fLength < 0.0001f)
			pTrace->m_fFraction = 0.0f;
		else
			pTrace->m_fFraction = fDist / fLength;
		pTrace->m_fDist = pTrace->m_fFraction * fLength;
	}
	else
	{
		pTrace->m_vPoint = query.m_To;
		pTrace->m_Plane.m_Normal.Init();
		pTrace->m_Plane.m_Dist = 0.0f;
		pTrace->m_SurfaceFlags = 0;
		pTrace->m_hPoly = (HPOLY)INVALID_HPOLY;
		pTrace->m_hObject = 0;
		pTrace->m_fFraction = 1.0f;
		pTrace->m_fDist = fLength;
	}
}

#endif  // __TRACE_H__
