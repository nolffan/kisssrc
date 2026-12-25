// JoinMenu.h -- the menu to select the type of the network. No other code uses it.
//
// cshell.dll 0x20016e20 to 0x20017580. The names are ours.

#ifndef __JOINMENU_H__
#define __JOINMENU_H__

#include "Menu.h"
#include "MenuControl.h"
#include "JoinTcpMenu.h"

enum JoinMenuItem
{
	JOINMENU_TCPIP,
	JOINMENU_IPX,
	JOINMENU_MODEM,
	JOINMENU_SERIAL,
	JOINMENU_BACK,
	NUM_JOINMENU_ITEMS
};

// The size is 0x19fc.
class JoinMenu : public Menu
{
	public:

						JoinMenu();					// 0x20016e20
		virtual			~JoinMenu();				// 0x20016ee0

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20016f60
		virtual void	Load();							// 0x20016fd0
		virtual void	Term();							// 0x20017210
		virtual void	Draw(HSURFACE hDest);			// 0x20017250
		virtual void	Update();						// 0x20017280
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x200173b0
		virtual void	Start();						// 0x20017550
		virtual bool	IsMouseOverItem();				// 0x20017340

		MenuControl		m_Items[NUM_JOINMENU_ITEMS];	// +0x64
		JoinTcpMenu		m_TcpMenu;			// +0x528
		int				m_nButton;				// +0x19f8
};

#endif  // __JOINMENU_H__
