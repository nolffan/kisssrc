// SaveGameMenu.h -- the menu to save a game.
//
// cshell.dll 0x2002c880 to 0x2002e610. The names are ours.

#ifndef __SAVEGAMEMENU_H__
#define __SAVEGAMEMENU_H__

#include "Menu.h"
#include "MenuControl.h"
#include "MenuListBox.h"
#include "SavedGames.h"

enum SaveGameMenuItem
{
	SAVEGAMEMENU_NAME,
	SAVEGAMEMENU_SAVE,
	SAVEGAMEMENU_DELETE,
	SAVEGAMEMENU_BACK,
	NUM_SAVEGAMEMENU_ITEMS
};

// The size is 0x6b4.
class SaveGameMenu : public Menu
{
	public:

						SaveGameMenu();					// 0x2002c8b0
		virtual			~SaveGameMenu();				// 0x2002c9a0

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x2002ca40
		virtual void	Load();							// 0x2002ca90
		virtual void	Term();							// 0x2002ced0
		virtual void	Draw(HSURFACE hDest);			// 0x2002d000
		virtual void	Update();						// 0x2002d050
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x2002d1d0
		virtual void	Start();						// 0x2002ddf0
		virtual bool	IsMouseOverItem();				// 0x2002d120
		virtual void	OnDialog(int nDialog, int nAnswer);	// 0x2002e430
		virtual void	OnMessage(int nMessage);		// 0x2002e470

		bool			OnEditBoxKey(int nKey, bool bFirst);	// 0x2002d180
		bool			OnSave();						// 0x2002d4f0: asks if there is a game with this name
		bool			SaveGame();						// 0x2002d680
		void			OnDelete();						// 0x2002d720
		void			DeleteGame();					// 0x2002d7a0
		void			SetName(char *pName);			// 0x2002e460

		void			FillGames();					// 0x2002e200: reads the folder of the player
		void			FillList();						// 0x2002e2e0
		bool			IsGame(char *pName);			// 0x2002e100: the folder has a file of a game
		void			ReadGame(char *pName, bool bPicture);	// 0x2002de30
		void			ReadGameLater();				// 0x2002e590: the picture 0.2 seconds after the last key
		void			CheckPicture();					// 0x2002e5c0

		void			DrawGame(HSURFACE hDest);		// 0x2002d870
		void			DrawWeapon(HSURFACE hDest, int x, int y, int nWidth, int nHeight, HSURFACE *pPictures, int nItem);	// 0x2002dad0
		void			DrawArmor(HSURFACE hDest, int x, int y, int nWidth, int nHeight, HSURFACE *pPictures, int nItem);	// 0x2002db90
		void			DrawInventory(HSURFACE hDest);	// 0x2002dc60

		MenuControl		*m_pItems[NUM_SAVEGAMEMENU_ITEMS];	// +0x64
		MenuListBox		m_List;					// +0x74
		SavedGames		m_Games;				// +0x40c: the last one is the first line of m_List
		HSURFACE		m_hWeapons[NUM_SAVE_WEAPONS][2];	// +0x414: [1] is gray
		HSURFACE		m_hArmor[NUM_SAVE_ARMOR][NUM_CHARACTERS+1];	// +0x474: for each character, and gray
		HSURFACE		m_hPicture;				// +0x4ec: of the game
		int				m_nCharacter;			// +0x4f0: of the game
		DDWORD			m_nArmor;				// +0x4f4
		DDWORD			m_nScore;				// +0x4f8
		float			m_fHealth;				// +0x4fc
		char			m_World[MAX_WORLDNAME];	// +0x500
		char			m_Title[MAX_WORLDNAME];	// +0x57f
		int				m_nWeapons[6];			// +0x600: the item for each place, or 0
		bool			m_bArmor[NUM_SAVE_ARMOR];	// +0x618
		char			m_Name[MAX_WORLDNAME];	// +0x61e: of the new game, for the name of the folder
		SaveFolderNode	*m_pGame;				// +0x6a0: the game to delete
		int				m_nButton;				// +0x6a4: SAVEGAMEMENU_
		bool			m_bInList;				// +0x6a8: the keys are for the list
		float			m_fReadTime;			// +0x6ac
		bool			m_bReadPicture;			// +0x6b0
};

#endif  // __SAVEGAMEMENU_H__
