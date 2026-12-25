// ActionNames.cpp -- the actions that a key or an axis can start.
//
// cshell.dll 0x20118c88 to 0x20119cf0 (data). The names are ours.

#include "ActionNames.h"

char	g_ActionNames[NUM_ACTIONS][MAX_ACTION_NAME] =
{
	"Forward",	// 0
	"Backward",
	"Jump",
	"StrafeLeft",
	"StrafeRight",
	"SpecialMove",	// 5
	"",
	"",
	"",
	"",
	"",	// 10
	"Slow",
	"Strafe",
	"Duck",
	"MoveUp",
	"",	// 15
	"",
	"",
	"",
	"",
	"Left",	// 20
	"Right",
	"LookUp",
	"LookDown",
	"",
	"",	// 25
	"",
	"",
	"",
	"",
	"Quit",	// 30
	"Fire",
	"Use",
	"Pose",
	"",
	"",	// 35
	"",
	"",
	"",
	"",
	"WalkRunToggle",	// 40
	"Scoreboard",
	"MultiplayerMessage",
	"",
	"",
	"",	// 45
	"",
	"",
	"",
	"",
	"Weapon_1",	// 50
	"Weapon_2",
	"Weapon_3",
	"Weapon_4",
	"Weapon_5",
	"Weapon_6",	// 55
	"NextWeapon",
	"PrevWeapon",
	"UseJackInTheBox",
	"UseHawkEyes",
	"SaveGame",	// 60
	"LoadGame",
	"QuickSave",
	"QuickLoad",
	"Help",
	"UseRageOrb",	// 65
	"",
	"",
	"",
	"",
	"Toggle_Health_Display",	// 70
	"Toggle_Ammo_Display",
	"Toggle_Inventory_Display",
	"NextInv",
	"PrevInv",
	"Use_Inventory_Item",	// 75
	"Toggle_State_Display",
	"Toggle_Weapons_Display",
	"Toggle_Armor_Display",
	"Toggle_Clue_Display",
	"Toggle_Score_Display",	// 80
	"Toggle_Time_Display",
	"Toggle_Stats_Display",
	"",
	"",
	"",	// 85
	"IncreaseHudDisplayLevel",
	"DecreaseHudDisplayLevel",
	"UseCrystalBall",
	"",
	"NoClip",	// 90
	"NoTarget",
	"Spectator",
	"Invuln",
	"ChaseCam",
	"Debug1",	// 95
	"Debug2",
	"CyclePlayerClass",
	"GimmieGimmieGimmie",
	"CameraLock",
	"NextArmor",	// 100
	"PrevArmor",
	"NextMonster",
	"PrevMonster",
	"RestartLevel",
};

int		g_nActionTexts[NUM_ACTIONS] =
{
	430, 431, 432, 433, 434, 435, 436, 436, 436, 436,
	440, 437, 438, 439, 441, 436, 436, 436, 436, 436,
	442, 443, 444, 445, 436, 436, 436, 436, 436, 436,
	446, 447, 448, 449, 436, 436, 436, 436, 436, 436,
	450, 451, 607, 0, 0, 0, 0, 0, 0, 0,
	452, 453, 454, 455, 456, 457, 458, 459, 460, 461,
	462, 463, 464, 465, 466, 655, 0, 0, 0, 0,
	467, 468, 469, 470, 471, 472, 473, 474, 475, 476,
	477, 478, 479, 0, 0, 0, 480, 481, 595, 0,
	482, 483, 484, 485, 486, 487, 488, 489, 490, 491,
	492, 493, 550, 551, 552,
};

int		g_nActionFlags[NUM_ACTIONS] =
{
	3, 3, 2, 3, 3, 2, 0, 0, 0, 0,
	0, 2, 2, 3, 3, 0, 0, 0, 0, 0,
	11, 11, 3, 3, 0, 0, 0, 0, 0, 0,
	2, 2, 2, 2, 0, 0, 0, 0, 0, 0,
	2, 2, 2, 0, 0, 0, 0, 0, 0, 0,
	2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
	2, 2, 2, 2, 2, 2, 0, 0, 0, 0,
	2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
	2, 2, 2, 0, 0, 0, 2, 2, 2, 0,
	2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
	2, 2, 2, 2, 2,
};
