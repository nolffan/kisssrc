// MultiMgr.h -- the state of a multiplayer game.
//
// object.lto 0x100fbdf0 to 0x100fc690. The names are ours.

#ifndef __MULTIMGR_H__
#define __MULTIMGR_H__

#include "ServerShell.h"

class CPlayerObj;

#define MAX_TEAMS	8

class MultiMgr
{
	public:

					MultiMgr();
		void		SetLevel(int nLevel);	// 0x100dd450
		void		SendPlayer(HCLIENT hClient, CPlayerObj *pPlayer);	// 0x100fbe20
		void		SendUpdateToAll(CPlayerObj *pPlayer);	// 0x100fbfc0
		void		SendUpdate(HCLIENT hClient, CPlayerObj *pPlayer);	// 0x100fc030
		void		SendCharacter(HCLIENT hClient, CPlayerObj *pPlayer);	// 0x100fc1a0
		void		SendRemoved(HCLIENT hClient);			// 0x100fc210
		void		SendFrag(HCLIENT hClient, DBYTE nPoints);	// 0x100fc270
		int			GetConquerPoints(CPlayerObj *pKiller, CPlayerObj *pVictim);	// 0x100fc2e0
		int			GetPoints(CPlayerObj *pKiller, CPlayerObj *pVictim, bool *pHighest, bool *pLowest);	// 0x100fc380
		void		CheckScore(CPlayerObj *pPlayer);		// 0x100fc430
		void		CheckTeams();							// 0x100fc470
		void		Update();								// 0x100fc520
		char*		GetNextLevel();							// 0x100fc640

		char*		GetLevel(GameInfo *pInfo)
		{
			if(m_nLevel >= pInfo->m_nLevels)
				return 0;
			return pInfo->m_Levels[m_nLevel];
		}

		bool		m_bLimit;			// +0x00: a player or a team has the frag limit
		bool		m_bLimitShown;
		bool		m_bTimeShown;
		float		m_fStartTime;
		HOBJECT		m_hWinner;			// +0x08
		int			m_nWinnerTeam;		// +0x0c
		int			m_nLevel;			// +0x10: in GameInfo::m_Levels
};

extern MultiMgr	g_MultiMgr;				// 0x1016da78

#endif  // __MULTIMGR_H__
