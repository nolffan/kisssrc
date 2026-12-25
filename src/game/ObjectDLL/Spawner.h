// Spawner.h -- CSpawner. Not complete: only what the other files use.
//
// The names of the members are ours.

#ifndef __SPAWNER_H__
#define __SPAWNER_H__

#include "BaseClass.h"

class CSpawner : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(CSpawner)			// 0x1009a770

		DBYTE		m_Unknown054[0x264];
		int			m_Unknown2b8;			// +0x2b8: 1 or 2 starts a jackInTheBox_t
};

#endif  // __SPAWNER_H__
