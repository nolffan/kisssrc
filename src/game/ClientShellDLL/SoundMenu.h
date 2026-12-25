// SoundMenu.h -- the settings of the sound.
//
// cshell.dll 0x20006e40 to 0x200080b0. The names are ours.

#ifndef __SOUNDMENU_H__
#define __SOUNDMENU_H__

#include "Menu.h"

class MenuControl;

enum SoundMenuItem
{
	SOUNDMENU_MUSIC,		// c_DisableMusic
	SOUNDMENU_MUSICVOLUME,		// c_MusicVol
	SOUNDMENU_MUSICTYPE,		// c_MusicType: the player does not see it
	SOUNDMENU_SOUND,		// c_DisableSound
	SOUNDMENU_SOUNDVOLUME,		// c_SoundVolume
	SOUNDMENU_PROVIDER,		// 3DSoundProvider
	SOUNDMENU_UNKNOWN6,		// the callback is that of PROVIDER
	SOUNDMENU_BACK,
	NUM_SOUNDMENU_ITEMS
};

// The size is 0x88.
class SoundMenu : public Menu
{
	public:

						SoundMenu();				// 0x20007280
		virtual			~SoundMenu();			// 0x200072e0

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x20007330
		virtual void	Load();							// 0x20007360
		virtual void	Term();							// 0x20007cc0
		virtual void	Draw(HSURFACE hDest);			// 0x20007d00
		virtual void	Update();						// 0x20007d40
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20007e70
		virtual void	Start();						// 0x20007fb0
		virtual bool	IsMouseOverItem();				// 0x20007e10

		bool			OnListKey(int nKey, bool bFirst);	// 0x20007fd0
		bool			OnCheckBoxKey(int nKey, bool bFirst);	// 0x20008020
		void			OnSliderKey(int nKey, bool bFirst);	// 0x20008070

		MenuControl		*m_pItems[NUM_SOUNDMENU_ITEMS];	// +0x64
		int				m_nButton;				// +0x84
};

#endif  // __SOUNDMENU_H__
