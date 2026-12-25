// PlayerStart.h -- a place where a player can start.
//
// object.lto 0x100f72f0 to 0x100f7840.

#ifndef __PLAYERSTART_H__
#define __PLAYERSTART_H__

#include "BaseClass.h"

#define MAX_STARTS		32
#define STARTNAME_LEN	0x7f

// The size is 0x1e4.
class PlayerStart : public CBaseClass
{
	public:

						PlayerStart();								// 0x100f7590
		virtual			~PlayerStart();								// 0x100f7600

		DECLARE_GAMECLASS(PlayerStart)								// 0x100f7510

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);	// 0x100f7620
		virtual void	InitialUpdate(int nType);					// 0x100f7810

		void		Init();											// 0x100f7820
		char*		GetName()		{return m_Name;}

		static DDWORD	s_nCount;		// 0x10168764

		char		m_Name[STARTNAME_LEN];				// +0x54
		char		m_TriggerTarget[STARTNAME_LEN];		// +0xd3
		char		m_TriggerMessage[STARTNAME_LEN];	// +0x152
		long		m_nGameType;			// +0x1d4
		DVector		m_vAngles;				// +0x1d8
};

inline PlayerStart*	GetPlayerStart(HOBJECT hObject)		{return PlayerStart::FromHandle(hObject);}

#endif  // __PLAYERSTART_H__
