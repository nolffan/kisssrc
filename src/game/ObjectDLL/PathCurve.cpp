// PathCurve.cpp -- PathCurve, a smooth motion through the points of a path.
//
// object.lto 0x10103380 to 0x10103940. The names are ours.

#include <math.h>
#include "BaseClass.h"
#include "PathCurve.h"
#include "SaveLoad.h"
#include "VecMath.h"

#define MIN_SPEED		1.0f


// A vector that is too short becomes 0, 0, 1. Gives the old length.
inline float NormalizeLength(DVector *pVec)
{
	float fLen = pVec->MagSqr();
	if(fLen < 0.0001f)
	{
		pVec->Init(0.0f, 0.0f, 1.0f);
		return 0.0f;
	}
	fLen = (float)sqrt(fLen);
	*pVec *= 1.0f / fLen;
	return fLen;
}

// The direction from pFrom to pTo.
inline void SetDirection(PathPoint *pFrom, PathPoint *pTo)
{
	VEC_SUB(pFrom->m_vVel, pTo->m_vPos, pFrom->m_vPos);
}


PathCurve::PathCurve()
{
	m_pPoint1 = new PathPoint;
	m_pPoint2 = new PathPoint;
	m_pPoint3 = new PathPoint;
}


PathCurve::~PathCurve()
{
	if(m_pPoint1)
	{
		delete m_pPoint1;
		m_pPoint1 = 0;
	}
	if(m_pPoint2)
	{
		delete m_pPoint2;
		m_pPoint2 = 0;
	}
	if(m_pPoint3)
	{
		delete m_pPoint3;
		m_pPoint3 = 0;
	}
}


void PathCurve::Start(float fSpeed, DVector *pPos1, DVector *pPos2, DVector *pPos3)
{
	if(fSpeed < MIN_SPEED)
		fSpeed = MIN_SPEED;

	m_pPoint1->m_vPos = *pPos1;
	m_pPoint2->m_vPos = *pPos2;
	m_pPoint3->m_vPos = *pPos3;

	CircleArc arc;
	float fAngle2, fAngle3;
	if(arc.Set(&m_pPoint1->m_vPos, &m_pPoint2->m_vPos, &m_pPoint3->m_vPos, &fAngle2, &fAngle3) == true)
	{
		m_fLength1 = arc.m_fRadius * fAngle2;
		m_fLength2 = (fAngle3 - fAngle2) * arc.m_fRadius;
		arc.GetTangent(0.0f, &m_pPoint1->m_vVel);
		arc.GetTangent(fAngle2, &m_pPoint2->m_vVel);
	}
	else
	{
		SetDirection(m_pPoint1, m_pPoint2);
		m_fLength1 = NormalizeLength(&m_pPoint1->m_vVel);
		SetDirection(m_pPoint2, m_pPoint3);
		m_fLength2 = NormalizeLength(&m_pPoint2->m_vVel);
	}

	m_fTime1 = m_fLength1 / fSpeed;
	m_fTime2 = m_fLength2 / fSpeed;
	m_pPoint1->m_vVel *= fSpeed;
	m_pPoint2->m_vVel *= fSpeed;
	m_Pos.Set(&m_pPoint1->m_vPos, &m_pPoint2->m_vPos, &m_pPoint1->m_vVel, &m_pPoint2->m_vVel, m_fTime1);
}


void PathCurve::Next(float fSpeed, DVector *pPos)
{
	if(fSpeed < MIN_SPEED)
		fSpeed = MIN_SPEED;

	PathPoint *pPoint = m_pPoint1;
	m_pPoint1 = m_pPoint2;
	m_pPoint2 = m_pPoint3;
	m_pPoint3 = pPoint;
	m_fTime1 = m_fTime2;
	m_fLength1 = m_fLength2;
	m_pPoint3->m_vPos = *pPos;

	CircleArc arc;
	float fAngle2, fAngle3;
	if(arc.Set(&m_pPoint1->m_vPos, &m_pPoint2->m_vPos, &m_pPoint3->m_vPos, &fAngle2, &fAngle3) == true)
	{
		m_fLength2 = (fAngle3 - fAngle2) * arc.m_fRadius;
		arc.GetTangent(fAngle2, &m_pPoint2->m_vVel);
	}
	else
	{
		SetDirection(m_pPoint2, m_pPoint3);
		m_fLength2 = NormalizeLength(&m_pPoint2->m_vVel);
	}

	m_fTime2 = m_fLength2 / fSpeed;
	m_pPoint2->m_vVel *= fSpeed;
	m_Pos.Set(&m_pPoint1->m_vPos, &m_pPoint2->m_vPos, &m_pPoint1->m_vVel, &m_pPoint2->m_vVel, m_fTime1);
}


float PathCurve::GetLength()
{
	return m_fLength1;
}


void PathCurve::GetPos(float fTime, DVector *pPos)
{
	m_Pos.Get(fTime, pPos);
}


void PathCurve::Save(HMESSAGEWRITE hWrite)
{
	m_pPoint1->Save(hWrite);
	SaveFloat(hWrite, m_fTime1);
	SaveFloat(hWrite, m_fLength1);
	m_pPoint2->Save(hWrite);
	SaveFloat(hWrite, m_fTime2);
	SaveFloat(hWrite, m_fLength2);
	m_pPoint3->Save(hWrite);
	m_Pos.Save(hWrite);
}


void PathCurve::Load(HMESSAGEREAD hRead)
{
	m_pPoint1->Load(hRead);
	m_fTime1 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLength1 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_pPoint2->Load(hRead);
	m_fTime2 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLength2 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_pPoint3->Load(hRead);
	m_Pos.Load(hRead);
}


void PathPoint::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vVel);
}


void PathPoint::Load(HMESSAGEREAD hRead)
{
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vVel);
}
