// OtherParts.h -- the parts that the menus use.

#ifndef __OTHERPARTS_H__
#define __OTHERPARTS_H__

#include "ClientGlobals.h"
#include "ClientData.h"
#include "GameInfo.h"
#include "CameraSway.h"
#include "HudMgr.h"
#include "WeaponMgr.h"
#include "SoundStart.h"
#include "NetClient.h"
#include "PlayerView.h"
#include "ConsoleCommands.h"

// The picture of a level, or the picture of the title.
HSURFACE	LoadLevelPicture(char *pWorld);			// 0x200ad7b0

// The names of the services in the string table: 4 items.
extern int			g_nServiceTexts[];	// 0x201169d0

#endif  // __OTHERPARTS_H__
