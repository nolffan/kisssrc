// Stargrave.h -- CStargrave, the boss Stargrave.
//
// object.lto 0x10002120 to 0x10005fd0. The names are ours, but for the names of the properties.

#ifndef __STARGRAVE_H__
#define __STARGRAVE_H__

#include "BaseClass.h"
#include "SafeRef.h"

// Not complete.
class CStargrave : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(CStargrave)			// 0x10002340

		void			AddStation(HOBJECT hObject);	// 0x100043f0

		DBYTE			m_Unknown054[0x114];
		int				m_nStage;				// +0x168
		DBYTE			m_Unknown16c[0x18];
		float			m_Unknown184;			// +0x184
		DBYTE			m_Unknown188[0x14];
		int				m_nMines;				// +0x19c
};

#endif  // __STARGRAVE_H__
