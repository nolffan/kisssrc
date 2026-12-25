// JoinTcpMenu.h -- the menu to find a server and to join its game.
//
// cshell.dll 0x20017580 to 0x20019440. The names are ours.

#ifndef __JOINTCPMENU_H__
#define __JOINTCPMENU_H__

#include <string.h>
#include "Menu.h"
#include "MenuListBox.h"

#define MAX_SERVERS			32
#define MAX_SERVER_TEXT		4096
#define MAX_SERVER_ADDRESS	22

// The size is 0x302c.
class ServerEntry
{
	public:

						ServerEntry()		{Clear();}

		void			Clear()
		{
			m_Name[0] = 0;
			m_Address[0] = 0;
			m_nPing = 0;
			m_nMaxPlayers = 0;
			m_nPlayers = 0;
			m_Type[0] = 0;
			m_Level[0] = 0;
			m_bPassword = false;
		}

		void			Copy(ServerEntry *pOther)
		{
			if(!pOther)
				return;

			m_pSession = pOther->m_pSession;
			strncpy(m_Name, pOther->m_Name, MAX_SERVER_TEXT-1);
			m_Name[MAX_SERVER_TEXT-1] = 0;
			strncpy(m_Address, pOther->m_Address, MAX_SERVER_ADDRESS-1);
			m_Address[MAX_SERVER_ADDRESS-1] = 0;
			m_nPing = pOther->m_nPing;
			m_nMaxPlayers = pOther->m_nMaxPlayers;
			m_nPlayers = pOther->m_nPlayers;
			strncpy(m_Type, pOther->m_Type, MAX_SERVER_TEXT-1);
			m_Type[MAX_SERVER_TEXT-1] = 0;
			strncpy(m_Level, pOther->m_Level, MAX_SERVER_TEXT-1);
			m_Level[MAX_SERVER_TEXT-1] = 0;
			m_bPassword = pOther->m_bPassword;
		}

		char			m_Name[MAX_SERVER_TEXT];	// +0x0000
		char			m_Address[MAX_SERVER_ADDRESS];	// +0x1000
		int				m_nPing;				// +0x1018: -1 = the server gives no answer
		int				m_nMaxPlayers;			// +0x101c
		int				m_nPlayers;				// +0x1020
		char			m_Type[MAX_SERVER_TEXT];	// +0x1024
		char			m_Level[MAX_SERVER_TEXT];	// +0x2024
		bool			m_bPassword;			// +0x3024: the server has a password
		NetSession		*m_pSession;			// +0x3028
};

// The size is 0x60584.
class ServerList
{
	public:

						ServerList()		{m_nServers = 0;}

		void			Clear()
		{
			for(int i=0; i < MAX_SERVERS; i++)
				m_Servers[i].Clear();
			m_nServers = 0;
		}

		ServerEntry*	Get(int nServer)
		{
			if(nServer < 0 || nServer >= m_nServers)
				return 0;
			return &m_Servers[nServer];
		}

		ServerEntry*	Find(char *pAddress)			// 0x20018d10
		{
			if(pAddress)
			{
				for(int i=0; i < m_nServers; i++)
				{
					ServerEntry *pServer = &m_Servers[i];
					if(stricmp(pAddress, pServer->m_Address) == 0)
						return pServer;
				}
			}
			return 0;
		}

		// false if the list is full or has the address.
		bool			Add(char *pName, char *pAddress, int nPing, int nMaxPlayers, int nPlayers, char *pType, char *pLevel, bool bPassword, NetSession *pSession)
		{
			if(m_nServers >= MAX_SERVERS)
				return false;
			if(!pName || !pAddress)
				return false;
			if(Find(pAddress))
				return false;

			ServerEntry *pServer = &m_Servers[m_nServers];
			m_nServers++;
			pServer->m_pSession = pSession;
			strncpy(pServer->m_Name, pName, MAX_SERVER_TEXT-1);
			pServer->m_Name[MAX_SERVER_TEXT-1] = 0;
			strncpy(pServer->m_Address, pAddress, MAX_SERVER_ADDRESS-1);
			pServer->m_Address[MAX_SERVER_ADDRESS-1] = 0;
			pServer->m_nPing = nPing;
			pServer->m_nMaxPlayers = nMaxPlayers;
			pServer->m_nPlayers = nPlayers;
			strncpy(pServer->m_Type, pType, MAX_SERVER_TEXT-1);
			pServer->m_Type[MAX_SERVER_TEXT-1] = 0;
			strncpy(pServer->m_Level, pLevel, MAX_SERVER_TEXT-1);
			pServer->m_Level[MAX_SERVER_TEXT-1] = 0;
			pServer->m_bPassword = bPassword;
			return true;
		}

		int				GetIndex(ServerEntry *pServer)
		{
			for(int i=0; i < m_nServers; i++)
			{
				if(pServer == &m_Servers[i])
					return i;
			}
			return -1;
		}

		// The last server does not move if two or more servers are after the
		// address: the list has the server before it 2 times. (Retail.)
		bool			Remove(char *pAddress)
		{
			ServerEntry *pServer = Find(pAddress);
			if(!pServer)
				return false;

			int nServer = GetIndex(pServer);
			m_nServers--;
			for(int i=nServer; i < m_nServers-1; i++)
				m_Servers[i].Copy(&m_Servers[i+1]);
			return true;
		}

		// The addresses, with ";" between them.
		void			GetAddresses(char *pText, int nLen)
		{
			if(!pText)
				return;

			memset(pText, 0, nLen);
			for(int i=0; i < m_nServers; i++)
			{
				if(strlen(m_Servers[i].m_Address) + strlen(pText) >= (unsigned int)nLen)
					break;
				strcat(pText, m_Servers[i].m_Address);
				strcat(pText, ";");
			}
		}

		ServerEntry		m_Servers[MAX_SERVERS];	// +0x00000
		int				m_nServers;				// +0x60580
};

enum JoinTcpMenuItem
{
	JOINTCPMENU_PORT,
	JOINTCPMENU_ADDRESS,
	JOINTCPMENU_ADD,
	JOINTCPMENU_REMOVE,
	JOINTCPMENU_START,
	JOINTCPMENU_BACK,
	NUM_JOINTCPMENU_ITEMS
};

// The size is 0x14d0.
class JoinTcpMenu : public Menu
{
	public:

						JoinTcpMenu();					// 0x200175f0
		virtual			~JoinTcpMenu();					// 0x20017700

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20017780
		virtual void	Load();							// 0x200177f0
		virtual void	Term();							// 0x20017d70
		virtual void	Draw(HSURFACE hDest);			// 0x20017e10
		virtual void	Update();						// 0x200180d0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20018270
		virtual void	Start();						// 0x200186c0
		virtual bool	IsMouseOverItem();				// 0x200181a0

		bool			OnListKey(int nKey, bool bFirst);	// 0x20018200: the arrows are for the list after Tab
		bool			OnEditBoxKey(int nKey, bool bFirst);	// 0x200186e0
		void			StartQuery();					// 0x20018730
		void			UpdateQuery();					// 0x200188b0
		void			FillList();						// 0x20018d70
		void			RemoveServer();					// 0x20018f00
		void			Join();							// 0x20019140

		// These read a text with ":" between the values. No function uses them.
		void			SetScanText(char *pText);		// 0x20019330
		void			ScanText(char *pDest, int nLen);	// 0x20019340
		int				ScanInt();						// 0x200193b0

		char			*m_pScanText;			// +0x64
		MenuControl		*m_pItems[NUM_JOINTCPMENU_ITEMS];	// +0x68
		MenuListBox		m_List;					// +0x80
		ServerList		*m_pServers;			// +0x418: the servers that gave an answer, and then the others
		ServerList		*m_pAddresses;			// +0x41c: from the player
		int				m_nButton;				// +0x420
		bool			m_bFirstDraw;			// +0x424
		bool			m_bListKeys;			// +0x425
		bool			m_bService;				// +0x426: TCP/IP is ready
		NetSession		m_Unknown428;
		bool			m_bQuery;				// +0x14c4
		float			m_fNextQuery;			// +0x14c8
		float			m_fLastQuery;			// +0x14cc
};

#endif  // __JOINTCPMENU_H__
