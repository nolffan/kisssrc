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
		void			ReadScore(HMESSAGEREAD hRead);		// 0x200bf1b0
		void			ReadTorsoAnim(HMESSAGEREAD hRead);	// 0x200bf230
		void			StopEffects();						// 0x200bf460
		bool			Init();								// 0x200bf6d0: finds the services
		NetService*		FindService(char *pName);			// 0x200bf930

		NetService		*m_pServices;			// +0x0000
		DBYTE			m_Unknown0004[0x104c];
		GameInfo		m_Game;					// +0x1050
		DDWORD			m_Unknown2964;
		NetSession		*m_pSessions;			// +0x2968
		PlayerViewList	m_Views;				// +0x296c
		int				m_nCharacter;			// +0x2980: of this client
		DBYTE			m_nID;					// +0x2984: of this client
		ClientData		m_Data;					// +0x2988
};

extern NetClient	g_NetClient;		// 0x201c5db0

#endif  // __NETCLIENT_H__
