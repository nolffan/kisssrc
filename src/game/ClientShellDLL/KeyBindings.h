// KeyBindings.h -- the commands of the game, and the keys that start each command.
//
// cshell.dll 0x2000c870 to 0x2000d060. The names are ours.

#ifndef __KEYBINDINGS_H__
#define __KEYBINDINGS_H__

#include "ClientGlobals.h"
#include "LinkedList.h"

// One key, button or axis that starts a command. The size is 0xe8.
struct KeyTrigger
{
	int				m_nDevice;				// +0x00: DEVICETYPE_
	char			m_TriggerName[INPUTNAME_LEN];	// +0x04
	char			m_DeviceName[INPUTNAME_LEN];	// +0x68
	int				m_Unknowncc[7];
};

// A command. The size is 0x34.
struct KeyAction
{
	int				m_nCode;				// +0x00
	char			m_Name[MAX_ACTIONNAME_LEN];	// +0x04
	float			m_fRangeLow;			// +0x24
	float			m_fRangeHigh;			// +0x28
	LinkedList<KeyTrigger>	m_Triggers;		// +0x2c
};

int		CompareActions(KeyAction *p1, KeyAction *p2);	// 0x2000ccd0
inline int CompareItems(KeyAction *p1, KeyAction *p2)	{return CompareActions(p1, p2);}

// The size is 0xc.
class KeyBindings
{
	public:

						KeyBindings();					// 0x2000c870
						~KeyBindings();					// 0x2000c880

		void			SetClient(ClientDE *pClientDE);	// 0x2000c900
		KeyAction*		FindAction(int nCode);			// 0x2000c910
		void			AddActions(DeviceBinding *pBinding);		// 0x2000c930
		void			AddAllActions(DeviceBinding *pBindings);	// 0x2000c9f0
		void			AddTrigger(KeyAction *pAction, DeviceBinding *pBinding, int nDevice);	// 0x2000ca20
		void			AddTriggers(DeviceBinding *pBinding, int nDevice);		// 0x2000caa0
		void			AddAllTriggers(DeviceBinding *pBindings, int nDevice);	// 0x2000cae0
		void			Load();							// 0x2000cb10: from the engine
		void			DeleteTriggers(LinkedList<KeyTrigger> *pTriggers);		// 0x2000cba0
		void			Clear();						// 0x2000cbf0

		KeyAction*		GetFirstAction();				// 0x2000cc90: no function calls it
		KeyAction*		GetNextAction(KeyAction *pAction);	// 0x2000cca0: no function calls it

		KeyTrigger*		GetFirstTrigger(int nCode);		// 0x2000ccf0
		KeyTrigger*		GetNextTrigger(int nCode, KeyTrigger *pTrigger);	// 0x2000cdc0
		int				GetNumTriggers(int nCode);		// 0x2000cf10

		ClientDE		*m_pClientDE;			// +0x00
		LinkedList<KeyAction>	m_Actions;		// +0x04
};

#endif  // __KEYBINDINGS_H__
