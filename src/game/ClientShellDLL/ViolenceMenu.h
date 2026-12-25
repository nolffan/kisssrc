// ViolenceMenu.h -- the settings of the blood.
//
// cshell.dll 0x200348c0 to 0x200351a0. The names are ours.

#ifndef __VIOLENCEMENU_H__
#define __VIOLENCEMENU_H__

#include "Menu.h"

class MenuControl;

enum ViolenceMenuItem
{
	VIOLENCE_BLOOD,		// c_AllowBlood
	VIOLENCE_GIBS,		// GibDetail
	VIOLENCE_BACK,
	NUM_VIOLENCE_ITEMS
};

// The size is 0x74.
class ViolenceMenu : public Menu
{
	public:

						ViolenceMenu();				// 0x20034960
		virtual			~ViolenceMenu();			// 0x200349c0

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20034a10
		virtual void	Load();							// 0x20034a40
		virtual void	Term();							// 0x20034e40
		virtual void	Draw(HSURFACE hDest);			// 0x20034e80
		virtual void	Update();						// 0x20034ec0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20034fe0
		virtual void	Start();						// 0x200350f0
		virtual bool	IsMouseOverItem();				// 0x20034f80

		bool			OnCheckBoxKey(int nKey, bool bFirst);	// 0x20035100
		bool			OnListKey(int nKey, bool bFirst);	// 0x20035150

		MenuControl		*m_pItems[NUM_VIOLENCE_ITEMS];	// +0x64
		int				m_nButton;				// +0x70
};

#endif  // __VIOLENCEMENU_H__
