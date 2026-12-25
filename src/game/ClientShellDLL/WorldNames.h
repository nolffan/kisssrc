// WorldNames.h -- the levels in which the player cannot save.
//
// The code is in cshell.dll at 0x200c9c80 and at 0x200c9cc0. The names are ours.

#ifndef __WORLDNAMES_H__
#define __WORLDNAMES_H__

bool		IsBossWorld(char *pWorld);				// 0x200c9c80: r1m4c, r2m4c, ...
bool		IsEntryWorld(char *pWorld);				// 0x200c9cc0: r1m0, r2m0, ...

#endif  // __WORLDNAMES_H__
