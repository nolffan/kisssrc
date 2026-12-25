// WeaponOptionsMenu.h -- the settings of the weapons: the priority of each group.
//
// cshell.dll 0x200351a0 to 0x20036a80. The names are ours.

#ifndef __WEAPONOPTIONSMENU_H__
#define __WEAPONOPTIONSMENU_H__

#include "Menu.h"

class MenuControl;

enum WeaponOptionsMenuItem
{
	WEAPONOPT_PRIORITY0,
	WEAPONOPT_PRIORITY1,
	WEAPONOPT_PRIORITY2,
	WEAPONOPT_PRIORITY3,
	WEAPONOPT_PRIORITY4,
	WEAPONOPT_PRIORITY5,
	WEAPONOPT_AUTOSWITCH,		// c_AutoSwitch
	WEAPONOPT_AUTOAIM,		// c_AutoAim
	WEAPONOPT_BACK,
	NUM_WEAPONOPT_ITEMS
};

// The size is 0x8c.
class WeaponOptionsMenu : public Menu
{
	public:

						WeaponOptionsMenu();				// 0x20035380
		virtual			~WeaponOptionsMenu();			// 0x200353e0

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20035430
		virtual void	Load();							// 0x20035460
		virtual void	Term();							// 0x200363d0
		virtual void	Draw(HSURFACE hDest);			// 0x20036410
		virtual void	Update();						// 0x200366f0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20036820
		virtual void	Start();						// 0x20036950
		virtual bool	IsMouseOverItem();				// 0x200367c0

		bool			OnListKey(int nKey, bool bFirst);	// 0x20036970
		bool			OnCheckBoxKey(int nKey, bool bFirst);	// 0x200369c0

		// No two groups have the same priority: the other one gets the old value.
		void			FixPriorities(int nItem, int nOld);	// 0x20036a10

		MenuControl		*m_pItems[NUM_WEAPONOPT_ITEMS];	// +0x64
		int				m_nButton;				// +0x88
};

#endif  // __WEAPONOPTIONSMENU_H__
