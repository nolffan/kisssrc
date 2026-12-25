// Menu.h -- the base class of the menu screens.
//
// cshell.dll 0x2000c740 to 0x2000c870. The names are ours.

#ifndef __MENU_H__
#define __MENU_H__

#include "ClientGlobals.h"

class DisplayMgr;
class MenuCursor;
class MenuMgr;

#define MAX_MENU_KEYS	16

// The size is 0x64.
class Menu
{
	public:

						Menu();							// 0x2000c740
		virtual			~Menu();						// 0x2000c790

		// The last argument is not known: a menu that the old menu can give.
		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x2000c7a0
		virtual void	Load();							// 0x2000c7c0: gets the pictures and the texts
		virtual void	Term();							// 0x2000c7d0
		virtual void	Draw(HSURFACE hDest);			// 0x2000c7e0
		virtual void	Update();						// 0x2000c7f0: before Draw
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x2000c800
		virtual void	Start();						// 0x2000c810
		virtual void	Unknown20();					// 0x2000c830
		virtual bool	IsMouseOverItem();				// 0x2000c820
		virtual void	Apply();						// 0x2000c840: when the player leaves the menu
		virtual void	OnDialog(int nDialog, int nAnswer);	// 0x2000c850
		virtual void	OnMessage(int nMessage);		// 0x2000c860

		int				m_nItems;				// +0x04
		int				m_Keys[MAX_MENU_KEYS];	// +0x08: a key for each item
		ClientDE		*m_pClientDE;			// +0x48
		DisplayMgr		*m_pDisplay;			// +0x4c
		MenuMgr			*m_pMenuMgr;			// +0x50
		Menu			*m_pParent;				// +0x54
		MenuCursor		*m_pCursor;				// +0x58
		bool			m_bActive;				// +0x5c
		int				m_nSelected;			// +0x60
};

#endif  // __MENU_H__
