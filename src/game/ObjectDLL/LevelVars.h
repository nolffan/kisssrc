// LevelVars.h -- the variables of the level: a name and a number.
//
// object.lto 0x1003e620 to 0x1003ed50. The names are ours.

#ifndef __LEVELVARS_H__
#define __LEVELVARS_H__

#include "cpp_server_de.h"

float	GetLevelVar(char *pName);									// 0x1003e720
DBOOL	IsLevelVarInRange(char *pName, float fLow, float fHigh);	// 0x1003e7f0

#endif  // __LEVELVARS_H__
