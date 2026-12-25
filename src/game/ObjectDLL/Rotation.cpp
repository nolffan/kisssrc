// Rotation.cpp -- a rotation, with the functions of the engine as members.
//
// object.lto 0x10053760 to 0x10053a80. The names are ours.

#include <math.h>
#include "Rotation.h"

extern ServerDE	*g_pServerDE;


Rotation::Rotation(DVector *pAxis, float fAngle)
{
	m_Vec.x = 0.0f;
	m_Vec.y = 0.0f;
	m_Vec.z = 0.0f;
	m_Spin = 1.0f;
	g_pServerDE->RotateAroundAxis(this, pAxis, fAngle);
}


void Rotation::SetAxis(DVector *pAxis, float fAngle)
{
	m_Vec.x = 0.0f;
	m_Vec.y = 0.0f;
	m_Vec.z = 0.0f;
	m_Spin = 1.0f;
	g_pServerDE->RotateAroundAxis(this, pAxis, fAngle);
}


void Rotation::SetEuler(float fYaw, float fPitch, float fRoll)
{
	g_pServerDE->SetupEuler(this, fPitch, fYaw, fRoll);
}


void Rotation::Align(DVector *pForward, DVector *pUp)
{
	g_pServerDE->AlignRotation(this, pForward, pUp);
}


void Rotation::GetVectors(DVector *pForward, DVector *pUp, DVector *pRight)
{
	g_pServerDE->GetRotationVectors(this, pUp, pRight, pForward);
}


void Rotation::GetForward(DVector *pForward)
{
	static DVector vUp;
	static DVector vRight;

	g_pServerDE->GetRotationVectors(this, &vUp, &vRight, pForward);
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
	g_pServerDE->RotateAroundAxis(this, pAxis, fAngle);
}


bool ObjectFinder::Find(char *pName)
{
	m_hObject = DNULL;

	ObjectList *pList = g_pServerDE->FindNamedObjects(pName);
	if(!pList)
	{
		g_pServerDE->RelinquishList(pList);
		return false;
	}

	if(!pList->m_pFirstLink)
		return false;

	m_hObject = pList->m_pFirstLink->m_hObject;
	g_pServerDE->RelinquishList(pList);
	return true;
}
