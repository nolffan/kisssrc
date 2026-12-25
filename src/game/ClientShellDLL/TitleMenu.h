// TitleMenu.h -- the first menu: the player selects a profile.
//
// cshell.dll 0x20030580 to 0x20031310. The names are ours.

#ifndef __TITLEMENU_H__
#define __TITLEMENU_H__

#include "Menu.h"

class MenuControl;

enum TitleMenuItem
{
	TITLEMENU_PROFILE,			// option 0 is a new profile
	TITLEMENU_NAME,				// of a new profile
	TITLEMENU_OKAY,
	NUM_TITLEMENU_ITEMS
};

// The size is 0x7c.
class TitleMenu : public Menu
{
	public:

						TitleMenu();					// 0x200305d0
		virtual			~TitleMenu();					// 0x20030630

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20030680
		virtual void	Load();							// 0x200306c0
		virtual void	Term();							// 0x200309b0
		virtual void	Draw(HSURFACE hDest);			// 0x200309f0
		virtual void	Update();						// 0x20030a90
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20030bc0
		virtual void	Start();						// 0x20030d30
		virtual bool	IsMouseOverItem();				// 0x20030b60

		bool			OnEditBoxKey(int nKey, bool bFirst);	// 0x20030d40
		bool			OnListKey(int nKey, bool bFirst);	// 0x20030d90
		void			FillProfiles();					// 0x20030de0
		void			OpenProfile();					// 0x20031030
		void			CreateProfile();				// 0x20031250

		MenuControl		*m_pItems[NUM_TITLEMENU_ITEMS];	// +0x64
		int				m_nButton;				// +0x70
		bool			m_bIgnoreKeys;			// +0x74: until the first Draw
		float			m_fEscapeTime;			// +0x78: no Escape before this time
};

#endif  // __TITLEMENU_H__
