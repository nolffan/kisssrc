// InputCommands.h -- the names of the commands of the keys, as autoexec.cfg has them. The index is the id of the command.
//
// object.lto 0x1014031c. No function of object.lto uses the table; cshell.dll does. (The name is ours.)
// It is not static: the compiler removes a static table that has no use. One file of each DLL has it.

#ifndef __INPUTCOMMANDS_H__
#define __INPUTCOMMANDS_H__

#define NUM_INPUT_COMMANDS	105

char g_InputCommands[NUM_INPUT_COMMANDS][32] =
{
	"Forward",					// 0x00
	"Backward",					// 0x01
	"Jump",						// 0x02
	"StrafeLeft",				// 0x03
	"StrafeRight",				// 0x04
	"SpecialMove",				// 0x05
	"",							// 0x06
	"",							// 0x07
	"",							// 0x08
	"",							// 0x09
	"",							// 0x0a
	"Slow",						// 0x0b
	"Strafe",					// 0x0c
	"Duck",						// 0x0d
	"MoveUp",					// 0x0e
	"",							// 0x0f
	"",							// 0x10
	"",							// 0x11
	"",							// 0x12
	"",							// 0x13
	"Left",						// 0x14
	"Right",					// 0x15
	"LookUp",					// 0x16
	"LookDown",					// 0x17
	"",							// 0x18
	"",							// 0x19
	"",							// 0x1a
	"",							// 0x1b
	"",							// 0x1c
	"",							// 0x1d
	"Quit",						// 0x1e
	"Fire",						// 0x1f
	"Use",						// 0x20
	"Pose",						// 0x21
	"",							// 0x22
	"",							// 0x23
	"",							// 0x24
	"",							// 0x25
	"",							// 0x26
	"",							// 0x27
	"WalkRunToggle",			// 0x28
	"Scoreboard",				// 0x29
	"MultiplayerMessage",		// 0x2a
	"",							// 0x2b
	"",							// 0x2c
	"",							// 0x2d
	"",							// 0x2e
	"",							// 0x2f
	"",							// 0x30
	"",							// 0x31
	"Weapon_1",					// 0x32
	"Weapon_2",					// 0x33
	"Weapon_3",					// 0x34
	"Weapon_4",					// 0x35
	"Weapon_5",					// 0x36
	"Weapon_6",					// 0x37
	"NextWeapon",				// 0x38
	"PrevWeapon",				// 0x39
	"UseJackInTheBox",			// 0x3a
	"UseHawkEyes",				// 0x3b
	"SaveGame",					// 0x3c
	"LoadGame",					// 0x3d
	"QuickSave",				// 0x3e
	"QuickLoad",				// 0x3f
	"Help",						// 0x40
	"UseRageOrb",				// 0x41
	"",							// 0x42
	"",							// 0x43
	"",							// 0x44
	"",							// 0x45
	"Toggle_Health_Display",	// 0x46
	"Toggle_Ammo_Display",		// 0x47
	"Toggle_Inventory_Display",	// 0x48
	"NextInv",					// 0x49
	"PrevInv",					// 0x4a
	"Use_Inventory_Item",		// 0x4b
	"Toggle_State_Display",		// 0x4c
	"Toggle_Weapons_Display",	// 0x4d
	"Toggle_Armor_Display",		// 0x4e
	"Toggle_Clue_Display",		// 0x4f
	"Toggle_Score_Display",		// 0x50
	"Toggle_Time_Display",		// 0x51
	"Toggle_Stats_Display",		// 0x52
	"",							// 0x53
	"",							// 0x54
	"",							// 0x55
	"IncreaseHudDisplayLevel",	// 0x56
	"DecreaseHudDisplayLevel",	// 0x57
	"UseCrystalBall",			// 0x58
	"",							// 0x59
	"NoClip",					// 0x5a
	"NoTarget",					// 0x5b
	"Spectator",				// 0x5c
	"Invuln",					// 0x5d
	"ChaseCam",					// 0x5e
	"Debug1",					// 0x5f
	"Debug2",					// 0x60
	"CyclePlayerClass",			// 0x61
	"GimmieGimmieGimmie",		// 0x62
	"CameraLock",				// 0x63
	"NextArmor",				// 0x64
	"PrevArmor",				// 0x65
	"NextMonster",				// 0x66
	"PrevMonster",				// 0x67
	"RestartLevel",				// 0x68
};

#endif  // __INPUTCOMMANDS_H__
