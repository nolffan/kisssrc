// CameraCurve.cpp -- the curves of the cinematic camera, and the math of them.
//
// object.lto 0x100c6920 to 0x100c73b0 (the circle and the cubic functions) and
// 0x10101060 to 0x10101f70 (CameraCurve). The names are ours.

#include <math.h>
#include "BaseClass.h"
#include "CameraCurve.h"

#define MIN_LENGTH_SQR		0.00001f
#define MAX_LINE_DOT		0.9999f
#define MIN_PART			0.001f
#define MIN_TIME			0.001f


// The length of the vector, which becomes a unit vector. Too short: 0, 0, 1.
inline float NormalizeLength(Vector3 *pVec)
{
	float fLen = pVec->DotPtr(pVec);
	if(fLen < 0.0001f)
	{
		pVec->Init(0.0f, 0.0f, 1.0f);
		return 0.0f;
	}
	fLen = (float)sqrt(fLen);
	*pVec *= 1.0f / fLen;
	return fLen;
}

inline float NormalizeDirect(DVector *pVec)
{
	float x = pVec->x, y = pVec->y, z = pVec->z;
	float fLen = x*x + y*y + z*z;
	if(fLen < 0.0001f)
	{
		pVec->x = 0.0f;
		pVec->y = 0.0f;
		pVec->z = 1.0f;
		return 0.0f;
	}
	fLen = (float)sqrt(fLen);
	float fScale = 1.0f / fLen;
	pVec->x *= fScale;
	pVec->y *= fScale;
	pVec->z *= fScale;
	return fLen;
}

inline float GetArcAngle(CurvePlane *pX, CurvePlane *pY, DVector *pDir)
{
	float x = pX->m_vNormal.DotPtr(pDir) + pX->m_fDist;
	return (float)atan2(pY->m_vNormal.DotPtr(pDir) + pY->m_fDist, x);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CircleArc::Set   [0x100c6920]
// ----------------------------------------------------------------------- //
bool CircleArc::Set(DVector *p1, DVector *p2, DVector *p3, float *pAngle2, float *pAngle3)
{
	Vector3 vDir1, vDir2;

	VEC_SUB(vDir1, *p2, *p1);
	float fLen1 = VEC_MAGSQR(vDir1);
	if(fLen1 < MIN_LENGTH_SQR)
		return false;

	VEC_SUB(vDir2, *p3, *p2);
	float fLen2 = VEC_MAGSQR(vDir2);
	if(fLen2 < MIN_LENGTH_SQR)
		return false;

	fLen1 = (float)sqrt(fLen1);
	fLen2 = (float)sqrt(fLen2);
	float fScale = 1.0f / fLen1;
	VEC_MULSCALAR(vDir1, vDir1, fScale);
	fScale = 1.0f / fLen2;
	VEC_MULSCALAR(vDir2, vDir2, fScale);

	float fDot = VEC_DOT(vDir2, vDir1);
	if(fDot > MAX_LINE_DOT)
		return false;
	if(fDot < -MAX_LINE_DOT)
		return false;

	CrossVec(&m_vNormal, &vDir1, &vDir2);
	NormalizeLength(&m_vNormal);

	// The center is in the plane of the points, and in the planes in the middle of the lines.
	DVector vMiddle1, vMiddle2;
	float fHalf = fLen1 * 0.5f;
	VEC_ADDSCALED(vMiddle1, *p1, vDir1, fHalf);
	CurvePlane plane1(&vDir1, &vMiddle1);
	fHalf = fLen2 * 0.5f;
	VEC_ADDSCALED(vMiddle2, *p2, vDir2, fHalf);
	CurvePlane plane2(&vDir2, &vMiddle2);
	CurvePlane plane(&m_vNormal, p1);
	plane.Intersect(&plane1, &plane2, &m_vCenter);

	VEC_SUB(m_vX, *p1, m_vCenter);
	m_fRadius = NormalizeLength(&m_vX);
	CrossVec(&m_vY, &m_vX, &m_vNormal);

	CurvePlane planeX(&m_vX, &g_vZero);
	CurvePlane planeY(&m_vY, &g_vZero);

	Vector3 vDir;
	VEC_SUB(vDir, *p2, m_vCenter);
	NormalizeLength(&vDir);
	*pAngle2 = GetArcAngle(&planeX, &planeY, &vDir);
	if(*pAngle2 < 0.0f)
		*pAngle2 += MATH_CIRCLE;

	VEC_SUB(vDir, *p3, m_vCenter);
	NormalizeDirect(&vDir);
	*pAngle3 = GetArcAngle(&planeX, &planeY, &vDir);
	if(*pAngle3 < 0.0f)
		*pAngle3 += MATH_CIRCLE;

	return true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CircleArc::GetTangent   [0x100c6e70]
// ----------------------------------------------------------------------- //
void CircleArc::GetTangent(float fAngle, DVector *pDir)
{
	fAngle += MATH_HALFPI;
	float fCos = (float)cos(fAngle);
	float fSin = (float)sin(fAngle);
	pDir->x = m_vY.x*fSin + m_vX.x*fCos;
	pDir->y = m_vY.y*fSin + m_vX.y*fCos;
	pDir->z = m_vY.z*fSin + m_vX.z*fCos;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CurvePlane::Intersect   [0x100c6ec0]
//	PURPOSE:	Solves the three equations.
// ----------------------------------------------------------------------- //
void CurvePlane::Intersect(CurvePlane *pPlane2, CurvePlane *pPlane3, DVector *pPoint)
{
	static CurvePlane	*s_pTemp;		// 0x1015a104
	CurvePlane plane1 = *this;
	CurvePlane plane2 = *pPlane2;
	CurvePlane plane3 = *pPlane3;
	CurvePlane *p1, *p2, *p3;
	float f;

	// The first equation is the one with the largest x.
	float f1 = (float)fabs(plane1.At(0));
	float f2 = (float)fabs(plane2.At(0));
	if(f1 >= f2 && f1 >= (float)fabs(plane3.At(0)))
	{
		p1 = &plane1;
		p2 = &plane2;
		p3 = &plane3;
	}
	else if(f1 < f2 && (float)fabs(plane3.At(0)) <= f2)
	{
		p1 = &plane2;
		p2 = &plane1;
		p3 = &plane3;
	}
	else
	{
		p1 = &plane3;
		p2 = &plane1;
		p3 = &plane2;
	}

	if(fabs(p2->At(0)) > MIN_PART)
	{
		f = p1->At(0) / p2->At(0);
		p2->At(1) = f*p2->At(1) - p1->At(1);
		p2->At(2) = f*p2->At(2) - p1->At(2);
		p2->At(3) = f*p2->At(3) - p1->At(3);
	}
	if(fabs(p3->At(0)) > MIN_PART)
	{
		f = p1->At(0) / p3->At(0);
		p3->At(1) = f*p3->At(1) - p1->At(1);
		p3->At(2) = f*p3->At(2) - p1->At(2);
		p3->At(3) = f*p3->At(3) - p1->At(3);
	}

	if(fabs(p2->At(1)) <= fabs(p3->At(1)))
	{
		s_pTemp = p2;
		p2 = p3;
		p3 = s_pTemp;
	}

	if(fabs(p3->At(1)) > MIN_PART)
	{
		f = p2->At(1) / p3->At(1);
		p3->At(2) = f*p3->At(2) - p2->At(2);
		p3->At(3) = f*p3->At(3) - p2->At(3);
	}

	pPoint->z = -(p3->At(3) / p3->At(2));
	pPoint->y = (-p2->At(3) - pPoint->z*p2->At(2)) / p2->At(1);
	pPoint->x = (-p1->At(3) - pPoint->y*p1->At(1) - p1->At(2)*pPoint->z) / p1->At(0);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	Cubic::Set   [0x100c7080]
// ----------------------------------------------------------------------- //
void Cubic::Set(float fPos1, float fPos2, float fVel1, float fVel2, float fTime)
{
	m_a = m_b = m_c = m_d = 0.0f;
	if(fTime <= 0.0f)
		return;

	float t2 = fTime * fTime;
	m_c = fVel1;
	m_d = fPos1;
	float t3 = t2 * fTime;
	float fRest = fPos2 - fVel1*fTime - fPos1;
	float f = t3 / (t2 * 3.0f);
	float fDiv = (fTime + fTime)*f - t2;
	if(fDiv == 0.0f)
		return;

	m_b = ((fVel2 - fVel1)*f - fRest) / fDiv;
	m_a = (fRest - m_b*t2) / t3;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	Cubic::SetLine   [0x100c7120]
// ----------------------------------------------------------------------- //
void Cubic::SetLine(float fPos1, float fPos2, float fTime)
{
	m_a = m_b = m_c = m_d = 0.0f;
	if(fTime <= 0.0f)
		return;

	m_a = 0.0f;
	m_b = 0.0f;
	m_c = (fPos2 - fPos1) / fTime;
	m_d = fPos1;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	Cubic::Get   [0x100c7160]
// ----------------------------------------------------------------------- //
float Cubic::Get(float fTime)
{
	return ((fTime*m_a + m_b)*fTime + m_c)*fTime + m_d;
}


void Cubic::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageFloat(hWrite, m_a);
	g_pServerDE->WriteToMessageFloat(hWrite, m_b);
	g_pServerDE->WriteToMessageFloat(hWrite, m_c);
	g_pServerDE->WriteToMessageFloat(hWrite, m_d);
}


void Cubic::Load(HMESSAGEREAD hRead)
{
	m_a = g_pServerDE->ReadFromMessageFloat(hRead);
	m_b = g_pServerDE->ReadFromMessageFloat(hRead);
	m_c = g_pServerDE->ReadFromMessageFloat(hRead);
	m_d = g_pServerDE->ReadFromMessageFloat(hRead);
}


void Cubic3::Set(DVector *pPos1, DVector *pPos2, DVector *pVel1, DVector *pVel2, float fTime)
{
	m_x.Set(pPos1->x, pPos2->x, pVel1->x, pVel2->x, fTime);
	m_y.Set(pPos1->y, pPos2->y, pVel1->y, pVel2->y, fTime);
	m_z.Set(pPos1->z, pPos2->z, pVel1->z, pVel2->z, fTime);
}


void Cubic3::SetLine(DVector *pPos1, DVector *pPos2, float fTime)
{
	m_x.SetLine(pPos1->x, pPos2->x, fTime);
	m_y.SetLine(pPos1->y, pPos2->y, fTime);
	m_z.SetLine(pPos1->z, pPos2->z, fTime);
}


void Cubic3::Get(float fTime, DVector *pPos)
{
	pPos->Init(m_x.Get(fTime), m_y.Get(fTime), m_z.Get(fTime));
}


void Cubic3::Save(HMESSAGEWRITE hWrite)
{
	m_x.Save(hWrite);
	m_y.Save(hWrite);
	m_z.Save(hWrite);
}


void Cubic3::Load(HMESSAGEREAD hRead)
{
	m_x.Load(hRead);
	m_y.Load(hRead);
	m_z.Load(hRead);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	NearAngle   [0x10101060]
//	PURPOSE:	Gives fAngle2, or the same angle that is nearer to fAngle1.
// ----------------------------------------------------------------------- //
static float NearAngle(float fAngle1, float fAngle2)
{
	if(fAngle1 > fAngle2)
	{
		if(fAngle1 - fAngle2 > MATH_PI)
			fAngle2 += MATH_CIRCLE;
	}
	else
	{
		if(fAngle2 - fAngle1 > MATH_PI)
			fAngle2 -= MATH_CIRCLE;
	}
	return fAngle2;
}


CameraCurve::CameraCurve()
{
	m_pPoint1 = new CameraPoint;
	m_pPoint2 = new CameraPoint;
	m_pPoint3 = new CameraPoint;
}


void CameraCurve::StartLine(CameraPlace *pPlace1, float fTime, CameraPlace *pPlace2)
{
	m_Pos.SetLine(&pPlace1->m_vPos, &pPlace2->m_vPos, fTime);
	((Rotation*)&pPlace1->m_rRot)->GetYawPitch(&m_pPoint1->m_fYaw, &m_pPoint1->m_fPitch);
	((Rotation*)&pPlace2->m_rRot)->GetYawPitch(&m_pPoint2->m_fYaw, &m_pPoint2->m_fPitch);
	m_Yaw.SetLine(m_pPoint1->m_fYaw, NearAngle(m_pPoint1->m_fYaw, m_pPoint2->m_fYaw), fTime);
	m_Pitch.SetLine(m_pPoint1->m_fPitch, m_pPoint2->m_fPitch, fTime);
}


// Keeps the velocity in the limit, which can be negative.
inline void ClampVel(float &fVel, float fLimit)
{
	if(fLimit > 0.0f)
	{
		if(fVel < -fLimit)
			fVel = -fLimit;
		if(fVel > fLimit)
			fVel = fLimit;
	}
	else
	{
		if(fVel < fLimit)
			fVel = fLimit;
		if(fVel > -fLimit)
			fVel = -fLimit;
	}
}

// The direction from pPoint to pNext. Gives the length.
inline float SetDirection(CameraPoint *pPoint, CameraPoint *pFrom, CameraPoint *pTo)
{
	VEC_SUB(pPoint->m_vVel, pTo->m_vPos, pFrom->m_vPos);
	return NormalizeDirect(&pPoint->m_vVel);
}


void CameraCurve::Start(CameraPlace *pPlace1, float fTime1, CameraPlace *pPlace2, float fTime2, CameraPlace *pPlace3)
{
	if(fTime1 < MIN_TIME)
		fTime1 = MIN_TIME;
	if(fTime2 < MIN_TIME)
		fTime2 = MIN_TIME;

	m_pPoint1->Set(pPlace1);
	m_fTime1 = fTime1;
	m_pPoint2->Set(pPlace2);
	m_fTime2 = fTime2;
	m_pPoint3->Set(pPlace3);
	m_pPoint1->SetAngles();
	m_pPoint2->SetAngles();
	m_pPoint3->SetAngles();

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
		m_fLength1 = SetDirection(m_pPoint1, m_pPoint1, m_pPoint2);
		m_fLength2 = SetDirection(m_pPoint2, m_pPoint2, m_pPoint3);
	}

	float fSpeed1 = m_fLength1 / m_fTime1;
	float fSpeed2 = m_fLength2 / m_fTime2;
	VEC_MULSCALAR(m_pPoint1->m_vVel, m_pPoint1->m_vVel, fSpeed1);

	float fPart1 = m_fTime2 / (m_fTime2 + m_fTime1);
	float fPart2 = 1.0f - fPart1;
	float fSpeed = fPart2*fSpeed2 + fPart1*fSpeed1;
	VEC_MULSCALAR(m_pPoint2->m_vVel, m_pPoint2->m_vVel, fSpeed);
	m_Pos.Set(&m_pPoint1->m_vPos, &m_pPoint2->m_vPos, &m_pPoint1->m_vVel, &m_pPoint2->m_vVel, m_fTime1);

	float fVel1 = NearAngle(m_pPoint1->m_fYaw, m_pPoint2->m_fYaw) - m_pPoint1->m_fYaw;
	float fVel2 = NearAngle(m_pPoint2->m_fYaw, m_pPoint3->m_fYaw) - m_pPoint2->m_fYaw;
	fVel1 /= m_fTime1;
	fVel2 /= m_fTime2;
	m_pPoint1->m_fYawVel = fVel1;
	m_pPoint2->m_fYawVel = fPart2*fVel2 + fPart1*fVel1;
	ClampVel(m_pPoint2->m_fYawVel, fVel1);
	ClampVel(m_pPoint2->m_fYawVel, fVel2);
	float fYaw = NearAngle(m_pPoint1->m_fYaw, m_pPoint2->m_fYaw);
	m_Yaw.Set(m_pPoint1->m_fYaw, fYaw, m_pPoint1->m_fYawVel, m_pPoint2->m_fYawVel, m_fTime1);

	fVel1 = (m_pPoint2->m_fPitch - m_pPoint1->m_fPitch) / m_fTime1;
	fVel2 = (m_pPoint3->m_fPitch - m_pPoint2->m_fPitch) / m_fTime2;
	m_pPoint1->m_fPitchVel = fVel1;
	m_pPoint2->m_fPitchVel = fPart2*fVel2 + fPart1*fVel1;
	ClampVel(m_pPoint2->m_fPitchVel, fVel1);
	ClampVel(m_pPoint2->m_fPitchVel, fVel2);
	m_Pitch.Set(m_pPoint1->m_fPitch, m_pPoint2->m_fPitch, m_pPoint1->m_fPitchVel, m_pPoint2->m_fPitchVel, m_fTime1);
}


void CameraCurve::Next(float fTime, CameraPlace *pPlace)
{
	CameraPoint *pPoint = m_pPoint1;
	m_pPoint1 = m_pPoint2;
	m_pPoint2 = m_pPoint3;
	m_fTime1 = m_fTime2;
	m_fLength1 = m_fLength2;
	m_fTime2 = fTime;
	m_pPoint3 = pPoint;
	m_pPoint3->Set(pPlace);
	m_pPoint3->SetAngles();

	CircleArc arc;
	float fAngle2, fAngle3;
	if(arc.Set(&m_pPoint1->m_vPos, &m_pPoint2->m_vPos, &m_pPoint3->m_vPos, &fAngle2, &fAngle3) == true)
	{
		m_fLength2 = (fAngle3 - fAngle2) * arc.m_fRadius;
		arc.GetTangent(fAngle2, &m_pPoint2->m_vVel);
	}
	else
		m_fLength2 = SetDirection(m_pPoint2, m_pPoint2, m_pPoint3);

	float fPart1 = m_fTime2 / (m_fTime1 + m_fTime2);
	float fPart2 = 1.0f - fPart1;
	float fSpeed = m_fLength2/m_fTime2*fPart2 + m_fLength1/m_fTime1*fPart1;
	VEC_MULSCALAR(m_pPoint2->m_vVel, m_pPoint2->m_vVel, fSpeed);
	m_Pos.Set(&m_pPoint1->m_vPos, &m_pPoint2->m_vPos, &m_pPoint1->m_vVel, &m_pPoint2->m_vVel, m_fTime1);

	float fVel1 = NearAngle(m_pPoint1->m_fYaw, m_pPoint2->m_fYaw) - m_pPoint1->m_fYaw;
	float fVel2 = NearAngle(m_pPoint2->m_fYaw, m_pPoint3->m_fYaw) - m_pPoint2->m_fYaw;
	fVel1 /= m_fTime1;
	fVel2 /= m_fTime2;
	m_pPoint2->m_fYawVel = fPart2*fVel2 + fPart1*fVel1;
	ClampVel(m_pPoint2->m_fYawVel, fVel1);
	ClampVel(m_pPoint2->m_fYawVel, fVel2);
	float fYaw = NearAngle(m_pPoint1->m_fYaw, m_pPoint2->m_fYaw);
	m_Yaw.Set(m_pPoint1->m_fYaw, fYaw, m_pPoint1->m_fYawVel, m_pPoint2->m_fYawVel, m_fTime1);

	fVel1 = (m_pPoint2->m_fPitch - m_pPoint1->m_fPitch) / m_fTime1;
	fVel2 = (m_pPoint3->m_fPitch - m_pPoint2->m_fPitch) / m_fTime2;
	m_pPoint2->m_fPitchVel = fPart2*fVel2 + fPart1*fVel1;
	ClampVel(m_pPoint2->m_fPitchVel, fVel1);
	ClampVel(m_pPoint2->m_fPitchVel, fVel2);
	m_Pitch.Set(m_pPoint1->m_fPitch, m_pPoint2->m_fPitch, m_pPoint1->m_fPitchVel, m_pPoint2->m_fPitchVel, m_fTime1);
}


// The motion from the second point to the third point.
void CameraCurve::NextLast()
{
	CircleArc arc;
	float fAngle2, fAngle3;
	if(arc.Set(&m_pPoint1->m_vPos, &m_pPoint2->m_vPos, &m_pPoint3->m_vPos, &fAngle2, &fAngle3) == true)
		arc.GetTangent(fAngle3, &m_pPoint3->m_vVel);
	else
		SetDirection(m_pPoint3, m_pPoint2, m_pPoint3);

	float fSpeed = m_fLength2 / m_fTime2;
	VEC_MULSCALAR(m_pPoint3->m_vVel, m_pPoint3->m_vVel, fSpeed);
	m_Pos.Set(&m_pPoint2->m_vPos, &m_pPoint3->m_vPos, &m_pPoint2->m_vVel, &m_pPoint3->m_vVel, m_fTime2);

	m_pPoint3->m_fYawVel = (NearAngle(m_pPoint2->m_fYaw, m_pPoint3->m_fYaw) - m_pPoint2->m_fYaw) / m_fTime2;
	float fYaw = NearAngle(m_pPoint2->m_fYaw, m_pPoint3->m_fYaw);
	m_Yaw.Set(m_pPoint2->m_fYaw, fYaw, m_pPoint2->m_fYawVel, m_pPoint3->m_fYawVel, m_fTime2);

	m_pPoint3->m_fPitchVel = (m_pPoint3->m_fPitch - m_pPoint2->m_fPitch) / m_fTime2;
	m_Pitch.Set(m_pPoint2->m_fPitch, m_pPoint3->m_fPitch, m_pPoint2->m_fPitchVel, m_pPoint3->m_fPitchVel, m_fTime2);
}


void CameraCurve::GetPos(float fTime, DVector *pPos)
{
	m_Pos.Get(fTime, pPos);
}


float CameraCurve::GetYaw(float fTime)
{
	return m_Yaw.Get(fTime);
}


float CameraCurve::GetPitch(float fTime)
{
	return m_Pitch.Get(fTime);
}


void CameraCurve::Save(HMESSAGEWRITE hWrite)
{
	m_pPoint1->Save(hWrite);
	g_pServerDE->WriteToMessageFloat(hWrite, m_fTime1);
	g_pServerDE->WriteToMessageFloat(hWrite, m_fLength1);
	m_pPoint2->Save(hWrite);
	g_pServerDE->WriteToMessageFloat(hWrite, m_fTime2);
	g_pServerDE->WriteToMessageFloat(hWrite, m_fLength2);
	m_pPoint3->Save(hWrite);
	m_Pos.Save(hWrite);
	m_Yaw.Save(hWrite);
	m_Pitch.Save(hWrite);
}


void CameraCurve::Load(HMESSAGEREAD hRead)
{
	m_pPoint1->Load(hRead);
	m_fTime1 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLength1 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_pPoint2->Load(hRead);
	m_fTime2 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLength2 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_pPoint3->Load(hRead);
	m_Pos.Load(hRead);
	m_Yaw.Load(hRead);
	m_Pitch.Load(hRead);
}


void CameraPoint::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vVel);
	g_pServerDE->WriteToMessageRotation(hWrite, &m_rRot);
	g_pServerDE->WriteToMessageFloat(hWrite, m_fYaw);
	g_pServerDE->WriteToMessageFloat(hWrite, m_fPitch);
	g_pServerDE->WriteToMessageFloat(hWrite, m_fYawVel);
	g_pServerDE->WriteToMessageFloat(hWrite, m_fPitchVel);
}


void CameraPoint::Load(HMESSAGEREAD hRead)
{
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vVel);
	g_pServerDE->ReadFromMessageRotation(hRead, &m_rRot);
	m_fYaw = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fPitch = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fYawVel = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fPitchVel = g_pServerDE->ReadFromMessageFloat(hRead);
}


CameraCurve::~CameraCurve()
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
