// MultiplayerMenu.h -- the menu for network games.
//
// cshell.dll 0x2000d680 to 0x2000de10. The names are ours.

#ifndef __MULTIPLAYERMENU_H__
#define __MULTIPLAYERMENU_H__

#include "Menu.h"
#include "MenuControl.h"
#include "HostMenu.h"
#include "JoinTcpMenu.h"
#include "PlayerMenu.h"

enum MultiplayerMenuItem
{
	MULTIMENU_HOST,
	MULTIMENU_JOIN,
	MULTIMENU_PLAYER,
	MULTIMENU_BACK,
	NUM_MULTIMENU_ITEMS
};

// The size is 0x1a7c.
class MultiplayerMenu : public Menu
{
	public:

						MultiplayerMenu();					// 0x2000d680
		virtual			~MultiplayerMenu();				// 0x2000d760

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x2000d800
		virtual void	Load();							// 0x2000d8a0
		virtual void	Term();							// 0x2000da70
		virtual void	Draw(HSURFACE hDest);			// 0x2000dad0
		virtual void	Update();						// 0x2000db00
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x2000dc30
		virtual void	Start();						// 0x2000dde0
		virtual bool	IsMouseOverItem();				// 0x2000dbc0

		MenuControl		m_Items[NUM_MULTIMENU_ITEMS];	// +0x64
		HostMenu		m_HostMenu;			// +0x434
		JoinTcpMenu		m_JoinMenu;			// +0x4f0
		PlayerMenu		m_PlayerMenu;			// +0x19c0
		int				m_nButton;				// +0x1a78
};

#endif  // __MULTIPLAYERMENU_H__
