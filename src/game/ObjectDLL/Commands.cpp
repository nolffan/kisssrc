// Commands.cpp -- the console commands that cshell.dll sends to the server.
//
// object.lto 0x100f9670 to 0x100fbdf0. The names of the functions are ours.

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CommandIds.h"
#include "LevelStats.h"
#include "MsgIds.h"
#include "CharMgr.h"
#include "Damage.h"
#include "ExitTrigger.h"
#include "IndexFile.h"
#include "Inventory.h"
#include "ItemTypes.h"
#include "ObjectMessage.h"
#include "PlayerCamera.h"
#include "PlayerObj.h"
#include "Print.h"
#include "Random.h"
#include "ServerShell.h"
#include "TextUtil.h"

extern ServerDE	*g_pServerDE;

// The velocities of the players. An elder is a player with the armor for it.
extern float	g_fAvatarJumpVel;			// 0x101488f8
extern float	g_fAvatarRunVel;			// 0x101488fc
extern float	g_fAvatarWalkVel;			// 0x10148900
extern float	g_fElderJumpVel;			// 0x10148918
extern float	g_fElderRunVel;				// 0x1014891c
extern float	g_fElderWalkVel;			// 0x10148920

extern bool		g_bFreeAmmo;				// 0x10156784

float	GetLevelVar(char *pName);					// 0x1003e720
void	SetLevelVar(char *pName, float fValue);		// 0x1003e350
bool	ParseFloat(char *pText, float *pValue);		// 0x10103b20
int		GetDamageBars();							// 0x100ea690
void	SetDamageBars(int nMode);					// 0x100ea670
void	SetUnknown1016da90(bool bValue);			// 0x100fcbd0
bool	GetUnknown1016da90();						// 0x100fcbe0

typedef void (*CommandFn)(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue);

enum
{
	COMMAND_CHEAT			= 0x01,		// only for a client with CIF_CHEAT
	COMMAND_SINGLEPLAYER	= 0x02,
	COMMAND_MULTIPLAYER		= 0x04,
	COMMAND_FLOAT			= 0x08,		// what follows in the message
	COMMAND_BYTE			= 0x10,
	COMMAND_STRING			= 0x20,
	COMMAND_WORD			= 0x40		// goes to the function as the float
};

#define NO_VALUE		255
#define NO_PENALTY		999999.0f
#define MAX_COMMAND_TEXT	256
#define MAX_COMMAND_ARGS	100

static DBYTE		s_bPrint = 1;						// 0x1014a508
static DDWORD		s_CommandFlags[NUM_COMMANDS];		// 0x1016d8a0
static CommandFn	s_Commands[NUM_COMMANDS];			// 0x1016d98c


static void CommandPrint(char *pFormat, ...)
{
	static char s_Text[256];		// 0x1016d7a0

	if(s_bPrint)
	{
		va_list args;
		va_start(args, pFormat);
		_vsnprintf(s_Text, 255, pFormat, args);
		va_end(args);
		g_pServerDE->CPrint(s_Text);
	}
}


static void CommandPrintClient(HCLIENT hClient, char *pFormat, ...)
{
	static char s_Text[256];		// 0x1016d6a0

	if(s_bPrint)
	{
		va_list args;
		va_start(args, pFormat);
		_vsnprintf(s_Text, 255, pFormat, args);
		va_end(args);
		PrintClient(hClient, s_Text);
	}
}


static void ConfirmCommand(HCLIENT hClient, DBYTE nCommand)
{
	ObjectMessage msg(0);
	msg.WriteByte(nCommand);
	msg.SendToClient(hClient, MID_CONFIRM_COMMAND);
}


static void CommandElderJump(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	if(fValue == -1.0f)
	{
		CommandPrint("USAGE: ejump [velocity]");
		CommandPrint("Current Elder jump velocity = %.2f", g_fElderJumpVel);
		return;
	}

	if(fValue <= 0.0f)
	{
#ifdef KISSSRC_MODERN
		CommandPrint("%.2f is not a valid jump velocity.", fValue);
#else
		CommandPrint("%.2f is not a valid jump velocity.");
#endif
		return;
	}

	g_fElderJumpVel = fValue;

	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
	while(hObject)
	{
		HOBJECT hPlayer = hObject;
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer && pPlayer->HasArmor(ITEM_BOOTS) == true)
			pPlayer->SetJumpVel(fValue);
		hObject = g_pCharMgr->GetNext(CHAR_PLAYER);
	}

	CommandPrint("Elder jump velocity set to %.2f.", g_fElderJumpVel);
}


static void CommandAvatarJump(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	if(fValue == -1.0f)
	{
		CommandPrint("USAGE: ajump [velocity]");
		CommandPrint("Current avatar jump velocity = %.2f", g_fAvatarJumpVel);
		return;
	}

	if(fValue <= 0.0f)
	{
#ifdef KISSSRC_MODERN
		CommandPrint("%.2f is not a valid jump velocity.", fValue);
#else
		CommandPrint("%.2f is not a valid jump velocity.");
#endif
		return;
	}

	g_fAvatarJumpVel = fValue;

	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
	while(hObject)
	{
		HOBJECT hPlayer = hObject;
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer && !pPlayer->HasArmor(ITEM_BOOTS))
			pPlayer->SetJumpVel(fValue);
		hObject = g_pCharMgr->GetNext(CHAR_PLAYER);
	}

	CommandPrint("Avatar jump velocity set to %.2f.", g_fAvatarJumpVel);
}


static void CommandElderRun(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	if(fValue == -1.0f)
	{
		CommandPrint("USAGE: erun [velocity]");
		CommandPrint("Current Elder run velocity = %.2f", g_fElderRunVel);
		return;
	}

	if(fValue <= 0.0f)
	{
#ifdef KISSSRC_MODERN
		CommandPrint("%.2f is not a valid run velocity.", fValue);
#else
		CommandPrint("%.2f is not a valid run velocity.");
#endif
		return;
	}

	g_fElderRunVel = fValue;

	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
	while(hObject)
	{
		HOBJECT hPlayer = hObject;
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer && pPlayer->HasArmor(ITEM_BELT) == true)
			pPlayer->SetRunVel(fValue);
		hObject = g_pCharMgr->GetNext(CHAR_PLAYER);
	}

	CommandPrint("Elder run velocity set to %.2f.", g_fElderRunVel);
}


static void CommandAvatarRun(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	if(fValue == -1.0f)
	{
		CommandPrint("USAGE: arun [velocity]");
		CommandPrint("Current avatar run velocity = %.2f", g_fAvatarRunVel);
		return;
	}

	if(fValue <= 0.0f)
	{
#ifdef KISSSRC_MODERN
		CommandPrint("%.2f is not a valid run velocity.", fValue);
#else
		CommandPrint("%.2f is not a valid run velocity.");
#endif
		return;
	}

	g_fAvatarRunVel = fValue;

	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
	while(hObject)
	{
		HOBJECT hPlayer = hObject;
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer && !pPlayer->HasArmor(ITEM_BELT))
			pPlayer->SetRunVel(fValue);
		hObject = g_pCharMgr->GetNext(CHAR_PLAYER);
	}

	CommandPrint("Avatar run velocity set to %.2f.", g_fAvatarRunVel);
}


static void CommandElderWalk(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	if(fValue == -1.0f)
	{
		CommandPrint("USAGE: ewalk [velocity]");
		CommandPrint("Current Elder walk velocity = %.2f", g_fElderWalkVel);
		return;
	}

	if(fValue <= 0.0f)
	{
#ifdef KISSSRC_MODERN
		CommandPrint("%.2f is not a valid walk velocity.", fValue);
#else
		CommandPrint("%.2f is not a valid walk velocity.");
#endif
		return;
	}

	g_fElderWalkVel = fValue;

	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
	while(hObject)
	{
		HOBJECT hPlayer = hObject;
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer && pPlayer->HasArmor(ITEM_BELT) == true)
			pPlayer->SetWalkVel(fValue);
		hObject = g_pCharMgr->GetNext(CHAR_PLAYER);
	}

	CommandPrint("Elder walk velocity set to %.2f.", g_fElderWalkVel);
}


static void CommandAvatarWalk(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	if(fValue == -1.0f)
	{
		CommandPrint("USAGE: awalk [velocity]");
		CommandPrint("Current avatar walk velocity = %.2f", g_fAvatarWalkVel);
		return;
	}

	if(fValue <= 0.0f)
	{
#ifdef KISSSRC_MODERN
		CommandPrint("%.2f is not a valid walk velocity.", fValue);
#else
		CommandPrint("%.2f is not a valid walk velocity.");
#endif
		return;
	}

	g_fAvatarWalkVel = fValue;

	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
	while(hObject)
	{
		HOBJECT hPlayer = hObject;
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer && !pPlayer->HasArmor(ITEM_BELT))
			pPlayer->SetWalkVel(fValue);
		hObject = g_pCharMgr->GetNext(CHAR_PLAYER);
	}

	CommandPrint("Avatar walk velocity set to %.2f.", g_fAvatarWalkVel);
}


static void CommandNextMonster(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(pPlayer)
		pPlayer->m_pCamera->NextMonster(hClient);
}


static void CommandPrevMonster(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(pPlayer)
		pPlayer->m_pCamera->PrevMonster(hClient);
}


static void CommandAIDebug(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	if(!GetUnknown1016da90())
	{
		SetUnknown1016da90(true);
		ConsolePrintf("AI debugging ON.");
	}
	else
	{
		SetUnknown1016da90(false);
		ConsolePrintf("AI debugging OFF.");
	}
}


static void CommandChaseCam(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(pPlayer)
		pPlayer->m_pCamera->NextView(hClient);
}


static void CommandAutoRespawn(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	if(!pInfo)
		return;

	if(nValue != 1 && nValue != 0)
	{
		CommandPrint("AutoRespawn = %i", pInfo->IsAutoRespawn());
	}
	else
	{
		pInfo->m_bAutoRespawn = nValue;
		CommandPrint("AutoRespawn set to %i.", nValue);
	}
}


static void CommandTimeLimit(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	if(!pInfo)
		return;

	if(fValue < 0.0f)
		CommandPrint("TimeLimit = %.1f", pInfo->m_fTimeLimit);
	else
	{
		pInfo->m_fTimeLimit = fValue;
		CommandPrint("TimeLimit set to %.1f.", fValue);
	}
}


static void CommandFragLimit(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	if(!pInfo)
		return;

	if(fValue < 0.0f)
		CommandPrint("FragLimit = %i", pInfo->m_nFragLimit);
	else
	{
		int nLimit = (int)fValue;
		if(nLimit < 0)
			nLimit = 0;
		pInfo->m_nFragLimit = nLimit;
		CommandPrint("FragLimit set to %i.", nLimit);
	}
}


static void CommandTeamplay(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	if(!pInfo)
		return;

	if(nValue == NO_VALUE)
		CommandPrint("Teamplay = %i", pInfo->m_nTeams);
	else
	{
		int nNew = nValue;
		if(nNew < 0 || nNew > 3)
			nNew = 0;
		pInfo->m_nTeams = nNew;
#ifdef KISSSRC_MODERN
		CommandPrint("Teamplay set to %i.", nNew);
#else
		CommandPrint("Teamplay set to %i.", nValue);
#endif
	}
}


static void CommandGameType(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	if(!pInfo)
		return;

	if(nValue == NO_VALUE)
		CommandPrint("GameType = %i", pInfo->m_nType);
	else
		CommandPrint("GameType set to %i. This will take effect when the next level starts.", nValue);
}


static void CommandRespawnMode(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	if(!pInfo)
		return;

	if(nValue == NO_VALUE)
		CommandPrint("RespawnMode = %i", pInfo->m_nRespawnMode);
	else
	{
		int nNew = nValue;
		if(nNew < 0 || nNew > 2)
			nNew = 0;
		pInfo->m_nRespawnMode = nNew;
#ifdef KISSSRC_MODERN
		CommandPrint("RespawnMode set to %i.", nNew);
#else
		CommandPrint("RespawnMode set to %i.", nValue);
#endif
	}
}


static void CommandRespawnType(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	if(!pInfo)
		return;

	if(nValue == NO_VALUE)
		CommandPrint("RespawnType = %i", pInfo->m_nRespawnType);
	else
	{
		int nNew = nValue;
		if(nNew < 0 || nNew > 5)
			nNew = 0;
		pInfo->m_nRespawnType = nNew;
#ifdef KISSSRC_MODERN
		CommandPrint("RespawnType set to %i.", nNew);
#else
		CommandPrint("RespawnType set to %i.", nValue);
#endif
	}
}


static void CommandSuicidePenalty(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	if(!pInfo)
		return;

	if(fValue == NO_PENALTY)
		CommandPrint("SuicidePenalty = %.0f", pInfo->m_fSuicidePenalty);
	else
	{
		pInfo->m_fSuicidePenalty = fValue;
		CommandPrint("SuicidePenalty set to %.1f.", fValue);
	}
}


static void CommandFriendlyKillPenalty(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	if(!pInfo)
		return;

	if(fValue == NO_PENALTY)
		CommandPrint("FriendlyKillPenalty = %.0f", pInfo->m_fTeamPenalty);
	else
	{
		pInfo->m_fTeamPenalty = fValue;
		CommandPrint("FriendlyKillPenalty set to %.1f.", fValue);
	}
}


static void CommandAllowFOVChange(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	if(!pInfo)
		return;

	if(nValue == NO_VALUE)
		CommandPrint("AllowFOVChange = %i", pInfo->m_bAllowFOVChange);
	else
	{
		pInfo->m_bAllowFOVChange = nValue;
		CommandPrint("AllowFOVChange set to %i.", (char)nValue);
	}
}


static void CommandCharacterSelection(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	if(!pInfo)
		return;

	if(nValue == NO_VALUE)
		CommandPrint("CharacterSelection = %i", pInfo->m_nCharacterSelection);
	else
	{
		int nNew = nValue;
		if(nNew < 0 || nNew > 3)
			nNew = 0;
		pInfo->m_nCharacterSelection = nNew;
#ifdef KISSSRC_MODERN
		CommandPrint("CharacterSelection set to %i.", nNew);
#else
		CommandPrint("CharacterSelection set to %i.", nValue);
#endif
	}
}


static void CommandCharacterChange(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	if(!pInfo)
		return;

	if(nValue == NO_VALUE)
		CommandPrint("CharacterChange = %i", pInfo->m_nCharacterChange);
	else
	{
		int nNew = nValue;
		if(nNew < 0 || nNew > 3)
			nNew = 0;
		pInfo->m_nCharacterChange = nNew;
#ifdef KISSSRC_MODERN
		CommandPrint("CharacterChange set to %i.", nNew);
#else
		CommandPrint("CharacterChange set to %i.", nValue);
#endif
	}
}


static void CommandPlayerColor(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	if(fValue < 0.0f)
	{
		CommandPrintClient(hClient, "PlayerColor = %.1f", pPlayer->m_fColor);
		return;
	}

	float fNew = fValue;
	if(fValue > 100.0f)
		fNew = 100.0f;

	DVector vColor;
	pPlayer->m_fColor = fNew;
	HueToColor(pPlayer->m_fColor, pPlayer->m_fBrightness, &vColor);
	g_pServerDE->SetObjectColor(pPlayer->m_hObject, vColor.x, vColor.y, vColor.z, 1.0f);
	CommandPrintClient(hClient, "PlayerColor set to %.1f.", pPlayer->m_fColor);
	pPlayer->m_nChanged |= PLAYERCHANGE_COLOR;
}


static void CommandPlayerBrightness(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	if(fValue < 0.0f)
	{
		CommandPrintClient(hClient, "PlayerBrightness = %.1f", pPlayer->m_fBrightness);
		return;
	}

	float fNew = fValue;
	if(fValue > 2.0f)
		fNew = 2.0f;

	DVector vColor;
	pPlayer->m_fBrightness = fNew;
	HueToColor(pPlayer->m_fColor, pPlayer->m_fBrightness, &vColor);
	g_pServerDE->SetObjectColor(pPlayer->m_hObject, vColor.x, vColor.y, vColor.z, 1.0f);
	CommandPrintClient(hClient, "PlayerBrightness set to %.1f.", pPlayer->m_fBrightness);
#ifdef KISSSRC_MODERN
	pPlayer->m_nChanged |= PLAYERCHANGE_COLOR;
#endif
}


static void CommandPlayerName(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	if(!pValue[0])
		CommandPrintClient(hClient, "PlayerName is %s", pPlayer->m_Name);
	else
	{
		strncpy(pPlayer->m_Name, pValue, 32);
		pPlayer->m_Name[32] = 0;
		CommandPrintClient(hClient, "PlayerName set to %s.", pPlayer->m_Name);
		pPlayer->m_nChanged |= PLAYERCHANGE_NAME;
	}
}


static void CommandPlayerTitle(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	if(!pValue[0])
		CommandPrintClient(hClient, "PlayerTitle is %s", pPlayer->m_Title);
	else
	{
		strncpy(pPlayer->m_Title, pValue, 64);
		pPlayer->m_Title[64] = 0;
		CommandPrintClient(hClient, "PlayerTitle set to %s.", pPlayer->m_Title);
		pPlayer->m_nChanged |= PLAYERCHANGE_TITLE;
	}
}


static void CommandPlayerTeam(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	if(nValue == NO_VALUE)
		CommandPrintClient(hClient, "PlayerTeam is %i", pPlayer->m_nTeam);
	else
	{
		pPlayer->m_nTeam = nValue;
		CommandPrintClient(hClient, "PlayerTeam set to %i.", nValue);
	}
}


static void CommandKill(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	DamageInfo damage;
	damage.Clear();
	damage.m_fDamage = 10000.0f;
	damage.m_hAttacker = pPlayer->m_hObject;
	damage.m_nType = 0;
	damage.m_hInflictor = 0;
	damage.m_vDir.x = 0.0f;
	damage.m_vDir.y = 1.0f;
	damage.m_vDir.z = 0.0f;
	g_pServerDE->GetObjectPos(pPlayer->m_hObject, &damage.m_vPos);
	pPlayer->Unknown20(&damage);
	CommandPrintClient(0, "%s annihilated himself.", pPlayer->m_Title);
}


static void CommandUnknown2c(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	ConfirmCommand(hClient, CMD_UNKNOWN2C);
}


static void CommandUnknown2d(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	ConfirmCommand(hClient, CMD_UNKNOWN2D);
}


static void CommandFreeAmmo(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	g_bFreeAmmo = !g_bFreeAmmo;
	if(!g_bFreeAmmo)
		CommandPrint("Free Ammo OFF.");
	else
		CommandPrint("Free Ammo ON.");
}


static void CommandGauntlets(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	if(fValue < 0.0f)
	{
		if(!pPlayer->HasArmor(ITEM_GAUNTLETS))
			CommandPrintClient(hClient, "gaunt = 0");
		else
			CommandPrintClient(hClient, "gaunt = 1");
	}
	else if(fValue == 0.0f)
	{
		pPlayer->RemoveArmor(ITEM_GAUNTLETS);
		CommandPrintClient(hClient, "Gauntlets removed.");
	}
	else
	{
		pPlayer->GiveArmor(ITEM_GAUNTLETS);
		CommandPrintClient(hClient, "Gauntlets added.");
	}
}


static void CommandBoots(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	if(fValue < 0.0f)
	{
		if(!pPlayer->HasArmor(ITEM_BOOTS))
			CommandPrintClient(hClient, "boots = 0");
		else
			CommandPrintClient(hClient, "boots = 1");
	}
	else if(fValue == 0.0f)
	{
		pPlayer->RemoveArmor(ITEM_BOOTS);
		CommandPrintClient(hClient, "Boots removed.");
	}
	else
	{
		pPlayer->GiveArmor(ITEM_BOOTS);
		CommandPrintClient(hClient, "Boots added.");
	}
}


static void CommandBelt(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	if(fValue < 0.0f)
	{
		if(!pPlayer->HasArmor(ITEM_BELT))
			CommandPrintClient(hClient, "belt = 0");
		else
			CommandPrintClient(hClient, "belt = 1");
	}
	else if(fValue == 0.0f)
	{
		pPlayer->RemoveArmor(ITEM_BELT);
		CommandPrintClient(hClient, "Belt removed.");
	}
	else
	{
		pPlayer->GiveArmor(ITEM_BELT);
		CommandPrintClient(hClient, "Belt added.");
	}
}


static void CommandBreastplate(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	if(fValue < 0.0f)
	{
		if(!pPlayer->HasArmor(ITEM_BREASTPLATE))
			CommandPrintClient(hClient, "breastplate = 0");
		else
			CommandPrintClient(hClient, "breastplate = 1");
	}
	else if(fValue == 0.0f)
	{
		pPlayer->RemoveArmor(ITEM_BREASTPLATE);
		CommandPrintClient(hClient, "Breastplate removed.");
	}
	else
	{
		pPlayer->GiveArmor(ITEM_BREASTPLATE);
		CommandPrintClient(hClient, "Breastplate added.");
	}
}


static void CommandShoulders(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	if(fValue < 0.0f)
	{
		if(!pPlayer->HasArmor(ITEM_SHOULDERPLATES))
			CommandPrintClient(hClient, "shoulders = 0");
		else
			CommandPrintClient(hClient, "shoulders = 1");
	}
	else if(fValue == 0.0f)
	{
		pPlayer->RemoveArmor(ITEM_SHOULDERPLATES);
		CommandPrintClient(hClient, "Shoulder plates removed.");
	}
	else
	{
		pPlayer->GiveArmor(ITEM_SHOULDERPLATES);
		CommandPrintClient(hClient, "Shoulder plates added.");
	}
}


static void CommandMask(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	if(fValue < 0.0f)
	{
		if(!pPlayer->HasArmor(ITEM_MASK))
			CommandPrintClient(hClient, "mask = 0");
		else
			CommandPrintClient(hClient, "mask = 1");
	}
	else if(fValue == 0.0f)
	{
		pPlayer->RemoveArmor(ITEM_MASK);
		CommandPrintClient(hClient, "Mask removed.");
	}
	else
	{
		pPlayer->GiveArmor(ITEM_MASK);
		CommandPrintClient(hClient, "Mask added.");
	}
}


static void CommandGimme(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	pPlayer->GiveArmor(ITEM_GAUNTLETS);
	pPlayer->GiveItem(ITEM_FISTS, 1, true);
	pPlayer->GiveItem(ITEM_MAGMACANNON, 1, true);
	pPlayer->GiveItem(ITEM_PUNISHER, 1, true);
	pPlayer->GiveItem(ITEM_ZEROCANNON, 1, true);
	pPlayer->GiveItem(ITEM_THORNBLADE, 1, true);
	pPlayer->GiveItem(ITEM_BEASTCLAWS, 1, true);
	pPlayer->GiveItem(ITEM_TWISTER, 1, true);
	pPlayer->GiveItem(ITEM_DRACO, 1, true);
	pPlayer->GiveItem(ITEM_GALAXION, 1, true);
	pPlayer->GiveItem(ITEM_SCOURGE, 1, true);
	pPlayer->GiveItem(ITEM_SPIRITLANCE, 1, true);
	pPlayer->GiveItem(ITEM_STARGAZE, 1, true);
	pPlayer->GiveItem(ITEM_WINDBLADE, 1, true);
	pPlayer->SelectWeapon(ITEM_FISTS, 1);
	pPlayer->GiveItem(ITEM_MAGMAAMMO, 200, true);
	pPlayer->GiveItem(ITEM_WATERAMMO, 200, true);
	pPlayer->GiveItem(ITEM_AIRAMMO, 200, true);
	pPlayer->GiveItem(ITEM_EARTHAMMO, 200, true);
	pPlayer->GiveItem(ITEM_JACKINTHEBOX, 10, true);
	pPlayer->GiveItem(ITEM_RAGEORB, 10, true);
	pPlayer->GiveItem(ITEM_HAWKEYES, 100, true);
	pPlayer->GiveItem(ITEM_BLACKDIAMOND, 90, true);
	ConsolePrintf("All weapons given.");
}


static void CommandLevelVar(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	char text[MAX_COMMAND_TEXT];
	char *args[MAX_COMMAND_ARGS];

	if(!pValue)
		return;

	strncpy(text, pValue, sizeof(text));
	int nArgs = ParseArgs(text, args);
	if(nArgs < 1 || nArgs > 2)
		return;

	if(nArgs == 1)
		CommandPrintClient(hClient, "Levelvar \"%s\" = %f", args[0], GetLevelVar(args[0]));
	else if(nArgs == 2)
	{
		float fNew;
		if(ParseFloat(args[1], &fNew))
		{
			SetLevelVar(args[0], fNew);
			fNew = GetLevelVar(args[0]);
			CommandPrintClient(hClient, "Levelvar \"%s\" = %f", args[0], fNew);
		}
	}
}


static void CommandNextPlayerClass(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(pPlayer)
	{
		pPlayer->SetCharacter(pPlayer->GetCharacter() + 1);
		ConfirmCommand(hClient, CMD_NEXTPLAYERCLASS);
	}
}


static void CommandGive(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	char text[MAX_COMMAND_TEXT];
	char *args[MAX_COMMAND_ARGS];

	if(!pValue)
		return;

	strncpy(text, pValue, sizeof(text));
	int nArgs = ParseArgs(text, args);
	if(nArgs != 2)
		return;

	ItemType *pType = 0;
	int i;
	for(i=0; i < NUM_ITEMS; i++)
	{
		pType = &g_ItemTypes[i];
		if(stricmp(pType->m_pName, args[0]) == 0)
			break;
	}

	if(i != NUM_ITEMS && pType)
	{
		int nCount = atoi(args[1]);
		CPlayerObj *pPlayer = FindPlayer(hClient);
		if(!pPlayer)
			return;

		if(pType->m_nID == ITEM_PAMPHLET)
		{
			for(int n=0; n < 9999; n++)
			{
				if(n >= g_pPamphletIndices->m_nNames || !g_pPamphletIndices->m_ppNames[n])
					break;

				pPlayer->GiveItem(ITEM_PAMPHLET, 1, true);
				HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_PAMPHLET);
				g_pServerDE->WriteToMessageByte(hWrite, n);
				g_pServerDE->EndMessage(hWrite);
			}
			CommandPrint("Gave all pamphlets.");
		}
		else
		{
			pPlayer->GiveItem(pType->m_nID, nCount, true);
			CommandPrint("Gave %i %s's.", nCount, args[0]);
		}
	}
	else
		CommandPrint("Item not found.");
}


static void CommandForce(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	char text[MAX_COMMAND_TEXT];
	char *args[MAX_COMMAND_ARGS];

	if(!pValue)
		return;

	strncpy(text, pValue, sizeof(text));
	int nArgs = ParseArgs(text, args);
	if(nArgs != 2)
		return;

	ItemType *pType = 0;
	int i;
	for(i=0; i < NUM_ITEMS; i++)
	{
		pType = &g_ItemTypes[i];
		if(stricmp(pType->m_pName, args[0]) == 0)
			break;
	}

	if(i != NUM_ITEMS && pType)
	{
		int nCount = atoi(args[1]);
		CPlayerObj *pPlayer = FindPlayer(hClient);
		int nID = pType->m_nID;
		if(!pPlayer)
			return;

		int nHas;
		if(nID == ITEM_HEALTH)
			nHas = (int)pPlayer->m_fHealth;
		else
			nHas = pPlayer->m_pInventory->GetCount(nID);

		if(nHas < nCount)
		{
			pPlayer->GiveItem(nID, nCount - nHas, true);
			if(nID == ITEM_HEALTH)
#ifdef KISSSRC_MODERN
				CommandPrint("Forced health to %i.", (int)pPlayer->m_fHealth);
#else
				CommandPrint("Forced health to %i.", pPlayer->m_fHealth);
#endif
			else
				CommandPrint("Forced %s to %i.", args[0], nCount);
		}
		else if(nID == ITEM_HEALTH)
		{
			pPlayer->RemoveHealth((float)(nHas - nCount));
			CommandPrint("Forced health to %i.", (int)pPlayer->m_fHealth);
		}
		else
		{
			pPlayer->m_pInventory->Remove(nID, nHas - nCount);
			CommandPrint("Forced %s count to %i.", args[0], nCount);
		}
	}
	else
		CommandPrint("Item not found");
}


static void CommandListItems(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	char line[101];
	memset(line, ' ', 100);
	line[100] = 0;

	int nColumn = 0;
	for(int i=0; i < NUM_ITEMS; i++)
	{
		if(g_ItemTypes[i].m_Flags & ITEMFLAG_NOLIST)
			continue;

		char *pName = g_ItemTypes[i].m_pName;
		if(strlen(pName) < 20)
			memcpy(&line[nColumn*20], pName, strlen(pName));
		else
		{
			char *pItem = &line[nColumn*20];
			memcpy(pItem, pName, 20);
			pItem[0] = '[';
			pItem[19] = ']';
		}

		nColumn++;
		if(nColumn >= 5)
		{
			ConsolePrintf("%s", line);
			nColumn = 0;
			memset(line, ' ', 100);
		}
	}

#ifdef KISSSRC_MODERN
	if(nColumn > 0)
		ConsolePrintf("%s", line);
#else
	if(nColumn >= 5)
		ConsolePrintf("%s", line);
#endif
}


static void CommandExitLevel(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	char *pNext = 0;
	int nLevel = g_pWorldOrder->FindName(g_pServerShell->m_Level);
	if(nLevel != -1)
	{
		pNext = g_pWorldOrder->GetName(nLevel + 1);
		if(!pNext || !pNext[0])
			pNext = g_pWorldOrder->GetName(0);
	}

	ObjectList *pList = g_pServerDE->FindNamedObjects("CExitTrigger");
	if((!pList || !pList->m_pFirstLink) && !pNext)
	{
		CommandPrint("Unable to do \"ExitLevel\". No CExitTrigger was found and this world is not in WorldOrder.txt");
		return;
	}

	CExitTrigger *pTrigger = 0;
	if(!pNext)
	{
		HOBJECT hObject = pList->m_pFirstLink->m_hObject;
		pTrigger = CExitTrigger::FromHandle(hObject);
	}
	else
	{
		for(ObjectLink *pLink = pList->m_pFirstLink; pLink; pLink = pLink->m_pNext)
		{
			HOBJECT hObject = pLink->m_hObject;
			CExitTrigger *pFound = CExitTrigger::FromHandle(hObject);
			if(pFound && stricmp(pFound->m_Exit.m_NextWorld, pNext) == 0)
			{
				pTrigger = pFound;
				break;
			}
		}
	}

	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
	{
		CommandPrint("Error doing \"ExitLevel\". Could not find player for HCLIENT.");
		return;
	}

	if(pTrigger)
	{
		CommandPrint("Exiting to level %s", pTrigger->m_Exit.m_NextWorld);
		pTrigger->m_Exit.Go(pPlayer->m_hObject);
	}
	else if(pNext)
	{
		LevelExit exit;
		CommandPrint("Exiting to level %s", pNext);
		exit.SetNextWorld(pNext);
		exit.Go(pPlayer->m_hObject, g_pServerShell->m_Level, pNext);
	}
	else
		CommandPrint("Error doing \"ExitLevel\". Could not find next world name or a valid CExitTrigger.");
}


static void CommandExitQuest(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	int nLevel = g_pWorldOrder->FindName(g_pServerShell->m_Level);
	if(nLevel == -1)
	{
		CommandPrint("Error doing \"ExitQuest\". This level is not part of any quest.");
		return;
	}

	int nRealm = atoi(g_pWorldOrder->GetField(nLevel, 1));
	int nQuest = atoi(g_pWorldOrder->GetField(nLevel, 2));
	int nNextRealm = nRealm;
	int nNextQuest = nQuest;
	int nLastQuest = 0;
	int i;

	for(i=0; i < g_pWorldOrder->m_nNames; i++)
	{
		if(atoi(g_pWorldOrder->GetField(i, 1)) == nRealm)
		{
			int n = atoi(g_pWorldOrder->GetField(i, 2));
			if(n > nLastQuest)
				nLastQuest = n;
		}
	}

	if(nNextRealm == 4 && nNextQuest == nLastQuest)
	{
		CommandPrint("This is the last Quest! There's nowhere to exit to!");
		return;
	}

	if(nNextQuest == nLastQuest)
	{
		if(nNextRealm == 4)
		{
			CommandPrint("This is the last Quest! There's nowhere to exit to!");
			return;
		}
		nNextRealm++;
		nNextQuest = 0;
	}
	else
		nNextQuest++;

	int nNext = -1;
	for(i=0; i < g_pWorldOrder->m_nNames; i++)
	{
		if(atoi(g_pWorldOrder->GetField(i, 1)) == nNextRealm &&
			atoi(g_pWorldOrder->GetField(i, 2)) == nNextQuest &&
			atoi(g_pWorldOrder->GetField(i, 3)) == 1)
			nNext = i;
	}

	int nLast = -1;
	for(i=0; i < g_pWorldOrder->m_nNames; i++)
	{
		if(atoi(g_pWorldOrder->GetField(i, 1)) == nRealm &&
			atoi(g_pWorldOrder->GetField(i, 2)) == nQuest && i > nLast)
			nLast = i;
	}

	if(nNext >= 0 && nLast >= 0)
	{
		LevelExit exit;
		char *pLast = g_pWorldOrder->GetName(nLast);
		char *pNext = g_pWorldOrder->GetName(nNext);

		CommandPrint("Exiting to Quest to level %s", pNext);
		CPlayerObj *pPlayer = FindPlayer(hClient);
		if(!pPlayer)
		{
			CommandPrint("Error doing \"ExitLevel\". Could not find player for HCLIENT.");
			return;
		}

		exit.SetNextWorld(pNext);
		exit.Go(pPlayer->m_hObject, pLast, pNext);
	}
	else
		CommandPrint("Error doing \"ExitQuest\". Could not find next quest.");
}


static void CommandDamageBars(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	if(fValue < 0.0f)
	{
		CommandPrintClient(hClient, "DamageBars = %i", GetDamageBars());
		return;
	}

	SetDamageBars((int)fValue);
	if(fValue == 0.0f)
		CommandPrintClient(hClient, "DamageBars set to ALL.");
	else if(fValue == 1.0f)
		CommandPrintClient(hClient, "DamageBars set to NO HORDE.");
	else if(fValue == 2.0f)
		CommandPrintClient(hClient, "DamageBars set to BOSSES ONLY.");
	else
		CommandPrintClient(hClient, "DamageBars set to NONE.");
}


static void CommandSkill(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	if(nValue == 6)
	{
		CommandPrintClient(hClient, "Skill = %i", g_LevelStats.m_nDifficulty);
		return;
	}

	if((g_LevelStats.m_nDifficulty = nValue) == 0)
		CommandPrintClient(hClient, "Skill level set to Lullaby.");
	else if(g_LevelStats.m_nDifficulty == 1)
		CommandPrintClient(hClient, "Skill level set to Daydream.");
	else if(g_LevelStats.m_nDifficulty == 2)
		CommandPrintClient(hClient, "Skill level set to Sleepless.");
	else if(g_LevelStats.m_nDifficulty == 3)
		CommandPrintClient(hClient, "Skill level set to Cold Sweat.");
	else
		CommandPrintClient(hClient, "Skill level set to Nightmare.");
}


static void CommandNextArmor(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	if(!pPlayer->HasArmor(ITEM_GAUNTLETS))
		pPlayer->GiveArmor(ITEM_GAUNTLETS);
	else if(!pPlayer->HasArmor(ITEM_BOOTS))
		pPlayer->GiveArmor(ITEM_BOOTS);
	else if(!pPlayer->HasArmor(ITEM_BELT))
		pPlayer->GiveArmor(ITEM_BELT);
	else if(!pPlayer->HasArmor(ITEM_SHOULDERPLATES))
		pPlayer->GiveArmor(ITEM_SHOULDERPLATES);
	else if(!pPlayer->HasArmor(ITEM_BREASTPLATE))
		pPlayer->GiveArmor(ITEM_BREASTPLATE);
	else if(!pPlayer->HasArmor(ITEM_MASK))
		pPlayer->GiveArmor(ITEM_MASK);
}


static void CommandPrevArmor(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(!pPlayer)
		return;

	if(pPlayer->HasArmor(ITEM_MASK) == true)
		pPlayer->RemoveArmor(ITEM_MASK);
	else if(pPlayer->HasArmor(ITEM_BREASTPLATE) == true)
		pPlayer->RemoveArmor(ITEM_BREASTPLATE);
	else if(pPlayer->HasArmor(ITEM_SHOULDERPLATES) == true)
		pPlayer->RemoveArmor(ITEM_SHOULDERPLATES);
	else if(pPlayer->HasArmor(ITEM_BELT) == true)
		pPlayer->RemoveArmor(ITEM_BELT);
	else if(pPlayer->HasArmor(ITEM_BOOTS) == true)
		pPlayer->RemoveArmor(ITEM_BOOTS);
	else if(pPlayer->HasArmor(ITEM_GAUNTLETS) == true)
		pPlayer->RemoveArmor(ITEM_GAUNTLETS);
}


static void CommandUnknown06(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
}


static void CommandUnknown07(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
}


static void CommandUnknown1b(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
}


static void CommandUnknown1c(HCLIENT hClient, float fValue, DBYTE nValue, char *pValue)
{
}


void HandleConsoleCommand(HCLIENT hClient, HMESSAGEREAD hMessage)
{
	int nCommand = g_pServerDE->ReadFromMessageByte(hMessage);
	s_bPrint = g_pServerDE->ReadFromMessageByte(hMessage);

#ifdef KISSSRC_MODERN
	if(nCommand >= NUM_COMMANDS)
#else
	if(nCommand > NUM_COMMANDS)
#endif
	{
		ConsolePrintf("Invalid command msg received from client.");
		return;
	}

	float fValue = 0.0f;
	if(s_CommandFlags[nCommand] & COMMAND_FLOAT)
		fValue = g_pServerDE->ReadFromMessageFloat(hMessage);

	DBYTE nValue = 0;
	if(s_CommandFlags[nCommand] & COMMAND_BYTE)
		nValue = g_pServerDE->ReadFromMessageByte(hMessage);

	char *pValue = 0;
	if(s_CommandFlags[nCommand] & COMMAND_STRING)
		pValue = g_pServerDE->ReadFromMessageString(hMessage);

	if(s_CommandFlags[nCommand] & COMMAND_WORD)
		fValue = (float)(short)g_pServerDE->ReadFromMessageWord(hMessage);

	if((s_CommandFlags[nCommand] & COMMAND_CHEAT) && !(g_pServerDE->GetClientInfoFlags(hClient) & 1))
		return;

	if((s_CommandFlags[nCommand] & COMMAND_SINGLEPLAYER) && 
		(g_pServerShell->m_GameInfo.m_nType == 1 || g_pServerShell->m_GameInfo.m_nType == 3 ||
		g_pServerShell->m_GameInfo.m_nType == 2 || g_pServerShell->m_GameInfo.m_nType == 4))
		return;

	if((s_CommandFlags[nCommand] & COMMAND_MULTIPLAYER) && g_pServerShell->m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
		return;

	if(s_Commands[nCommand])
		s_Commands[nCommand](hClient, fValue, nValue, pValue);
}


#define SET_COMMAND(id, fn, flags)	s_Commands[id] = fn; s_CommandFlags[id] = flags;

#define CHEAT_SP	(COMMAND_CHEAT | COMMAND_SINGLEPLAYER)
#define HOST_MP		(COMMAND_CHEAT | COMMAND_MULTIPLAYER)

void InitConsoleCommands()
{
	SET_COMMAND(CMD_ELDERJUMP, CommandElderJump, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_AVATARJUMP, CommandAvatarJump, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_ELDERRUN, CommandElderRun, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_AVATARRUN, CommandAvatarRun, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_ELDERWALK, CommandElderWalk, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_AVATARWALK, CommandAvatarWalk, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_UNKNOWN06, CommandUnknown06, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_UNKNOWN07, CommandUnknown07, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_GAUNTLETS, CommandGauntlets, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_BOOTS, CommandBoots, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_BELT, CommandBelt, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_BREASTPLATE, CommandBreastplate, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_SHOULDERS, CommandShoulders, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_MASK, CommandMask, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_NEXTMONSTER, CommandNextMonster, CHEAT_SP)
	SET_COMMAND(CMD_PREVMONSTER, CommandPrevMonster, CHEAT_SP)
	SET_COMMAND(CMD_AIDEBUG, CommandAIDebug, CHEAT_SP)
	SET_COMMAND(CMD_CHASECAM, CommandChaseCam, 0)
	SET_COMMAND(CMD_AUTORESPAWN, CommandAutoRespawn, HOST_MP | COMMAND_BYTE)
	SET_COMMAND(CMD_TIMELIMIT, CommandTimeLimit, HOST_MP | COMMAND_FLOAT)
	SET_COMMAND(CMD_FRAGLIMIT, CommandFragLimit, HOST_MP | COMMAND_WORD)
	SET_COMMAND(CMD_TEAMPLAY, CommandTeamplay, HOST_MP | COMMAND_BYTE)
	SET_COMMAND(CMD_GAMETYPE, CommandGameType, HOST_MP | COMMAND_BYTE)
	SET_COMMAND(CMD_RESPAWNMODE, CommandRespawnMode, HOST_MP | COMMAND_BYTE)
	SET_COMMAND(CMD_RESPAWNTYPE, CommandRespawnType, HOST_MP | COMMAND_BYTE)
	SET_COMMAND(CMD_SUICIDEPENALTY, CommandSuicidePenalty, HOST_MP | COMMAND_FLOAT)
	SET_COMMAND(CMD_FRIENDLYKILLPENALTY, CommandFriendlyKillPenalty, HOST_MP | COMMAND_FLOAT)
	SET_COMMAND(CMD_ALLOWFOVCHANGE, CommandAllowFOVChange, HOST_MP | COMMAND_BYTE)
	SET_COMMAND(CMD_CHARACTERSELECTION, CommandCharacterSelection, HOST_MP | COMMAND_BYTE)
	SET_COMMAND(CMD_CHARACTERCHANGE, CommandCharacterChange, HOST_MP | COMMAND_BYTE)
	SET_COMMAND(CMD_UNKNOWN1B, CommandUnknown1b, HOST_MP | COMMAND_STRING)
	SET_COMMAND(CMD_UNKNOWN1C, CommandUnknown1c, HOST_MP | COMMAND_BYTE)
	SET_COMMAND(CMD_PLAYERCOLOR, CommandPlayerColor, COMMAND_MULTIPLAYER | COMMAND_FLOAT)
	SET_COMMAND(CMD_PLAYERBRIGHTNESS, CommandPlayerBrightness, COMMAND_MULTIPLAYER | COMMAND_FLOAT)
	SET_COMMAND(CMD_PLAYERNAME, CommandPlayerName, COMMAND_MULTIPLAYER | COMMAND_STRING)
	SET_COMMAND(CMD_PLAYERTITLE, CommandPlayerTitle, COMMAND_MULTIPLAYER | COMMAND_STRING)
	SET_COMMAND(CMD_PLAYERTEAM, CommandPlayerTeam, COMMAND_MULTIPLAYER | COMMAND_BYTE)
	SET_COMMAND(CMD_KILL, CommandKill, 0)
	SET_COMMAND(CMD_UNKNOWN2C, CommandUnknown2c, CHEAT_SP)
	SET_COMMAND(CMD_UNKNOWN2D, CommandUnknown2d, CHEAT_SP)
	SET_COMMAND(CMD_FREEAMMO, CommandFreeAmmo, CHEAT_SP)
	SET_COMMAND(CMD_GIMME, CommandGimme, CHEAT_SP)
	SET_COMMAND(CMD_LEVELVAR, CommandLevelVar, CHEAT_SP | COMMAND_STRING)
	SET_COMMAND(CMD_NEXTPLAYERCLASS, CommandNextPlayerClass, CHEAT_SP)
	SET_COMMAND(CMD_GIVE, CommandGive, CHEAT_SP | COMMAND_STRING)
	SET_COMMAND(CMD_FORCE, CommandForce, CHEAT_SP | COMMAND_STRING)
	SET_COMMAND(CMD_LISTITEMS, CommandListItems, CHEAT_SP)
	SET_COMMAND(CMD_EXITLEVEL, CommandExitLevel, CHEAT_SP)
	SET_COMMAND(CMD_EXITQUEST, CommandExitQuest, CHEAT_SP)
	SET_COMMAND(CMD_DAMAGEBARS, CommandDamageBars, CHEAT_SP | COMMAND_FLOAT)
	SET_COMMAND(CMD_SKILL, CommandSkill, CHEAT_SP | COMMAND_BYTE)
	SET_COMMAND(CMD_NEXTARMOR, CommandNextArmor, CHEAT_SP)
	SET_COMMAND(CMD_PREVARMOR, CommandPrevArmor, CHEAT_SP)
}
