// GameMenu.h -- the menu to start, load and save a game.
//
// cshell.dll 0x20011c30 to 0x200132b0. The names are ours.

#ifndef __GAMEMENU_H__
#define __GAMEMENU_H__

#include "Menu.h"

// The size is 0x41dc. This is not complete.
class GameMenu : public Menu
{
	public:

						GameMenu();
		virtual			~GameMenu();

		void			OpenLoad();						// 0x20012960: not sure
		void			OpenSave();						// 0x20012930: not sure

		DBYTE			m_Unknown64[0x41dc - 0x64];
};

#endif  // __GAMEMENU_H__
