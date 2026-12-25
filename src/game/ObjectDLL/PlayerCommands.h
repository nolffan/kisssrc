// PlayerCommands.h -- the commands that a trigger can send to the player.
//
// object.lto 0x100f6890 to 0x100f7070. The words of the commands are in the
// retail binary. The other names are ours.

#ifndef __PLAYERCOMMANDS_H__
#define __PLAYERCOMMANDS_H__

class CPlayerObj;

class PlayerCommands
{
	public:

					~PlayerCommands()	{}

		// Gives false if the command is unknown, or if a word is missing.
		bool		Run(CPlayerObj *pPlayer, char *pText);				// 0x100f6890

	private:

		// These do nothing.
		bool		RestoreHealth(CPlayerObj *pPlayer);					// 0x100f6b30
		bool		RestoreWeapons(CPlayerObj *pPlayer);					// 0x100f6b30
		bool		RestoreItems(CPlayerObj *pPlayer);					// 0x100f6b30
		bool		RestoreArmor(CPlayerObj *pPlayer);					// 0x100f6b30
		bool		RestoreAmmo(CPlayerObj *pPlayer);					// 0x100f6b30

		bool		SetHealth(CPlayerObj *pPlayer, char **ppArgs);	// 0x100f6b00
		bool		GiveItem(CPlayerObj *pPlayer, char **ppArgs);	// 0x100f6b40
		bool		AddToScore(CPlayerObj *pPlayer, char **ppArgs);	// 0x100f6bc0
		bool		Invulnerable(CPlayerObj *pPlayer, char **ppArgs);	// 0x100f6bf0
		bool		Teleport(CPlayerObj *pPlayer, char **ppArgs);	// 0x100f6c50
		bool		AlignTorso(CPlayerObj *pPlayer, char **ppArgs);	// 0x100f6cd0
		bool		LookAt(CPlayerObj *pPlayer, char **ppArgs);	// 0x100f6d00
		bool		LookAtAngles(CPlayerObj *pPlayer, char **ppArgs);	// 0x100f6d70
		bool		Class(CPlayerObj *pPlayer, char **ppArgs);	// 0x100f6de0
		bool		Animate(CPlayerObj *pPlayer, char **ppArgs);	// 0x100f6ef0
		bool		Powerup(CPlayerObj *pPlayer, char **ppArgs);	// 0x100f6ff0
};

#endif  // __PLAYERCOMMANDS_H__
