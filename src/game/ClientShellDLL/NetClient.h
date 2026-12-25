// NetClient.h -- the client in a network game: the players, the options of the game and the services.
//
// cshell.dll 0x200be7d0 to 0x200bfee0. The names are ours.

#ifndef __NETCLIENT_H__
#define __NETCLIENT_H__

#include "ClientGlobals.h"
#include "ClientData.h"
#include "GameInfo.h"
#include "PlayerView.h"

// The size is 0x2a98.
class NetClient
{
	public:

						NetClient();						// 0x200be850
						~NetClient();						// 0x200be9f0

		void			ReadMultiplayerInit(HMESSAGEREAD hRead);	// 0x200bea70
		void			ReadSingleplayerInit(HMESSAGEREAD hRead);	// 0x200beaf0
		void			ReadAddPlayer(HMESSAGEREAD hRead);	// 0x200bec20
		void			ReadPlayerData(HMESSAGEREAD hRead);	// 0x200bedd0
		void			ReadPlayerClass(HMESSAGEREAD hRead);	// 0x200bf040
		void			ReadRemovePlayer(HMESSAGEREAD hRead);	// 0x200bf110
		void			ReadScore(HMESSAGEREAD hRead, DBYTE nMessage);	// 0x200bf1b0
		void			ReadTorsoAnim(HMESSAGEREAD hRead);	// 0x200bf230
		void			SendPlayerInfo();					// 0x200bf300: the name, the color and the team
		void			SendInit();							// 0x200bf3d0: for one player
		void			SendAlwaysWalk();					// 0x200bf400
		void			StopEffects();						// 0x200bf460
		void			GetTeamColor(int nTeam, DVector *pColor);	// 0x200bf480: only in a game with teams
		void			AddPlayer(char *pName, char *pTitle, DBYTE nID, float fScore, DDWORD p5,
								DVector vColor, int nCharacter, int nColor);	// 0x200bf4c0
		void			RemovePlayer(DBYTE nID);			// 0x200bf620
		bool			Init();								// 0x200bf6d0: finds the services

		// The engine has a name for each service, and cres.dll has a text for it.
		char*			GetServiceText(char *pName);		// 0x200bf800
		char*			GetServiceName(char *pText);		// 0x200bf850
		NetService*		FindServiceByName(char *pName);		// 0x200bf8a0
		NetService*		FindServiceByText(char *pText);		// 0x200bf8e0
		NetService*		FindService(char *pName);			// 0x200bf930: a part of the name is sufficient
		void			ReadGameSettings();					// 0x200bf990: into m_Game

		NetService		*m_pServices;			// +0x0000
		NetHost			m_Host;					// +0x0004
		GameInfo		m_Game;					// +0x1050
		NetSession		*m_pJoin;				// +0x2964: the game to join
		NetSession		*m_pSessions;			// +0x2968
		PlayerViewList	m_Views;				// +0x296c
		int				m_nCharacter;			// +0x2980: of this client
		DBYTE			m_nID;					// +0x2984: of this client
		ClientData		m_Data;					// +0x2988
};

extern NetClient	g_NetClient;		// 0x201c5db0

#endif  // __NETCLIENT_H__
