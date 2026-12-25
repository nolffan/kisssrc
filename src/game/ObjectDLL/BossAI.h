// BossAI.h -- the functions that CStargrave, CNightmareFetus and CNightmareSpider have in common.
//
// object.lto. The names are ours. In retail this can be a copy in each class:
// the linker folds identical functions.

#ifndef __BOSSAI_H__
#define __BOSSAI_H__

#include "BaseAI.h"
#include "BaseMonster.h"
#include "CharMgr.h"

class BossAI : public CBaseAI
{
	public:

						BossAI(DBYTE nType) : CBaseAI(nType)	{}

		HOBJECT			FindTarget();								// 0x100047a0: in Stargrave.cpp
		void			CheckStuck();								// 0x10010e50: in NightmareSpider.cpp
		void			ResetStuck()		{m_Stuck.Reset(&m_vPos, &m_vForward, m_fTime);}

		// These two functions of CBaseMonster use only the data of CBaseAI.
		void			ApplyFriction(DVector *pVel, float fFriction, float fTime)
						{((CBaseMonster*)(CBaseAI*)this)->ApplyFriction(pVel, fFriction, fTime);}
		void			AccelerateLimited(DVector vDir, float fMax, DVector *pVel, float fAccel, float fTime)
						{((CBaseMonster*)(CBaseAI*)this)->AccelerateLimited(vDir, fMax, pVel, fAccel, fTime);}
};

#endif  // __BOSSAI_H__
