// ActionNames.h -- the actions that a key or an axis can start.
//
// cshell.dll 0x20118c88 to 0x20119cf0 (data). The names are ours.

#ifndef __ACTIONNAMES_H__
#define __ACTIONNAMES_H__

#define NUM_ACTIONS			105
#define MAX_ACTION_NAME		32

#define ACTION_AXIS			0x01	// an axis of the joystick can start it
#define ACTION_BUTTON		0x02	// a button can start it
#define ACTION_SLIDER		0x08	// a slider of the joystick can start it

extern char		g_InputCommands[NUM_ACTIONS][MAX_ACTION_NAME];	// 0x20118c88: InputCommands.h. The index is the number of the action.
extern int		g_nActionTexts[NUM_ACTIONS];	// 0x201199a8: the string for the player
extern int		g_nActionFlags[NUM_ACTIONS];	// 0x20119b4c: ACTION_

// The groups of the actions in the menu of the keys.
#define NUM_ACTION_GROUPS	7
#define ACTIONGROUP_CHEAT	0x01	// only if the setting for the developers is on
#define ACTIONGROUP_HIDDEN	0x40

struct ActionGroup
{
	int			m_nText;			// +0x00: in the string table
	int			m_nFlag;			// +0x04: in g_nActionGroups
	int			m_nCheats;			// +0x08: 1 = only if the setting for the developers is on
};

extern int			g_nActionGroups[NUM_ACTIONS];		// 0x20119cf0
extern ActionGroup	g_ActionGroups[NUM_ACTION_GROUPS];	// 0x20119e98

#endif  // __ACTIONNAMES_H__
