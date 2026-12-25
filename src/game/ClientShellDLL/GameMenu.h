// GameMenu.h -- the menu to start, load and save a game.
//
// cshell.dll 0x20011c30 to 0x200129d0. The names are ours.

#ifndef __GAMEMENU_H__
#define __GAMEMENU_H__

#include "Menu.h"
#include "MenuControl.h"
#include "NewGameMenu.h"
#include "UserMapsMenu.h"
#include "MultiplayerMenu.h"
#include "SaveGameMenu.h"
#include "LoadGameMenu.h"

enum GameMenuItem
{
	GAMEMENU_NEW,
	GAMEMENU_LOAD,
	GAMEMENU_SAVE,
	GAMEMENU_MULTIPLAYER,
	GAMEMENU_TRAINING,
	GAMEMENU_USERMAPS,
	GAMEMENU_BACK,
	NUM_GAMEMENU_ITEMS
};

// The size is 0x41dc.
class GameMenu : public Menu
{
	public:

						GameMenu();					// 0x20011c30
		virtual			~GameMenu();				// 0x20011d40

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20011e00
		virtual void	Load();							// 0x20011ed0
		virtual void	Term();							// 0x200121d0
		virtual void	Draw(HSURFACE hDest);			// 0x20012250
		virtual void	Update();						// 0x200122c0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x200124a0
		virtual void	Start();						// 0x20012700
		virtual bool	IsMouseOverItem();				// 0x20012380
		virtual void	OnDialog(int nDialog, int nAnswer);	// 0x20012910

		void			OpenUserMaps();					// 0x200123f0
		bool			NewGame();						// 0x20012730: asks before it writes over a game
		bool			StartNewGame();					// 0x200128a0
		void			LoadTraining();					// 0x200128e0: shows a message first
		void			OpenSave();						// 0x20012930
		void			OpenLoad();						// 0x20012960
		void			StartTraining();				// 0x20012990

		// The same as the members of Menu, which this class does not set.
		ClientDE		*m_pClientDE;			// +0x64
		DisplayMgr		*m_pDisplay;			// +0x68
		MenuMgr			*m_pMenuMgr;			// +0x6c
		Menu			*m_pParent;				// +0x70
		MenuCursor		*m_pCursor;				// +0x74
		MenuControl		m_Items[NUM_GAMEMENU_ITEMS];	// +0x78
		NewGameMenu		m_NewGameMenu;			// +0x724
		UserMapsMenu		m_UserMapsMenu;			// +0x109c
		MultiplayerMenu		m_MultiplayerMenu;			// +0x1798
		SaveGameMenu		m_SaveMenu;			// +0x3214
		LoadGameMenu		m_LoadMenu;			// +0x38c8
		int				m_nButton;				// +0x41d0
		int				m_bStartTraining;		// +0x41d4: after the message is on each buffer
		int				m_nFrames;				// +0x41d8
};

#endif  // __GAMEMENU_H__
