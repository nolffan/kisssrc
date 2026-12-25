// PlayerCommands.cpp -- the commands that a trigger can send to the player.
//
// object.lto 0x100f6890 to 0x100f7070. The words of the commands are in the
// retail binary. The other names are ours.

#include <stdlib.h>
#include <string.h>
#include "../Shared/MsgIds.h"
#include "ItemTypes.h"
#include "ObjectMessage.h"
#include "PlayerCommands.h"
#include "PlayerObj.h"
#include "TextUtil.h"

#define COMMAND_LEN		127
#define MAX_ARGS		32

#define HAS_ARG(i)		(ppArgs[i] && ppArgs[i][0])

enum
{
	PLAYERCMD_RESTOREHEALTH,
	PLAYERCMD_RESTOREWEAPONS,
	PLAYERCMD_RESTOREITEMS,
	PLAYERCMD_RESTOREARMOR,
	PLAYERCMD_RESTOREAMMO,
	PLAYERCMD_RESTOREPOSITION,
	PLAYERCMD_SETHEALTH,
	PLAYERCMD_GIVEITEM,
	PLAYERCMD_ADDTOSCORE,
	PLAYERCMD_INVULNERABLE,
	PLAYERCMD_TELEPORT,
	PLAYERCMD_ALIGNTORSO,
	PLAYERCMD_LOOKAT,
	PLAYERCMD_LOOKATANGLES,
	PLAYERCMD_CLASS,
	PLAYERCMD_ANIMATE,
	PLAYERCMD_POWERUP,
	NUM_PLAYERCMDS,
	PLAYERCMD_NONE
};

static char	*g_PlayerCommands[NUM_PLAYERCMDS] =		// 0x10148d00
{
	"RestoreHealth",
	"RestoreWeapons",
	"RestoreItems",
	"RestoreArmor",
	"RestoreAmmo",
	"RestorePosition",
	"SetHealth",
	"GiveItem",
	"AddToScore",
	"Invulnerable",
	"Teleport",
	"AlignTorso",
	"LookAt",
	"LookAtAngles",
	"Class",
	"Animate",
	"powerup"
};


static inline int FindCommand(char *pName)
{
	for(int i = 0; i < NUM_PLAYERCMDS; i++)
	{
		if(!stricmp(pName, g_PlayerCommands[i]))
			return i;
	}
	return PLAYERCMD_NONE;
}


bool PlayerCommands::Run(CPlayerObj *pPlayer, char *pText)
{
	if(!pPlayer)
		return false;

	char *args[MAX_ARGS];
	char text[COMMAND_LEN + 1];
	strncpy(text, pText, COMMAND_LEN - 1);
	text[COMMAND_LEN - 1] = 0;
	memset(args, 0, sizeof(args));
	ParseArgs(text, args);

	int nCommand = FindCommand(args[0]);
	if(nCommand == PLAYERCMD_NONE)
		return false;

	switch(nCommand)
	{
		case PLAYERCMD_RESTOREHEALTH:
			return RestoreHealth(pPlayer);
		case PLAYERCMD_RESTOREWEAPONS:
			return RestoreWeapons(pPlayer);
		case PLAYERCMD_RESTOREITEMS:
			return RestoreItems(pPlayer);
		case PLAYERCMD_RESTOREARMOR:
			return RestoreArmor(pPlayer);
		case PLAYERCMD_RESTOREAMMO:
			return RestoreAmmo(pPlayer);
		case PLAYERCMD_SETHEALTH:
			return SetHealth(pPlayer, args);
		case PLAYERCMD_GIVEITEM:
			return GiveItem(pPlayer, args);
		case PLAYERCMD_ADDTOSCORE:
			return AddToScore(pPlayer, args);
		case PLAYERCMD_INVULNERABLE:
			return Invulnerable(pPlayer, args);
		case PLAYERCMD_TELEPORT:
			return Teleport(pPlayer, args);
		case PLAYERCMD_ALIGNTORSO:
			return AlignTorso(pPlayer, args);
		case PLAYERCMD_LOOKAT:
			return LookAt(pPlayer, args);
		case PLAYERCMD_LOOKATANGLES:
			return LookAtAngles(pPlayer, args);
		case PLAYERCMD_CLASS:
			return Class(pPlayer, args);
		case PLAYERCMD_ANIMATE:
			return Animate(pPlayer, args);
		case PLAYERCMD_POWERUP:
			return Powerup(pPlayer, args);
	}
	return false;
}


bool PlayerCommands::SetHealth(CPlayerObj *pPlayer, char **ppArgs)
{
	if(HAS_ARG(1))
	{
		pPlayer->m_fHealth = (float)atof(ppArgs[1]);
		return true;
	}
	return false;
}


bool PlayerCommands::RestoreHealth(CPlayerObj *pPlayer)
{
	return true;
}


bool PlayerCommands::RestoreWeapons(CPlayerObj *pPlayer)
{
	return true;
}


bool PlayerCommands::RestoreItems(CPlayerObj *pPlayer)
{
	return true;
}


bool PlayerCommands::RestoreArmor(CPlayerObj *pPlayer)
{
	return true;
}


bool PlayerCommands::RestoreAmmo(CPlayerObj *pPlayer)
{
	return true;
}


bool PlayerCommands::GiveItem(CPlayerObj *pPlayer, char **ppArgs)
{
	if(HAS_ARG(1))
	{
		ItemType *pType = 0;
		for(int i = 0; i < NUM_ITEMS; i++)
		{
			pType = &g_ItemTypes[i];
			if(!stricmp(pType->m_pName, ppArgs[1]))
				break;
		}

		if(pType)
		{
			int nCount = 1;
			if(HAS_ARG(2))
				nCount = atoi(ppArgs[2]);
			pPlayer->GiveItem(pType->m_nID, nCount, true);
			return true;
		}
	}
	return false;
}


bool PlayerCommands::AddToScore(CPlayerObj *pPlayer, char **ppArgs)
{
	if(HAS_ARG(1))
	{
		pPlayer->AddKillScore(atoi(ppArgs[1]));
		return true;
	}
	return false;
}


bool PlayerCommands::Invulnerable(CPlayerObj *pPlayer, char **ppArgs)
{
	if(HAS_ARG(1))
	{
		if(!stricmp(ppArgs[1], "true"))
			pPlayer->m_bInvulnerable = true;
		else if(!stricmp(ppArgs[1], "false"))
			pPlayer->m_bInvulnerable = false;
		return true;
	}
	return false;
}


bool PlayerCommands::Teleport(CPlayerObj *pPlayer, char **ppArgs)
{
	if(HAS_ARG(1))
	{
		ObjectFinder finder;
		finder.m_hObject = 0;
		finder.Find(ppArgs[1]);
		if(finder.m_hObject)
		{
			DVector vPos;
			g_pServerDE->GetObjectPos(finder.m_hObject, &vPos);
			g_pServerDE->TeleportObject(pPlayer->m_hObject, &vPos);
			pPlayer->SendDirection();
			return true;
		}
	}
	return false;
}


bool PlayerCommands::AlignTorso(CPlayerObj *pPlayer, char **ppArgs)
{
	if(HAS_ARG(1))
	{
		pPlayer->SendYaw();
		return true;
	}
	return false;
}


bool PlayerCommands::LookAt(CPlayerObj *pPlayer, char **ppArgs)
{
	if(HAS_ARG(1))
	{
		ObjectFinder finder;
		finder.m_hObject = 0;
		finder.Find(ppArgs[1]);
		if(finder.m_hObject)
		{
			DVector vPos;
			g_pServerDE->GetObjectPos(finder.m_hObject, &vPos);
			pPlayer->LookAt(&vPos, true);
			return true;
		}
	}
	return false;
}


bool PlayerCommands::LookAtAngles(CPlayerObj *pPlayer, char **ppArgs)
{
	if(HAS_ARG(1) && HAS_ARG(2))
	{
		float fPitch = (float)atof(ppArgs[1]) * (MATH_PI / 180.0f);
		float fYaw = (float)atof(ppArgs[2]) * (MATH_PI / 180.0f);
		pPlayer->SendAngles(fPitch, fYaw, 0.0f, false);
		return true;
	}
	return false;
}


bool PlayerCommands::Class(CPlayerObj *pPlayer, char **ppArgs)
{
	if(HAS_ARG(1))
	{
		if(!stricmp(ppArgs[1], "starbearer"))
			pPlayer->SetCharacter(0);
		else if(!stricmp(ppArgs[1], "beastking"))
			pPlayer->SetCharacter(1);
		else if(!stricmp(ppArgs[1], "celestial"))
			pPlayer->SetCharacter(2);
		else if(!stricmp(ppArgs[1], "demon"))
			pPlayer->SetCharacter(3);
		return true;
	}
	return false;
}


// "Animate <animation> <seconds> [loop]"
bool PlayerCommands::Animate(CPlayerObj *pPlayer, char **ppArgs)
{
	if(HAS_ARG(1) && HAS_ARG(2))
	{
		bool bLoop = false;
		if(ppArgs[3])
		{
			if(stricmp(ppArgs[3], "loop"))
				return false;
			bLoop = true;
		}

		if(pPlayer && pPlayer->m_pAnims)
		{
			float fTime = (float)atof(ppArgs[2]);
			pPlayer->m_pAnims->m_fUnknown0c = g_pServerDE->GetTime() + fTime;
			int nBody = pPlayer->m_pAnims->FindAnim(pPlayer, ppArgs[1], 1);
			int nTorso = pPlayer->m_pAnims->FindAnim(pPlayer, ppArgs[1], 0);
			pPlayer->m_pAnims->PlayBody(pPlayer, nBody, bLoop, true);
			pPlayer->m_pAnims->PlayTorso(pPlayer, nTorso, bLoop, true, true);
			return true;
		}
	}
	return false;
}


bool PlayerCommands::Powerup(CPlayerObj *pPlayer, char **ppArgs)
{
	ObjectMessage msg(0);
	msg.WriteObject(pPlayer->m_hObject);
	msg.WriteByte(0x35);
	msg.SendToAll(MID_SFX);
	return true;
}
