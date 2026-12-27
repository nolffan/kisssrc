// AIGoal.h -- where a monster goes to, and the check that it moves. (The names are ours.)
//
// object.lto. The functions are inline. A copy of some of them is in the
// binary: 0x100043a0, 0x1006f550, 0x100720d0, 0x10072d60.

#ifndef __AIGOAL_H__
#define __AIGOAL_H__

#include <float.h>
#include <math.h>
#include "SafeRef.h"

// The names are in the debug text of the retail binary, except MOVEGOAL_ENEMY.
enum GoalType
{
	MOVEGOAL_NONE,
	MOVEGOAL_TEMP,			// a step to the side; the goal before it comes back
	MOVEGOAL_LINKSTART,			// the link to the next node volume
	MOVEGOAL_LINKEND,			// the other end of that link
	MOVEGOAL_ENEMY,
	MOVEGOAL_POS			// the position where the monster started
};

// The size is 0x4c.
class AIGoal
{
	public:

						AIGoal()		{Reset();}

		void			Clear()								// 0x100043a0
		{
			m_nType = MOVEGOAL_NONE;
			m_bSet = false;
			m_Object.Set((HOBJECT)0);
			m_fDist = 0.0f;
			m_fRadius = 64.0f;
			m_fTime = 0.0f;
			VEC_INIT(m_vDir);
			VEC_INIT(m_vPos);
		}

		// Retail does not copy the radius here.
		void			Reset()
		{
			Clear();
			m_nOldType = m_nType;
			m_bOldSet = m_bSet;
			m_OldObject.Set(m_Object);
			VEC_COPY(m_vOldPos, m_vPos);
		}

		__forceinline void			Push()
		{
			if(m_nType != MOVEGOAL_TEMP)
			{
				m_nOldType = m_nType;
				m_bOldSet = m_bSet;
				m_OldObject.Set(m_Object);
				m_fOldRadius = m_fRadius;
				VEC_COPY(m_vOldPos, m_vPos);
			}
		}

		// Removes the goal and the old goal, too.
		void			ClearAll()
		{
			Clear();
			m_nOldType = m_nType;
			m_bOldSet = m_bSet;
			m_OldObject = m_Object;
			VEC_COPY(m_vOldPos, m_vPos);
		}

		__forceinline void			CheckPos()
		{
			_isnan(m_vPos.x);
			_isnan(m_vPos.y);
			_isnan(m_vPos.z);
		}

		void			Pop()								// 0x100720d0
		{
			m_nType = m_nOldType;
			m_bSet = m_bOldSet;
			m_Object.Set(m_OldObject);
			VEC_COPY(m_vPos, m_vOldPos);
			m_fRadius = m_fOldRadius;
			CheckPos();
			if(m_Object)
				g_pServerDE->GetObjectPos(m_Object, &m_vPos);
			m_fTime = g_pServerDE->GetTime();
		}

		void			Set(int nType, DVector vPos, HOBJECT hObject, float fRadius)	// 0x10072d60
		{
			if(nType == MOVEGOAL_NONE)
				return;

			Push();
			Clear();
			m_nType = nType;
			m_Object.Set(hObject);
			m_fRadius = fRadius;
			VEC_COPY(m_vPos, vPos);
			m_bSet = true;
			m_fTime = g_pServerDE->GetTime();
			CheckPos();
		}

		DVector			GetPos()		{return m_vPos;}
		DVector			GetDir()		{return m_vDir;}
		float			GetDist()		{return m_fDist;}
		float			GetRadius()		{return m_fRadius;}
		float			GetAge(float fTime)	{return fTime - m_fTime;}

		void			Update()
		{
			if(m_Object)
				g_pServerDE->GetObjectPos(m_Object, &m_vPos);
		}

		// The direction and the distance to the goal, without the height.
		void			UpdateDir(DVector &vPos)
		{
			m_vDir.x = m_vPos.x - vPos.x;
			m_vDir.y = 0.0f;
			m_vDir.z = m_vPos.z - vPos.z;
			m_vDir.y = 0.0f;
			m_fDist = VEC_MAG(m_vDir);
			float fScale = 1.0f / m_fDist;
			VEC_MULSCALAR(m_vDir, m_vDir, fScale);
			_isnan(m_vDir.x);
			_isnan(m_vDir.y);
			_isnan(m_vDir.z);
		}

		// The same. Retail always expands it in the functions of the movement.
		__forceinline void			UpdateDirInline(DVector &vPos)
		{
			m_vDir.x = m_vPos.x - vPos.x;
			m_vDir.y = 0.0f;
			m_vDir.z = m_vPos.z - vPos.z;
			m_vDir.y = 0.0f;
			m_fDist = VEC_MAG(m_vDir);
			float fScale = 1.0f / m_fDist;
			VEC_MULSCALAR(m_vDir, m_vDir, fScale);
			_isnan(m_vDir.x);
			_isnan(m_vDir.y);
			_isnan(m_vDir.z);
		}

		int				m_nType;			// +0x00
		bool			m_bSet;				// +0x04
		SafeRef			m_Object;			// +0x08
		DVector			m_vPos;				// +0x0c
		DVector			m_vDir;				// +0x18
		float			m_fDist;			// +0x24
		float			m_fRadius;			// +0x28
		float			m_fTime;			// +0x2c

		int				m_nOldType;			// +0x30
		bool			m_bOldSet;			// +0x34
		SafeRef			m_OldObject;		// +0x38
		DVector			m_vOldPos;			// +0x3c
		float			m_fOldRadius;		// +0x48
};


// Finds if the monster is stuck: it does not move 120 units or turn 90
// degrees in one second. The size is 0x3c.
class AIStuck
{
	public:

						AIStuck()
		{
			m_fTime = 0.0f;
			m_fDist = 0.0f;
			m_fMinDist = 120.0f;
			m_fMaxTime = 1.0f;
			m_bStuck = false;
			m_fMinCos = (float)cos(MATH_HALFPI);
		}

		void			Reset(DVector *pPos, DVector *pForward, float fTime)		// 0x1006f550
		{
			VEC_COPY(m_vPos, *pPos);
			VEC_COPY(m_vForward, *pForward);
			m_fTime = fTime;
			m_bStuck = false;
		}

		void			Update(DVector *pPos, DVector *pForward, float fTime)
		{
			if(m_vVel.x == 0.0f && m_vVel.z == 0.0f)
			{
				Reset(pPos, pForward, fTime);
				return;
			}

			DVector vDiff;
			VEC_SUB(vDiff, m_vPos, *pPos);
			m_fDist = VEC_MAG(vDiff);
			if(m_fDist >= m_fMinDist)
				Reset(pPos, pForward, fTime);
			else if(VEC_DOT(m_vForward, *pForward) < m_fMinCos)
				Reset(pPos, pForward, fTime);

			if(fTime - m_fTime > m_fMaxTime && m_fDist < m_fMinDist)
				m_bStuck = true;
		}

		// Gives a velocity to the monster.
		void			SetVel(HOBJECT hObject, DVector *pVel)
		{
			VEC_COPY(m_vVel, *pVel);
			g_pServerDE->SetVelocity(hObject, pVel);
		}

		void			SetVelReset(HOBJECT hObject, DVector *pVel, DVector *pPos, DVector *pForward, float fTime)
		{
			SetVel(hObject, pVel);
			Reset(pPos, pForward, fTime);
		}

		// Stops the monster, but not its fall.
		void			Stop(HOBJECT hObject, DVector *pVel, DVector *pPos, DVector *pForward, float fTime)
		{
			pVel->x = 0.0f;
			pVel->z = 0.0f;
			SetVel(hObject, pVel);
			Reset(pPos, pForward, fTime);
		}

		void			Save(HMESSAGEWRITE hWrite);		// in BaseAI.cpp
		void			Load(HMESSAGEREAD hRead);

		DVector			m_vPos;				// +0x00
		DVector			m_vForward;			// +0x0c
		float			m_fMinCos;			// +0x18
		float			m_fMaxTime;			// +0x1c
		float			m_fTime;			// +0x20
		float			m_fDist;			// +0x24
		float			m_fMinDist;			// +0x28
		bool			m_bStuck;			// +0x2c
		DVector			m_vVel;				// +0x30: the velocity that the monster gets
};

#endif  // __AIGOAL_H__
