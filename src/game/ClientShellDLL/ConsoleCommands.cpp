// ConsoleCommands.cpp -- the commands of the console, and the commands to the server.
//
// cshell.dll 0x200c3570 to 0x200c56e0. The names are ours; the names of the
// commands are retail. A command without a value asks the server for the value.

#include <stdio.h>
#include <stdlib.h>
#include "ClientShell.h"
#include "CameraStates.h"
#include "ClientUtil.h"
#include "CommandIds.h"
#include "ConsoleCommands.h"
#include "FormatString.h"
#include "ActionNames.h"
#include "MoveMgr.h"
#include "MsgIds.h"
#include "MusicMgr.h"
#include "ObjectCreate.h"
#include "Settings.h"
#include "ShellParts.h"
#include "TickCounter.h"

char		g_bParticles = true;		// 0x20119eec
char		g_bWeaponAttach = true;		// 0x20119eed
extern float	g_fWeaponScale;		// 0x201c8890
extern float	g_fAimAngle;			// 0x201d89f4


void GetCharacterFiles(int nCharacter, char **ppModel, char **ppSkin, bool bMask)
{
	switch(nCharacter)
	{
		case 0:
		{
			*ppModel = "models/player/starbearer/pablo.abc";
			if(bMask == true)
				*ppSkin = "skins/player/starbearer/pablo_m.dtx";
			else
				*ppSkin = "skins/player/starbearer/pablo.dtx";
			break;
		}
		case 1:
		{
			*ppModel = "models/player/beastking/patrick.abc";
			if(bMask == true)
				*ppSkin = "skins/player/beastking/patrick_m.dtx";
			else
				*ppSkin = "skins/player/beastking/patrick.dtx";
			break;
		}
		case 2:
		{
			*ppModel = "models/player/celestial/andy.abc";
			if(bMask == true)
				*ppSkin = "skins/player/celestial/andy_m.dtx";
			else
				*ppSkin = "skins/player/celestial/andy.dtx";
			break;
		}
		case 3:
		{
			*ppModel = "models/player/demon/gabe.abc";
			if(bMask == true)
				*ppSkin = "skins/player/demon/gabe_m.dtx";
			else
				*ppSkin = "skins/player/demon/gabe.dtx";
			break;
		}
	}
}


// The id of a command of the keys, or -1.
int FindInputCommand(char *pName)		// 0x200c3640
{
	if(!pName)
		return -1;

	for(int i=0; i < NUM_ACTIONS; i++)
	{
		if(stricmp(pName, g_InputCommands[i]) == 0)
			return i;
	}
	return -1;
}


void SendCommand(int nCommand, bool bTell)
{
	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_CON_COMMAND);
	g_pClientDE->WriteToMessageByte(hWrite, nCommand);
	g_pClientDE->WriteToMessageByte(hWrite, bTell);
	g_pClientDE->EndMessage(hWrite);
}


void SendCommandFloat(int nCommand, float fVal, bool bTell)
{
	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_CON_COMMAND);
	g_pClientDE->WriteToMessageByte(hWrite, nCommand);
	g_pClientDE->WriteToMessageByte(hWrite, bTell);
	g_pClientDE->WriteToMessageFloat(hWrite, fVal);
	g_pClientDE->EndMessage(hWrite);
}


void SendCommandByte(int nCommand, DBYTE nVal, bool bTell)
{
	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_CON_COMMAND);
	g_pClientDE->WriteToMessageByte(hWrite, nCommand);
	g_pClientDE->WriteToMessageByte(hWrite, bTell);
	g_pClientDE->WriteToMessageByte(hWrite, nVal);
	g_pClientDE->EndMessage(hWrite);
}


void SendCommandWord(int nCommand, short nVal, bool bTell)
{
	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_CON_COMMAND);
	g_pClientDE->WriteToMessageByte(hWrite, nCommand);
	g_pClientDE->WriteToMessageByte(hWrite, bTell);
	g_pClientDE->WriteToMessageWord(hWrite, nVal);
	g_pClientDE->EndMessage(hWrite);
}


void SendCommandString(int nCommand, char *pVal, bool bTell)
{
	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_CON_COMMAND);
	g_pClientDE->WriteToMessageByte(hWrite, nCommand);
	g_pClientDE->WriteToMessageByte(hWrite, bTell);
	g_pClientDE->WriteToMessageString(hWrite, pVal);
	g_pClientDE->EndMessage(hWrite);
}


void CClientShell::ToggleNoClip()
{
	if(!m_pMoveMgr)
		return;

	if(m_pMoveMgr->m_bNoClip)
	{
		m_pMoveMgr->SetNoClip(false);
		g_pClientDE->CPrint("No clipping OFF");

		DVector vPos;
		HLOCALOBJ hObject = m_pMoveMgr->m_hObject;
		g_pClientDE->GetObjectPos(hObject, &vPos);
		vPos.y += 0.1f;
		g_pClientDE->Physics()->MoveObject(hObject, &vPos, 0);
		g_pClientShell->SendFlags();
	}
	else
	{
		m_pMoveMgr->SetNoClip(true);
		g_pClientDE->CPrint("No clipping ON");
		g_pClientShell->SendFlags();
	}
}


void SendNoClip()
{
	SendCommand(CMD_UNKNOWN2C, true);
}


static void NoClip(int argc, char **argv)
{
	SendNoClip();
}


void CClientShell::ToggleSpectator()
{
	if(!m_pMoveMgr)
		return;

	if(m_pMoveMgr->m_bSpectator)
	{
		m_pMoveMgr->SetSpectator(false);
		g_pClientDE->CPrint("Spectator mode OFF");

		DVector vPos;
		HLOCALOBJ hObject = m_pMoveMgr->m_hObject;
		g_pClientDE->GetObjectPos(hObject, &vPos);
		vPos.y += 0.1f;
		g_pClientDE->Physics()->MoveObject(hObject, &vPos, 0);
		g_pClientShell->SendFlags();
	}
	else
	{
		m_pMoveMgr->SetSpectator(true);
		g_pClientDE->CPrint("Spectator mode ON");
		g_pClientShell->SendFlags();
	}
}


void SendSpectator()
{
	SendCommand(CMD_UNKNOWN2D, true);
}


static void Spectator(int argc, char **argv)
{
	SendSpectator();
}


void CmdNoTarget()
{
}


void CmdInvulnerable()
{
}


// Shows the file of a tool as a red line: each line of the file has two points.
static bool ShowLeakFile(ClientDE *pClientDE, char *pName)		// 0x200c3a10
{
	char line[0x100];
	ObjectCreateStruct create;
	DELine deLine;

	create.Clear();
	HLOCALOBJ hObject = 0;

	FILE *pFile = fopen(pName, "rt");
	if(!pFile)
		return false;

	ObjectCreate object;
	object.m_pStruct->m_ObjectType = OT_LINESYSTEM;
	*object.m_pFlags = FLAG_VISIBLE;
	hObject = CreateObject(object.m_pStruct);
	if(!hObject)
	{
		fclose(pFile);
		return false;
	}

	while(fgets(line, sizeof(line), pFile))
	{
		sscanf(line, "%f %f %f %f %f %f",
			&deLine.m_Points[0].m_Pos.x, &deLine.m_Points[0].m_Pos.y, &deLine.m_Points[0].m_Pos.z,
			&deLine.m_Points[1].m_Pos.x, &deLine.m_Points[1].m_Pos.y, &deLine.m_Points[1].m_Pos.z);
		deLine.m_Points[0].r = 1.0f;
		deLine.m_Points[0].g = 1.0f;
		deLine.m_Points[0].b = 1.0f;
		deLine.m_Points[0].a = 1.0f;
		deLine.m_Points[1].r = 1.0f;
		deLine.m_Points[1].g = 0.0f;
		deLine.m_Points[1].b = 0.0f;
		deLine.m_Points[1].a = 1.0f;
		pClientDE->AddLine(hObject, &deLine);
	}
	fclose(pFile);
	return true;
}


static void LeakFile(int argc, char **argv)
{
	char name[0x104];

#ifdef KISSSRC_MODERN
	if(argc < 1)
#else
	if(argc < 0)
#endif
	{
		g_pClientDE->CPrint("LeakFile <filename>");
		return;
	}

	strcpy(name, argv[0]);
	if(ShowLeakFile(g_pClientDE, name))
		g_pClientDE->CPrint("Leak file %s loaded successfully!", argv[0]);
	else
		g_pClientDE->CPrint("Unable to load leak file %s", argv[0]);
}


static void Record(int argc, char **argv)
{
	if(argc < 2)
	{
		ConsolePrintf("Record <world name> <filename>");
		return;
	}
	if(!g_pClientShell->StartGame(argv[0], 0, 1, argv[1], 0, 1))
		ConsolePrintf("Error starting demo record.");
}


static void PlayDemo(int argc, char **argv)
{
	if(argc < 1)
	{
		ConsolePrintf("Playdemo <filename>");
		return;
	}
	if(!g_pClientShell->StartGame("asdf", 0, 1, 0, argv[0], 1))
		ConsolePrintf("Error starting demo playback.");
}


static void EJump(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_ELDERJUMP, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_ELDERJUMP, fVal, true);
}


static void AJump(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_AVATARJUMP, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_AVATARJUMP, fVal, true);
}


static void ERun(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_ELDERRUN, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_ELDERRUN, fVal, true);
}


static void ARun(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_AVATARRUN, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_AVATARRUN, fVal, true);
}


static void EWalk(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_ELDERWALK, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_ELDERWALK, fVal, true);
}


static void AWalk(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_AVATARWALK, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_AVATARWALK, fVal, true);
}


static void FallMin(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_UNKNOWN06, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_UNKNOWN06, fVal, true);
}


static void FallMax(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_UNKNOWN07, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_UNKNOWN07, fVal, true);
}


static void Gauntlets(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_GAUNTLETS, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_GAUNTLETS, fVal, true);
}


static void Boots(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_BOOTS, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_BOOTS, fVal, true);
}


static void Belt(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_BELT, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_BELT, fVal, true);
}


static void Breastplate(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_BREASTPLATE, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_BREASTPLATE, fVal, true);
}


static void Shoulders(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_SHOULDERS, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_SHOULDERS, fVal, true);
}


static void Mask(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_MASK, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	SendCommandFloat(CMD_MASK, fVal, true);
}


static void NextMonster(int argc, char **argv)
{
	SendCommand(CMD_NEXTMONSTER, true);
}


static void PrevMonster(int argc, char **argv)
{
	SendCommand(CMD_PREVMONSTER, true);
}


static void AIDebug(int argc, char **argv)
{
	SendCommand(CMD_AIDEBUG, true);
}


void CmdChaseCam()
{
	SendCommand(CMD_CHASECAM, true);
}


static void ChaseCam(int argc, char **argv)
{
	CmdChaseCam();
}


static void SendFreeAmmo()
{
	SendCommand(CMD_FREEAMMO, true);
}


static void FreeAmmo(int argc, char **argv)
{
	SendFreeAmmo();
}


void CmdNextArmor()
{
	SendCommand(CMD_NEXTARMOR, true);
}


static void NextArmor(int argc, char **argv)
{
	CmdNextArmor();
}


void CmdPrevArmor()
{
	SendCommand(CMD_PREVARMOR, true);
}


static void PrevArmor(int argc, char **argv)
{
	CmdPrevArmor();
}


static void AutoRespawn(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandByte(CMD_AUTORESPAWN, 0xff, true);
		return;
	}
	DBYTE nVal = (DBYTE)atof(argv[0]);
	if(nVal < 2)
	{
		ClientSettings *pSettings = g_pSettings;
		if(nVal == 1)
			pSettings->SetFloat(SETTINGS_SERVER, 0, 1.0f);
		else
			pSettings->SetFloat(SETTINGS_SERVER, 0, 0.0f);
	}
	else
		ConsolePrintf("Can't set AutoRespawn to %i.", nVal);
}


static void FragLimit(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandWord(CMD_FRAGLIMIT, -1, true);
		return;
	}
	int nVal = atoi(argv[0]);
	if(nVal > 0x7fff)
		nVal = 0x7fff;
	g_pSettings->SetFloat(SETTINGS_SERVER, 2, (float)nVal);
}


static void TimeLimit(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_TIMELIMIT, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	g_pSettings->SetFloat(SETTINGS_SERVER, 1, fVal);
}


static void Teamplay(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandByte(CMD_TEAMPLAY, 0xff, true);
		return;
	}
	DBYTE nVal = atoi(argv[0]);
	if(nVal < 3)
		g_pSettings->SetFloat(SETTINGS_SERVER, 3, nVal);
	else
		ConsolePrintf("Can't sent Teamplay to %i.", nVal);
}


static void Hand2Hand(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandByte(CMD_HAND2HAND, 3, true);
		return;
	}
	DBYTE nVal = atoi(argv[0]);
	if(nVal < 2)
	{
		ClientSettings *pSettings = g_pSettings;
		if(nVal == 1)
			pSettings->SetFloat(SETTINGS_SERVER, 4, 1.0f);
		else
			pSettings->SetFloat(SETTINGS_SERVER, 4, 0.0f);
	}
	else
		ConsolePrintf("Can't set Hand2Hand to %i.", nVal);
}


static void GameType(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandByte(CMD_GAMETYPE, 0xff, true);
		return;
	}
	DBYTE nVal = atoi(argv[0]);
	if(nVal < 5)
		g_pSettings->SetFloat(SETTINGS_SERVER, 5, nVal);
	else
		ConsolePrintf("Can't set GameType to %i.", nVal);
}


static void Particles(int argc, char **argv)
{
	if(argc == 1)
		g_bParticles = atoi(argv[0]) != 0;
	ConsolePrintf("Particles %d", g_bParticles);
}


static void WeaponAttach(int argc, char **argv)
{
	if(argc == 1)
		g_bWeaponAttach = atoi(argv[0]) != 0;
	ConsolePrintf("Weapon_Attach %d", g_bWeaponAttach);
}


static void WeaponScale(int argc, char **argv)
{
	if(argc == 1)
		g_fWeaponScale = (float)atof(argv[0]);
	ConsolePrintf("weapon_scale %f", g_fWeaponScale);
}


static void MusicIntensity(int argc, char **argv)
{
	if(argc == 1)
	{
		if(!g_pMusicMgr)
			return;
		g_pMusicMgr->SetVolume(atoi(argv[0]));
	}
	if(g_pMusicMgr)
		ConsolePrintf("MusicIntensity %d", g_pMusicMgr->m_nIntensity);
}


static void MusicList(int argc, char **argv)
{
	if(!g_pMusicMgr)
		return;

	for(int i=0; i < MAX_SONGS; i++)
	{
		Song *pSong = g_pMusicMgr->m_pSongs[i];
		if(pSong && pSong->m_pFiles)
			ConsolePrintf(":%s", (char*)pSong->m_pFiles);
	}
}


static void MusicUnload(int argc, char **argv)
{
	if(g_pMusicMgr)
	{
		g_pMusicMgr->UnloadSongs(0xff);
		ConsolePrintf("** Music Unloaded **");
	}
}


static void MusicTransition(int argc, char **argv)
{
	char *pName;

	if(argc == 1 && g_pMusicMgr)
	{
		int nType = -1;
		if(stricmp(argv[0], "instant") == 0 || stricmp(argv[0], "0") == 0)
			nType = 0;
		else if(stricmp(argv[0], "beat") == 0 || stricmp(argv[0], "1") == 0)
			nType = 1;
		else if(stricmp(argv[0], "measure") == 0 || stricmp(argv[0], "2") == 0)
			nType = 2;
		if(nType != -1)
			g_pMusicMgr->SetBoundary(nType);
	}

	pName = "blah";
	if(g_pMusicMgr)
	{
		switch(g_pMusicMgr->GetBoundary())
		{
			case 0:
				pName = "INSTANT";
				break;
			case 1:
				pName = "BEAT";
				break;
			case 2:
				pName = "MEASURE";
				break;
		}
	}
	ConsolePrintf("Music Transition: %s", pName);
}


static void Music(int argc, char **argv)
{
	if(argc == 1 && g_pMusicMgr)
	{
		g_pMusicMgr->LoadSong(argv[0], SONG_LEVEL);
		g_pMusicMgr->Play(argv[0]);
		g_pMusicMgr->SetVolume(0);
	}

	char *pName = "None";
	if(g_pMusicMgr && g_pMusicMgr->m_pReady)
		pName = (char*)g_pMusicMgr->m_pReady->m_pFiles;
	ConsolePrintf("Music Loaded: %s", pName);
}


static void CrosshairAngle(int argc, char **argv)
{
	if(argc == 1)
		g_fAimAngle = (float)atof(argv[0]);
	ConsolePrintf("ch_angle: %f", g_fAimAngle);
	ConsolePrintf("Valid Range: [.01] (up)      to      [-.01] (down)");
	ConsolePrintf("             [0] == standard cursor position");
}


static void RespawnMode(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandByte(CMD_RESPAWNMODE, 0xff, true);
		return;
	}
	DBYTE nVal = atoi(argv[0]);
	if(nVal < 2)
		g_pSettings->SetFloat(SETTINGS_SERVER, 6, nVal);
	else
		ConsolePrintf("Can't set RespawnMode to %i.", nVal);
}


static void RespawnType(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandByte(CMD_RESPAWNTYPE, 0xff, true);
		return;
	}
	DBYTE nVal = atoi(argv[0]);
	if(nVal < 5)
		g_pSettings->SetFloat(SETTINGS_SERVER, 7, nVal);
	else
		ConsolePrintf("Can't set RespawnType to %i.", nVal);
}


static void SuicidePenalty(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_SUICIDEPENALTY, -99999.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	g_pSettings->SetFloat(SETTINGS_SERVER, 8, fVal);
}


static void FriendlyKillPenalty(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_FRIENDLYKILLPENALTY, -999999.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	g_pSettings->SetFloat(SETTINGS_SERVER, 9, fVal);
}


static void AllowFOVChange(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandByte(CMD_ALLOWFOVCHANGE, 0xff, true);
		return;
	}
	DBYTE nVal = atoi(argv[0]);
	if(nVal < 2)
	{
		ClientSettings *pSettings = g_pSettings;
		if(nVal == 1)
			pSettings->SetFloat(SETTINGS_SERVER, 10, 1.0f);
		else
			pSettings->SetFloat(SETTINGS_SERVER, 10, 0.0f);
	}
	else
		ConsolePrintf("Can't set AllowFOVChange to %i.", nVal);
}


static void CharacterSelection(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandByte(CMD_CHARACTERSELECTION, 0xff, true);
		return;
	}
	DBYTE nVal = atoi(argv[0]);
	if(nVal < 3)
		g_pSettings->SetFloat(SETTINGS_SERVER, 11, nVal);
	else
		ConsolePrintf("Can't set CharacterSelection to %i.", nVal);
}


static void CharacterChange(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandByte(CMD_CHARACTERCHANGE, 0xff, true);
		return;
	}
	DBYTE nVal = atoi(argv[0]);
	if(nVal < 3)
		g_pSettings->SetFloat(SETTINGS_SERVER, 12, nVal);
	else
		ConsolePrintf("Can't set CharacterChange to %i.", nVal);
}


static void PlayerColor(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_PLAYERCOLOR, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	if(fVal <= 100.0f && fVal >= 0.0f)
		g_pSettings->SetFloat(SETTINGS_PLAYER, 2, fVal);
	else
		ConsolePrintf("Can't set PlayerColor to %.1f.", fVal);
}


static void PlayerBrightness(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandFloat(CMD_PLAYERBRIGHTNESS, -1.0f, true);
		return;
	}
	float fVal = (float)atof(argv[0]);
	if(fVal <= 2.0f && fVal >= 0.0f)
		g_pSettings->SetFloat(SETTINGS_PLAYER, 3, fVal);
	else
		ConsolePrintf("Can't set PlayerBrightness to %.1f.", fVal);
}


static void PlayerName(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandString(CMD_PLAYERNAME, "", true);
		return;
	}
	char *pName = argv[0];
	if(!pName[0])
	{
		ConsolePrintf("Cannot not set PlayerName to nothing.");
		return;
	}
	g_pSettings->SetText(SETTINGS_PLAYER, 0, pName);
}


static void PlayerTitle(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandString(CMD_PLAYERTITLE, "", true);
		return;
	}
	char *pTitle = argv[0];
	if(strlen(pTitle) <= 0x40 && pTitle[0])
		g_pSettings->SetText(SETTINGS_PLAYER, 1, pTitle);
	else
		ConsolePrintf("Could not set PlayerTitle to that.");
}


static void PlayerTeam(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandByte(CMD_PLAYERTEAM, 0xff, true);
		return;
	}
	DBYTE nVal = atoi(argv[0]);
	if(nVal >= 8)
		ConsolePrintf("Could not set PlayerTeam to %i.", nVal);
	else
		g_pSettings->SetFloat(SETTINGS_PLAYER, 4, nVal);
}


static void Kill(int argc, char **argv)
{
	SendCommand(CMD_KILL, true);
}


static void KeepItems(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandByte(CMD_KEEPITEMS, 3, true);
		return;
	}
	DBYTE nVal = atoi(argv[0]);
	if(nVal < 2)
	{
		ClientSettings *pSettings = g_pSettings;
		if(nVal == 1)
			pSettings->SetFloat(SETTINGS_SERVER, 17, 1.0f);
		else
			pSettings->SetFloat(SETTINGS_SERVER, 17, 0.0f);
	}
	else
		ConsolePrintf("Can't set KeepItems to %i.", nVal);
}


void CmdGimme()
{
	SendCommand(CMD_GIMME, true);
}


static void Gimme(int argc, char **argv)
{
	CmdGimme();
}


void CmdNextPlayerClass()
{
	SendCommand(CMD_NEXTPLAYERCLASS, true);
}


static void NextPlayerClass(int argc, char **argv)
{
	CmdNextPlayerClass();
}


static void LevelVar(int argc, char **argv)
{
	char text[0x100];

	if(argc < 1 || argc > 2)
		return;

	text[0] = 0;
	if(argc == 1)
	{
		if(argv[0] && argv[0][0])
		{
			strncpy(text, argv[0], 0xff);
			text[0xff] = 0;
		}
		else
			text[0] = 0;
	}
	else
		FormatText(text, "%s %s", argv[0], argv[1]);
	SendCommandString(CMD_LEVELVAR, text, true);
}


static void ListItems(int argc, char **argv)
{
	if(g_pClientShell->IsNetClient() == true)
	{
		ConsolePrintf("\"ListItems\" command not allowed in multiplayer.");
		return;
	}
	SendCommand(CMD_LISTITEMS, true);
}


static void Give(int argc, char **argv)
{
	char text[0x400];

	if(g_pClientShell->IsNetClient() == true)
	{
		ConsolePrintf("\"Give\" command not allowed in multiplayer.");
		return;
	}

	bool bPamphlets = false;
	if(argc >= 1 && stricmp(argv[0], "pamphlets") == 0)
		bPamphlets = true;
	if(argc != 2 && !bPamphlets)
	{
		ConsolePrintf("Format: give <itemname> <amount>");
		ConsolePrintf("--------------------------------");
		ListItems(0, 0);
		return;
	}

	if(bPamphlets)
		strcpy(text, "pamphlet 1");
	else
	{
		text[0] = 0;
		for(int i=0; i < 2; i++)
		{
			if((int)(strlen(text) + strlen(argv[i]) + 1) > 0x3ff)
				break;
			strcat(text, argv[i]);
			if(i < 1)
				strcat(text, " ");
		}
	}
	SendCommandString(CMD_GIVE, text, true);
}


static void Force(int argc, char **argv)
{
	char text[0x400];

	if(g_pClientShell->IsNetClient() == true)
	{
		ConsolePrintf("\"Force\" command not allowed in multiplayer.");
		return;
	}
	if(argc != 2)
	{
		if(argv[0] && stricmp(argv[0], "list") == 0)
		{
			ListItems(0, 0);
			return;
		}
		ConsolePrintf("Format: force <itemname> <amount>");
		return;
	}

	text[0] = 0;
	for(int i=0; i < 2; i++)
	{
		if((int)(strlen(text) + strlen(argv[i]) + 1) > 0x3ff)
			break;
		strcat(text, argv[i]);
		if(i < 1)
			strcat(text, " ");
	}
	SendCommandString(CMD_FORCE, text, true);
}


static void ExitLevel(int argc, char **argv)
{
	SendCommand(CMD_EXITLEVEL, true);
}


static void ExitQuest(int argc, char **argv)
{
	SendCommand(CMD_EXITQUEST, true);
}


static void Skill(int argc, char **argv)
{
	if(argc != 1)
	{
		SendCommandByte(CMD_SKILL, 6, true);
		return;
	}
	DBYTE nVal = (DBYTE)atof(argv[0]);
	if(nVal < 5)
	{
		SendCommandByte(CMD_SKILL, nVal, true);
		g_pSettings->SetFloat(SETTINGS_GAME, 15, nVal);
	}
	else
		ConsolePrintf("Can't set Skill to %i.", nVal);
}


void RegisterConsoleCommands(ClientDE *pClientDE)
{
	if(!pClientDE)
		return;

	g_pCommonLT->RegisterConsoleProgram("noclip", NoClip);
	g_pCommonLT->RegisterConsoleProgram("spectator", Spectator);
	g_pCommonLT->RegisterConsoleProgram("leakfile", LeakFile);
	g_pCommonLT->RegisterConsoleProgram("weapon_attach", WeaponAttach);
	g_pCommonLT->RegisterConsoleProgram("weapon_scale", WeaponScale);
	g_pCommonLT->RegisterConsoleProgram("music", Music);
	g_pCommonLT->RegisterConsoleProgram("musiclist", MusicList);
	g_pCommonLT->RegisterConsoleProgram("musicunload", MusicUnload);
	g_pCommonLT->RegisterConsoleProgram("musicintensity", MusicIntensity);
	g_pCommonLT->RegisterConsoleProgram("musictransition", MusicTransition);
	g_pCommonLT->RegisterConsoleProgram("ch_angle", CrosshairAngle);
	g_pCommonLT->RegisterConsoleProgram("record", Record);
	g_pCommonLT->RegisterConsoleProgram("playdemo", PlayDemo);
	g_pCommonLT->RegisterConsoleProgram("ejump", EJump);
	g_pCommonLT->RegisterConsoleProgram("erun", ERun);
	g_pCommonLT->RegisterConsoleProgram("ewalk", EWalk);
	g_pCommonLT->RegisterConsoleProgram("ajump", AJump);
	g_pCommonLT->RegisterConsoleProgram("arun", ARun);
	g_pCommonLT->RegisterConsoleProgram("awalk", AWalk);
	g_pCommonLT->RegisterConsoleProgram("fallmin", FallMin);
	g_pCommonLT->RegisterConsoleProgram("fallmax", FallMax);
	g_pCommonLT->RegisterConsoleProgram("gaunt", Gauntlets);
	g_pCommonLT->RegisterConsoleProgram("boots", Boots);
	g_pCommonLT->RegisterConsoleProgram("Belt", Belt);
	g_pCommonLT->RegisterConsoleProgram("Breastplate", Breastplate);
	g_pCommonLT->RegisterConsoleProgram("Shoulders", Shoulders);
	g_pCommonLT->RegisterConsoleProgram("Mask", Mask);
	g_pCommonLT->RegisterConsoleProgram("NextMonster", NextMonster);
	g_pCommonLT->RegisterConsoleProgram("PrevMonster", PrevMonster);
	g_pCommonLT->RegisterConsoleProgram("AIDebug", AIDebug);
	g_pCommonLT->RegisterConsoleProgram("ChaseCam", ChaseCam);
	g_pCommonLT->RegisterConsoleProgram("FreeAmmo", FreeAmmo);
	g_pCommonLT->RegisterConsoleProgram("particles", Particles);
	g_pCommonLT->RegisterConsoleProgram("AutoRespawn", AutoRespawn);
	g_pCommonLT->RegisterConsoleProgram("TimeLimit", TimeLimit);
	g_pCommonLT->RegisterConsoleProgram("FragLimit", FragLimit);
	g_pCommonLT->RegisterConsoleProgram("Teamplay", Teamplay);
	g_pCommonLT->RegisterConsoleProgram("Hand2Hand", Hand2Hand);
	g_pCommonLT->RegisterConsoleProgram("GameType", GameType);
	g_pCommonLT->RegisterConsoleProgram("RespawnMode", RespawnMode);
	g_pCommonLT->RegisterConsoleProgram("RespawnType", RespawnType);
	g_pCommonLT->RegisterConsoleProgram("SuicidePenalty", SuicidePenalty);
	g_pCommonLT->RegisterConsoleProgram("FriendlyKillPenalty", FriendlyKillPenalty);
	g_pCommonLT->RegisterConsoleProgram("AllowFOVChange", AllowFOVChange);
	g_pCommonLT->RegisterConsoleProgram("CharacterSelection", CharacterSelection);
	g_pCommonLT->RegisterConsoleProgram("CharacterChange", CharacterChange);
	g_pCommonLT->RegisterConsoleProgram("PlayerColor", PlayerColor);
	g_pCommonLT->RegisterConsoleProgram("PlayerBrightness", PlayerBrightness);
	g_pCommonLT->RegisterConsoleProgram("PlayerName", PlayerName);
	g_pCommonLT->RegisterConsoleProgram("PlayerTitle", PlayerTitle);
	g_pCommonLT->RegisterConsoleProgram("PlayerTeam", PlayerTeam);
	g_pCommonLT->RegisterConsoleProgram("Kill", Kill);
	g_pCommonLT->RegisterConsoleProgram("KeepItems", KeepItems);
	g_pCommonLT->RegisterConsoleProgram("NextArmor", NextArmor);
	g_pCommonLT->RegisterConsoleProgram("PrevArmor", PrevArmor);
	g_pCommonLT->RegisterConsoleProgram("Gimme", Gimme);
	g_pCommonLT->RegisterConsoleProgram("LevelVar", LevelVar);
	g_pCommonLT->RegisterConsoleProgram("NextPlayerClass", NextPlayerClass);
	g_pCommonLT->RegisterConsoleProgram("Give", Give);
	g_pCommonLT->RegisterConsoleProgram("Force", Force);
	g_pCommonLT->RegisterConsoleProgram("ListItems", ListItems);
	g_pCommonLT->RegisterConsoleProgram("ExitLevel", ExitLevel);
	g_pCommonLT->RegisterConsoleProgram("ExitQuest", ExitQuest);
	g_pCommonLT->RegisterConsoleProgram("Skill", Skill);
}


// The server lets the client do a command.
void ReadConfirmCommand(HMESSAGEREAD hRead)
{
	DBYTE nCommand = g_pClientDE->ReadFromMessageByte(hRead);
	switch(nCommand)
	{
		case CMD_UNKNOWN2C:
			g_pClientShell->ToggleNoClip();
			break;

		case CMD_UNKNOWN2D:
			g_pClientShell->ToggleSpectator();
			break;

		case CMD_CHASECAM:
		{
			DBYTE nSide = g_pClientDE->ReadFromMessageByte(hRead);
			ToggleChaseCamera(nSide);
			break;
		}

		case CMD_NEXTPLAYERCLASS:
			g_pClientShell->Unknowncab70();
			break;

		default:
			ConsolePrintf("ConfirmCommand: Unknown command.");
			break;
	}
}
