// MovingObject.cpp -- an object of the client that moves with the physics.
//
// cshell.dll 0x200d7030 to 0x200d7420. The names are ours.

#include <math.h>
#include "MovingObject.h"
#include "ClientShell.h"

#define TURN_LIMIT	0.001f

static MovingObject	*s_pMoving;			// 0x201d2784: the object of the movement now


static void OnMovingTouch(HOBJECT hMain, CollisionInfo *pInfo, float fForce)		// 0x200d7030
{
	if(s_pMoving)
		s_pMoving->OnTouch(pInfo, fForce);
}


MovingObject::MovingObject()
{
	MovingObject::Reset();
}


void MovingObject::Reset()
{
	m_fGravity = CLIENT_GRAVITY;
	m_bStopped = false;
	m_Unknown20 = false;
	m_fIdleTime = 0.0f;
	VEC_INIT(m_vTurnSpeed);
	VEC_INIT(m_vTurn);
	m_Unknown24 = 0.0f;
	m_Unknown2c = 0.0f;
}


MovingObject::~MovingObject()
{
}


void MovingObject::MoveTo(DVector *pPos, bool bTeleport)
{
	g_pClientShell->SetTouchFn(OnMovingTouch);
	SetMoving(this);
	g_pPhysicsLT->MoveObject(m_Object.m_hObject, pPos, bTeleport ? 1 : 0);
	SetMoving(0);
	g_pClientShell->SetTouchFn(0);
}


void MovingObject::Update(float fTime)
{
	if(m_bStopped == true)
		return;

	if(m_vTurnSpeed.x > TURN_LIMIT || m_vTurnSpeed.x < TURN_LIMIT ||
		m_vTurnSpeed.y > TURN_LIMIT || m_vTurnSpeed.y < TURN_LIMIT ||
		m_vTurnSpeed.z > TURN_LIMIT || m_vTurnSpeed.z < TURN_LIMIT)
	{
		DRotation rRot;
		float fPitch = m_vTurn.x = (m_vTurnSpeed.x - m_vTurn.x) * fTime + m_vTurn.x;
		float fYaw = m_vTurn.y = (m_vTurnSpeed.y - m_vTurn.y) * fTime + m_vTurn.y;
		float fRoll = m_vTurn.z = (m_vTurnSpeed.z - m_vTurn.z) * fTime + m_vTurn.z;
		g_pClientDE->SetupEuler(&rRot, fPitch, fYaw, fRoll);
		g_pClientDE->SetObjectRotation(m_Object.m_hObject, &rRot);
	}

	DVector vVel;
	g_pPhysicsLT->GetVelocity(m_Object.m_hObject, &vVel);
	if(g_pClientDE->GetObjectFlags(m_Object.m_hObject) & FLAG_GRAVITY)
		vVel.y += fTime * m_fGravity;
	g_pPhysicsLT->SetVelocity(m_Object.m_hObject, &vVel);

	DVector vMove = vVel * fTime;
	if(VEC_MAG(vMove) >= 0.01f)
	{
		m_fIdleTime = 0.0f;
	}
	else
	{
		// The movement is too small: collect more time.
		vMove = vVel * m_fIdleTime;
		if(VEC_MAG(vMove) < 0.01f)
		{
			m_fIdleTime += fTime;
			return;
		}
		m_fIdleTime = 0.0f;
	}

	DVector vOldPos, vNewPos, vPos;
	g_pClientDE->GetObjectPos(m_Object.m_hObject, &vOldPos);
	VEC_ADD(vNewPos, vOldPos, vMove);
	MoveTo(&vNewPos, false);

	g_pClientDE->GetObjectPos(m_Object.m_hObject, &vPos);
	DVector vDiff;
	VEC_SUB(vDiff, vOldPos, vPos);
	if(VEC_MAGSQR(vDiff) < 0.01f)
		g_pPhysicsLT->SetVelocity(m_Object.m_hObject, &g_vZero);
}


void MovingObject::SetMoving(MovingObject *pObject)
{
	s_pMoving = pObject;
}


void MovingObject::OnTouch(CollisionInfo *pInfo, float fForce)
{
	HOBJECT hWorld;
	g_pPhysicsLT->GetWorldObject(&hWorld);
	if(hWorld == pInfo->m_hObject)
	{
		// Nothing uses the velocity.
		DVector vVel;
		g_pPhysicsLT->GetVelocity(m_Object.m_hObject, &vVel);
	}
}
