// JoystickMenu.h -- the settings of the joystick, and the actions of its parts.
//
// cshell.dll 0x20019440 to 0x2001ba90. The names are ours.

#ifndef __JOYSTICKMENU_H__
#define __JOYSTICKMENU_H__

#include "Menu.h"
#include "ClientGlobals.h"

class MenuFont;
class MenuOptionList;
typedef void	(*OptionChangeFn)(MenuOptionList *pList);

// A command of the console, with the arguments of printf.
void	RunCommand(char *pFormat, ...);			// 0x20019440

// The number of an action, or NUM_ACTIONS.
int		FindAction(char *pName);				// 0x20019530

// The options are the actions that have one of the flags.
void	FillActionList(MenuOptionList *pList, OptionChangeFn pfnChange, int nFlags);	// 0x2001a050

class MenuControl;

enum JoystickMenuItem
{
	JOYMENU_DEADZONE,		// c_JoyDeadZone
	JOYMENU_SENSITIVITY,		// c_JoySensitivity
	JOYMENU_YAXISLOW,
	JOYMENU_YAXISHIGH,
	JOYMENU_XAXISLOW,
	JOYMENU_XAXISHIGH,
	JOYMENU_BUTTON0,
	JOYMENU_BUTTON1,
	JOYMENU_BUTTON2,
	JOYMENU_BUTTON3,
	JOYMENU_SLIDER0,
	JOYMENU_SLIDER1,
	JOYMENU_POVUP,
	JOYMENU_POVDOWN,
	JOYMENU_POVLEFT,
	JOYMENU_POVRIGHT,
	JOYMENU_BACK,
	NUM_JOYMENU_ITEMS
};

// The size is 0xb4.
class JoystickMenu : public Menu
{
	public:

						JoystickMenu();				// 0x2001a220
		virtual			~JoystickMenu();			// 0x2001a280

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x2001a2d0
		virtual void	Load();							// 0x2001a320
		virtual void	Term();							// 0x2001b090
		virtual void	Draw(HSURFACE hDest);			// 0x2001b1e0
		virtual void	Update();						// 0x2001b220
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x2001b3e0
		virtual void	Start();						// 0x2001b510
		virtual bool	IsMouseOverItem();				// 0x2001b2f0
		virtual void	Apply();						// 0x2001ba80

		MenuOptionList*	GetList(int nItem);				// 0x2001a200: 0 for an item that does not exist

		bool			OnListKey(int nKey, bool bFirst);	// 0x2001b350
		void			OnSliderKey(int nKey, bool bFirst);	// 0x2001b3a0

		void			SetBindings();					// 0x2001b0e0: from the lists to the engine
		void			ReadBindings();					// 0x2001b8d0

		// Shows the action that the engine has for a part of the joystick.
		bool			SelectAxisAction(MenuOptionList *pList, DeviceBinding *pBindings, char *pName, bool bHigh);	// 0x2001b530
		bool			SelectAction(MenuOptionList *pList, DeviceBinding *pBindings, char *pName);		// 0x2001b650
		bool			SelectAction2(MenuOptionList *pList, DeviceBinding *pBindings, char *pName);	// 0x2001b710: the same, but nothing uses it
		bool			SelectRangeAction(MenuOptionList *pList, DeviceBinding *pBindings, char *pName, float fLow, float fHigh);	// 0x2001b7d0

		MenuControl		*m_pItems[NUM_JOYMENU_ITEMS];	// +0x64
		MenuFont		*m_pFont;				// +0xa8
		MenuFont		*m_pBoldFont;			// +0xac
		int				m_nButton;				// +0xb0
};

#endif  // __JOYSTICKMENU_H__
