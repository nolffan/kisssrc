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

extern char		g_ActionNames[NUM_ACTIONS][MAX_ACTION_NAME];	// 0x20118c88: the index is the number of the action
extern int		g_nActionTexts[NUM_ACTIONS];	// 0x201199a8: the string for the player
extern int		g_nActionFlags[NUM_ACTIONS];	// 0x20119b4c: ACTION_

#endif  // __ACTIONNAMES_H__
