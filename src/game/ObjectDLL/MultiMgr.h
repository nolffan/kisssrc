// MultiMgr.h -- the state of a multiplayer game. Not complete.
//
// object.lto 0x100fb910 to 0x100fc690. The names are ours.

#ifndef __MULTIMGR_H__
#define __MULTIMGR_H__

#include "ServerShell.h"

class CPlayerObj;

class MultiMgr
{
	public:

		void		SetLevel(int nLevel)	{m_nLevel = nLevel;}	// 0x100dd450
		void		SendPlayer(HCLIENT hClient, CPlayerObj *pPlayer);	// 0x100fbe20
		void		SendRemoved(HCLIENT hClient);			// 0x100fc210
		void		Update();								// 0x100fc520
		char*		GetNextLevel();							// 0x100fc640

		char*		GetLevel(GameInfo *pInfo)
		{
			if(m_nLevel >= pInfo->m_nLevels)
				return 0;
			return pInfo->m_Levels[m_nLevel];
		}

		bool		m_Unknown00;
		bool		m_Unknown01;
		bool		m_Unknown02;
		float		m_fUnknown04;
		DDWORD		m_Unknown08;
		DDWORD		m_Unknown0c;
		int			m_nLevel;			// +0x10: in GameInfo::m_Levels
};

extern MultiMgr	g_MultiMgr;				// 0x1016da78

#endif  // __MULTIMGR_H__
