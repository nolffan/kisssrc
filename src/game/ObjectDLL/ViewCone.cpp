// ViewCone.cpp -- the part of the level that something can see.
//
// object.lto 0x100d74f0 to 0x100d7d80. The names are ours.

#include <math.h>
#include "ViewCone.h"
#include "MotionMath.h"
#include "SaveLoad.h"


ViewCone::ViewCone()
{
	m_hObject = 0;
}


ViewCone::~ViewCone()
{
}


// The plane through two points. It does not turn around the line of them.
void ViewCone::MakePlane(DPlane *pPlane, DVector *p1, DVector *p2)
{
	DVector vDir, vNormal;
	float x, z;

	VEC_SUB(vDir, *p2, *p1);
	float fInv = 1.0f / VEC_MAG(vDir);
	VEC_MULSCALAR(vDir, vDir, fInv);

	if(vDir.y > 0.9999f)
	{
		x = 1.0f;
		z = 0.0f;
	}
	else
	{
		x = vDir.z;
		z = -vDir.x;
	}

	vNormal.x = -(z * vDir.y);
	vNormal.y = z * vDir.x - x * vDir.z;
	vNormal.z = x * vDir.y;
	VEC_COPY(pPlane->m_Normal, vNormal);
	pPlane->m_Dist = VEC_DOT(vNormal, *p1);
}


void ViewCone::MakeSide(DVector *pNormal, DPlane *pPlane, DVector *pPos, DVector *pEnd, float fNear, float fFar)
{
	DVector v1, v2;

	VEC_MULSCALAR(v1, *pNormal, fNear);
	VEC_ADD(v1, v1, *pPos);
	VEC_MULSCALAR(v2, *pNormal, fFar);
	VEC_ADD(v2, v2, *pEnd);
	MakePlane(pPlane, &v1, &v2);
}


void ViewCone::Set(DVector vPos, DVector vDir, float fFOV, float fTop, float fTopFar, float fRange, float fDepth)
{
	DVector vEnd, vNormal;
	DPlane plane;

	VEC_COPY(m_vPos, vPos);
	VEC_COPY(m_vDir, vDir);
	m_fFOV = fFOV;
	m_fTop = fTop;
	m_fTopFar = fTopFar;
	m_fRange = fRange;
	m_fDepth = fDepth;

	float fInv = 1.0f / (float)sqrt(vDir.x*vDir.x + vDir.z*vDir.z);
	m_vFlatDir.x = vDir.x * fInv;
	m_vFlatDir.y = 0.0f;
	m_vFlatDir.z = vDir.z * fInv;

	VEC_MULSCALAR(vEnd, vDir, fRange);
	VEC_ADD(vEnd, vEnd, vPos);

	vNormal.x = -vDir.x * vDir.y;
	vNormal.y = vDir.z * vDir.z - -vDir.x * vDir.x;
	vNormal.z = -(vDir.z * vDir.y);
	plane.m_Normal = vNormal;
	plane.m_Dist = VEC_DOT(plane.m_Normal, vPos);

	MakeSide(&plane.m_Normal, &m_Top, &vPos, &vEnd, fTop, fTopFar);
	MakeSide(&plane.m_Normal, &m_Bottom, &vPos, &vEnd, -fTop, -fTopFar);

	m_fCos = (float)cos(fFOV * 0.5f);
}


// The test ignores the height.
bool ViewCone::IsPointIn(DVector *pPos, float fRadius, bool bCenterOnly)
{
	DVector vDiff;

	float fMax = m_fRange + fRadius;
	fMax *= fMax;
	float fMin = m_fRange - m_fDepth - fRadius;
	if(fMin < 0.0f)
		fMin = 0.0f;
	else
		fMin *= fMin;

	VEC_SUB(vDiff, *pPos, m_vPos);
	float fDist = VEC_MAGSQR(vDiff);
	if(fDist > fMax || fDist < fMin)
		return false;

	DVector vDir;
	VEC_SET(vDir, vDiff.x, 0.0f, vDiff.z);
	float fInv = 1.0f / VEC_MAG(vDir);
	VEC_MULSCALAR(vDir, vDir, fInv);
	if(VEC_DOT(vDir, m_vFlatDir) > m_fCos)
		return true;

	if(bCenterOnly)
		return false;

	if(m_vFlatDir.y > 0.95f || m_vFlatDir.y < -0.95f)
		return false;

	// The point of the sphere that is the nearest to the center of the cone.
	float fAlong = vDiff.x*m_vFlatDir.x + vDiff.z*m_vFlatDir.z;
	VEC_MULSCALAR(vDir, m_vFlatDir, fAlong);
	VEC_ADD(vDir, vDir, m_vPos);
	VEC_SUB(vDir, vDir, *pPos);
	fInv = 1.0f / VEC_MAG(vDir);
	vDir.y = 0.0f;
	vDir.x *= fInv;
	vDir.z *= fInv;
	vDir.x *= fRadius;
	vDir.z *= fRadius;
	vDir.x += pPos->x;
	vDir.z += pPos->z;
	vDir.x -= m_vPos.x;
	vDir.z -= m_vPos.z;
	fInv = 1.0f / (float)sqrt(vDir.x*vDir.x + vDir.z*vDir.z);
	vDir.x *= fInv;
	vDir.z *= fInv;
	return VEC_DOT(vDir, m_vFlatDir) > m_fCos;
}


bool ViewCone::IsObjectIn(HOBJECT hObject, bool bCenterOnly)
{
	DVector vPos, vMin, vMax, vBoxMin, vBoxMax;

	g_pServerDE->GetObjectPos(hObject, &vPos);
	g_pServerDE->GetObjectDims(hObject, &vMin, &vMax);

	float fRadius = (vMax.x > vMax.z) ? vMax.x : vMax.z;
	fRadius *= 1.5f;
	if(IsPointIn(&vPos, fRadius, bCenterOnly) == true)
	{
		VEC_ADD(vBoxMin, vMin, vPos);
		VEC_ADD(vBoxMax, vMax, vPos);

		int nTop = BoxPlaneSides(&vBoxMin, &vBoxMax, &m_Top);
		int nBottom = BoxPlaneSides(&vBoxMin, &vBoxMax, &m_Bottom);
		if((nTop & 1) && (nBottom & 1))
			return true;
		if((nTop & 1) && (nTop & 2))
			return true;
		if((nBottom & 1) && (nBottom & 2))
			return true;
	}
	return false;
}


void ViewCone::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hObject);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vDir);
	SaveFloat(hWrite, m_fFOV);
	SaveFloat(hWrite, m_fTop);
	SaveFloat(hWrite, m_fTopFar);
	SaveFloat(hWrite, m_fRange);
	SaveFloat(hWrite, m_fDepth);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vFlatDir);
	SaveFloat(hWrite, m_Top.m_Dist);
	g_pServerDE->WriteToMessageVector(hWrite, &m_Top.m_Normal);
	SaveFloat(hWrite, m_Bottom.m_Dist);
	g_pServerDE->WriteToMessageVector(hWrite, &m_Bottom.m_Normal);
	SaveFloat(hWrite, m_fCos);
}


void ViewCone::Load(HMESSAGEREAD hRead)
{
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &m_hObject);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vDir);
	m_fFOV = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTop = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTopFar = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDepth = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vFlatDir);
	m_Top.m_Dist = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_Top.m_Normal);
	m_Bottom.m_Dist = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_Bottom.m_Normal);
	m_fCos = g_pServerDE->ReadFromMessageFloat(hRead);
}
