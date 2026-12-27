// WheelTracker.cpp -- how far an object rolls.
//
// cshell.dll 0x200e2650 to 0x200e2720. The names are ours.

#include "WheelTracker.h"


WheelTracker::WheelTracker()
{
	VEC_INIT(m_vPos);
	VEC_SET(m_vForward, 0.0f, 0.0f, 1.0f);
}


float WheelTracker::Update(DVector *pPos, Rotation *pRot)
{
	DVector vMove;
	VEC_SUB(vMove, *pPos, m_vPos);
	DVector *pForward = &m_vForward;
	float fDist = VEC_DOT(vMove, *pForward);

	pRot->GetForward(pForward);
	m_vPos = *pPos;
	return fDist;
}


float WheelTracker::Update(DVector *pPos, DVector *pForward)
{
	DVector vMove;
	VEC_SUB(vMove, *pPos, m_vPos);
	float fDist = VEC_DOT(vMove, m_vForward);

	m_vForward = *pForward;
	m_vPos = *pPos;
	return fDist;
}
