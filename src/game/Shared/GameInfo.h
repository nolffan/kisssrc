// GameInfo.h -- the options of a game. (The names are ours.)

#ifndef __GAMEINFO_H__
#define __GAMEINFO_H__

#include "GameEngine.h"

#define MAX_GAME_LEVELS		50
#define MAX_LEVEL_NAME		127

// The types of game. The names are from the table at 0x1013fed4.
enum GameType
{
	GAMETYPE_SINGLEPLAYER,
	GAMETYPE_DEATHMATCH,
	GAMETYPE_CONQUER,
	GAMETYPE_SURGEON,
	GAMETYPE_DEATHTAG,
	GAMETYPE_EARTH,
	GAMETYPE_WIND,
	GAMETYPE_FIRE
};

// The options that cshell.dll or dedicated.exe gives to the engine
// (StartGameRequest::m_pGameInfo). The size is 0x1914.
struct GameInfo;
inline void InitGameInfo(GameInfo *pInfo);	// 0x100fd390, 0x200bfbb0

struct GameInfo
{
				GameInfo()		{InitGameInfo(this);}

	void		Write(HMESSAGEWRITE hWrite);	// 0x100eac20, 0x200d9fc0
	void		Read(HMESSAGEREAD hRead);		// 0x200d9ff0: only cshell.dll has it

	char		IsAutoRespawn()		{return (m_bAutoRespawn == 1) ? 1 : 0;}

	char*		GetLevel(int nLevel)
	{
		if(nLevel >= m_nLevels)
			return 0;
		return m_Levels[nLevel];
	}

	// False if the list is full.
	bool		AddLevel(char *pName)
	{
		if(m_nLevels >= MAX_GAME_LEVELS)
			return false;
		if(!pName)
			m_Levels[m_nLevels][0] = 0;
		else
		{
			strncpy(m_Levels[m_nLevels], pName, MAX_LEVEL_NAME-1);
			m_Levels[m_nLevels][MAX_LEVEL_NAME-1] = 0;
		}
		m_nLevels++;
		return true;
	}

	int			m_nType;				// +0x00: GAMETYPE_
	int			m_nFragLimit;			// +0x04
	float		m_fTimeLimit;			// +0x08: minutes
	float		m_fSuicidePenalty;		// +0x0c
	float		m_fTeamPenalty;			// +0x10: for a kill in the same team
	char		m_bAllowFOVChange;		// +0x14
	int			m_nMaxPlayers;			// +0x18
	int			m_bAutoRespawn;			// +0x1c
	int			m_nTeams;				// +0x20: 0 = no teams, 2 = no points for the own team
	int			m_nRespawnMode;			// +0x24: 0 to 2
	int			m_nRespawnType;			// +0x28: 0 to 5
	int			m_nCharacterSelection;	// +0x2c: 0 to 3
	int			m_nCharacterChange;		// +0x30: 0 to 3
	int			m_Unknown34;
	int			m_Unknown38;
	int			m_Unknown3c;
	char		m_Levels[MAX_GAME_LEVELS][MAX_LEVEL_NAME];	// +0x40
	int			m_nLevels;				// +0x1910
};

inline void InitGameInfo(GameInfo *pInfo)
{
	pInfo->m_nType = GAMETYPE_SINGLEPLAYER;
	pInfo->m_nFragLimit = 0;
	pInfo->m_fTimeLimit = 0.0f;
	pInfo->m_fSuicidePenalty = 1.0f;
	pInfo->m_fTeamPenalty = 2.0f;
	pInfo->m_bAllowFOVChange = false;
	pInfo->m_nMaxPlayers = 4;
	pInfo->m_bAutoRespawn = 0;
	pInfo->m_nTeams = 0;
	pInfo->m_nRespawnMode = 0;
	pInfo->m_nRespawnType = 0;
	pInfo->m_nCharacterSelection = 0;
	pInfo->m_nCharacterChange = 0;
	pInfo->m_Unknown38 = 0;
	pInfo->m_Unknown3c = 3;

	for(int i=0; i < MAX_GAME_LEVELS; i++)
		pInfo->m_Levels[i][0] = 0;

	pInfo->m_nLevels = 0;
}

#endif  // __GAMEINFO_H__
