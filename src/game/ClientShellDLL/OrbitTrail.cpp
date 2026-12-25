// OrbitTrail.cpp -- a trail of polygons that goes around a line.
//
// See OrbitTrail.h.

#include "OrbitTrail.h"
#include "ClientShell.h"
#include "MotionMath.h"

typedef char CheckOrbitTrail[sizeof(OrbitTrail) == 0xb8 ? 1 : -1];

#define TRAIL_ALPHA			0.75f


void OrbitTrail::Init()
{
	m_hObject = 0;
	m_hSprite = 0;
	m_fRadiusAccel = 0.0f;
	m_fAccel = 0.0f;
	m_fAngleAccel = 0.0f;
	m_fWidth = 4.0f;
}


void OrbitTrail::Term()
{
	Clear();
}


void OrbitTrail::Setup(HLOCALOBJ hObject, char *pSprite, DVector *pPos, DVector *pOffset, DVector *pDir,
	float fRadius, float fRadiusSpeed, float fRadiusAccel, float fSpeed, float fAccel,
	float fAngle, float fAngleSpeed, float fAngleAccel, float fTime,
	float fFadeInStart, float fFadeInTime, float fFadeOutStart, float fFadeOutTime,
	float p19, float fSegmentLength, float fMaxLength, float fWidth)
{
	m_hObject = hObject;
	VEC_COPY(m_vPos, *pPos);
	VEC_COPY(m_vOffset, *pOffset);
	m_fRadius = fRadius;
	m_fRadiusSpeed = fRadiusSpeed;
	m_fRadiusAccel = fRadiusAccel;
	m_fSpeed = fSpeed;
	m_fAccel = fAccel;
	m_fAngle = fAngle;
	m_fAngleSpeed = fAngleSpeed;
	m_fAngleAccel = fAngleAccel;
	m_fTime = fTime;
	m_fFadeInStart = fFadeInStart;
	m_fFadeInTime = fFadeInTime;
	m_fFadeOutStart = fFadeOutStart;
	m_fFadeOutTime = fFadeOutTime;
	m_fWidth = fWidth;
	m_fDist = 0.0f;
	m_fAge = 0.0f;

	m_pTrail->SetSprite(pSprite);
	m_pTrail->m_fAlpha = TRAIL_ALPHA;
	m_pTrail->m_fSegmentLength = fSegmentLength;
	m_pTrail->m_bUnlit = false;
	m_pTrail->m_fMaxLength = fMaxLength;

	DRotation rRot;
	if(*pDir == g_vUp)
		g_pClientDE->AlignRotation(&rRot, pDir, &g_vAxisZ);
	else
		g_pClientDE->AlignRotation(&rRot, pDir, &g_vUp);
	g_pClientDE->GetRotationVectors(&rRot, &m_vUp, &m_vRight, &m_vForward);
	VEC_COPY(m_vForward, *pDir);
}


void OrbitTrail::Update(float fTime)
{
	m_fAge += fTime;
	if(m_fAge > m_fTime)
		return;

	float fAlpha = TRAIL_ALPHA;
	if(m_fFadeInTime > 0.0f && m_fAge >= m_fFadeInStart)
	{
		float fFade = m_fAge - m_fFadeInStart;
		if(fFade < m_fFadeInTime)
			fAlpha = fFade / m_fFadeInTime * TRAIL_ALPHA;
	}
	if(m_fFadeOutTime >= 0.0f && m_fAge >= m_fFadeOutStart)
	{
		float fFade = m_fAge - m_fFadeOutStart;
		if(fFade < m_fFadeOutTime)
			fAlpha *= 1.0f - fFade / m_fFadeOutTime;
	}
	if(fAlpha < 0.0f)
		fAlpha = 0.0f;
	m_pTrail->m_fAlpha = fAlpha;

	if(m_hObject)
		g_pClientDE->GetObjectPos(m_hObject, &m_vPos);

	m_fAngle += m_fAngleSpeed * fTime;
	if(m_fAngle >= MATH_CIRCLE)
		m_fAngle -= MATH_CIRCLE;
	else if(m_fAngle <= 0.0f)
		m_fAngle += MATH_CIRCLE;

	m_fRadius += m_fRadiusSpeed * fTime;
	m_fDist += m_fSpeed * fTime;
	m_fRadiusSpeed += m_fRadiusAccel * fTime;
	m_fSpeed += m_fAccel * fTime;
	m_fAngleSpeed += m_fAngleAccel * fTime;

	DVector vOut;
	RotateVector(&m_vRight, &m_vForward, &vOut, m_fAngle);
	DVector *pPos = &m_vTrailPos;
	VEC_MULSCALAR((*pPos), vOut, m_fRadius);
	VEC_ADD((*pPos), m_vPos, (*pPos));
	DVector vLine;
	VEC_MULSCALAR(vLine, m_vForward, m_fDist);
	VEC_ADD((*pPos), vLine, (*pPos));
	VEC_ADD((*pPos), (*pPos), m_vOffset);
	if(m_hSprite)
		g_pClientDE->SetObjectPos(m_hSprite, pPos);

	TrailEdge edge;
	DVector vSide;
	VEC_MULSCALAR(vSide, g_vUp, m_fWidth);
	VEC_ADD(edge.m_vLeft, vSide, (*pPos));
	VEC_SUB(edge.m_vRight, (*pPos), vSide);
	m_pTrail->Update(pPos, &edge, fTime);
}


bool OrbitTrail::IsDone()
{
	return m_fAge > m_fTime ? true : false;
}


void OrbitTrail::Clear()
{
	if(m_hSprite)
	{
		g_pClientDE->DeleteObject(m_hSprite);
		m_hSprite = 0;
	}
	if(m_pTrail)
		m_pTrail->Clear();
}
