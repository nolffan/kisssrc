// BossAI.h -- the functions that CStargrave, CNightmareFetus and CNightmareSpider have in common.
//
// object.lto. The names are ours. In retail this can be a copy in each class:
// the linker folds identical functions.

#ifndef __BOSSAI_H__
#define __BOSSAI_H__

#include "BaseAI.h"
#include "BaseMonster.h"
#include "CharMgr.h"

// ApplyFriction and AccelerateLimited of CBaseMonster use only the data of
// CBaseAI. Retail calls them for a boss that is not a CBaseMonster.
#define THIS_MONSTER	((CBaseMonster*)(CBaseAI*)this)

// The m_nStrafe of the fetus and of the spider.
enum StrafeDir
{
	STRAFE_NONE,
	STRAFE_LEFT,
	STRAFE_RIGHT
};

class BossAI : public CBaseAI
{
	public:

						BossAI(DBYTE nType) : CBaseAI(nType)	{}

		HOBJECT			FindTarget();								// 0x100047a0: in Stargrave.cpp
		void			CheckStuck();								// 0x10010e50: in NightmareSpider.cpp
		void			ResetStuck()		{m_Stuck.Reset(&m_vPos, &m_vForward, m_fTime);}
};

#endif  // __BOSSAI_H__
