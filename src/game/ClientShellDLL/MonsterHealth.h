// MonsterHealth.h -- the bars with the health of the monsters near the player.
//
// cshell.dll 0x200b8700 to 0x200b95d0. The names are ours.

#ifndef __MONSTERHEALTH_H__
#define __MONSTERHEALTH_H__

#include "ClientGlobals.h"

void	InitMonsterHealth();						// 0x200b8960
void	ReadMonsterHealth(HMESSAGEREAD hRead);		// 0x200b8c80
void	UpdateMonsterHealth(float fTime);			// 0x200b8d50
void	DrawMonsterHealth();						// 0x200b8dc0
void	TermMonsterHealth();						// 0x200b9340

#endif  // __MONSTERHEALTH_H__
