// ServerShell.h -- the server shell.
//
// object.lto 0x100fcbd0 to 0x10100dd0. The names of the virtual functions and of
// the class are retail; the other names are ours.

#ifndef __SERVERSHELL_H__
#define __SERVERSHELL_H__

#include "cpp_server_de.h"
#include "cpp_servershell_de.h"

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
inline void InitGameInfo(GameInfo *pInfo);	// 0x100fd390

struct GameInfo
{
				GameInfo()		{InitGameInfo(this);}

	void		Write(HMESSAGEWRITE hWrite);	// 0x100eac20

	char		IsAutoRespawn()		{return (m_bAutoRespawn == 1) ? 1 : 0;}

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

// What server.dll gives to dedicated.exe about a client. The size is 0x84.
struct ClientInfo
{
	char		m_Name[33];				// +0x00
	char		m_Title[67];				// +0x21
	int			m_nScore;				// +0x64
	int			m_Unknown68;
	int			m_Unknown6c;
	int			m_nPing;				// +0x70
	int			m_Unknown74;
	int			m_nCharacter;			// +0x78
	int			m_Unknown7c;
	int			m_nTeam;				// +0x80
};

// How the player comes into the level: ServerShell::m_nLoadType.
enum
{
	LOADTYPE_2 = 2,
	LOADTYPE_RESTORE = 6,
	LOADTYPE_7 = 7
};

// A static object of this class adds a function that PreStartWorld calls. (The name is ours.)
class PreStart
{
	public:

						PreStart(void (*pFn)());			// 0x100ff880
};

class CPlayerObj;

// The size is 0x1b0c.
class ServerShell : public CServerShellDE
{
	public:

						ServerShell();			// 0x100fd040
						~ServerShell();			// 0x100fd8b0

		DRESULT			ServerAppMessageFn(char *pMsg);		// 0x100fde00
		void			OnAddClient(HCLIENT hClient);		// 0x100fdf50
		void			OnRemoveClient(HCLIENT hClient);	// 0x100fdf80
		LPBASECLASS		OnClientEnterWorld(HCLIENT hClient, void *pClientData, DDWORD clientDataLen);	// 0x100fe2a0
		void			OnClientExitWorld(HCLIENT hClient);	// 0x100fe320
		void			PreStartWorld(DBOOL bSwitchingWorlds);	// 0x100ff8b0
		void			PostStartWorld();					// 0x100ffd40
		void			OnLoadWorld(DDWORD param1, DDWORD param2);	// 0x100ffa10
		void			OnMessage(HCLIENT hSender, DBYTE messageID, HMESSAGEREAD hMessage);	// 0x100fe3a0
		void			Update(DFLOAT timeElapsed);			// 0x100ffb70
		void			CacheFiles();						// 0x100ffd60

		DRESULT			GetClientInfo(int index, void *pData);	// 0x10100b40

		void			InitGame();							// 0x100fdd10
		void			InitClient(CPlayerObj *pPlayer, HCLIENT hClient);	// 0x100fdfb0
		CPlayerObj*		CreatePlayer(HCLIENT hClient);		// 0x100fe0a0
		void			HandleUpdate(HCLIENT hClient, HMESSAGEREAD hMessage);	// 0x100feff0
		void			HandleEndWorld(HCLIENT hClient, HMESSAGEREAD hMessage);	// 0x100ff020
		void			HandleSaveGame(HCLIENT hClient, HMESSAGEREAD hMessage);	// 0x100ff080
		void			HandleLoadGame(HCLIENT hClient, HMESSAGEREAD hMessage);	// 0x100ff470
		void			RemoveUnsaved(ObjectList *pList);	// 0x100ff840
		void			CacheItems();						// 0x100ffe70
		void			CacheWeapons();						// 0x100ffda0
		void			CacheSprites();						// 0x101000b0
		void			CacheModels();						// 0x101001e0
		void			CacheSkins();						// 0x10100380
		void			CacheSounds();						// 0x10100450
		void			SetPause(bool bPause);				// 0x101004a0
		void			SendDialog(HCLIENT hClient, DBYTE nDialog);	// 0x10100540
		void			SendMenu(HCLIENT hClient, DBYTE nMenu);		// 0x10100580
		void			NextLevel();						// 0x101005c0
		int				LoadLevel(char *pLevel);			// 0x10100650
		void			CheckNextLevel();					// 0x10100720
		void			StartIntermission();				// 0x10100760
		void			UpdateIntermission();				// 0x101007c0
		bool			GetWorldTitle(char *pWorld, char *pTitle, int nLen);	// 0x10100840
		void			UpdateSessionName();				// 0x101009a0

		GameInfo*		GetGameInfo()			{return &m_GameInfo;}
		bool			IsMultiplayer()			{return m_GameInfo.m_nType != GAMETYPE_SINGLEPLAYER;}

		char			m_PlayerModel[127];		// +0x4c: "DEFAULT"
		char			m_Level[127];			// +0xcb
		char			m_SaveName[127];		// +0x14a
		DDWORD			GetLoadType()		{return m_nLoadType;}

		int				m_nLoadType;			// +0x1cc
		GameInfo		m_GameInfo;				// +0x1d0
		float			m_fIntermission;		// +0x1ae4: the time it started
		bool			m_bIntermission;		// +0x1ae8
		bool			m_bNextLevel;			// +0x1ae9
		char			m_PlayerName[32];		// +0x1aea: the folder of the saved games
		bool			m_bServerApp;			// +0x1b0a: dedicated.exe runs the game
};

extern ServerShell	*g_pServerShell;		// 0x1016de60

void	ServerAppPrintf(int nType, char *pFormat, ...);	// 0x10100d60

#endif  // __SERVERSHELL_H__
