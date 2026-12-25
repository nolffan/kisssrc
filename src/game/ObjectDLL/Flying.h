// Flying.h -- the movement that the monsters in the air have (CMeanieBeanie,
// CGasbag and CTickler).
//
// object.lto. Each of these classes has a copy of these functions. The names
// are ours.

#ifndef __FLYING_H__
#define __FLYING_H__

#include "BaseMonster.h"
#include "Random.h"
#include "Trace.h"

#define FLY_SPEED			100.0f		// up and down

// The friction stops the monster. It continues to fall. (UpdateMovement_Dead, 0x10092000)
#define FLY_STOP(pInterface, fFriction) \
	{ \
		if(m_dwFlags & AIF_ACCELERATE) \
		{ \
			DVector vOld, vVel; \
			pInterface->GetVelocity(m_hObject, &vOld); \
			vVel = vOld; \
			ApplyFriction(&vVel, fFriction, m_fMoveInterval); \
			vVel.y = vOld.y; \
			m_Stuck.SetVelReset(m_hObject, &vVel, &m_vPos, &m_vForward, m_fTime); \
		} \
		else \
		{ \
			DVector vVel; \
			pInterface->GetVelocity(m_hObject, &vVel); \
			m_Stuck.Stop(m_hObject, &vVel, &m_vPos, &m_vForward, m_fTime); \
		} \
	}

// Selects a random height between the floor and the ceiling, not far from the
// height of the enemy. (0x10092390)
#define FLY_SELECT_HEIGHT() \
	{ \
		if(m_fTime < m_fNextHeight) \
			return; \
		if(m_Goal.m_nType != MOVEGOAL_LINKSTART && m_Goal.m_nType != MOVEGOAL_LINKEND) \
		{ \
			DVector vDown, vUp; \
			VEC_SET(vDown, m_vPos.x, m_vPos.y - 1024.0f, m_vPos.z); \
			TraceInfo down; \
			VEC_SET(vUp, m_vPos.x, m_vPos.y + 1024.0f, m_vPos.z); \
			down.Trace(m_vPos, vDown, IGNORE_NONSOLID | INTERSECT_HPOLY, 0, 0, 0x6003); \
			TraceInfo up; \
			up.Trace(m_vPos, vUp, IGNORE_NONSOLID | INTERSECT_HPOLY, 0, 0, 0x6003); \
			float fDown = down.m_fFraction * 1024.0f - m_vMax.y; \
			float fUp = up.m_fFraction * 1024.0f + m_vMin.y; \
			float fRange = fUp + fDown; \
			m_fHeight = m_vPos.y - fDown + Random(0.0f, fRange); \
			if(m_hEnemy) \
			{ \
				DVector vEnemy; \
				g_pServerDE->GetObjectPos(m_hEnemy, &vEnemy); \
				float fDiff = m_fHeight - vEnemy.y; \
				if(fDiff < -512.0f) \
					m_fHeight = Random(vEnemy.y, vEnemy.y - 512.0f); \
				else if(fDiff > 512.0f) \
					m_fHeight = Random(vEnemy.y, vEnemy.y + 512.0f); \
				if(m_fHeight > fUp + m_vPos.y) \
					m_fHeight = fUp + m_vPos.y; \
				else if(m_fHeight < m_vPos.y - fDown) \
					m_fHeight = m_vPos.y - fDown; \
			} \
		} \
		m_fNextHeight = Random(1.5f, 3.0f) + m_fTime; \
	}

// Goes to the selected height. (0x100927e0)
#define FLY_TO_HEIGHT(pVel) \
	{ \
		if(m_Goal.m_nType != MOVEGOAL_LINKSTART && m_Goal.m_nType != MOVEGOAL_LINKEND) \
		{ \
			if(m_fHeight - 16.0f > m_vPos.y) \
				(pVel)->y = FLY_SPEED; \
			else if(m_fHeight + 16.0f < m_vPos.y) \
				(pVel)->y = -FLY_SPEED; \
		} \
	}

#endif  // __FLYING_H__
