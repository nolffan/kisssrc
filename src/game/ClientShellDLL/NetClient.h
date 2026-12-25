// NetClient.h -- the client in a network game. Partial.
//
// The class (cshell.dll 0x200be7d0 to 0x200bfee0) belongs to another file: only
// what the effects use is here. The names are ours.

#ifndef __NETCLIENT_H__
#define __NETCLIENT_H__

#include "PlayerView.h"

class NetClient
{
	public:

		void			ReadTorsoAnim(HMESSAGEREAD hRead);	// 0x200bf230

		DDWORD			m_Unknown0000[2651];
		PlayerViewList	m_Views;				// +0x296c
		int				m_nCharacter;			// +0x2980: of this client
};

extern NetClient	g_NetClient;		// 0x201c5db0

#endif  // __NETCLIENT_H__
