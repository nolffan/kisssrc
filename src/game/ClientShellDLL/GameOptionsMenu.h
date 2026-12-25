// GameOptionsMenu.h -- the settings of the game.
//
// cshell.dll 0x200129d0 to 0x200132b0. The names are ours.

#ifndef __GAMEOPTIONSMENU_H__
#define __GAMEOPTIONSMENU_H__

#include "Menu.h"

class MenuControl;

enum GameOptionsMenuItem
{
	GAMEOPT_HINTTIME,		// c_HintBoxTime
	GAMEOPT_SPEECH,		// c_SpeechEnabled
	GAMEOPT_SUBTITLES,		// c_Subtitles
	GAMEOPT_BACK,
	NUM_GAMEOPT_ITEMS
};

// The size is 0x78.
class GameOptionsMenu : public Menu
{
	public:

						GameOptionsMenu();				// 0x20012a60
		virtual			~GameOptionsMenu();			// 0x20012ac0

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20012b10
		virtual void	Load();							// 0x20012b40
		virtual void	Term();							// 0x20012f60
		virtual void	Draw(HSURFACE hDest);			// 0x20012fa0
		virtual void	Update();						// 0x20012fe0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20013100
		virtual void	Start();						// 0x20013210
		virtual bool	IsMouseOverItem();				// 0x200130a0

		bool			OnCheckBoxKey(int nKey, bool bFirst);	// 0x20013230
		void			OnSliderKey(int nKey, bool bFirst);	// 0x20013280

		MenuControl		*m_pItems[NUM_GAMEOPT_ITEMS];	// +0x64
		int				m_nButton;				// +0x74
};

#endif  // __GAMEOPTIONSMENU_H__
