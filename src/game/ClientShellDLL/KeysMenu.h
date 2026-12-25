// KeysMenu.h -- the menu of the keys.
//
// cshell.dll 0x2001ba90 to 0x2001ccb0. The names are ours.

#ifndef __KEYSMENU_H__
#define __KEYSMENU_H__

#include "KeysListBox.h"
#include "Menu.h"
#include "MenuControl.h"

class KeyBindings;
struct KeyAction;

#define MAX_KEY_INPUTS		8

enum KeysMenuItem
{
	KEYSMENU_BACK,
	NUM_KEYSMENU_ITEMS
};

// The size is 0xbb4.
class KeysMenu : public Menu
{
	public:

						KeysMenu();						// 0x2001ba90
		virtual			~KeysMenu();					// 0x2001bb50

		virtual void	Init(ClientDE *pClientDE, MenuMgr *pMenuMgr, DisplayMgr *pDisplay, Menu *pParent);	// 0x2001bbd0
		virtual void	Load();							// 0x2001bf70
		virtual void	Term();							// 0x2001c050
		virtual void	Draw(HSURFACE hDest);			// 0x2001c7c0
		virtual void	Update();						// 0x2001c8e0
		virtual bool	OnKey(int nKey, bool bFirst);	// 0x2001cbb0
		virtual void	Start();						// 0x2001ca10
		virtual bool	IsMouseOverItem();				// 0x2001c9a0

		void			GetTriggerText(KeyAction *pAction, char *pText, int nLen);	// 0x2001bc40
		void			FillList();						// 0x2001be20
		void			ReadBindings();					// 0x2001bf50
		void			Unbind();						// 0x2001c080: removes the keys of the selected action
		void			BindRange(DeviceInput *pInput);	// 0x2001c180: keeps the action for the other direction
		void			Bind(DeviceInput *pInput);		// 0x2001c4a0
		void			CheckInput();					// 0x2001c5e0: did the player use a key for the action?
		bool			StartInput();					// 0x2001ca30

		KeyBindings		*m_pBindings;			// +0x64
		MenuControl		m_Items[NUM_KEYSMENU_ITEMS];	// +0x68
		KeysListBox		m_List;					// +0x15c
		DeviceInput		m_Inputs[MAX_KEY_INPUTS];	// +0x4fc
		bool			m_bWait;				// +0xb5c: for the new key
		KeyItem			m_Key;					// +0xb60: a copy of the line that gets the key
		KeyItem			*m_pItem;				// +0xba8
		int				m_nButton;				// +0xbac: KEYSMENU_
		int				m_nFrames;				// +0xbb0: how many buffers must get the texts
};

#endif  // __KEYSMENU_H__
