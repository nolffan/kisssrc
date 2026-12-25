// ServerShell.cpp -- the functions that the DLL exports, and the start and the
// end of the server shell.
//
// object.lto 0x100fcbd0 to 0x100fdb30. GameShell.cpp has the other functions of
// the shell. The names are ours, but for the exports.

#include <stdlib.h>
#include <string.h>
#include "cpp_engineobjects_de.h"
#include "cpp_server_de.h"
#include "BaseClass.h"
#include "CharMgr.h"
#include "ExternalData.h"
#include "IndexFile.h"
#include "CinematicScript.h"
#include "LevelStats.h"
#include "LevelVars.h"
#include "MonsterAnims.h"
#include "ObjectGroup.h"
#include "ServerShell.h"
#include "StringTable.h"
#include "TickCounter.h"

#ifndef SAFE_DELETE
#define SAFE_DELETE(p)	{if(p) {delete (p); (p) = 0;}}
#endif

// The functions that read the numbers of external_data.txt, one for each class.
// The files of the classes have them.
void	LoadWeaponData();
void	LoadSpawnerHealth();
void	LoadHeadlessData();
void	LoadStumpData();
void	LoadBallBusterData();
void	LoadUnipsychoData();
void	LoadArachniClownData();
void	LoadGasbagData();
void	LoadBladeMasterData();
void	LoadFatLadyData();
void	LoadStrutterFireData();
void	LoadStrutterIceData();
void	LoadTicklerData();
void	LoadGrinderData();
void	LoadStrongmanData();
void	LoadMeanieBeanieData();
void	LoadPlayerVelocities();

void	Unknown_1009c0e0();
void	InitConsoleCommands();
void	DeleteScripts();
void	DeleteLevelVars();

PhysicsLT	*g_pPhysicsLT;
MonsterAnimList	*g_pMonsterAnims;
CommonLT	*g_pCommonLT;
ServerShell	*g_pServerShell;
int			g_nPlayerUpdateTicks;	// 0x1016de5c
int			g_nObjectVisibleTicks;	// 0x1016de58

bool	g_Unknown1016da90;			// 0x1016da90


void SetUnknown1016da90(bool nValue)
{
	g_Unknown1016da90 = nValue;
}


bool GetUnknown1016da90()
{
	return g_Unknown1016da90;
}


BEGIN_EXTERNC()
	__declspec(dllexport) char* GetServerTimeStamp();
	__declspec(dllexport) char* GetServerBuild();
END_EXTERNC()


char* GetServerTimeStamp()
{
	return "Fri Feb  9 16:53:26 2001";
}


char* GetServerBuild()
{
	return "0.1";
}


ServerShellDE* CreateServerShell(ServerDE *pServerDE)
{
	g_pServerDE = pServerDE;

	LoadStringTable("SRes.dll");

	g_pServerShell = new ServerShell;

	g_pNodeIndices = new IndexFile("Models/NodeIndices.txt");
	g_pModelIndices = new IndexFile("Models/ModelIndices.txt");
	g_pSkinIndices = new IndexFile("Skins/SkinIndices.txt");
	g_pMusicIndices = new IndexFile("Music/MusicIndices.txt");
	g_pMessageIndices = new IndexFile("Hud/Info/Messages/MessageIndices.txt");
	g_pSpriteIndices = new IndexFile("Sprites/SpriteIndices.txt");
	g_pPamphletIndices = new IndexFile("interface/tome/pamphlets/PamphletIndices.txt");
	g_pGibIndices = new IndexFile("Models/GibIndices.txt");
	g_pWorldOrder = new IndexFile("Worlds/WorldOrder.txt");
	g_pTextureIndices = new IndexFile("Textures/TextureIndices.txt");
	g_pQuestNames = new IndexFile("Worlds/QuestNames.txt");
	g_pMapMessages = new IndexFile("MapData/MapMessages.txt");

	return (ServerShellDE*)g_pServerShell;
}


void DeleteServerShell(ServerShellDE *pShell)
{
	delete g_pNodeIndices;
	delete g_pModelIndices;
	delete g_pSkinIndices;
	delete g_pMusicIndices;
	delete g_pMessageIndices;
	delete g_pSpriteIndices;
	delete g_pPamphletIndices;
	delete g_pGibIndices;
	delete g_pWorldOrder;
	delete g_pTextureIndices;
	delete g_pQuestNames;
	delete g_pMapMessages;

	delete (ServerShell*)pShell;
}


ServerShell::ServerShell()
{
	strncpy(m_PlayerModel, "DEFAULT", 126);
	m_PlayerModel[126] = 0;

	InitGame();

	g_pPhysicsLT = g_pServerDE->Physics();
	g_pCommonLT = g_pServerDE->Common();

	DVector vGravity;
	VEC_SET(vGravity, 0.0f, -1200.0f, 0.0f);
	g_pPhysicsLT->SetGlobalForce(vGravity);

	g_pCharMgr = new CharMgr;
	g_pObjectGroupMgr = new ObjectGroupMgr;
	g_pMonsterAnims = new MonsterAnimList;

	m_bServerApp = false;
	InitConsoleCommands();
	m_bNextLevel = false;
	m_bIntermission = false;
	Unknown_1009c0e0();

	g_ExternalData.Load("mapdata\\external_data.txt");

	LoadWeaponData();
	LoadSpawnerHealth();
	LoadHeadlessData();
	LoadStumpData();
	LoadBallBusterData();
	LoadUnipsychoData();
	LoadArachniClownData();
	LoadGasbagData();
	LoadBladeMasterData();
	LoadFatLadyData();
	LoadStrutterFireData();
	LoadStrutterIceData();
	LoadTicklerData();
	LoadGrinderData();
	LoadStrongmanData();
	LoadMeanieBeanieData();
	LoadPlayerVelocities();

	g_nPlayerUpdateTicks = g_TickCounters.Add("PlayerUpdateTicks");
	g_nObjectVisibleTicks = g_TickCounters.Add("ObjectVisibleTicks");

	g_LevelStats.Init();
}


ServerShell::~ServerShell()
{
	g_ExternalData.Free();

	SAFE_DELETE(g_pCharMgr);
	SAFE_DELETE(g_pObjectGroupMgr);
	SAFE_DELETE(g_pMonsterAnims);

	DeleteScripts();
	DeleteLevelVars();
}


SETUP_SERVERSHELL()

DEFINE_CLASSES()
