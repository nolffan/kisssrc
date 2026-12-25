// BallBuster.h -- CBallBuster. Not complete.
//
// object.lto 0x10067b10 to 0x1006b350. The names of the members are ours.

#ifndef __BALLBUSTER_H__
#define __BALLBUSTER_H__

#include "BaseMonster.h"
#include "WeaponAttack.h"

class CBallBuster : public CBaseMonster
{
	public:

		DECLARE_GAMECLASS(CBallBuster)

		// Gives the shot that goes back. False: the monster does not turn the shot back.
		bool			ReflectShot(AimFrame *pAim);			// 0x1006ac30
};

#endif  // __BALLBUSTER_H__
