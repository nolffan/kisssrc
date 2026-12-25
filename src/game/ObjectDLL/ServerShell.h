// ServerShell.h -- the server shell. Not complete.
//
// object.lto 0x100fcc10 to 0x100fda10. The names are ours.

#ifndef __SERVERSHELL_H__
#define __SERVERSHELL_H__

#include "cpp_server_de.h"

// The size is 0x1b0c.
class ServerShell
{
	public:

		DDWORD		GetUnknown1cc()			{return m_Unknown1cc;}

		DBYTE		m_Unknown000[0xcb];
		char		m_WorldName[0x101];		// +0xcb
		DDWORD		m_Unknown1cc;			// +0x1cc
		DDWORD		m_bNoPrintAll;			// +0x1d0
		DBYTE		m_Unknown1d4[0x1936];
		bool		m_bEchoText;			// +0x1b0a
		bool		m_Unknown1b0b;
};

extern ServerShell	*g_pServerShell;		// 0x1016de60

#endif  // __SERVERSHELL_H__
