// WeaponEffectParts.h -- the parts that the effects of the weapons use.

#ifndef __WEAPONEFFECTPARTS_H__
#define __WEAPONEFFECTPARTS_H__

#include "ClientGlobals.h"
#include "ClientObject.h"
#include "AimFrame.h"
#include "PolyStrip.h"
#include "StripSphere.h"
#include "Ribbon.h"
#include "DracoShot.h"
#include "ShotMgr.h"

#ifndef __FLAMECOLUMN_H__
#define __FLAMECOLUMN_H__

// The effect of a column of flames. The callers put the address 0x201a0fbc in ecx:
// thus the function is a member.
class FlameColumnCreator
{
	public:

		void			Add(DVector *pPos, DVector *pDir, char *pSprite, float fTime, float fScale);	// 0x200622e0
};

extern FlameColumnCreator	g_FlameColumns;		// 0x201a0fbc

#endif  // __FLAMECOLUMN_H__

#endif  // __WEAPONEFFECTPARTS_H__
