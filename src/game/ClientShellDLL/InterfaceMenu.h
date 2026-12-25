// InterfaceMenu.h -- the settings of the display in the game.
//
// cshell.dll 0x20016200 to 0x20016e20. The names are ours.

#ifndef __INTERFACEMENU_H__
#define __INTERFACEMENU_H__

#include "Menu.h"

class MenuControl;

enum InterfaceMenuItem
{
	INTERFACE_INVENTORY,		// c_InventoryMode
	INTERFACE_CROSSHAIR,		// c_Crosshair
	INTERFACE_DAMAGEBARS,		// DamageBars
	INTERFACE_FOV,		// c_FOV
	INTERFACE_BACK,
	NUM_INTERFACE_ITEMS
};

// The size is 0x7c.
class InterfaceMenu : public Menu
{
	public:

						InterfaceMenu();				// 0x20016280
		virtual			~InterfaceMenu();			// 0x200162e0

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20016330
		virtual void	Load();							// 0x20016360
		virtual void	Term();							// 0x20016960
		virtual void	Draw(HSURFACE hDest);			// 0x200169a0
		virtual void	Update();						// 0x200169e0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20016b00
		virtual void	Start();						// 0x20016cd0
		virtual bool	IsMouseOverItem();				// 0x20016aa0

		bool			OnListKey(int nKey, bool bFirst);	// 0x20016ce0
		bool			OnCheckBoxKey(int nKey, bool bFirst);	// 0x20016d30
		bool			OnEditBoxKey(int nKey, bool bFirst);	// 0x20016d40

		void			SetFOV(char *pText);			// 0x20016d90

		MenuControl		*m_pItems[NUM_INTERFACE_ITEMS];	// +0x64
		int				m_nButton;				// +0x78
};

#endif  // __INTERFACEMENU_H__
