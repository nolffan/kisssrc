// MouseCamera.cpp -- a camera that the player turns with the mouse.
//
// cshell.dll 0x20023930 to 0x20023df0. The names are ours.

#include <math.h>
#include "MouseCamera.h"
#include "ClientUtil.h"

#define MIN_DISTANCE	32.0f
#define MAX_DISTANCE	512.0f

// The codes of the mouse buttons, when the player releases them.
#define KEY_LEFT_UP		0xb3
#define KEY_RIGHT_UP	0xb4
#define KEY_MIDDLE_UP	0xb5


MouseCamera::MouseCamera()
{
	m_fUsedTime = 0.0f;
	m_bRotate = false;
	m_bZoom = false;
	m_bPan = false;
	m_bUsed = false;
}


MouseCamera::~MouseCamera()
{
}


void MouseCamera::Update()
{
	float fOffsets[6];
	DVector vTarget, vPos, vDir, vNew;

	g_pClientDE->GetAxisOffsets(fOffsets);

	if(m_hTarget)
		g_pClientDE->GetObjectPos(m_hTarget, &vTarget);
	else
		VEC_COPY(vTarget, m_vTarget);
	VEC_ADD(vTarget, vTarget, m_vOffset);

	g_pClientDE->GetObjectPos(m_hCamera, &vPos);
	VEC_SUB(vDir, vPos, vTarget);
	VEC_NORM(vDir);

	if(m_bZoom == true)
	{
		float fMove = fOffsets[1] * -32.0f;
		vNew.x = vDir.x * fMove + vPos.x;
		vNew.y = vDir.y * fMove + vPos.y;
		vNew.z = vDir.z * fMove + vPos.z;

		DVector vDist;
		VEC_SUB(vDist, vNew, vTarget);
		float fDist = VEC_MAG(vDist);
		if(fDist < MIN_DISTANCE)
		{
			vNew.x = vDir.x * MIN_DISTANCE + vTarget.x;
			vNew.y = vDir.y * MIN_DISTANCE + vTarget.y;
			vNew.z = vDir.z * MIN_DISTANCE + vTarget.z;
		}
		else if(fDist > MAX_DISTANCE)
		{
			vNew.x = vDir.x * MAX_DISTANCE + vTarget.x;
			vNew.y = vDir.y * MAX_DISTANCE + vTarget.y;
			vNew.z = vDir.z * MAX_DISTANCE + vTarget.z;
		}
		g_pClientDE->SetObjectPos(m_hCamera, &vNew);
	}
	else if(m_bRotate == true && m_bPan != true && !(GetKeyState(VK_CAPITAL) & 1))
	{
		if(!m_bPan)
			OrbitObject(m_hCamera, vTarget, &m_fPitch, fOffsets[1] * (MATH_PI/8.0f), &m_fYaw, fOffsets[0] * (MATH_PI/4.0f), true);
	}
	else
	{
		if(m_bRotate == true || m_bPan == true)
		{
			DVector vRight, vMove, vUp;

			VEC_SUB(vDir, vTarget, vPos);
			VEC_NORM(vDir);
			VEC_SET(vRight, vDir.z, 0.0f, -vDir.x);
			VEC_MULSCALAR(vMove, vRight, fOffsets[0] * -4.0f);
			VEC_SET(vUp, 0.0f, fOffsets[1] * 4.0f, 0.0f);

			m_vOffset.x += vUp.x + vMove.x;
			m_vOffset.y += vUp.y + vMove.y;
			m_vOffset.z += vUp.z + vMove.z;

			if(m_hTarget)
				g_pClientDE->GetObjectPos(m_hTarget, &vTarget);
			else
				VEC_COPY(vTarget, m_vTarget);
			VEC_ADD(vTarget, vTarget, m_vOffset);
		}
		OrbitObject(m_hCamera, vTarget, &m_fPitch, 0.0f, &m_fYaw, 0.0f, true);
	}
}


bool MouseCamera::OnKey(int nKey, MenuCursor *pCursor)
{
	if(nKey == KEY_LEFT_UP && m_bRotate == true)
		return true;
	m_bRotate = false;

	if(nKey == KEY_RIGHT_UP && m_bZoom == true)
		return true;
	m_bZoom = false;

	if(nKey == KEY_MIDDLE_UP && m_bPan == true)
		return true;
	m_bPan = false;

	if(IsMouseOver(pCursor) == true)
	{
		if(nKey == VK_LBUTTON)
		{
			m_bRotate = true;
			m_bUsed = true;
		}
		else
			m_bRotate = false;

		if(nKey == VK_RBUTTON)
		{
			m_bZoom = true;
			m_bUsed = true;
		}
		else
			m_bZoom = false;

		if(nKey == VK_MBUTTON)
		{
			m_bPan = true;
			m_bUsed = true;
		}
		else
			m_bPan = false;
	}

	return m_bRotate || m_bZoom || m_bPan;
}
