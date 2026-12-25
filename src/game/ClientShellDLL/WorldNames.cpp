// WorldNames.cpp -- the levels in which the player cannot save.
//
// cshell.dll 0x200c9c80 to 0x200c9d00. The names are ours.

#include "WorldNames.h"
#include "ClientGlobals.h"
#include <string.h>

static char	*s_pBossWorlds[] =				// 0x2011a908
{
	"worlds/realm1/r1m4c",
	"worlds/realm2/r2m4c",
	"worlds/realm3/r3m4b",
	"worlds/realm4/r4m4b",
	"worlds/realm5/r5m1b",
	"worlds\\realm1\\r1m4c",
	"worlds\\realm2\\r2m4c",
	"worlds\\realm3\\r3m4b",
	"worlds\\realm4\\r4m4b",
	"worlds\\realm5\\r5m1b",
	0
};

static char	*s_pEntryWorlds[] =				// 0x2011a934
{
	"worlds/realm1/r1m0",
	"worlds/realm2/r2m0",
	"worlds/realm3/r3m0",
	"worlds/realm4/r4m0",
	"worlds/realm5/r5m0",
	"worlds\\realm1\\r1m0",
	"worlds\\realm2\\r2m0",
	"worlds\\realm3\\r3m0",
	"worlds\\realm4\\r4m0",
	"worlds\\realm5\\r5m0",
	0
};


bool IsBossWorld(char *pWorld)
{
	for(char **ppName = s_pBossWorlds; *ppName; ppName++)
	{
		if(stricmp(*ppName, pWorld) == 0)
			return true;
	}
	return false;
}


bool IsEntryWorld(char *pWorld)
{
	for(char **ppName = s_pEntryWorlds; *ppName; ppName++)
	{
		if(stricmp(*ppName, pWorld) == 0)
			return true;
	}
	return false;
}
