//------------------------------------------------------------------
//
//	FILE	  : netgame.h
//
//	PURPOSE	  : NetGame, the game settings that the server gives to
//              object.lto (StartGameRequest::m_pGameInfo). The names are
//              ours: retail has no symbols.
//
//------------------------------------------------------------------

#ifndef __NETGAME_H__
#define __NETGAME_H__

#define MAX_GAME_LEVELS		50
#define NML_LEVEL			127
#define MAX_PLAYERS			16

// NetGame::m_dwStartItems
#define NGI_GAUNTLETS		0x0001
#define NGI_BELT			0x0002
#define NGI_BOOTS			0x0004
#define NGI_SHOULDERPLATES	0x0008
#define NGI_BREASTPLATE		0x0010
#define NGI_MASK			0x0020
#define NGI_SCOURGE			0x0040
#define NGI_ZERO			0x0080
#define NGI_MAGMA			0x0100
#define NGI_WINDBLADE		0x0200
#define NGI_ULTIMATE		0x0400


typedef struct NetGame_t
{
	// 0x402b60. It does not set m_nHand2Hand.
	NetGame_t()
	{
		m_nGameType = 0;
		m_nFragLimit = 0;
		m_fTimeLimit = 0.0f;
		m_fSuicide = 1.0f;
		m_fFriendlyKill = 2.0f;
		m_bFovChange = 0;
		m_nMaxClients = 4;
		m_nAutoRespawn = 0;
		m_nTeamPlay = 0;
		m_nUnknown24 = 0;
		m_nSpawnType = 0;
		m_nUnknown2c = 0;
		m_nUnknown30 = 0;
		m_nKeepItems = 0;
		m_dwStartItems = NGI_GAUNTLETS | NGI_BELT;

		for (int i = 0; i < MAX_GAME_LEVELS; i++)
			m_sLevels[i][0] = 0;

		m_nNumLevels = 0;
	}

	void	AddLevel(char *pLevel)
	{
		if (m_nNumLevels >= MAX_GAME_LEVELS)
			return;

		if (!pLevel)
		{
			m_sLevels[m_nNumLevels][0] = 0;
		}
		else
		{
			strncpy(m_sLevels[m_nNumLevels], pLevel, NML_LEVEL - 1);
			m_sLevels[m_nNumLevels][NML_LEVEL - 1] = 0;
		}

		m_nNumLevels++;
	}

	char*	GetLevel(int nLevel)
	{
		return (nLevel < m_nNumLevels) ? m_sLevels[nLevel] : NULL;
	}

	int		m_nGameType;		// 0x0000
	int		m_nFragLimit;		// 0x0004
	float	m_fTimeLimit;		// 0x0008
	float	m_fSuicide;			// 0x000c
	float	m_fFriendlyKill;	// 0x0010
	BYTE	m_bFovChange;		// 0x0014
	int		m_nMaxClients;		// 0x0018
	int		m_nAutoRespawn;		// 0x001c
	int		m_nTeamPlay;		// 0x0020
	int		m_nUnknown24;		// 0x0024
	int		m_nSpawnType;		// 0x0028
	int		m_nUnknown2c;		// 0x002c
	int		m_nUnknown30;		// 0x0030
	int		m_nHand2Hand;		// 0x0034
	int		m_nKeepItems;		// 0x0038
	DWORD	m_dwStartItems;		// 0x003c
	char	m_sLevels[MAX_GAME_LEVELS][NML_LEVEL];	// 0x0040
	int		m_nNumLevels;		// 0x1910

}	NetGame;

extern NetGame g_NetGame;

#endif  // __NETGAME_H__
