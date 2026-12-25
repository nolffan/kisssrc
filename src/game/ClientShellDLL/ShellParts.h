// ShellParts.h -- the parts that the client shell uses.

#ifndef __SHELLPARTS_H__
#define __SHELLPARTS_H__

#include "ClientGlobals.h"
#include "ClientObject.h"
#include "ClientWeapon.h"
#include "WeaponMgr.h"
#include "HudMgr.h"
#include "HudItems.h"
#include "MenuMgr.h"
#include "SceneMove.h"

#ifndef __SFXMGR_H__
void	CreateSfx(ObjectRef object, HMESSAGEREAD hMessage);			// 0x20080020
void	OnSfxMessage(HMESSAGEREAD hMessage);						// 0x20080080
void	TermEffects();												// 0x200800f0
void	UpdateEffects();											// 0x20080120
void	OnSfxObjectRemove(ObjectRef object, bool bKeepItems);		// 0x20080180
void	ClearEffects();												// 0x20080260
#endif

#endif  // __SHELLPARTS_H__
