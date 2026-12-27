// MotionMath.cpp -- vectors, rotations and curves for the motion of the objects.
//
// object.lto 0x100d28c0 to 0x100d32d0.

#include "GameEngine.h"
#include "MotionMath.h"
#include "Random.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "VecMath.h"
#ifdef CLIENTSHELL
#include "Matrix.h"
#endif



void RandomDirection(DVector *pDir)
{
	float z = RandomOffset(2.0f, 1.0f);
	pDir->z = z;
	float fRadius = (float)sqrt(1.0f - z * z);
	float fAngle = Random(0.0f, MATH_PI * 2.0f);
	pDir->x = (float)cos(fAngle) * fRadius;
	pDir->y = (float)sin(fAngle) * fRadius;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	TurnDirection   [0x100d2910]
// ----------------------------------------------------------------------- //

void TurnDirection(DVector *pFrom, DVector *pTo, float fRate, float fTime, DVector *pOut)
{
	float fAngle = (float)acos(pFrom->x*pTo->x + pFrom->y*pTo->y + pFrom->z*pTo->z);
	float fMax = fRate * fTime;

	if(fAngle <= fMax)
	{
		*pOut = *pTo;
		return;
	}

	DVector vAxis;
	if(fAngle < MATH_PI - 0.01)
	{
		CrossVec(&vAxis, pFrom, pTo);
		Normalize(&vAxis);
	}
	else
	{
		// The directions are opposite: use an axis that is not near pFrom.
		DVector vSide;
		if(fabs(pFrom->y) < 0.5f)
		{
			CrossVec(&vSide, pFrom, &g_vUp);
			Normalize(&vSide);
			CrossVec(&vAxis, pFrom, &vSide);
		}
		else
		{
			CrossVec(&vSide, pFrom, &g_vUp);
			Normalize(&vSide);
			CrossVec(&vAxis, pFrom, &vSide);
		}
	}

	Vector3 vTurn;
	vTurn.Cross(&vAxis, pFrom);
	((Vector3*)pOut)->Combine(pFrom, (float)cos(fMax), &vTurn, (float)sin(fMax));
}


void Vector3::Combine(DVector *pA, float fA, DVector *pB, float fB)
{
	x = pA->x * fA + pB->x * fB;
	y = pA->y * fA + pB->y * fB;
	z = pA->z * fA + pB->z * fB;
}


void Vector3::Cross(DVector *pA, DVector *pB)
{
	CrossVec(this, pA, pB);
}


void RandomizeRotation(DRotation *pIn, DRotation *pOut, float fMaxAngle)
{
	DVector vAxis;
	RandomDirection(&vAxis);
	*pOut = *pIn;
	((Rotation*)pOut)->RotateAroundAxis(&vAxis, Random(-fMaxAngle, fMaxAngle));
}


#ifdef CLIENTSHELL
void RandomizeDirection(DVector *pIn, DVector *pOut, float fMaxAngle)
{
	DVector vAxis;
	RandomDirection(&vAxis);

	Matrix mat;
	mat.SetIdentity();
	mat.SetRotation(&vAxis, Random(-fMaxAngle, fMaxAngle));

	float x = pIn->x;
	float y = pIn->y;
	float z = pIn->z;
	pOut->x = mat.m[0][0] * x + mat.m[0][1] * y + mat.m[0][2] * z;
	pOut->y = mat.m[1][0] * x + mat.m[1][1] * y + mat.m[1][2] * z;
	pOut->z = mat.m[2][0] * x + mat.m[2][1] * y + mat.m[2][2] * z;
}
#endif  // CLIENTSHELL


void RotateVectorY(DVector *pIn, DVector *pOut, float fAngle)
{
	float fSin = (float)sin(fAngle);
	pOut->y = pIn->y;
	float fCos = (float)cos(fAngle);
	pOut->x = pIn->x * fCos - pIn->z * fSin;
	pOut->z = pIn->x * fSin + pIn->z * fCos;
}


void RotateVector(DVector *pIn, DVector *pAxis, DVector *pOut, float fAngle)
{
	DVector vSide;
	vSide.x = pAxis->z * pIn->y - pIn->z * pAxis->y;
	vSide.z = pIn->x * pAxis->y - pAxis->x * pIn->y;
	vSide.y = pIn->z * pAxis->x - pIn->x * pAxis->z;

	float fCos = (float)cos(fAngle);
	float fSin = (float)sin(fAngle);
	pOut->x = pIn->x * fCos + vSide.x * fSin;
	pOut->y = pIn->y * fCos + vSide.y * fSin;
	pOut->z = pIn->z * fCos + vSide.z * fSin;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ChangeSpeed   [0x100d2da0]
// ----------------------------------------------------------------------- //

float ChangeSpeed(float fTime, float fAccel, float fSpeed, float fNewSpeed, float *pSpeed)
{
	if(fAccel < 0.001f)
	{
		*pSpeed = fSpeed;
		return (float)fabs(fTime * fSpeed);
	}

	float fDiff = fNewSpeed - fSpeed;
	if(fDiff < 0.0f)
		fAccel = -fAccel;

	float fNeeded = fDiff / fAccel;
	if(fNeeded > fTime)
	{
		*pSpeed = fDiff / fNeeded * fTime + fSpeed;
		return (float)fabs((fTime * fAccel * 0.5f + fSpeed) * fTime);
	}

	*pSpeed = fNewSpeed;
	return (float)fabs((fNeeded * fAccel * 0.5f + fSpeed) * fNeeded + (fTime - fNeeded) * fNewSpeed);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	TurnToTarget   [0x100d2e60]
// ----------------------------------------------------------------------- //

void TurnToTarget(DVector *pForward, DVector *pTarget, DVector *pUp, float fRate, float fTime)
{
	DVector vRight;

	if(pForward->y > 0.99f)
	{
		vRight.x = 1.0f;
		vRight.z = 0.0f;
	}
	else
	{
		vRight.x = pForward->z;
		vRight.z = -pForward->x;
	}
	vRight.y = 0.0f;

	float fInv = 1.0f / (float)sqrt(vRight.x*vRight.x + vRight.z*vRight.z);
	vRight.x *= fInv;
	vRight.z *= fInv;

	float fSide = vRight.x*pTarget->x + vRight.y*pTarget->y + vRight.z*pTarget->z;
	if(fSide >= 0.501f || fSide <= -0.501f)
	{
		float fMax = fRate * fTime;
		float fAngle = (float)acos(pForward->x*pTarget->x + pForward->y*pTarget->y + pForward->z*pTarget->z);
		if(fAngle <= fMax)
			fMax = fAngle;
		if(fSide < 0.0f)
			fMax *= -1.0f;

		Rotation rRot;
		DVector vUp;
		g_pGameDE->AlignRotation(&rRot, pForward, pUp);
		g_pGameDE->RotateAroundAxis(&rRot, pUp, fMax);
		g_pGameDE->GetRotationVectors(&rRot, &vUp, &vRight, pForward);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AimAtHeight   [0x100d2fe0]
//
//	PURPOSE:	Gives the direction pDir, but with the height of pTo.
// ----------------------------------------------------------------------- //

float AimAtHeight(DVector *pDir, DVector *pFrom, DVector *pTo, DVector *pOut)
{
	float dx = pTo->x - pFrom->x;
	float dz = pTo->z - pFrom->z;
	float fDist = (float)sqrt(dx*dx + dz*dz);

	pOut->x = pDir->x * fDist;
	pOut->y = pDir->y * fDist;
	pOut->z = pDir->z * fDist;

	DVector vPos;
	vPos.x = pFrom->x + pOut->x;
	vPos.z = pFrom->z + pOut->z;
	vPos.y = pTo->y;

	pOut->x = vPos.x - pFrom->x;
	pOut->y = vPos.y - pFrom->y;
	pOut->z = vPos.z - pFrom->z;
	return NormalizeVector(*pOut);
}


#ifdef CLIENTSHELL
inline bool CrossesPlane(DVector *pFrom, DVector *pTo, DPlane *pPlane)
{
	DVector vDir;
	VEC_SUB(vDir, *pTo, *pFrom);

	DVector vPoint;
	vPoint.x = pPlane->m_Dist * pPlane->m_Normal.x;
	vPoint.y = pPlane->m_Dist * pPlane->m_Normal.y;
	vPoint.z = pPlane->m_Dist * pPlane->m_Normal.z;

	float fDir = VEC_DOT(vDir, pPlane->m_Normal);
	float fDist = -VEC_DOT(vPoint, pPlane->m_Normal) + pFrom->x*pPlane->m_Normal.x +
		pFrom->y*pPlane->m_Normal.y + pFrom->z*pPlane->m_Normal.z;

	if(fDir == 0.0f)
	{
		if(fDist == 0.0f)
			return true;
		return false;
	}

	float fPart = -(fDist / fDir);
	if(fPart >= 0.0f && fPart <= 1.0f)
		return true;
	return false;
}


bool BoxCrossesPlane(DVector *pMin, DVector *pMax, DVector *pPos, DPlane *pPlane)
{
	DVector vTop[4];
	DVector vBottom[4];

	vTop[0].x = pMax->x + pPos->x;
	vTop[0].y = pMax->y + pPos->y;
	vTop[0].z = pMax->z + pPos->z;
	vBottom[0].x = pMax->x + pPos->x;
	vBottom[0].y = pMin->y + pPos->y;
	vBottom[0].z = pMax->z + pPos->z;
	if(CrossesPlane(&vTop[0], &vBottom[0], pPlane))
		return true;

	vTop[1].x = pMax->x + pPos->x;
	vTop[1].y = pMax->y + pPos->y;
	vTop[1].z = pMin->z + pPos->z;
	vBottom[1].x = pMax->x + pPos->x;
	vBottom[1].y = pMin->y + pPos->y;
	vBottom[1].z = pMin->z + pPos->z;
	if(CrossesPlane(&vTop[1], &vBottom[1], pPlane))
		return true;

	vTop[2].x = pMin->x + pPos->x;
	vTop[2].y = pMax->y + pPos->y;
	vTop[2].z = pMin->z + pPos->z;
	vBottom[2].x = pMin->x + pPos->x;
	vBottom[2].y = pMin->y + pPos->y;
	vBottom[2].z = pMin->z + pPos->z;
	if(CrossesPlane(&vTop[2], &vBottom[2], pPlane))
		return true;

	vTop[3].x = pMin->x + pPos->x;
	vTop[3].y = pMax->y + pPos->y;
	vTop[3].z = pMax->z + pPos->z;
	vBottom[3].x = pMin->x + pPos->x;
	vBottom[3].y = pMin->y + pPos->y;
	vBottom[3].z = pMax->z + pPos->z;
	if(CrossesPlane(&vTop[3], &vBottom[3], pPlane))
		return true;

	if(LineCrossesPlane(&vBottom[0], &vBottom[1], pPlane) == true)
		return true;
	if(LineCrossesPlane(&vBottom[1], &vBottom[2], pPlane) == true)
		return true;
	if(LineCrossesPlane(&vBottom[2], &vBottom[3], pPlane) == true)
		return true;
	if(LineCrossesPlane(&vBottom[3], &vBottom[0], pPlane) == true)
		return true;
	if(LineCrossesPlane(&vTop[0], &vTop[1], pPlane) == true)
		return true;
	if(LineCrossesPlane(&vTop[1], &vTop[2], pPlane) == true)
		return true;
	if(LineCrossesPlane(&vTop[2], &vTop[3], pPlane) == true)
		return true;
	return LineCrossesPlane(&vTop[3], &vTop[0], pPlane) == true;
}


bool LineCrossesPlane(DVector *pFrom, DVector *pTo, DPlane *pPlane)
{
	return CrossesPlane(pFrom, pTo, pPlane);
}
#endif  // CLIENTSHELL


// The corners of a box: the nearest and the farthest in the direction of a plane.
struct BoxCorners
{
				~BoxCorners()	{}				// 0x100d31f0

	int			m_nSides;
	DVector		m_vNear;
	DVector		m_vFar;
};


int BoxPlaneSides(DVector *pMin, DVector *pMax, DPlane *pPlane)
{
	static BoxCorners box;			// 0x1015b6dc

	box.m_nSides = 0;

	if(pPlane->m_Normal.x < 0.0f)
	{
		box.m_vNear.x = pMin->x;
		box.m_vFar.x = pMax->x;
	}
	else
	{
		box.m_vNear.x = pMax->x;
		box.m_vFar.x = pMin->x;
	}

	if(pPlane->m_Normal.y < 0.0f)
	{
		box.m_vNear.y = pMin->y;
		box.m_vFar.y = pMax->y;
	}
	else
	{
		box.m_vNear.y = pMax->y;
		box.m_vFar.y = pMin->y;
	}

	if(pPlane->m_Normal.z < 0.0f)
	{
		box.m_vNear.z = pMin->z;
		box.m_vFar.z = pMax->z;
	}
	else
	{
		box.m_vNear.z = pMax->z;
		box.m_vFar.z = pMin->z;
	}

	float fFar = box.m_vFar.x*pPlane->m_Normal.x + box.m_vFar.y*pPlane->m_Normal.y + box.m_vFar.z*pPlane->m_Normal.z - pPlane->m_Dist;
	float fNear = box.m_vNear.x*pPlane->m_Normal.x + box.m_vNear.y*pPlane->m_Normal.y + box.m_vNear.z*pPlane->m_Normal.z - pPlane->m_Dist;

	if(fNear >= 0.0f)
		box.m_nSides = 1;
	if(fFar <= 0.0f)
		box.m_nSides |= 2;

	return box.m_nSides;
}


#ifndef CLIENTSHELL

// ----------------------------------------------------------------------- //
//	MotionCurve   [0x100d3200 to 0x100d32c0]
// ----------------------------------------------------------------------- //

MotionCurve::MotionCurve()
{
	m_fAccel = 1.0f;
	m_fStart = 0.0f;
	m_fSpeed = 0.0f;
	m_fTime = 0.0f;
}


void MotionCurve::Set(float fAccel, float fSpeed, float fStart, float fTime)
{
	if(fAccel >= 0.001f || fAccel <= -0.001f)
	{
		m_fAccel = fAccel;
		m_fSpeed = fSpeed;
		m_fStart = fStart;
		m_fTime = fTime;
	}
}


void MotionCurve::Advance(float fTime)
{
	m_fTime += fTime;
}


float MotionCurve::GetSpeed()
{
	return m_fTime * m_fAccel + m_fSpeed;
}


float MotionCurve::GetExtreme()
{
	return GetPos(-(m_fSpeed / m_fAccel));
}


float MotionCurve::GetPos(float fTime)
{
	return (fTime * m_fAccel * 0.5f + m_fSpeed) * fTime + m_fStart;
}


void MotionCurve::Save(HMESSAGEWRITE hWrite)
{
	SaveFloat(hWrite, m_fAccel);
	SaveFloat(hWrite, m_fSpeed);
	SaveFloat(hWrite, m_fStart);
	SaveFloat(hWrite, m_fTime);
}


void MotionCurve::Load(HMESSAGEREAD hRead)
{
	m_fAccel = g_pGameDE->ReadFromMessageFloat(hRead);
	m_fSpeed = g_pGameDE->ReadFromMessageFloat(hRead);
	m_fStart = g_pGameDE->ReadFromMessageFloat(hRead);
	m_fTime = g_pGameDE->ReadFromMessageFloat(hRead);
}

#endif  // CLIENTSHELL
