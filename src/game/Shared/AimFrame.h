// AimFrame.h -- a position with a direction, for a weapon that a player aims.
//
// object.lto 0x10059df0 and 0x10059e10. The names are ours.

#ifndef __AIMFRAME_H__
#define __AIMFRAME_H__

#include "GameEngine.h"
#include "Rotation.h"
#ifdef CLIENTSHELL
#include "Random.h"
#endif

// A position with a direction. The size is 0x40.
struct AimFrame
{
				AimFrame()			{}						// 0x10059df0
				AimFrame(DVector *pPos, DRotation *pRot)
	{
		g_pGameDE->GetRotationVectors(pRot, &m_vUp, &m_vRight, &m_vForward);
		m_vPos = *pPos;
		m_rRot = *(Rotation*)pRot;
	}
	__forceinline void	Set(DVector *pPos, DRotation *pRot)
	{
		g_pGameDE->GetRotationVectors(pRot, &m_vUp, &m_vRight, &m_vForward);
		m_vPos = *pPos;
		m_rRot = *(Rotation*)pRot;
	}
#ifdef CLIENTSHELL
	// Random turns and a random move, as MagmaCannonWeapon::Attack of the server makes them.
	void		Spread(DVector vSpread, float fAngle, DVector vOffset)		// 0x2008a4e0
	{
		DVector vForward = m_vForward;
		DVector vRight = m_vRight;
		DVector vUp = m_vUp;

		float fRight = Random(0.0f, vSpread.x) - vSpread.x * 0.5f;
		float fUp = Random(0.0f, vSpread.y) - vSpread.y * 0.5f;
		g_pGameDE->EulerRotateX(&m_rRot, DEG_TO_RAD(-(fUp * fAngle)));
		g_pGameDE->EulerRotateY(&m_rRot, DEG_TO_RAD(fRight * fAngle));
		g_pGameDE->GetRotationVectors(&m_rRot, &m_vUp, &m_vRight, &m_vForward);

		m_vPos += vRight * (vOffset.x + fRight);
		m_vPos += vUp * (vOffset.y + fUp);
		m_vPos += vForward * vOffset.z;
	}
#endif
	void		Save(HMESSAGEWRITE hWrite)
	{
		g_pGameDE->WriteToMessageVector(hWrite, &m_vPos);
		g_pGameDE->WriteToMessageRotation(hWrite, &m_rRot);
	}
	void		Load(HMESSAGEREAD hRead)
	{
		g_pGameDE->ReadFromMessageVector(hRead, &m_vPos);
		g_pGameDE->ReadFromMessageRotation(hRead, &m_rRot);
		g_pGameDE->GetRotationVectors(&m_rRot, &m_vUp, &m_vRight, &m_vForward);
	}
	void		Move(DVector vMove)	{m_vPos += vMove;}		// 0x10059e10

	DVector		m_vPos;				// +0x00
	Rotation	m_rRot;				// +0x0c
	DVector		m_vForward;			// +0x1c
	DVector		m_vRight;			// +0x28
	DVector		m_vUp;				// +0x34
};

#endif  // __AIMFRAME_H__
