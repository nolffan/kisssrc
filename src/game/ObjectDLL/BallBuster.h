// BallBuster.h -- the monster that turns shots back. A partial declaration.
//
// object.lto 0x10067d90 and 0x1006ac30. The names of the functions are ours.

#ifndef __BALLBUSTER_H__
#define __BALLBUSTER_H__

#include "BaseMonster.h"
#include "WeaponAttack.h"

class CBallBuster : public CBaseMonster
{
	public:

		static CBallBuster*	FromObject(CBaseClass *pObject);	// 0x10067d90

		// Gives the shot that goes back. False: the monster does not turn the shot back.
		bool			ReflectShot(AimFrame *pAim);			// 0x1006ac30
};

#endif  // __BALLBUSTER_H__
