// EmitTracker.cpp -- tells where a moving object must leave a particle.
//
// cshell.dll 0x2007fc70 to 0x2007ff40. The names are ours.

#include <math.h>
#include "EmitTracker.h"


EmitTracker::EmitTracker()
{
	m_Time.Set(0.0f);
}


EmitTracker::~EmitTracker()
{
}


void EmitTracker::Init(DVector *pPos, float fDist, float fMinTime)
{
	if(fDist < 1.0f)
		fDist = 1.0f;
	if(fMinTime < 0.01f)
		fMinTime = 0.01f;

	m_vPos = *pPos;
	m_vTarget = *pPos;
	m_fMinTime = fMinTime;
	m_fDist = fDist;
	m_fDistSqr = fDist * fDist;
	m_Time.Set(0.0f);
}


void EmitTracker::Move(DVector *pPos, float fTime)
{
	if(fTime < 0.0f)
		fTime = 0.0f;
	else if(fTime > 1.0f)
		fTime = 1.0f;

	m_Time.Add(fTime);
	m_vTarget = *pPos;
}


bool EmitTracker::GetNext(DVector *pPos, float *pTimeLeft, float *pFraction)
{
	DVector vDir;
	VEC_SUB(vDir, m_vTarget, m_vPos);
	float fDistSqr = VEC_MAGSQR(vDir);

	if(m_Time.m_fTime < m_fMinTime)
	{
		if(fDistSqr < m_fDistSqr)
			return false;

		float fFraction = m_fDist / (float)sqrt(fDistSqr);
		m_Time.Take(m_Time.m_fTime * fFraction, pTimeLeft);
		*pFraction = *pTimeLeft / m_fDist;
		pPos->x = vDir.x * fFraction + m_vPos.x;
		pPos->y = vDir.y * fFraction + m_vPos.y;
		pPos->z = vDir.z * fFraction + m_vPos.z;
		m_vPos = *pPos;
		return true;
	}

	if(fDistSqr < m_fDistSqr)
	{
		m_vPos = m_vTarget;
		*pPos = m_vTarget;
		m_Time.Take(m_fMinTime, pTimeLeft);
		*pFraction = 1.0f;
		return true;
	}

	float fFraction = m_fDist / (float)sqrt(fDistSqr);
	float fTimeFraction = m_fMinTime / m_Time.m_fTime;
	if(fFraction < fTimeFraction)
		fTimeFraction = fFraction;
	m_Time.Take(m_Time.m_fTime * fTimeFraction, pTimeLeft);
	*pFraction = *pTimeLeft / m_fDist;
	pPos->x = vDir.x * fTimeFraction + m_vPos.x;
	pPos->y = vDir.y * fTimeFraction + m_vPos.y;
	pPos->z = vDir.z * fTimeFraction + m_vPos.z;
	m_vPos = *pPos;
	return true;
}
