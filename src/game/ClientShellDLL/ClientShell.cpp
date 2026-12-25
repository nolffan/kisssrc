// ClientShell.cpp -- the start and the end of the client shell.
//
// cshell.dll 0x200c58e0 to 0x200c7010. The names are ours, but for the
// functions of the SDK and the exports.

#include <windows.h>
#include "ClientShell.h"
#include "StringTable.h"
#include "Settings.h"
#include "BitmapFont.h"
#include "DisplayMgr.h"

// The sizes in the retail binary.
typedef char CheckShell[sizeof(CClientShell) == 0x17d0 ? 1 : -1];
typedef char CheckSettings[sizeof(ClientSettings) == 0x2610 ? 1 : -1];
typedef char CheckFont[sizeof(BitmapFont) == 0x53c ? 1 : -1];
typedef char CheckDisplay[sizeof(DisplayMgr) == 0x588 ? 1 : -1];


ClientDE		*g_pClientDE;			// 0x201c8dfc
CommonLT		*g_pCommonLT;			// 0x201c8de0
PhysicsLT		*g_pPhysicsLT;			// 0x201c8de4
CClientShell	*g_pClientShell;		// 0x201c8de8
void			*g_hLTDLLInstance;		// 0x201c8df8

ClientSettings	*g_pSettings;			// 0x201d30e4
MusicMgr		*g_pMusicMgr;			// 0x201d2788
HLOCALOBJ		g_hNewObject;			// 0x201d91fc


int		g_nUpdateTicks;
int		g_nClientMoveTicks;
int		g_nSFXUpdateTicks;
int		g_nSFXRemoveTicks;
int		g_nLightFlareTicks;
int		g_nParticleTicks;
int		g_nTorchTicks;
int		g_nSpurtTicks;
int		g_nBloodSplatTicks;
int		g_nFlowingWaterTicks;
int		g_nPolyGridTicks;
int		g_nWallDamageTicks;
int		g_nUniPsychoTicks;
int		g_nLightningTicks;
int		g_nWeaponTicks;
int		g_nPickupItemTicks;
int		g_nGalaxionTicks;
int		g_nSphereTicks;
int		g_nCylinderTicks;
int		g_nGibCloudTicks;
int		g_nTickerHeadTicks;
int		g_nTickerShotTicks;
int		g_nExplosionTicks;
int		g_nPlasmaSphereTicks;
int		g_nBarrelExplosionTicks;
int		g_nParticleCreateTicks;
int		g_nOldBloodTicks;
int		g_nNewBloodTicks;
int		g_nParticleDynamicTicks;
int		g_nParticleEmitterTicks;
int		g_nOldEmitterTicks;
int		g_nMiscTicks;
int		g_nCreateTicks;

DVector	g_vUp(0.0f, 1.0f, 0.0f);					// 0x201c8dd0
DVector	g_vUnitX(1.0f, 0.0f, 0.0f);					// 0x201c8dc0
DVector	g_vAxisY(0.0f, 1.0f, 0.0f);					// 0x201c8db0
DVector	g_vAxisZ(0.0f, 0.0f, 1.0f);					// 0x201c8da0
DVector	g_vDown(0.0f, -1.0f, 0.0f);					// 0x201c8d90
DVector	g_vZero(0.0f, 0.0f, 0.0f);					// 0x201c8d80
DVector	g_vHalf(0.5f, 0.5f, 0.5f);					// 0x201c8d70
DVector	g_vQuarter(0.25f, 0.25f, 0.25f);			// 0x201c8d60
DVector	g_vEighth(0.125f, 0.125f, 0.125f);			// 0x201c8d50
DVector	g_vSixteenth(0.0625f, 0.0625f, 0.0625f);	// 0x201c8d40
DVector	g_vOne(1.0f, 1.0f, 1.0f);					// 0x201c8d30


extern "C"
{
	__declspec(dllexport) char* GetClientTimeStamp();
	__declspec(dllexport) char* GetClientBuild();
	__declspec(dllexport) void GetClientShellFunctions(CreateClientShellFn *pCreate, DeleteClientShellFn *pDelete);
	__declspec(dllexport) int GetClientShellVersion();
	__declspec(dllexport) void SetInstanceHandle(void *handle);
}


char* GetClientTimeStamp()
{
	return "Mon Jan 22 15:20:45 2001";
}


char* GetClientBuild()
{
	return "113";
}


// The name of the user of the computer.
char* GetComputerUser()
{
	static char name[1024];			// 0x201c88a8
	static DWORD nLen;				// 0x201c8ca8

	nLen = sizeof(name);
	if(GetUserName(name, &nLen) != TRUE)
		name[0] = 0;
	return name;
}


ClientShellDE* CreateClientShell(ClientDE *pClientDE)
{
	g_pClientDE = pClientDE;
	g_pPhysicsLT = (PhysicsLT*)pClientDE->Physics();
	g_pCommonLT = pClientDE->Common();

	LoadStringTable("CRes.dll");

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

	return (ClientShellDE*)(new CClientShell);
}


void DeleteClientShell(ClientShellDE *pShell)
{
	if(g_pNodeIndices)
		delete g_pNodeIndices;
	if(g_pModelIndices)
		delete g_pModelIndices;
	if(g_pSkinIndices)
		delete g_pSkinIndices;
	if(g_pMusicIndices)
		delete g_pMusicIndices;
	if(g_pMessageIndices)
		delete g_pMessageIndices;
	if(g_pSpriteIndices)
		delete g_pSpriteIndices;
	if(g_pPamphletIndices)
		delete g_pPamphletIndices;
	if(g_pGibIndices)
		delete g_pGibIndices;
	if(g_pWorldOrder)
		delete g_pWorldOrder;
	if(g_pTextureIndices)
		delete g_pTextureIndices;
	if(g_pQuestNames)
		delete g_pQuestNames;

	CClientShell *pClientShell = (CClientShell*)pShell;
	if(pClientShell)
		delete pClientShell;
}


void GetClientShellFunctions(CreateClientShellFn *pCreate, DeleteClientShellFn *pDelete)
{
	*pCreate = CreateClientShell;
	*pDelete = DeleteClientShell;
}


int GetClientShellVersion()
{
	return 2;
}


void SetInstanceHandle(void *handle)
{
	g_hLTDLLInstance = handle;
}


CClientShell::CClientShell()
	: m_hCamera(0)
{
	InitEffects();

	g_nUpdateTicks = g_TickCounters.Add("CClientShell::Update Ticks");
	g_nClientMoveTicks = g_TickCounters.Add("ClientMove Ticks");
	g_nSFXUpdateTicks = g_TickCounters.Add("SFXMgr_Update Ticks");
	g_nSFXRemoveTicks = g_TickCounters.Add("SFXMgr_OnObjectRemove Ticks");
	g_nLightFlareTicks = g_TickCounters.Add("LightFlare Ticks");
	g_nParticleTicks = g_TickCounters.Add("Particle Ticks");
	g_nTorchTicks = g_TickCounters.Add("Torch Ticks");
	g_nSpurtTicks = g_TickCounters.Add("Spurt Ticks");
	g_nBloodSplatTicks = g_TickCounters.Add("BloodSplat Ticks");
	g_nFlowingWaterTicks = g_TickCounters.Add("FlowingWater Ticks");
	g_nPolyGridTicks = g_TickCounters.Add("PolyGrid Ticks");
	g_nWallDamageTicks = g_TickCounters.Add("WallDamage Ticks");
	g_nUniPsychoTicks = g_TickCounters.Add("UniPsycho Ticks");
	g_nLightningTicks = g_TickCounters.Add("Lightning Ticks");
	g_nWeaponTicks = g_TickCounters.Add("Weapon Ticks");
	g_nPickupItemTicks = g_TickCounters.Add("PickupItem Ticks");
	g_nGalaxionTicks = g_TickCounters.Add("Galaxion Update Ticks");
	g_nSphereTicks = g_TickCounters.Add("Sphere Update Ticks");
	g_nCylinderTicks = g_TickCounters.Add("Cylinder Update Ticks");
	g_nGibCloudTicks = g_TickCounters.Add("Gib Cloud Ticks");
	g_nTickerHeadTicks = g_TickCounters.Add("TickerHead Ticks");
	g_nTickerShotTicks = g_TickCounters.Add("TickerShot Ticks");
	g_nExplosionTicks = g_TickCounters.Add("Explosion Ticks");
	g_nPlasmaSphereTicks = g_TickCounters.Add("PlasmaSphere Ticks");
	g_nBarrelExplosionTicks = g_TickCounters.Add("Barrel Explosion Ticks");
	g_nParticleCreateTicks = g_TickCounters.Add("Particle Creation Ticks");
	g_nOldBloodTicks = g_TickCounters.Add("Old Blood Ticks");
	g_nNewBloodTicks = g_TickCounters.Add("New Blood Ticks");
	g_nParticleDynamicTicks = g_TickCounters.Add("Particle Dynamic Ticks");
	g_nParticleEmitterTicks = g_TickCounters.Add("Particle Emitter Ticks");
	g_nOldEmitterTicks = g_TickCounters.Add("Old Particle Emitter Ticks");
	g_nMiscTicks = g_TickCounters.Add("Miscellaneous Ticks");
	g_nCreateTicks = g_TickCounters.Add("Object Creation Ticks");

	g_pClientShell = this;
	m_pMoveMgr = 0;
	m_pDisplay = 0;
	m_pMenuMgr = 0;
	m_pCameraSway = 0;
	m_pScreenMgr = 0;
	m_pHudMgr = 0;
	m_pWeaponMgr = 0;
	m_pInventory = 0;
	m_pContainers = 0;
	m_Unknown1384 = 0;
	m_nPlayerState = 0;
	m_bInWorld = false;
	m_Unknown139d = false;
	m_Unknown139e = false;
	m_bHidePlayer = false;
	m_Unknown139f = true;
	m_Unknown13a0 = true;
	m_fLastSend = 0.0f;
	m_wUpdateFlags = 0;
	m_Unknown13a2 = true;
	m_Unknown13a4 = false;
	m_Unknown13a3 = false;
	m_Unknown13d0 = false;
	m_Unknown13d1 = false;
	m_bReadyToDraw = true;
	m_nLoadMode = 0;
	m_bSavePicture = false;
	memset(m_ConfigName, 0, sizeof(m_ConfigName));
	m_Unknown13ac = 0;
	m_Unknown13b0 = 24.0f;
	m_Unknown13b4 = 0;
	m_vCameraPos.Init();
	g_pSettings = 0;
	m_pTouchFn = 0;
	m_nState = CLIENTSTATE_NONE;
}
