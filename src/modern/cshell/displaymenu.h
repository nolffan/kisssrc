// displaymenu.h -- the display menu of the modern build (docs/MODERN.md).
//
// It replaces the retail menu (DisplayMenu.cpp), which has a list of the
// renderers, of the cards and of the color depths: the modern build has one
// renderer, and it always uses 32 bits. In their place are the settings of
// the modern renderer and of the engine.
//
// The settings are console variables: the engine saves them in autoexec.cfg.
//
// Modern build only (KISSSRC_MODERN).

#ifndef __MODERN_DISPLAYMENU_H__
#define __MODERN_DISPLAYMENU_H__

#include "../../game/ClientShellDLL/Menu.h"

class MenuControl;
class MenuOptionList;

enum ModernDisplayItem
{
	MODERNDISPLAY_MODE,			// ScreenWidth, ScreenHeight
	MODERNDISPLAY_WINDOW,		// Windowed, WindowMode
	MODERNDISPLAY_ANTIALIAS,	// Antialiasing
	MODERNDISPLAY_ANISOTROPIC,	// Anisotropic
	MODERNDISPLAY_LIMIT,		// FramerateLimit
	MODERNDISPLAY_VSYNC,		// VSync
	MODERNDISPLAY_FOV,			// c_FOV
	MODERNDISPLAY_HUDSCALE,		// HUDScale
	MODERNDISPLAY_CINEMATICS,	// RestrictCinematicsTo4x3
	NUM_MODERNDISPLAY_LISTS,
	MODERNDISPLAY_GAMMA = NUM_MODERNDISPLAY_LISTS,
	MODERNDISPLAY_TEST,
	MODERNDISPLAY_APPLY,
	MODERNDISPLAY_BACK,
	NUM_MODERNDISPLAY_ITEMS
};

#define MAX_MODERN_MODES	128

struct ModernMode
{
	DDWORD			m_nWidth;
	DDWORD			m_nHeight;
};

class ModernDisplayMenu : public Menu
{
	public:

						ModernDisplayMenu();
		virtual			~ModernDisplayMenu();

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);
		virtual void	Load();
		virtual void	Term();
		virtual void	Draw(HSURFACE hDest);
		virtual void	Update();
		virtual bool	OnKey(int nKey, bool bFirst);
		virtual void	Start();
		virtual bool	IsMouseOverItem();

	private:

		void			ReadModes();
		void			SetNewMode(bool bTest);
		void			Select(int nButton);
		MenuOptionList*	List(int nItem)		{return (MenuOptionList*)m_pItems[nItem];}

		MenuControl		*m_pItems[NUM_MODERNDISPLAY_ITEMS];
		int				m_nButton;
		ModernMode		m_Modes[MAX_MODERN_MODES];
		int				m_nModes;
};

// The kind of window and the antialiasing from before the last change, if
// the player does not keep the new mode.
void		ModernRestoreWindow();

#endif  // __MODERN_DISPLAYMENU_H__
