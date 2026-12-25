// VelocityTracker.cpp -- the velocity of an object, from its positions.
//
// cshell.dll 0x200802b0 to 0x200803d0. The names are ours.

#include "EmitTracker.h"


VelocityTracker::VelocityTracker()
{
}


void VelocityTracker::Init(DVector *pPos)
{
	m_vVel.x = m_vVel.y = m_vVel.z = 0.0f;
	m_vPos = *pPos;
}


// The velocity goes to the new value in a half of a second.
void VelocityTracker::Update(DVector *pPos, float fTime)
{
	if(fTime < 0.001f)
		fTime = 0.001f;

	DVector vVel;
	VEC_SUB(vVel, *pPos, m_vPos);
	float fScale = 1.0f / fTime;
	VEC_MULSCALAR(vVel, vVel, fScale);

	fTime = fTime + fTime;
	m_vVel.x += (vVel.x - m_vVel.x) * fTime;
	m_vVel.y += (vVel.y - m_vVel.y) * fTime;
	m_vVel.z += (vVel.z - m_vVel.z) * fTime;
	m_vPos = *pPos;
}


void VelocityTracker::GetVelocity(DVector *pVel)
{
	*pVel = m_vVel;
}
