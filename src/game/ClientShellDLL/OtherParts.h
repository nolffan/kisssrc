// OtherParts.h -- small parts of classes that the menus use, and that other files must have.
//
// Remove a class from this file when its own header is in the tree. The names are ours.

#ifndef __OTHERPARTS_H__
#define __OTHERPARTS_H__

#include "ClientGlobals.h"
#include "ClientData.h"
#include "GameInfo.h"

// 0x200b73d0. The size is 0x10c.
class CameraSway
{
	public:

		DBYTE			m_Unknown000[0x108];
		bool			m_bStop;				// +0x108: true while the menus are open
};

// 0x2009f5b0. The size is 0x11c.
class HudMgr
{
	public:

		void			ReadKeys();				// 0x2009fa30
};

// 0x2009d890. The size is 0x80.
class WeaponMgr
{
	public:

		void			ReadSlots();			// 0x2009ed40
};

// The sound of the engine. The start of it is at 0x200dc4e0.
class SoundSetup
{
	public:

		void			Init();					// 0x200dc510
		void			Term();					// 0x200dc8c0

		void			SetVolume(int nVolume)
		{
			if(nVolume < 0)
				nVolume = 0;
			else if(nVolume > 100)
				nVolume = 100;
			m_nVolume = nVolume;
			g_pClientDE->SetSoundVolume(nVolume);
		}

		int				m_Unknown00[3];
		bool			m_bReady;				// +0x0c
		int				m_nVolume;				// +0x10: 0 to 100
};

extern SoundSetup	*g_pSoundSetup;		// 0x201d3104

#ifndef __NETCLIENT_H__
// The client in a network game. 0x200be850. The size is 0x2a98.
class NetClient
{
	public:

		bool			Init();								// 0x200bf6d0: finds the services
		char*			GetServiceName(char *pText);		// 0x200bf850: from the text for the player; 0 if there is none
		void			ReadGameSettings();					// 0x200bf990: from g_pSettings to m_Game

		NetService		*m_pServices;			// +0x0000
		NetHost			m_Host;					// +0x0004
		GameInfo		m_Game;					// +0x1050
		int				m_Unknown2964;
		NetSession		*m_pSessions;			// +0x2968
		DBYTE			m_Unknown296c[0x18];
		DBYTE			m_nID;					// +0x2984: of this client
		ClientData		m_Data;					// +0x2988
};

extern NetClient	g_NetClient;		// 0x201c5db0
#endif

// The names of the services in the string table: 4 items.
extern int			g_nServiceTexts[];	// 0x201169d0

#endif  // __OTHERPARTS_H__
