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
#include "MarkerList.h"
#include "ObjectGroup.h"
#include "ServerShell.h"
#include "StringTable.h"
#include "TickCounter.h"

#ifndef SAFE_DELETE
#define SAFE_DELETE(p)	{if(p) {delete (p); (p) = 0;}}
#endif

// The functions that read the numbers of external_data.txt, one for each class.
// The files of the classes have them.
void	Init_100dd530();
void	Init_1009bff0();
void	Init_1008bf80();
void	Init_100a6d70();
void	Init_100680f0();
void	Init_100af080();
void	Init_100642c0();
void	Init_100837b0();
void	Init_10078d10();
void	Init_10080530();
void	Init_100a01c0();
void	Init_100a3990();
void	Init_100aa8d0();
void	Init_10088270();
void	Init_1009ce20();
void	Init_1008f940();
void	Init_100f58c0();

void	Unknown_1009c0e0();
void	Unknown_100fba60();
void	Unknown_100c5700();
void	Unknown_1003e2e0();

// 0x1015b4e8: the items that the player takes to the next level.
class CarryOver
{
	public:
		void	Init();			// 0x100d17a0
};
extern CarryOver	g_CarryOver;

PhysicsLT	*g_pPhysicsLT;
TickCounterMgr	g_TickCounters;
MarkerList	*g_pMarkerList;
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
	g_pMarkerList = new MarkerList;

	m_bServerApp = false;
	Unknown_100fba60();
	m_bNextLevel = false;
	m_bIntermission = false;
	Unknown_1009c0e0();

	g_ExternalData.Load("mapdata\\external_data.txt");

	Init_100dd530();
	Init_1009bff0();
	Init_1008bf80();
	Init_100a6d70();
	Init_100680f0();
	Init_100af080();
	Init_100642c0();
	Init_100837b0();
	Init_10078d10();
	Init_10080530();
	Init_100a01c0();
	Init_100a3990();
	Init_100aa8d0();
	Init_10088270();
	Init_1009ce20();
	Init_1008f940();
	Init_100f58c0();

	g_nPlayerUpdateTicks = g_TickCounters.Add("PlayerUpdateTicks");
	g_nObjectVisibleTicks = g_TickCounters.Add("ObjectVisibleTicks");

	g_CarryOver.Init();
}


ServerShell::~ServerShell()
{
	g_ExternalData.Free();

	SAFE_DELETE(g_pCharMgr);
	SAFE_DELETE(g_pObjectGroupMgr);
	SAFE_DELETE(g_pMarkerList);

	Unknown_100c5700();
	Unknown_1003e2e0();
}


SETUP_SERVERSHELL()

DEFINE_CLASSES()
