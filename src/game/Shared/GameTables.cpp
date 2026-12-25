// GameTables.cpp -- the names of the types of game, the teams and the characters, and the
// values of the volumes.
//
// object.lto 0x1013fed4 to 0x1013ffc4 (data), cshell.dll 0x20118a18. The names are ours.

#include "GameEngine.h"
#include "GameTables.h"

char	*g_GameTypeNames[5] =				// 0x1013fed4
{
	"SinglePlayer",
	"Deathmatch",
	"Conquer",
	"Surgeon",
	"DeathTag",
};

char	*g_TeamNames[8] =					// 0x1013fee8, 0x20118a2c
{
	"Earth",
	"Wind",
	"Fire",
	"Water",
	"Alpha",
	"Beta",
	"Gamma",
	"Epsilon",
};

char	*g_CharacterNames[4] =				// 0x1013ff08, 0x20118a4c
{
	"Pablo",
	"Patrick",
	"Andy",
	"Gabe",
};

char	*g_CharacterLastNames[4] =			// 0x1013ff18, 0x20118a5c
{
	"Ramirez",
	"Scott",
	"Chang",
	"Gordo",
};

char	*g_CharacterTitles[4] =				// 0x1013ff28, 0x20118a6c
{
	"The Starbearer",
	"The Beast King",
	"The Celestial",
	"The Demon",
};

int		g_CharacterRealms[4] = {0, 1, 2, 3};	// 0x1013ff38: no code uses it
int		g_RealmCharacters[4] = {0, 1, 2, 3};	// 0x1013ff48

// 0x1013ff84: for each value of the property "Gravity" of a volume
float	g_VolumeGravity[8] = {0.0f, -300.0f, -600.0f, -1200.0f, -2400.0f, -3600.0f, -4800.0f, -6000.0f};

// 0x1013ffa4: for each value of the property "Friction" of a volume
float	g_VolumeFriction[8] = {0.0f, 0.1f, 0.2f, 0.35f, 0.45f, 0.55f, 0.75f, 1.0f};
