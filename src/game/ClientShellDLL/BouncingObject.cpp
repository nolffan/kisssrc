// BouncingObject.cpp -- an object of the client that turns back from a surface.
//
// cshell.dll 0x200b7ec0 to 0x200b8150. The names are ours.

#include <math.h>
#include "MovingObject.h"


BouncingObject::BouncingObject()
{
	BouncingObject::Reset();
}


BouncingObject::~BouncingObject()
{
}


void BouncingObject::Update(float fTime)
{
	MovingObject::Update(fTime);
}


void BouncingObject::OnTouch(CollisionInfo *pInfo, float fForce)
{
	DVector vVel;
	g_pPhysicsLT->GetVelocity(m_Object.m_hObject, &vVel);
	float fSpeed = VEC_MAG(vVel);

	// A slow object stops on the floor.
	if(fSpeed < 125.0f && pInfo->m_Plane.m_Normal.y > 0.5f && vVel.y < 0.0f)
	{
		m_bStopped = true;
		g_pClientDE->SetObjectFlags(m_Object.m_hObject,
			g_pClientDE->GetObjectFlags(m_Object.m_hObject) & ~(FLAG_GRAVITY | FLAG_TOUCH_NOTIFY));
		return;
	}

	m_bTouched = true;
	DVector vDir = vVel * (1.0f / fSpeed);
	float fDot = VEC_DOT(vDir, pInfo->m_Plane.m_Normal);
	DVector vNormal = pInfo->m_Plane.m_Normal * fDot;
	vDir = vDir - vNormal * 2.0f;
	vDir *= 1.0f / VEC_MAG(vDir);

	g_pPhysicsLT->SetStoppingVelocity(&g_vZero);
	float fNewSpeed = fSpeed * m_fBounce;
	vDir *= fNewSpeed;
	g_pPhysicsLT->SetVelocity(m_Object.m_hObject, &vDir);
}
