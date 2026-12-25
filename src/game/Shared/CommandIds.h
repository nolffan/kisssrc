// CommandIds.h -- the console commands that cshell.dll sends to object.lto.
//
// The IDs come from the table that object.lto 0x100fba60 fills. The names are
// from the commands of cshell.dll and from the text that the functions print.

#ifndef __COMMANDIDS_H__
#define __COMMANDIDS_H__

enum
{
	CMD_ELDERJUMP				= 0x00,
	CMD_AVATARJUMP				= 0x01,
	CMD_ELDERRUN				= 0x02,
	CMD_AVATARRUN				= 0x03,
	CMD_ELDERWALK				= 0x04,
	CMD_AVATARWALK				= 0x05,
	CMD_UNKNOWN06				= 0x06,		// no function: fallmin or fallmax
	CMD_UNKNOWN07				= 0x07,		// no function: fallmin or fallmax
	CMD_GAUNTLETS				= 0x08,
	CMD_BOOTS					= 0x09,
	CMD_BELT					= 0x0a,
	CMD_BREASTPLATE				= 0x0b,
	CMD_SHOULDERS				= 0x0c,
	CMD_MASK					= 0x0d,
	CMD_AUTORESPAWN				= 0x0e,
	CMD_TIMELIMIT				= 0x0f,
	CMD_FRAGLIMIT				= 0x10,
	CMD_TEAMPLAY				= 0x11,
	CMD_HAND2HAND				= 0x12,
	CMD_GAMETYPE				= 0x13,
	CMD_RESPAWNMODE				= 0x14,
	CMD_RESPAWNTYPE				= 0x15,
	CMD_SUICIDEPENALTY			= 0x16,
	CMD_FRIENDLYKILLPENALTY		= 0x17,
	CMD_ALLOWFOVCHANGE			= 0x18,
	CMD_CHARACTERSELECTION		= 0x19,
	CMD_CHARACTERCHANGE			= 0x1a,
	CMD_UNKNOWN1B				= 0x1b,		// no function
	CMD_UNKNOWN1C				= 0x1c,		// no function
	CMD_PLAYERCOLOR				= 0x1d,
	CMD_PLAYERBRIGHTNESS		= 0x1e,
	CMD_PLAYERNAME				= 0x1f,
	CMD_PLAYERTITLE				= 0x20,
	CMD_PLAYERTEAM				= 0x21,
	CMD_KILL					= 0x25,
	CMD_KEEPITEMS				= 0x26,
	CMD_NEXTMONSTER				= 0x28,
	CMD_PREVMONSTER				= 0x29,
	CMD_AIDEBUG					= 0x2a,
	CMD_CHASECAM				= 0x2b,
	CMD_UNKNOWN2C				= 0x2c,		// only goes back to the client
	CMD_UNKNOWN2D				= 0x2d,		// only goes back to the client
	CMD_FREEAMMO				= 0x2e,
	CMD_GIMME					= 0x2f,
	CMD_LEVELVAR				= 0x30,
	CMD_NEXTPLAYERCLASS			= 0x31,
	CMD_GIVE					= 0x32,
	CMD_FORCE					= 0x33,
	CMD_LISTITEMS				= 0x34,
	CMD_EXITLEVEL				= 0x35,
	CMD_EXITQUEST				= 0x36,
	CMD_DAMAGEBARS				= 0x37,
	CMD_SKILL					= 0x38,
	CMD_NEXTARMOR				= 0x39,
	CMD_PREVARMOR				= 0x3a,
	NUM_COMMANDS				= 0x3b
};

#endif  // __COMMANDIDS_H__
