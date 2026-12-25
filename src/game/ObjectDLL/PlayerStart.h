// PlayerStart.h -- a place where a player can start. Not complete.
//
// object.lto 0x100f72f0 to 0x100f7a00.

#ifndef __PLAYERSTART_H__
#define __PLAYERSTART_H__

#include "BaseClass.h"

#define MAX_STARTS	32

class PlayerStart : public CBaseClass
{
	public:

		DECLARE_GAMECLASS(PlayerStart)		// 0x100f7510

		char*		GetName()		{return m_Name;}

		char		m_Name[0x180];			// +0x54
		int			m_nGameType;			// +0x1d4
		DVector		m_vAngles;				// +0x1d8
};

inline PlayerStart*	GetPlayerStart(HOBJECT hObject)		{return PlayerStart::FromHandle(hObject);}

#endif  // __PLAYERSTART_H__
