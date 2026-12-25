// LoadGameMenu.h -- the menu to load a game.
//
// cshell.dll 0x2001f700 to 0x200210f0. The names are ours.

#ifndef __LOADGAMEMENU_H__
#define __LOADGAMEMENU_H__

#include "Menu.h"
#include "MenuControl.h"
#include "MenuListBox.h"
#include "SavedGames.h"

enum LoadGameMenuItem
{
	LOADGAMEMENU_LOAD,
	LOADGAMEMENU_DELETE,
	LOADGAMEMENU_BACK,
	NUM_LOADGAMEMENU_ITEMS
};

// The size is 0x908.
class LoadGameMenu : public Menu
{
	public:

						LoadGameMenu();					// 0x2001f700
		virtual			~LoadGameMenu();				// 0x2001f840

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x2001f940
		virtual void	Load();							// 0x2001f9d0
		virtual void	Term();							// 0x2001fc50
		virtual void	Draw(HSURFACE hDest);			// 0x2001fd80
		virtual void	Update();						// 0x2001fe10
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x2001ff40
		virtual void	Start();						// 0x20020a50
		virtual bool	IsMouseOverItem();				// 0x2001fed0
		virtual void	OnDialog(int nDialog, int nAnswer);	// 0x20021030

		void			StartLoading();					// 0x200201d0
		bool			OnLoad();						// 0x20020200: asks if the player is in a game
		bool			LoadGame();						// 0x20020290
		void			OnDelete();						// 0x20020360
		void			DeleteGame();					// 0x200203e0

		void			FillGames();					// 0x20020e60: reads the folder of the player
		void			FillList();						// 0x20020fd0
		bool			IsGame(char *pName);			// 0x20020d60: the folder has a file of a game
		void			ReadGame(char *pName, bool bPicture);	// 0x20020a90
		void			ReadGameLater();				// 0x20021060: the picture 0.2 seconds after the last key
		void			CheckPicture();					// 0x200210a0

		void			DrawGame(HSURFACE hDest);		// 0x200204c0
		void			DrawWeapon(HSURFACE hDest, int x, int y, int nWidth, int nHeight, HSURFACE *pPictures, int nItem);	// 0x20020730
		void			DrawArmor(HSURFACE hDest, int x, int y, int nWidth, int nHeight, HSURFACE *pPictures, int nItem);	// 0x200207f0
		void			DrawInventory(HSURFACE hDest);	// 0x200208c0

		MenuControl		m_Items[NUM_LOADGAMEMENU_ITEMS];	// +0x64
		MenuListBox		m_List;					// +0x340
		SavedGames		m_Games;				// +0x6d8: the last one is the first line of m_List
		HSURFACE		m_hWeapons[NUM_SAVE_WEAPONS][2];	// +0x6e0: [1] is gray
		HSURFACE		m_hArmor[NUM_SAVE_ARMOR][NUM_CHARACTERS+1];	// +0x740: for each character, and gray
		HSURFACE		m_hPicture;				// +0x7b8: of the game
		int				m_nCharacter;			// +0x7bc: of the game
		DDWORD			m_nArmor;				// +0x7c0
		DDWORD			m_nScore;				// +0x7c4
		float			m_fHealth;				// +0x7c8
		char			m_World[MAX_WORLDNAME];	// +0x7cc
		char			m_Title[MAX_WORLDNAME];	// +0x84b
		int				m_nWeapons[6];			// +0x8cc: the item for each place, or 0
		bool			m_bArmor[NUM_SAVE_ARMOR];	// +0x8e4
		int				m_nGame;				// +0x8ec: the game to load
		SaveFolderNode	*m_pGame;				// +0x8f0
		int				m_nButton;				// +0x8f4: LOADGAMEMENU_
		bool			m_bInList;				// +0x8f8: the keys are for the list
		float			m_fReadTime;			// +0x8fc
		bool			m_bReadPicture;			// +0x900
		bool			m_bStarting;			// +0x901
		int				m_nFrames;				// +0x904
};

#endif  // __LOADGAMEMENU_H__
