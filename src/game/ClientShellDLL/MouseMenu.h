// MouseMenu.h -- the settings of the mouse.
//
// cshell.dll 0x20024650 to 0x20025660. The names are ours.

#ifndef __MOUSEMENU_H__
#define __MOUSEMENU_H__

#include "Menu.h"
#include "ClientGlobals.h"

class MenuFont;
class MenuOptionList;

class MenuControl;

enum MouseMenuItem
{
	MOUSEMENU_SENSITIVITY,		// c_MouseSensitivity
	MOUSEMENU_INPUTRATE,		// InputRate
	MOUSEMENU_INVERT,		// c_MouseInvert
	MOUSEMENU_LOOK,		// c_MouseLook
	MOUSEMENU_WHEELUP,
	MOUSEMENU_WHEELDOWN,
	MOUSEMENU_BACK,
	NUM_MOUSEMENU_ITEMS
};

// The size is 0x8c.
class MouseMenu : public Menu
{
	public:

						MouseMenu();				// 0x20024840
		virtual			~MouseMenu();			// 0x200248a0

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x200248f0
		virtual void	Load();							// 0x20024940
		virtual void	Term();							// 0x200250b0
		virtual void	Draw(HSURFACE hDest);			// 0x20025110
		virtual void	Update();						// 0x20025150
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x20025370
		virtual void	Start();						// 0x200254b0
		virtual bool	IsMouseOverItem();				// 0x20025220

		void			OnSliderKey(int nKey, bool bFirst);	// 0x20025280
		void			OnCheckBoxKey(int nKey, bool bFirst);	// 0x200252c0
		bool			OnListKey(int nKey, bool bFirst);	// 0x20025320

		bool			SelectAction(MenuOptionList *pList, DeviceBinding *pBindings, char *pName, bool bHigh);	// 0x200254f0
		void			ReadBindings();					// 0x20025610: show the actions of the wheel

		MenuControl		*m_pItems[NUM_MOUSEMENU_ITEMS];	// +0x64
		MenuFont		*m_pFont;				// +0x80
		MenuFont		*m_pBoldFont;			// +0x84
		int				m_nButton;				// +0x88
};

#endif  // __MOUSEMENU_H__
