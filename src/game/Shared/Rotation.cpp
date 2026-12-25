// Rotation.cpp -- a rotation, with the functions of the engine as members.
//
// object.lto 0x10053760 to 0x10053a80. The names are ours.

#include <math.h>
#include "Rotation.h"


Rotation::Rotation(DVector *pAxis, float fAngle)
{
	m_Vec.x = 0.0f;
	m_Vec.y = 0.0f;
	m_Vec.z = 0.0f;
	m_Spin = 1.0f;
	g_pGameDE->RotateAroundAxis(this, pAxis, fAngle);
}


void Rotation::SetAxis(DVector *pAxis, float fAngle)
{
	m_Vec.x = 0.0f;
	m_Vec.y = 0.0f;
	m_Vec.z = 0.0f;
	m_Spin = 1.0f;
	g_pGameDE->RotateAroundAxis(this, pAxis, fAngle);
}


void Rotation::SetEuler(float fYaw, float fPitch, float fRoll)
{
	g_pGameDE->SetupEuler(this, fPitch, fYaw, fRoll);
}


void Rotation::Align(DVector *pForward, DVector *pUp)
{
	g_pGameDE->AlignRotation(this, pForward, pUp);
}


void Rotation::GetVectors(DVector *pForward, DVector *pUp, DVector *pRight)
{
	g_pGameDE->GetRotationVectors(this, pUp, pRight, pForward);
}


void Rotation::GetForward(DVector *pForward)
{
	static DVector vUp;
	static DVector vRight;

	g_pGameDE->GetRotationVectors(this, &vUp, &vRight, pForward);
}


float Rotation::GetYaw()
{
	static DVector vForward;

	GetForward(&vForward);
	if(vForward.y > 0.9999f)
		return 0.0f;
	if(vForward.y < -0.9999f)
		return 0.0f;

	return -(float)atan2(-vForward.x, vForward.z);
}


void Rotation::GetYawPitch(float *pYaw, float *pPitch)
{
	DVector vForward;

	GetForward(&vForward);
	if(vForward.y > 0.9999f)
	{
		*pYaw = 0.0f;
		*pPitch = -(MATH_PI/2);
	}
	else if(vForward.y < -0.9999f)
	{
		*pYaw = 0.0f;
		*pPitch = (MATH_PI/2);
	}
	else
	{
		*pPitch = -(float)asin(vForward.y);
		*pYaw = -(float)atan2(-vForward.x, vForward.z);
	}
}


void Rotation::RotateAroundAxis(DVector *pAxis, float fAngle)
{
	g_pGameDE->RotateAroundAxis(this, pAxis, fAngle);
}


#ifdef CLIENTSHELL
void Rotation::Interpolate(DRotation *pRot1, DRotation *pRot2, float fFraction)
{
	g_pClientDE->InterpolateRotation(this, pRot1, pRot2, fFraction);
}
#endif


#ifndef CLIENTSHELL
bool ObjectFinder::Find(char *pName)
{
	m_hObject = DNULL;

	ObjectList *pList = g_pGameDE->FindNamedObjects(pName);
	if(!pList)
	{
		g_pGameDE->RelinquishList(pList);
		return false;
	}

	if(!pList->m_pFirstLink)
		return false;

	m_hObject = pList->m_pFirstLink->m_hObject;
	g_pGameDE->RelinquishList(pList);
	return true;
}
#endif  // CLIENTSHELL
