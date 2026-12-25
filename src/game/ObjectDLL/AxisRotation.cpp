// AxisRotation.cpp -- a rotation around a line of the level.
//
// object.lto 0x101027e0 to 0x10102bd0. The names are ours.

#include <math.h>
#include "AxisRotation.h"
#include "Rotation.h"
#include "VecMath.h"
#include "VectorNorm.h"

extern ServerDE	*g_pServerDE;
extern DVector	g_vUp;					// 0x1016de48


AxisRotation::AxisRotation()
{
	VEC_SET(m_vPoint, 0.0f, 0.0f, 0.0f);
	VEC_SET(m_vUnknown0c, 1.0f, 0.0f, 0.0f);
	VEC_SET(m_vUnknown18, 0.0f, 0.0f, 1.0f);
	VEC_SET(m_vAxis, 0.0f, 1.0f, 0.0f);
}


void AxisRotation::Setup(DVector *pPoint1, DVector *pPoint2)
{
	VEC_COPY(m_vPoint, *pPoint1);
	VEC_SUB(m_vAxis, *pPoint2, *pPoint1);
	if(NormalizeVector(m_vAxis) < 0.001f)
		return;

	float fAngle = (float)acos(VEC_DOT(m_vAxis, g_vUp));
	if(fAngle < 0.01f)
		return;

	if(fAngle > MATH_PI - 0.001f)
	{
		VEC_SET(m_vUnknown18, 0.0f, 0.0f, -1.0f);
		return;
	}

	DVector vCross;
	CrossVec(&vCross, &g_vUp, &m_vAxis);
	NormalizeVector(vCross);
	Rotation rot(&vCross, -fAngle);
	rot.GetVectors(&m_vUnknown18, &m_vAxis, &m_vUnknown0c);
}


void AxisRotation::RotatePoint(DVector *pPoint, float fAngle, DVector *pResult)
{
	DVector vDiff;
	VEC_SUB(vDiff, *pPoint, m_vPoint);

	float x = VEC_DOT(vDiff, m_vUnknown0c);
	float y = VEC_DOT(vDiff, m_vUnknown18);
	float z = VEC_DOT(vDiff, m_vAxis);

	fAngle = -fAngle;
	float fSin = (float)sin(fAngle);
	float fCos = (float)cos(fAngle);
	float x2 = x * fCos - y * fSin;
	float y2 = x * fSin + y * fCos;

	pResult->x = m_vAxis.x * z + m_vPoint.x;
	pResult->y = m_vAxis.y * z + m_vPoint.y;
	pResult->z = m_vAxis.z * z + m_vPoint.z;
	pResult->x += m_vUnknown0c.x * x2;
	pResult->y += m_vUnknown0c.y * x2;
	pResult->z += m_vUnknown0c.z * x2;
	pResult->x += m_vUnknown18.x * y2;
	pResult->y += m_vUnknown18.y * y2;
	pResult->z += m_vUnknown18.z * y2;
}


void AxisRotation::GetRotation(float fAngle, DRotation *pRot)
{
	((Rotation*)pRot)->SetAxis(&m_vAxis, fAngle);
}


void AxisRotation::Save(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageVector(hWrite, &m_vPoint);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vUnknown0c);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vUnknown18);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vAxis);
}


void AxisRotation::Load(HMESSAGEREAD hRead, DDWORD dwParam)
{
	g_pServerDE->ReadFromMessageVector(hRead, &m_vPoint);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vUnknown0c);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vUnknown18);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vAxis);
}
