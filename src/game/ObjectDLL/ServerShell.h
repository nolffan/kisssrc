// ServerShell.h -- the server shell. Not complete.
//
// object.lto 0x100fcc10 to 0x100fda10. The names are ours.

#ifndef __SERVERSHELL_H__
#define __SERVERSHELL_H__

#include "cpp_server_de.h"

// The settings of the game. The start is not known.
struct GameInfo
{
	DDWORD		m_nType;				// +0x00: 0 in a single-player game
	DBYTE		m_Unknown04[0x38];
	DDWORD		m_Unknown3c;			// +0x3c: bits 0 to 5 remove the pieces of armor
};

// The size is 0x1b0c.
class ServerShell
{
	public:

		GameInfo*	GetGameInfo()	{return (GameInfo*)&m_bNoPrintAll;}

		DBYTE		m_Unknown000[0x1d0];
		DDWORD		m_bNoPrintAll;			// +0x1d0: GameInfo::m_nType
		DBYTE		m_Unknown1d4[0x1936];
		bool		m_bEchoText;			// +0x1b0a
		bool		m_Unknown1b0b;
};

extern ServerShell	*g_pServerShell;		// 0x1016de60

#endif  // __SERVERSHELL_H__
