// PlayerObj.h -- CPlayerObj, the player. Not complete.
//
// object.lto 0x100ee700 to 0x100f6000.

#ifndef __PLAYEROBJ_H__
#define __PLAYEROBJ_H__

#include "BaseClass.h"

// The size is 0x2b8.
class CPlayerObj : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(CPlayerObj)		// 0x100ee7d0

		void		AddVelocity(DVector *pVel);// 0x100eef50

		DBYTE		m_Unknown054[0xcc];
		HCLIENT		m_hClient;				// +0x120
		DBYTE		m_Unknown124[0x194];
};

// The player of a client, or NULL.
CPlayerObj*	FindPlayer(HCLIENT hClient);	// 0x100f4370

#endif  // __PLAYEROBJ_H__
