// HostMenu.h -- the screen that starts a server.
//
// cshell.dll 0x20013970 to 0x20016200. The names are ours.

#ifndef __HOSTMENU_H__
#define __HOSTMENU_H__

#include "Menu.h"
#include "NameList.h"

class MenuOptionList;

class MenuControl;

enum HostMenuItem
{
	HOSTMENU_NAME,		// c_ServerName
	HOSTMENU_TYPE,		// c_GameType
	HOSTMENU_TEAMPLAY,
	HOSTMENU_MAXPLAYERS,
	HOSTMENU_FRAGLIMIT,
	HOSTMENU_TIMELIMIT,
	HOSTMENU_SUICIDEPENALTY,
	HOSTMENU_FRIENDLYPENALTY,
	HOSTMENU_MAP,		// c_StartMap
	HOSTMENU_MAPLIST,		// c_MapListFile
	HOSTMENU_PORT,
	HOSTMENU_RESPAWNTYPE,
	HOSTMENU_FOVCHANGE,
	HOSTMENU_GAUNTLETS,
	HOSTMENU_BELT,
	HOSTMENU_START,
	HOSTMENU_BACK,
	NUM_HOSTMENU_ITEMS
};

// The size is 0xbc.
class HostMenu : public Menu
{
	public:

						HostMenu();				// 0x20013d80
		virtual			~HostMenu();			// 0x20013df0

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20013f00
		virtual void	Load();							// 0x20013f30
		virtual void	Term();							// 0x20014ef0
		virtual void	Draw(HSURFACE hDest);			// 0x20014f90
		virtual void	Update();						// 0x20014fd0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20015100
		virtual void	Start();						// 0x20015380
		virtual bool	IsMouseOverItem();				// 0x200150a0

		bool			OnEditBoxKey(int nKey, bool bFirst);	// 0x200153a0
		bool			OnListKey(int nKey, bool bFirst);	// 0x200153f0
		bool			OnCheckBoxKey(int nKey, bool bFirst);	// 0x20015440

		void			SaveSettings();					// 0x20015490
		void			SelectService();				// 0x20015500: c_NetServiceName
		void			StartServer();					// 0x20015560
		void			FillMaps(MenuOptionList *pList);		// 0x20015940
		void			FillMapLists(MenuOptionList *pList);	// 0x20015cc0
		void			AddLevels();					// 0x20016030: to the options of the game

		MenuControl		*m_pItems[NUM_HOSTMENU_ITEMS];	// +0x64
		int				m_nButton;				// +0xa8
		NameList		m_Maps;					// +0xac
		NameList		m_MapLists;				// +0xb4: the first name is "None"
};

#endif  // __HOSTMENU_H__
