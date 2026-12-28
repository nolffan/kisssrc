// ClientShell.cpp -- the start and the end of the client shell.
//
// cshell.dll 0x200c58e0 to 0x200c7010. The names are ours, but for the
// functions of the SDK and the exports.

#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <direct.h>
#include <io.h>
#include "ClientShell.h"
#include "BitmapFont.h"
#include "CameraStates.h"
#include "CameraSway.h"
#include "ClientInventory.h"
#include "ClientUtil.h"
#include "CommandIds.h"
#include "ConsoleCommands.h"
#include "ContainerEffects.h"
#include "ConVar.h"
#include "DisplayMgr.h"
#include "ExternalData.h"
#include "FogMgr.h"
#include "InputLock.h"
#include "ItemTypes.h"
#include "LevelStats.h"
#include "MapErrors.h"
#include "MonsterHealth.h"
#include "MouseLook.h"
#include "MoveMgr.h"
#include "MsgIds.h"
#include "MusicMgr.h"
#include "NetClient.h"
#include "ObjectCreate.h"
#include "PamphletViewer.h"
#include "Trace.h"
#include "Rotation.h"
#include "SaveFile.h"
#include "ScreenMgr.h"
#include "ScreenText.h"
#include "Settings.h"
#include "ShellParts.h"
#include "Sound.h"
#include "SoundStart.h"
#include "StrCopy.h"
#include "StringTable.h"
#include "VectorNorm.h"
#include "ViewSize.h"
#include "WeaponType.h"
#ifdef KISSSRC_MODERN
#include "../../modern/cshell/pad.h"
#include "../../modern/cshell/keys.h"
#include "../../modern/cshell/space.h"
void ModernStopMasterList();		// JoinTcpMenu.cpp
#endif

// The sizes in the retail binary.
typedef char CheckShell[sizeof(CClientShell) == 0x17d0 ? 1 : -1];
typedef char CheckSettings[sizeof(ClientSettings) == 0x2610 ? 1 : -1];
typedef char CheckFont[sizeof(BitmapFont) == 0x53c ? 1 : -1];
typedef char CheckDisplay[sizeof(DisplayMgr) == 0x588 ? 1 : -1];
typedef char CheckMusic[sizeof(MusicMgr) == 0x504 ? 1 : -1];
typedef char CheckSway[sizeof(CameraSway) == 0x10c ? 1 : -1];
typedef char CheckScreen1[sizeof(IntermissionScreen) == 0xdc ? 1 : -1];
typedef char CheckScreen2[sizeof(ScoreScreen) == 0xd8 ? 1 : -1];
typedef char CheckHud[sizeof(HudMgr) == 0x11c ? 1 : -1];
typedef char CheckMenu[sizeof(MenuMgr) == 0x105c ? 1 : -1];
typedef char CheckWeapons[sizeof(WeaponMgr) == 0x80 ? 1 : -1];
typedef char CheckNet[sizeof(NetClient) == 0x2a98 ? 1 : -1];


ClientDE		*g_pClientDE;			// 0x201c8dfc
CommonLT		*g_pCommonLT;			// 0x201c8de0
PhysicsLT		*g_pPhysicsLT;			// 0x201c8de4
CClientShell	*g_pClientShell;		// 0x201c8de8
void			*g_hLTDLLInstance;		// 0x201c8df8

ClientSettings	*g_pSettings;			// 0x201d30e4
SoundStart		*g_pSoundStart;			// 0x201d3104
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


void			LoadWeaponData();				// 0x200d6b30

extern char		*g_MessageNames[];				// 0x2011ca6c

DDWORD			g_nFrame;						// 0x201d2f98

static bool		g_bUnlockAfterLoad = false;		// 0x201c8dec: the next picture releases the keys
static bool		g_bDisconnected = false;		// 0x201c8ded
static int		g_nPictureFrames = 0;			// 0x201c8df0
static bool		g_bTicksOn = false;				// 0x201c8df4
static bool		g_bHasFocus = true;				// 0x201c8df5
static int		g_nMovie = 0;					// 0x201c8ddc
static bool		g_bWantPicture = true;			// 0x2011a8f4

static DGUID	g_AppGuid = {0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 1}};		// 0x2011a8f8

// The player cannot save a game in these levels.
static char	*g_BossLevels[] =		// 0x2011a908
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

static char	*g_IntroLevels[] =		// 0x2011a934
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

// The texts for MID_DEATH_MSG: the string and the names in it. 1 = killer and
// victim, 2 = victim and killer, 3 = the victim, 4 = the killer.
static int	g_DeathTexts[] =		// 0x2011dd78
{
	654, 633, 634, 640, 641, 642, 635, 643, 644, 636, 646, 647, 648, 638,
	645, 637, 649, 650, 651, 639, 652, 653, 657, 658, 659, 660, 661, 662
};

static int	g_DeathTextTypes[] =	// 0x2011dde8
{
	0, 1, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 3, 3, 3, 4, 4, 4, 4, 4, 4
};

static void	OnMessageDone(MessageWindow *pWindow);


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
	m_bSentReady = false;
	m_bReadVars = false;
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


CClientShell::~CClientShell()
{
	if(m_pWeaponMgr)
	{
		m_pWeaponMgr->Term();
		if(m_pWeaponMgr)
			delete m_pWeaponMgr;
	}
	if(m_pInventory)
	{
		m_pInventory->Clear();
		if(m_pInventory)
			delete m_pInventory;
	}
	if(m_pMenuMgr)
	{
		delete m_pMenuMgr;
		m_pMenuMgr = 0;
	}
	if(m_pMoveMgr)
	{
		delete m_pMoveMgr;
		m_pMoveMgr = 0;
	}
	if(m_pCameraSway)
	{
		delete m_pCameraSway;
		m_pCameraSway = 0;
	}
	if(m_pScreenMgr)
	{
		delete m_pScreenMgr;
		m_pScreenMgr = 0;
	}
	if(g_pSettings)
	{
		delete g_pSettings;
		g_pSettings = 0;
	}
	if(m_pHudMgr)
	{
		delete m_pHudMgr;
		m_pHudMgr = 0;
	}
	if(g_pMusicMgr)
	{
		delete g_pMusicMgr;
		g_pMusicMgr = 0;
	}
	if(g_pSoundStart)
	{
		delete g_pSoundStart;
		g_pSoundStart = 0;
	}
	if(m_pContainers)
	{
		delete m_pContainers;
		m_pContainers = 0;
	}
	TermMonsterHealth();
	TermMapErrors();
	if(m_pDisplay)
	{
		delete m_pDisplay;
		m_pDisplay = 0;
	}
}


void CClientShell::ShowMenu(bool bMenu, int nMenu, bool bSound)
{
	if(bMenu)
	{
		if(m_nState != CLIENTSTATE_MENU)
		{
			m_nState = CLIENTSTATE_MENU;
			m_pMenuMgr->Open(0, nMenu);
			PauseServer(true, true);
		}
	}
	else
	{
		m_nState = CLIENTSTATE_PLAY;
		if(bSound)
			m_pMenuMgr->Close(true);
		else
			m_pMenuMgr->Close(true);
		PauseServer(false, false);
	}

	if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
	{
		g_InputLock.Lock(IT_COMMANDS, DISABLE_MENU, 0.0f);
		g_InputLock.Lock(IT_SERVER_COMMANDS, DISABLE_MENU, 0.0f);
	}
	else
	{
		g_InputLock.Unlock(IT_COMMANDS, DISABLE_MENU, 0.5f);
		g_InputLock.Unlock(IT_SERVER_COMMANDS, DISABLE_MENU, 0.5f);
	}
}


void CClientShell::BindKeys()
{
	g_pCommonLT->RunConsoleString("bind \"keyboard\" \"F8\" \"Screenshot\"");
}


void CClientShell::InitConsoleVars()
{
	char text[0x40];

	sprintf(text, "+NumRuns %f", GetVarFloat("NumRuns") + 1.0f);
	g_pCommonLT->RunConsoleString(text);

	g_pCommonLT->SetConVar2("ShowClientTicks", "0", 0);
	g_pCommonLT->SetConVar2("c_DebugMessages", "0", 0);
	g_pCommonLT->SetConVar2("c_ClearScreen", "0", 0);
	g_pCommonLT->SetConVar2("CanvasParticles", "1", 0);

	float fGamma;
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar("Gamma");
	if(!hVar || (fGamma = g_pCommonLT->GetVarValueFloat(hVar)) == 0.0f)
		g_pCommonLT->SetConVar2("+Gamma", "1.0f", 0);
	else
	{
		sprintf(text, "+Gamma %f", fGamma);
		g_pCommonLT->RunConsoleString(text);
	}
}


void CClientShell::UpdateFOV()
{
	if(g_pSettings->m_Group2220[10].m_fValue < 10.0f || g_pSettings->m_Group2220[10].m_fValue > 170.0f)
		g_pSettings->SetFloat(SETTINGS_HUD, 10, 90.0f);
	SetFOV(g_pSettings->m_Group2220[10].GetFloat());
}


void CClientShell::SetFOV(float fDegrees)
{
	SetViewFOV(DEG_TO_RAD(fDegrees), &m_hCamera);
}


// Finds the server and starts the game. pAddress is "address" or "address:port".
bool CClientShell::Connect(char *pAddress)
{
	char address[32];
	char message[256];
	StartGameRequest request;
	char *pError;
	int nPort;

	timeGetTime();
	char *pPort = strstr(pAddress, ":");
	memset(&request, 0, sizeof(request));

	if(!g_NetClient.Init())
		pError = "\nCould not initialize\nnetworking.";
	else
	{
		NetService *pService = g_NetClient.FindService("TCP/IP");
		if(!pService)
			pError = "\nCould not initialize\nTCP/IP.";
		else
		{
			g_pClientDE->SelectService(pService->m_handle);
			if(!pPort)
			{
				nPort = (int)g_pSettings->m_Group1458[16].m_fValue;
				_snprintf(address, 15, "%s", pAddress);
			}
			else
			{
				nPort = atoi(pPort + 1);
				int nLen = pPort - pAddress;
				strncpy(address, pAddress, nLen);
				address[nLen] = 0;
			}

			g_pClientDE->StartQuery(pAddress);
			DWORD nStart = timeGetTime();
			do
			{
				g_pClientDE->UpdateQuery();
				if(g_NetClient.m_pSessions)
				{
					g_pClientDE->FreeSessionList(g_NetClient.m_pSessions);
					g_NetClient.m_pSessions = 0;
				}
				g_pClientDE->GetQueryResults(g_NetClient.m_pSessions);

				for(NetSession *pSession = g_NetClient.m_pSessions; pSession; pSession = pSession->m_pNext)
				{
					if(stricmp(pSession->m_HostIP, address) == 0)
					{
						g_pClientDE->EndQuery();
						g_NetClient.m_Data.Read();
						request.m_pClientData = &g_NetClient.m_Data;
						request.m_ClientDataLen = sizeof(ClientData);
						request.m_Type = STARTGAME_CLIENT;
						request.m_pNetSession = pSession;
						if(g_pClientDE->StartGame(&request) != DE_OK)
						{
							ConsolePrintf("Could not connect to %s", pAddress);
							return false;
						}

						m_pMenuMgr->Close(false);
						StartLoading(true);
						g_pClientDE->FreeSessionList(g_NetClient.m_pSessions);
						g_NetClient.m_pSessions = 0;
						return false;
					}
				}
			} while(timeGetTime() - nStart < 3000);

			g_pClientDE->EndQuery();
			_snprintf(message, sizeof(message)-1, "\nCould not connect\nto server at %s\nport %d.", address, nPort);
			pError = message;
		}
	}

	m_nState = CLIENTSTATE_MENU;
	m_pMenuMgr->Open(1, 0);
	if(pError)
		m_pMenuMgr->ShowMessage(pError);
	return false;
}


DRESULT CClientShell::OnEngineInitialized(struct RMode_t *pMode, DGUID *pAppGuid)
{
	*pAppGuid = g_AppGuid;
#ifdef KISSSRC_MODERN
	M22_Install(g_pClientDE);
#endif

	g_ExternalData.Load("mapdata\\external_data.txt");
	LoadWeaponData();
	g_nFrame = 0;
	RunConfig();
	InitConsoleVars();

	g_pMusicMgr = new MusicMgr;
	if(!g_pMusicMgr)
		return DE_ERROR;
	g_pMusicMgr->Init();

	m_pDisplay = new DisplayMgr;
	if(!m_pDisplay)
		return DE_ERROR;
	if(m_pDisplay->Init(pMode, false) != 0)
		return DE_ERROR;

	g_pSettings->Apply();
	BindKeys();

	ObjectCreateStruct create;
	create.Clear();
	create.m_ObjectType = OT_CAMERA;
	m_hCamera = CreateObject(&create);
	UpdateFOV();
	m_pDisplay->Draw();

	if(g_pSettings->IsOn(&g_pSettings->m_Group0444[0]))
		m_pDisplay->ShowTitle(m_hCamera);

	m_pMenuMgr = new MenuMgr;
	if(!m_pMenuMgr)
		return DE_ERROR;
	if(!m_pMenuMgr->Init(g_pClientDE, this))
	{
		g_pClientDE->CPrint("ERROR:  could not initialize menu.");
		return DE_ERROR;
	}

	m_pMoveMgr = new MoveMgr(this);
	if(!m_pMoveMgr)
		return DE_ERROR;
	m_pMoveMgr->Init(g_pClientShell);
	InitCamera();

	m_pCameraSway = new CameraSway;
	if(!m_pCameraSway)
		return DE_ERROR;

	m_pScreenMgr = new ScreenMgr;
	if(!m_pScreenMgr)
		return DE_ERROR;

	DVector vForce;
	VEC_SET(vForce, 0.0f, -1200.0f, 0.0f);
	g_pPhysicsLT->SetGlobalForce(vForce);
	RegisterConsoleCommands(g_pClientDE);

	m_pHudMgr = new HudMgr;
	if(!m_pHudMgr)
		return DE_ERROR;
	m_pHudMgr->Init(this);

	m_pWeaponMgr = new WeaponMgr;
	if(!m_pWeaponMgr)
		return DE_ERROR;
	m_pWeaponMgr->Init(this);

	m_pInventory = new ClientInventory(this);
	if(!m_pInventory)
		return DE_ERROR;
	m_pInventory->Init();

	m_pContainers = new ContainerEffects;
	if(!m_pContainers)
		return DE_ERROR;

	g_pSoundStart = new SoundStart;
	if(!g_pSoundStart)
		return DE_ERROR;
	g_pSoundStart->Init();

	g_ScreenText.Init("interface/arial7", 0, 324, 226, 100, -2);

	// The arguments of the command line.
	char *pRunWorld = GetVarString("runworld");
	char *pPlayDemo = GetVarString("playdemo");
	char *pConnect = GetVarString("connect");
	char *pHost = GetVarString("host");

	if(pConnect && pConnect[0])
		return Connect(pConnect);

	if(!(pHost && pHost[0]))
	{
		if(pRunWorld && pRunWorld[0])
		{
			char world[256];
			sprintf(world, "%s", GetVarString("runworld"));
			g_LevelStats.m_nRealm = GetWorldRealm(world);
			g_LevelStats.m_nDifficulty = (int)g_pSettings->m_Group0444[15].m_fValue;
			g_LevelStats.m_nCharacter = (int)g_pSettings->m_Group1110[5].m_fValue;
			if(!StartGame(world, 0, 1, 0, 0, 1))
			{
				ShowMenu(true, 0, false);
				m_pMenuMgr->ShowMessage(GetTableString(500));
			}
		}
		else if(pPlayDemo && pPlayDemo[0])
		{
			if(!StartGame("", 0, 1, 0, GetVarString("playdemo"), 1))
			{
				ShowMenu(true, 0, false);
				m_pMenuMgr->ShowMessage(GetTableString(501));
			}
		}
		else if(g_pSettings->IsOn(&g_pSettings->m_Group0444[0]))
		{
			m_nState = CLIENTSTATE_MENU;
			m_pMenuMgr->Open(1, 0);
		}
		else
			PlayNextMovie();
	}
	return DE_OK;
}


void CClientShell::OnEngineTerm()
{
	g_ExternalData.Free();
	m_nState = CLIENTSTATE_SHUTDOWN;
	if(m_hCamera)
		DeleteHooked(m_hCamera);
	m_hCamera = 0;

	if(m_nState == CLIENTSTATE_MENU)
		m_pMenuMgr->Close(false);
	if(g_pMusicMgr)
		g_pMusicMgr->Term();
	if(g_pSoundStart)
		g_pSoundStart->Term();
	TermEffects();
	TermCamera();
	SaveProfile();
#ifdef KISSSRC_MODERN
	M22_Uninstall();
	ModernStopMasterList();
#endif
}


void CClientShell::OnEnterWorld()
{
	g_ExternalData.GetInt("SpiritLance", IsNetClient() ? "DeathmatchAmmoPerShot" : "AmmoPerShot", &g_SpiritLance.m_nAmmoPerShot);

	m_bInWorld = true;
	m_nPlayerState = 0;
	m_bReadVars = true;
	g_bDisconnected = false;
	m_bSavePicture = false;
	g_bWantPicture = true;

	if(m_nState != CLIENTSTATE_LOADSCREEN)
	{
		m_pScreenMgr->Close();
		ShowMenu(false, 0, false);
	}

	m_wUpdateFlags |= 1;
	HidePlayer(false);
	m_pWeaponMgr->Init(this);
	m_pInventory->Init();
	m_pHudMgr->Unknown9fd70(m_nLoadMode);
	m_dwFragLimit = 0;
	m_fLevelTime = 0.0f;
	m_Unknown17cc = 1800.0f;
	InitMonsterHealth();
	InitMapErrors();
	m_pContainers->Reset();

	if(!IsNetClient())
	{
		char text[16];

		m_bReadyToDraw = false;
		sprintf(text, "%f", 1.0);
		g_pCommonLT->SetConVar("prediction", text);
		sprintf(text, "%f", 30.0);
		g_pCommonLT->SetConVar("updaterate", text);
	}
	else
	{
		m_bReadyToDraw = true;
		StartSavePicture();
	}
}


void CClientShell::OnExitWorld()
{
	if(IsNetClient() == true && m_nState != CLIENTSTATE_LOADSCREEN && m_nState != CLIENTSTATE_SHUTDOWN &&
		g_bDisconnected != true)
	{
		StartLoading(false);
	}

	m_bInWorld = false;
	m_bSentReady = false;
	if(m_nState != CLIENTSTATE_LOADING && m_nState != CLIENTSTATE_LOADSCREEN && m_nState != CLIENTSTATE_SHUTDOWN)
		m_pMenuMgr->Open(0, 0);

	m_pWeaponMgr->Term();
	m_pInventory->Clear();
	StopScene();
	g_InputLock.Clear();
}


void CClientShell::OnEvent(DDWORD dwEventID, DDWORD dwParam)
{
	switch(dwEventID)
	{
		case LTEVENT_DISCONNECT:
		{
			if(m_nState != CLIENTSTATE_SHUTDOWN)
			{
				if((dwParam & 0xfdffffff) == LT_INVALIDNETVERSION)
				{
					if(IsNetClient() == true)
					{
						ShowMenu(true, 0, false);
						m_pMenuMgr->ShowMessage(GetTableString(502));
					}
				}
				else if(IsNetClient() == true)
				{
					if(m_nState != CLIENTSTATE_MENU)
						ShowMenu(true, 0, false);
					if(m_nGameMode <= 0 || m_nGameMode > 2)
						m_pMenuMgr->ShowMessage(GetTableString(503));
				}
			}
			g_bDisconnected = true;
			break;
		}

		case LTEVENT_SHUTDOWN:
		case LTEVENT_RENDERALMOSTINITTED:
			break;

		case LTEVENT_RENDERINIT:
		{
			if(m_pDisplay->m_bNewMode == true)
			{
				if(m_pDisplay->m_nReason == 1 || m_pDisplay->m_nReason == 0 || m_pDisplay->m_nReason == 2)
					ShowMenu(false, 3, false);

				m_pDisplay->InitScreen();

				if(m_pDisplay->m_nReason == 1 || m_pDisplay->m_nReason == 0 || m_pDisplay->m_nReason == 2)
					ShowMenu(true, 3, false);

				m_pMenuMgr->OnNewMode();
				if(m_pDisplay->m_nReason == 1 || m_pDisplay->m_nReason == 0)
					m_pMenuMgr->OpenDisplayMenu(m_pDisplay->m_nReason);
			}
			else if(m_pMenuMgr && m_pMenuMgr->m_nState == MENUSTATE_OPEN)
				m_pMenuMgr->OnNewMode();

			if(g_pMusicMgr)
				g_pMusicMgr->Resume();
			g_bHasFocus = true;
			break;
		}

		case LTEVENT_RENDERTERM:
		{
			if(g_pMusicMgr)
				g_pMusicMgr->Pause();
			g_bHasFocus = false;
			break;
		}

		case 6:
		{
			m_bNewDisplay = true;
			break;
		}

		case 7:
		{
			// The engine is ready for console variables.
			if(!g_pSettings)
			{
				g_pSettings = new ClientSettings;
				if(g_pSettings)
					g_pSettings->Init();

				g_pCommonLT->SetConVar2("runworld", "", 0);
				g_pCommonLT->SetConVar2("playdemo", "", 0);
				g_pCommonLT->SetConVar2("connect", "", 0);
				g_pCommonLT->SetConVar2("password", "", 0);
				g_pCommonLT->SetConVar2("ip", "", 0);
				g_pCommonLT->SetConVar2("name", "", 0);
				g_pCommonLT->SetConVar2("team", "", 0);
				g_pCommonLT->SetConVar2("host", "", 0);
			}
			break;
		}

		default:
		{
			ShowMenu(true, 0, false);
			m_pMenuMgr->ShowMessage(GetTableString(504));
			break;
		}
	}
}


static inline void ReadVar(float *pValue, char *pName)
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar(pName);
	if(!hVar)
		*pValue = 0.0f;
	else
		*pValue = g_pCommonLT->GetVarValueFloat(hVar);
}


// The console variables that the level sets.
void CClientShell::ReadLevelVars()
{
	char text[200];
	char envMap[0x104];
	char panSky[0x104];

	m_bReadVars = false;
	g_pCommonLT->RunConsoleString("+ModelWarble 0");
	g_pCommonLT->RunConsoleString("+WarbleSpeed 15");
	g_pCommonLT->RunConsoleString("+WarbleScale .95");
	g_pCommonLT->RunConsoleString("ShadowTexture textures\\shadow.dtx");

	HCONSOLEVAR hVar = g_pCommonLT->GetConVar("PanSky");
	if(hVar)
		*(char*)&m_bPanSky = (char)g_pCommonLT->GetVarValueFloat(hVar);
	else
		m_bPanSky = false;

	// The second name is wrong in retail.
	ReadVar(&m_fPanSkyOffsetX, "PanSkyOffsetX");
#ifdef KISSSRC_MODERN
	ReadVar(&m_fPanSkyOffsetZ, "PanSkyOffsetZ");
#else
	ReadVar(&m_fPanSkyOffsetZ, "PanSkyOffsetX");
#endif
	ReadVar(&m_fPanSkyScaleX, "PanSkyScaleX");
	ReadVar(&m_fPanSkyScaleZ, "PanSkyScaleZ");

	hVar = g_pCommonLT->GetConVar("PanSkyTexture");
	if(!hVar)
		panSky[0] = 0;
	else
		_snprintf(panSky, 0x103, "%s", g_pCommonLT->GetVarValueString(hVar));
	if(m_bPanSky)
		g_pClientDE->SetGlobalPanTexture(0, panSky);

	hVar = g_pCommonLT->GetConVar("EnvironmentMap");
	if(!hVar)
		envMap[0] = 0;
	else
		_snprintf(envMap, 0x103, "%s", g_pCommonLT->GetVarValueString(hVar));
	char *pEnvMap = envMap;
	if(pEnvMap)
	{
		sprintf(text, "EnvMap %s", !pEnvMap[0] ? "Textures\\metal2.dtx" : pEnvMap);
		g_pCommonLT->RunConsoleString(text);
	}
	g_pCommonLT->RunConsoleString("EnvMapEnable 1");

	ReadVar(&m_vWind.x, "WindX");
	ReadVar(&m_vWind.y, "WindY");
	ReadVar(&m_vWind.z, "WindZ");

	sprintf(text, "saturate %d", (int)GetVarFloat("ServerSaturate"));
	g_pCommonLT->RunConsoleString(text);

	hVar = g_pCommonLT->GetConVar("FarZ");
	if(hVar)
	{
		float fFarZ = g_pCommonLT->GetVarValueFloat(hVar);
		if(fFarZ > 0.0f)
		{
			sprintf(text, "FarZ %d", (int)fFarZ);
			g_pCommonLT->RunConsoleString(text);
		}
	}

	g_FogMgr.ReadVars();

	if(g_pMusicMgr)
	{
		if(IsNetClient())
			g_pMusicMgr->UnloadSongs(SONG_LEVEL);
		else
			g_pMusicMgr->ReadLevelMusic();
	}
}


// Tells the server where the player looks, and the keys.
void CClientShell::SendPlayerUpdate()
{
	if(!g_pClientDE->GetClientObject())
		return;

	float fYaw, fPitch, fTime, fOldYaw, fOldPitch;
	DRotation rot;
	DVector vPos;
	bool bSend;

	m_wUpdateFlags |= 1;
	GetLookAngles(&fOldYaw, &fOldPitch);
	GetLookAngles(&fYaw, &fPitch);
	g_pClientDE->SetupEuler(&rot, 0.0f, fYaw, 0.0f);

	fTime = g_pClientDE->GetTime() - m_fLastSend;
	if(IsNetClient() == true)
		bSend = fTime >= 1.0f/15.0f;
	else
		bSend = fTime >= 1.0f/20.0f;

	if(m_pMoveMgr->m_bScene == true)
		m_wUpdateFlags |= 0x80;

	if((m_wUpdateFlags && bSend) || (m_wUpdateFlags & 0x20))
	{
		HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_PLAYER_UPDATE);
		g_pClientDE->WriteToMessageWord(hWrite, m_wUpdateFlags);
		if(m_wUpdateFlags & 0x20)
			g_pClientDE->WriteToMessageByte(hWrite, 1);
		if(m_wUpdateFlags & 1)
		{
			g_pClientDE->WriteToMessageFloat(hWrite, fPitch);
			g_pClientDE->WriteToMessageFloat(hWrite, fYaw);
			GetCameraPos(&vPos);
			g_pClientDE->WriteToMessageCompPosition(hWrite, &vPos);
		}
		if(m_wUpdateFlags & 0x80)
			g_pClientDE->WriteToMessageDWord(hWrite, GetControlFlags());
		g_pClientDE->EndMessage(hWrite);

		if(bSend)
			m_fLastSend = g_pClientDE->GetTime();
		m_wUpdateFlags = 0;
	}
}


// No function calls it.
void CClientShell::UpdateMenu()
{
	if(g_pClientDE)
		m_pMenuMgr->Update();
}


void CClientShell::UpdatePlayerVisibility()
{
	HLOCALOBJ hObject = g_pClientDE->GetClientObject();
	if(!hObject)
		return;

	DDWORD dwFlags = g_pClientDE->GetObjectFlags(hObject);
	if(m_bHidePlayer)
		g_pClientDE->SetObjectFlags(hObject, dwFlags | FLAG_VISIBLE);
	else
		g_pClientDE->SetObjectFlags(hObject, dwFlags & ~FLAG_VISIBLE);
}


void CClientShell::PreUpdate()
{
	if(m_nState == CLIENTSTATE_MOVIES || m_nState == CLIENTSTATE_ENDMOVIE)
		m_pDisplay->Clear();
}


void CClientShell::PlayEndMovie()
{
	m_nState = CLIENTSTATE_ENDMOVIE;
	if(g_pMusicMgr)
		g_pMusicMgr->SetVolume(0);

	char path[0x104];
	if(g_pClientDE->GetFullFilename("movies\\EndCine.smk", path, sizeof(path)) == DE_OK)
		g_pClientDE->StartVideo(path, PLAYBACK_FULLSCREEN);
}


void CClientShell::PlayNextMovie()
{
	char path[0x104];
	DRESULT dResult = DE_ERROR;

	m_nState = CLIENTSTATE_MOVIES;
	g_pClientDE->SetConsoleEnabled(DFALSE);

	if(g_nMovie >= 5)
	{
		g_pClientDE->SetConsoleEnabled(DTRUE);
		m_pDisplay->ShowTitle(m_hCamera);
		m_nState = CLIENTSTATE_MENU;
		m_pMenuMgr->Open(1, 0);
		return;
	}

	switch(g_nMovie)
	{
		case 0:
		{
			g_nMovie = 1;
			dResult = g_pClientDE->GetFullFilename("movies\\Gathering.smk", path, sizeof(path));
			if(dResult == DE_OK)
			{
				dResult = g_pClientDE->StartVideo(path, PLAYBACK_FULLSCREEN);
				if(dResult == DE_OK)
					return;
			}
			PlayNextMovie();
			break;
		}

		case 1:
		{
			g_nMovie = 2;
			dResult = g_pClientDE->GetFullFilename("movies\\LithTechLogo.smk", path, sizeof(path));
			if(dResult == DE_OK)
			{
				dResult = g_pClientDE->StartVideo(path, PLAYBACK_FULLSCREEN);
				if(dResult == DE_OK)
					return;
			}
			PlayNextMovie();
			break;
		}

		case 2:
		{
			g_nMovie = 3;
			dResult = g_pClientDE->GetFullFilename("movies\\ThirdLaw.smk", path, sizeof(path));
			if(dResult == DE_OK)
			{
				dResult = g_pClientDE->StartVideo(path, PLAYBACK_FULLSCREEN);
				if(dResult == DE_OK)
					return;
			}
			PlayNextMovie();
			break;
		}

		case 3:
		{
			g_nMovie = 4;
			if(g_pClientDE->GetFullFilename("movies\\IntroCine.smk", path, sizeof(path)) == DE_OK)
			{
				dResult = g_pClientDE->StartVideo(path, PLAYBACK_FULLSCREEN);
				if(dResult == DE_OK)
					return;
			}
			PlayNextMovie();
			// There is no break here in retail.
		}

		case 4:
		{
			g_nMovie = 5;
			if(g_pClientDE->GetFullFilename("movies\\blank.smk", path, sizeof(path)) == DE_OK)
				dResult = g_pClientDE->StartVideo(path, PLAYBACK_FULLSCREEN);
			if(dResult != DE_OK)
				PlayNextMovie();
			break;
		}
	}
}


void CClientShell::UpdateMovie()
{
	g_pClientDE->UpdateVideo();
	if(g_pClientDE->IsVideoPlaying() != VIDEO_PLAYING)
	{
		if(m_nState == CLIENTSTATE_ENDMOVIE)
		{
			ShowMenu(true, 0, false);
			m_pMenuMgr->OpenViewMenu();
		}
		else
			PlayNextMovie();
	}
}


// These print the ticks of a counter, or the sum of the ticks since the last frame.
#define PRINT_TICKS(n)	\
	ConsolePrintf("  % 30s: High % 6d : % 6d", g_TickCounters.GetName(n), g_TickCounters.GetMaxLast(n), g_TickCounters.GetLast(n))
#define PRINT_TICK_SUM(n)	\
	ConsolePrintf("  % 30s: High % 6d : % 6d", g_TickCounters.GetName(n), g_TickCounters.GetMaxTicks(n), g_TickCounters.GetTicks(n))

void CClientShell::Update()
{
	if(m_nState == CLIENTSTATE_NONE)
		return;
#ifdef KISSSRC_MODERN
	static bool bKeys = false;
	if(!bKeys)
	{
		bKeys = true;
		ModernKeyLayout();
	}
	ModernPadUpdate(this);
#endif

	m_fFrameTime = g_pClientDE->GetFrameTime();
	if(m_fFrameTime > 0.2f)
		m_fFrameTime = 0.2f;

	if(m_bReadVars == true)
		ReadLevelVars();

	bool bMove = true;
	bool bLook = true;
	bool bCamera = true;
	bool bEffects = true;
	bool bView = true;
	bool bHealth = true;
	bool bWeapon = true;

	switch(m_nState)
	{
		case CLIENTSTATE_PLAY:
			break;

		case CLIENTSTATE_PAUSED:
			bHealth = false;
			bEffects = false;
			bWeapon = false;
			bMove = false;
			break;

		case CLIENTSTATE_MOVIES:
		case CLIENTSTATE_ENDMOVIE:
			UpdateMovie();
			return;

		case CLIENTSTATE_MENU:
		case 14:
			bHealth = false;
			bEffects = false;
			bWeapon = false;
			break;

		case CLIENTSTATE_SCORES:
			bLook = false;
			bMove = true;
			bCamera = false;
			bEffects = false;
			bView = false;
			bHealth = false;
			break;

		case CLIENTSTATE_LOADING:
		case CLIENTSTATE_LOADSCREEN:
			bHealth = false;
			break;

		default:
			ConsolePrintf("Unhandled GameState %i", m_nState);
			break;
	}

	float fTime = g_pClientDE->GetFrameTime();
	if(fTime < 0.0f)
		fTime = 0.0f;
	else if(fTime > 0.2f)
		fTime = 0.2f;

	g_InputLock.Update();
	g_FogMgr.Update(fTime);

	if(m_nState == CLIENTSTATE_PLAY && g_bHasFocus == true)
		m_fLevelTime += m_fFrameTime;
	if(m_Unknown17cc > 0.0f)
		m_Unknown17cc -= m_fFrameTime;

	if(!m_bSentReady)
	{
		m_bSentReady = true;
		SendReady();
	}

	if(bLook == true)
		UpdateLook();

	if(bMove == true)
	{
		g_TickCounters.Start(g_nClientMoveTicks);
		m_pMoveMgr->Update();
		g_TickCounters.Stop(g_nClientMoveTicks);
	}

	if(bCamera == true)
		UpdateCamera();

	if(bWeapon)
	{
		if(GetControlFlags() & (CONTROL_FIRE|CONTROL_USE))
			OnFire();
		m_pWeaponMgr->Update(fTime);
	}

	if(bEffects == true)
	{
		g_TickCounters.Start(g_nSFXUpdateTicks);
		UpdateEffects();
		g_TickCounters.Stop(g_nSFXUpdateTicks);
	}

	if(bHealth == true)
		UpdateMonsterHealth(fTime);
	UpdateMapErrors(fTime);

	SendPlayerUpdate();
	m_pMoveMgr->SendView();

	if(bView == true)
	{
		m_pCameraSway->Update(m_hCamera, m_fFrameTime);
		UpdateContainers();
	}
	UpdatePlayerVisibility();

	if(m_nState != CLIENTSTATE_PAUSED)
	{
		float fShow = GetVarFloat("ShowClientTicks");
		if(fShow > 0.0f)
		{
			if(!g_bTicksOn)
			{
				for(int i=0; i < g_TickCounters.m_nMax; i++)
					g_TickCounters.Clear(i);
			}
			g_bTicksOn = true;

			ConsolePrintf("------------- Client Ticks -------------");
			PRINT_TICKS(g_nUpdateTicks);
			PRINT_TICKS(g_nClientMoveTicks);
			PRINT_TICKS(g_nSFXUpdateTicks);
			PRINT_TICK_SUM(g_nCreateTicks);
			PRINT_TICK_SUM(g_nSFXRemoveTicks);
			PRINT_TICK_SUM(g_nMiscTicks);
			if(fShow > 1.0f)
			{
				PRINT_TICK_SUM(g_nParticleCreateTicks);
				PRINT_TICK_SUM(g_nParticleDynamicTicks);
				PRINT_TICK_SUM(g_nOldBloodTicks);
				PRINT_TICK_SUM(g_nNewBloodTicks);
				PRINT_TICK_SUM(g_nParticleEmitterTicks);
				PRINT_TICK_SUM(g_nOldEmitterTicks);
			}
			if(fShow > 2.0f)
			{
				PRINT_TICK_SUM(g_nLightFlareTicks);
				PRINT_TICK_SUM(g_nParticleTicks);
				PRINT_TICKS(g_nTorchTicks);
				PRINT_TICKS(g_nSpurtTicks);
				PRINT_TICK_SUM(g_nBloodSplatTicks);
				PRINT_TICKS(g_nFlowingWaterTicks);
				PRINT_TICKS(g_nPolyGridTicks);
				PRINT_TICKS(g_nWallDamageTicks);
				PRINT_TICKS(g_nUniPsychoTicks);
				PRINT_TICKS(g_nLightningTicks);
				PRINT_TICKS(g_nWeaponTicks);
				PRINT_TICKS(g_nPickupItemTicks);
				PRINT_TICKS(g_nGalaxionTicks);
				PRINT_TICK_SUM(g_nSphereTicks);
				PRINT_TICK_SUM(g_nCylinderTicks);
				PRINT_TICK_SUM(g_nGibCloudTicks);
				PRINT_TICK_SUM(g_nTickerHeadTicks);
				PRINT_TICK_SUM(g_nTickerShotTicks);
				PRINT_TICK_SUM(g_nExplosionTicks);
				PRINT_TICK_SUM(g_nPlasmaSphereTicks);
				PRINT_TICK_SUM(g_nBarrelExplosionTicks);
			}
		}
		else
			g_bTicksOn = false;

		g_TickCounters.ResetAll();
	}

	Draw();
	g_nFrame++;
}


static bool IsBossLevel(char *pWorld)		// 0x200c9c80
{
	for(char **ppName = g_BossLevels; *ppName; ppName++)
	{
		if(stricmp(*ppName, pWorld) == 0)
			return true;
	}
	return false;
}


static bool IsIntroLevel(char *pWorld)		// 0x200c9cc0
{
	for(char **ppName = g_IntroLevels; *ppName; ppName++)
	{
		if(stricmp(*ppName, pWorld) == 0)
			return true;
	}
	return false;
}


void CClientShell::PostUpdate()
{
	if(m_pDisplay->m_bNewMode == true)
	{
		ShowMenu(false, 0, false);
		if(m_pDisplay)
		{
			if(m_pDisplay->m_nReason == 1)
				m_pDisplay->Init(&m_pDisplay->m_NewMode, false);
			else
				m_pDisplay->Init(&m_pDisplay->m_NewMode, true);
		}
		UpdateFOV();
		m_pDisplay->m_bNewMode = false;
	}

	if(m_nState == CLIENTSTATE_MOVIES || m_nState == CLIENTSTATE_ENDMOVIE)
		m_pDisplay->Flip(0);
}


void CClientShell::OnCommandOn(int command)
{
	if(!g_InputLock.m_dwLocks[IT_KEYS])
	{
		switch(command)
		{
			case 30:		// Quit
			{
				g_pClientDE->Shutdown();
				break;
			}

			case 60:		// SaveGame
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				if(IsBossLevel(m_WorldName) == true)
				{
					g_ScreenText.Print("You cannot save in a boss encounter.", 3.0f, 0, 1);
					break;
				}
				if(IsIntroLevel(m_WorldName) == true)
				{
					g_ScreenText.Print(GetTableString(594), 3.0f, 0, 1);
					break;
				}
				ShowMenu(true, 1, false);
				m_pMenuMgr->OpenSaveMenu();
				break;
			}

			case 61:		// LoadGame
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				ShowMenu(true, 1, false);
				m_pMenuMgr->OpenLoadMenu();
				break;
			}

			case 62:		// QuickSave
			{
				if(IsNetClient())
				{
					g_ScreenText.Print("Can't quicksave in deathmatch.", 3.0f, 0, 0);
					break;
				}
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				if(g_PamphletViewer.m_bOpen)
					break;
				if(IsBossLevel(m_WorldName) == true)
				{
					g_ScreenText.Print(GetTableString(592), 3.0f, 0, 1);
					break;
				}
				if(IsIntroLevel(m_WorldName) == true)
				{
					g_ScreenText.Print(GetTableString(594), 3.0f, 0, 1);
					break;
				}

				SaveFolder folder(g_pSettings->m_Group0444[1].m_Text);
				folder.SaveGame("QuickSave", true, 0);
				break;
			}

			case 63:		// QuickLoad
			{
				if(IsNetClient())
				{
					g_ScreenText.Print("Can't quickload in deathmatch.", 3.0f, 0, 0);
					break;
				}
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;

				int nRealm, nCharacter, nDifficulty;
				if(ReadSaveInfo("QuickSave", &nRealm, &nCharacter, &nDifficulty) == true)
				{
					g_LevelStats.m_nDifficulty = nDifficulty;
					g_LevelStats.m_nRealm = nRealm;
					g_LevelStats.m_nCharacter = nCharacter;
					StartGame(0, "QuickSave", 6, 0, 0, 0);
				}
				else
					g_ScreenText.Print(GetTableString(590), 3.0f, 0, 1);
				break;
			}

			case 70:		// Toggle_Health_Display
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->Command(HUD_HEALTH, "toggle", (void*)1);
				break;
			}

			case 71:		// Toggle_Ammo_Display
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->Command(HUD_AMMO, "toggle", (void*)1);
				break;
			}

			case 77:		// Toggle_Weapons_Display
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->Command(HUD_3, "toggle", (void*)1);
				break;
			}

			case 78:		// Toggle_Armor_Display
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->Command(HUD_4, "toggle", (void*)1);
				break;
			}

			case 79:		// Toggle_Clue_Display
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->Command(HUD_CLUE, "toggle", (void*)1);
				break;
			}

			case 80:		// Toggle_Score_Display
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->Command(7, "toggle", (void*)1);
				break;
			}

			case 81:		// Toggle_Time_Display
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->Command(8, "toggle", (void*)1);
				break;
			}

			case 82:		// Toggle_Stats_Display
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->Command(HUD_9, "toggle", (void*)1);
				m_pHudMgr->Command(HUD_TIMERS, "toggle", (void*)1);
				break;
			}

			case 86:		// IncreaseHudDisplayLevel
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->ShowMore();
				break;
			}

			case 87:		// DecreaseHudDisplayLevel
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->ShowLess();
				break;
			}

			case 90:		// NoClip
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				SendNoClip();
				break;
			}

			case 91:		// NoTarget
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				CmdNoTarget();
				break;
			}

			case 92:		// Spectator
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				SendSpectator();
				break;
			}

			case 93:		// Invuln
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				CmdInvulnerable();
				break;
			}

			case 94:		// ChaseCam
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				CmdChaseCam();
				break;
			}

			case 95:		// Debug1
			{
				g_ScreenText.Print("", 3.0f, 0, 0);
				break;
			}

			case 96:		// Debug2
			{
				HLOCALOBJ *phObject = &GetMoveMgr()->m_hObject;
				DDWORD dwFlags = g_pClientDE->GetObjectFlags2(*phObject);
				if(dwFlags & 0x40000000)
					g_pClientDE->SetObjectFlags2(*phObject, dwFlags & ~0x40000000);
				else
					g_pClientDE->SetObjectFlags2(*phObject, dwFlags | 0x40000000);
				break;
			}

			case 97:		// CyclePlayerClass
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				CmdNextPlayerClass();
				break;
			}

			case 98:		// GimmieGimmieGimmie
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				CmdGimme();
				break;
			}

			case 99:		// CameraLock
			{
				if(IsCameraFrozen() == true)
					UnfreezeCamera();
				else
					FreezeCamera();
				break;
			}

			case 100:		// NextArmor
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				CmdNextArmor();
				break;
			}

			case 101:		// PrevArmor
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				CmdPrevArmor();
				break;
			}

			case 102:		// NextMonster
			{
				SendCommand(CMD_NEXTMONSTER, true);
				break;
			}

			case 103:		// PrevMonster
			{
				SendCommand(CMD_PREVMONSTER, true);
				break;
			}

			case 104:		// RestartLevel
			{
				if(!StartGame(m_WorldName, 0, 1, 0, 0, 1))
				{
					ShowMenu(true, 0, false);
					m_pMenuMgr->ShowMessage(GetTableString(500));
				}
				break;
			}
		}
	}

	if(!g_InputLock.m_dwLocks[IT_COMMANDS])
	{
		switch(command)
		{
			case 40:		// WalkRunToggle
			{
				if(m_pMoveMgr)
					m_pMoveMgr->m_bAlwaysRun = m_pMoveMgr->m_bAlwaysRun != true;
				break;
			}

			case 41:		// Scoreboard
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				if(IsInWorld() && IsNetClient() && m_pScreenMgr->m_nType != SCREEN_INTERMISSION)
				{
					if(AreScoresOn())
						m_pScreenMgr->Close();
					else
						m_pScreenMgr->Open(SCREEN_SCORES);
				}
				break;
			}

			case 50:		// Weapon_1
			case 51:
			case 52:
			case 53:
			{
				// A test of the music.
				if(GetVarFloat("music_test") != 0.0f)
				{
					switch(command)
					{
						case 50:
						{
							g_pMusicMgr->SetBoundary(false);
							g_pMusicMgr->Stop();
							g_pMusicMgr->UnloadSongs(SONG_LEVEL);
							g_pMusicMgr->LoadSong("song2", SONG_LEVEL);
							g_pMusicMgr->Play("song2");
							g_pMusicMgr->SetVolume(2);
							break;
						}

						case 51:
						{
							g_pMusicMgr->SetBoundary(false);
							g_pMusicMgr->Stop();
							g_pMusicMgr->UnloadSongs(SONG_LEVEL);
							g_pMusicMgr->LoadSong("song1", SONG_LEVEL);
							g_pMusicMgr->Play("song1");
							g_pMusicMgr->SetVolume(2);
							break;
						}

						case 52:
						{
							g_pMusicMgr->SetBoundary(false);
							g_pMusicMgr->Stop();
							g_pMusicMgr->UnloadSongs(SONG_LEVEL);
							g_pMusicMgr->LoadSong("song4", SONG_LEVEL);
							g_pMusicMgr->Play("song4");
							g_pMusicMgr->SetVolume(2);
							break;
						}

						case 53:
						{
							g_pMusicMgr->Stop();
							g_pMusicMgr->SetBoundary(false);
							g_pMusicMgr->UnloadSongs(SONG_LEVEL);
							g_pMusicMgr->LoadSong("song8", SONG_LEVEL);
							g_pMusicMgr->Play("song8");
							g_pMusicMgr->SetVolume(2);
							break;
						}
					}
					break;
				}
				// There is no break here in retail: the same as the other weapons.
			}

			case 54:
			case 55:		// Weapon_6
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pWeaponMgr->Select(g_CharacterWeapons[m_pWeaponMgr->GetCharacter()][command - 50], true);
				break;
			}

			case 56:		// NextWeapon
			{
				m_pWeaponMgr->SelectPrev();
				break;
			}

			case 57:		// PrevWeapon
			{
				m_pWeaponMgr->SelectNext();
				break;
			}

			case 58:		// UseJackInTheBox
			{
				if(g_pClientShell->m_pInventory->Find(ITEM_JACKINTHEBOX))
				{
					Rotation rot;
					DVector vPos;
					g_pClientShell->GetCameraRotation(&rot);
					g_pClientShell->GetCameraPos(&vPos);

					HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_HUD_INV_USE);
					g_pClientDE->WriteToMessageByte(hWrite, ITEM_JACKINTHEBOX);
					g_pClientDE->WriteToMessageVector(hWrite, &vPos);
					g_pClientDE->WriteToMessageRotation(hWrite, &rot);
					g_pClientDE->EndMessage(hWrite);
				}
				break;
			}

			case 59:		// UseHawkEyes
			{
				m_pWeaponMgr->m_Zoom.Toggle(70.0f, 0.25f);
				break;
			}

			case 65:		// UseRageOrb
			{
				Rotation rot;
				DVector vPos;
				int nItem;
				g_pClientShell->GetCameraRotation(&rot);
				g_pClientShell->GetCameraPos(&vPos);

				if(g_pClientShell->m_pInventory->Find(ITEM_RAGEORB))
					nItem = ITEM_RAGEORB;
				else if(g_pClientShell->m_pInventory->Find(ITEM_BLACKDIAMOND))
					nItem = ITEM_BLACKDIAMOND;
				else
					break;

				HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_HUD_INV_USE);
				g_pClientDE->WriteToMessageByte(hWrite, nItem);
				g_pClientDE->WriteToMessageVector(hWrite, &vPos);
				g_pClientDE->WriteToMessageRotation(hWrite, &rot);
				g_pClientDE->EndMessage(hWrite);
				break;
			}

			case 72:		// Toggle_Inventory_Display
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->Command(HUD_INVENTORY, "autohide", 0);
				break;
			}

			case 73:		// NextInv
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->Command(HUD_INVENTORY, "next", 0);
				break;
			}

			case 74:		// PrevInv
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->Command(HUD_INVENTORY, "prev", 0);
				break;
			}

			case 75:		// Use_Inventory_Item
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				if(m_nPlayerState == PLAYERSTATE_ALIVE)
					m_pHudMgr->Command(HUD_INVENTORY, "use", 0);
				break;
			}

			case 76:		// Toggle_State_Display
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				m_pHudMgr->Command(HUD_CHAOS, "toggle", (void*)1);
				break;
			}

			case 88:		// UseCrystalBall
			{
				if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
					break;
				if(m_nPlayerState == PLAYERSTATE_ALIVE && m_pHudMgr && m_pHudMgr->m_pItems[HUD_INFO] &&
					!g_pClientShell->IsNetClient())
				{
					m_pHudMgr->m_pItems[HUD_INFO]->Command("toggle", 0);
				}
				break;
			}
		}
	}

	// MultiplayerMessage
	if(command == 42 && g_pClientShell->IsNetClient() && !m_Messages.IsOpen())
	{
		char text;
		int nWidth = m_pDisplay->m_nWidth;

		m_Messages.Init(g_pClientDE, 0, m_pDisplay);
		m_Messages.LoadBox(GetTableString(625), &text, nWidth, 5, false);
		m_Messages.m_nX = 0;
		if(m_pHudMgr->IsVisible() && m_pScreenMgr->m_nType != SCREEN_INTERMISSION)
			m_Messages.m_nY = 410;
		else
			m_Messages.m_nY = 462;
		m_Messages.SetToolTip(GetTableString(95));
		m_Messages.m_pfnDone = OnMessageDone;
		m_Messages.SetOpen(true);
		g_InputLock.Lock(IT_COMMANDS, 0x20, 0.0f);
		g_InputLock.Lock(IT_KEYS, 0x20, 0.0f);
	}
}


void CClientShell::OnCommandOff(int command)
{
}


void CClientShell::Unknowncab70()
{
}


bool CClientShell::IsNetClient()
{
	if(g_pClientDE)
	{
		int nMode = 0;
		g_pClientDE->GetGameMode(&nMode);
		if(nMode != STARTGAME_NORMAL && nMode != GAMEMODE_NONE)
			return true;
	}
	return false;
}


bool CClientShell::IsInWorld()
{
	if(g_pClientDE)
	{
		HLOCALOBJ hObject = g_pClientDE->GetClientObject();
		if(m_bInWorld && m_nPlayerState && hObject)
			return true;
	}
	return false;
}


void CClientShell::SendReady()
{
	if(!g_pClientDE || IsNetClient() == true)
		return;
	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_SINGLEPLAYER_START);
	g_pClientDE->EndMessage(hWrite);
}


void CClientShell::ReadPlayerState(HMESSAGEREAD hRead)
{
	int nLoad = 6;

	m_nPlayerState = g_pClientDE->ReadFromMessageByte(hRead);
	if(!IsNetClient())
		nLoad = g_pClientDE->ReadFromMessageByte(hRead);

	if(m_nPlayerState == PLAYERSTATE_DEAD)
	{
		StartDeathCamera(0);
		m_pWeaponMgr->Show(false);
		if(g_pMusicMgr)
			g_pMusicMgr->SetVolume(1);
		if(m_pHudMgr->m_pItems[HUD_CHAOS])
			((HudChaos*)m_pHudMgr->m_pItems[HUD_CHAOS])->Reset();
		if(IsNetClient())
		{
			if(m_pWeaponMgr->m_pCurrent)
				m_pWeaponMgr->m_pCurrent->HideLight();
			m_pWeaponMgr->ForceReady(ITEM_FISTS);
		}
	}
	else if(m_nPlayerState == PLAYERSTATE_ALIVE)
	{
		StartPlayerCamera();
		m_pWeaponMgr->Show(true);
		if(nLoad != 6 && !IsNetClient())
			SetLookPitch(0.0f);
	}
}


void CClientShell::OnMessage(DBYTE messageID, HMESSAGEREAD hMessage)
{
	if(!g_pClientDE)
		return;

	if(GetVarFloat("c_DebugMessages") != 0.0f)
		ConsolePrintf("Client OnMessage: %i %s", messageID, g_MessageNames[messageID]);

	switch(messageID)
	{
		case MID_UPDATE_STATS:
		{
			g_LevelStats.ReadChanges(hMessage);
			break;
		}

		case MID_PICKUPS_SOUND:
		{
			int nItem = g_pClientDE->ReadFromMessageByte(hMessage);
			DBYTE nID = g_pClientDE->ReadFromMessageByte(hMessage);
			if(g_NetClient.m_nID == nID)
			{
				SoundInfo sound;
				sound.PlayLocal(g_ItemTypes[nItem].m_pSound, 0, 0);
				m_pCameraSway->StartPickup(128);
			}
			else
			{
				PlayerView *pView = g_NetClient.m_Views.Find(nID);
				if(pView)
				{
					DVector vPos;
					g_pClientDE->GetObjectPos(pView->m_hObject, &vPos);
					SoundInfo sound;
					sound.Play3D(g_ItemTypes[nItem].m_pSound, &vPos, 0, SOUNDRADIUS_MEDIUM, 0);
				}
			}
			break;
		}

		case MID_PLAYERHIT_SOUND:
		{
			SoundInfo sound;
			sound.PlayLocal("sounds/player/playerhit.wav", 1, 0);
			break;
		}

		case MID_PLAYER_STATE_CHANGE:
		{
			ReadPlayerState(hMessage);
			break;
		}

		case MID_PHYSICS_UPDATE:
		{
			if(m_pMoveMgr)
				m_pMoveMgr->ReadPhysics(hMessage);
			break;
		}

		case MID_PLAYER_ADD_VELOCITY:
		{
			if(m_pMoveMgr)
				m_pMoveMgr->ReadImpulse(hMessage);
			break;
		}

		case MID_PLAYER_FORCE_VELOCITY:
		{
			if(m_pMoveMgr)
				m_pMoveMgr->ReadVelocity(hMessage);
			break;
		}

		case MID_PLAYER_SERVER_FORCE_POS:
		{
			if(m_pMoveMgr)
				m_pMoveMgr->ReadPos(hMessage);
			break;
		}

		case MID_PLAYER_ORIENTATION:
		{
			DVector vAngles;
			g_pClientDE->ReadFromMessageVector(hMessage, &vAngles);
			if(g_pClientDE->ReadFromMessageByte(hMessage) == true)
			{
				PlayerView *pView = g_NetClient.m_Views.Find(g_NetClient.m_nID);
				if(pView)
					pView->SetAngles(vAngles.y, vAngles.x);
				else
					SetLookAngles(vAngles.y, vAngles.x);
			}
			else
				SetLookAngles(vAngles.y, vAngles.x);
			break;
		}

		case MID_PLAYER_INFOCHANGE:
		{
			ReadInfoChange(hMessage);
			break;
		}

		case MID_WEAPON_SELECT:
		{
			m_pWeaponMgr->Select(g_pClientDE->ReadFromMessageByte(hMessage), true);
			break;
		}

		case MID_WEAPON_FORCEREADY:
		{
			m_pWeaponMgr->ForceReady(g_pClientDE->ReadFromMessageByte(hMessage));
			break;
		}

		case MID_WEAPON_PICKUP:
		{
			m_pWeaponMgr->OnNewWeapon(g_pClientDE->ReadFromMessageByte(hMessage));
			break;
		}

		case MID_INVENTORY_ADD:
		{
			m_pInventory->Add(g_pClientDE->ReadFromMessageByte(hMessage), 1);
			break;
		}

		case MID_INVENTORY_REMOVE:
		{
			m_pInventory->Remove(g_pClientDE->ReadFromMessageByte(hMessage), 1);
			break;
		}

		case MID_INVENTORY_ADD_MULTI:
		{
			int nItem = g_pClientDE->ReadFromMessageByte(hMessage);
			int nCount = g_pClientDE->ReadFromMessageWord(hMessage);
			m_pInventory->Add(nItem, nCount);
			break;
		}

		case MID_INVENTORY_REMOVE_MULTI:
		{
			int nItem = g_pClientDE->ReadFromMessageByte(hMessage);
			int nCount = g_pClientDE->ReadFromMessageWord(hMessage);
			m_pInventory->Remove(nItem, nCount);
			break;
		}

		case MID_WEAPON_SPECIAL:
		{
			m_pWeaponMgr->m_pCurrent->Unknown21(g_pClientDE->ReadFromMessageByte(hMessage));
			break;
		}

		case MID_BLEND_DAMAGE:
		{
			m_pCameraSway->ReadDamage(hMessage);
			break;
		}

		case MID_BLEND_PICKUP:
		{
			m_pCameraSway->ReadPickup(hMessage);
			break;
		}

		case MID_SFX:
		{
			HLOCALOBJ hObject = g_pClientDE->ReadFromMessageObject(hMessage);
			SpecialEffectNotify(hObject, hMessage);
			break;
		}

		case MID_EFFECT_UPDATE:
		{
			ReadEffect(hMessage);
			break;
		}

		case MID_SHOW_PLAYER:
		{
			HidePlayer(g_pClientDE->ReadFromMessageByte(hMessage) != 0);
			break;
		}

		case MID_PLAYERCAM_TARGET:
		{
			ReadChaseCamera(hMessage);
			break;
		}

		case MID_CINEMATIC:
		{
			ReadScene(hMessage);
			break;
		}

		case MID_CONFIRM_COMMAND:
		{
			ReadConfirmCommand(hMessage);
			break;
		}

		case MID_CLIENT_DIALOG:
		{
			ReadDisconnect(hMessage);
			break;
		}

		case MID_PLAYER_SINGLEPLAYER_INIT:
		{
			g_NetClient.ReadSingleplayerInit(hMessage);
			break;
		}

		case MID_PLAYER_MULTIPLAYER_INIT:
		{
			g_NetClient.ReadMultiplayerInit(hMessage);
			break;
		}

		case MID_PLAYER_ADDED:
		{
			g_NetClient.ReadAddPlayer(hMessage);
			if(IsNetClient() == true && m_nState == CLIENTSTATE_LOADSCREEN)
			{
				m_nState = CLIENTSTATE_PLAY;
				if((m_pScreenMgr->m_nType == SCREEN_NONE || m_pScreenMgr->m_nType == SCREEN_INTERMISSION) &&
					g_pClientDE->GetClientObject())
				{
					m_pScreenMgr->Close();
					ShowMenu(false, 0, false);
					if(m_Messages.IsOpen())
					{
						m_Messages.SetOpen(false);
						g_InputLock.Unlock(IT_COMMANDS, 0x20, 0.1f);
						g_InputLock.Unlock(IT_KEYS, 0x20, 0.1f);
					}
				}
			}
			break;
		}

		case MID_PLAYER_REMOVED:
		{
			g_NetClient.ReadRemovePlayer(hMessage);
			break;
		}

		case MID_PLAYER_TORSO_ANIM:
		{
			g_NetClient.ReadTorsoAnim(hMessage);
			break;
		}

		case MID_CLIENT_PRINT:
		{
			float fTime;
			int p4 = 0;
			D_WORD nFlags;

			nFlags = (DBYTE)g_pClientDE->ReadFromMessageByte(hMessage);
			if(nFlags & 0x80)
				nFlags |= (D_WORD)((DBYTE)g_pClientDE->ReadFromMessageByte(hMessage)) << 8;

			fTime = 3.0f;
			if(nFlags & 0x02)
				fTime = (g_pClientDE->ReadFromMessageByte(hMessage) + 1.0f) * 0.125f;
			if(nFlags & 0x04)
				p4 = g_pClientDE->ReadFromMessageByte(hMessage);
			if(nFlags & 0x08)
			{
				g_pClientDE->ReadFromMessageWord(hMessage);
				g_pClientDE->ReadFromMessageWord(hMessage);
			}

			char *pText = g_pClientDE->ReadFromMessageString(hMessage);
			if(pText && (nFlags & 0x200))
			{
				AddMapError(pText);
				ConsolePrintf(pText);
			}
			else
			{
				if(nFlags & 0x08)
					g_ScreenText.Print(pText, fTime, nFlags, p4);
				else
					g_ScreenText.Print(pText, fTime, nFlags, p4);
			}

			if(nFlags & 0x40)
			{
				SoundInfo sound;
				sound.PlayLocalVolume("sounds/menu/message.wav", 0, 255, 0);
			}
			break;
		}

		case MID_CHANGING_LEVELS:
		{
			StartLoading(false);
			g_NetClient.m_Views.DeleteAll();
			ClearEffects();
			break;
		}

		case MID_MULTI_INTERMISSION:
		{
			ShowIntermission();
			g_NetClient.StopEffects();
			break;
		}

		case MID_SINGLE_INTERMISSION:
		{
			ShowPauseText();
			break;
		}

		case MID_MULTI_ADD_FRAG:
		{
			g_NetClient.ReadScore(hMessage, messageID);
			break;
		}

		case MID_MUSIC_LOAD:
		{
			g_pMusicMgr->LoadSong(g_pMusicIndices->GetName((char)g_pClientDE->ReadFromMessageByte(hMessage)), SONG_LEVEL);
			break;
		}

		case MID_MUSIC_LOAD_STRING:
		{
			g_pMusicMgr->LoadSong(g_pClientDE->ReadFromMessageString(hMessage), SONG_LEVEL);
			break;
		}

		case MID_MUSIC_READY:
		{
			g_pMusicMgr->Play(g_pMusicIndices->GetName((char)g_pClientDE->ReadFromMessageByte(hMessage)));
			break;
		}

		case MID_MUSIC_READY_STRING:
		{
			g_pMusicMgr->Play(g_pClientDE->ReadFromMessageString(hMessage));
			break;
		}

		case MID_MUSIC_PLAY:
		{
			g_pMusicMgr->PlayNow(g_pMusicIndices->GetName((char)g_pClientDE->ReadFromMessageByte(hMessage)));
			break;
		}

		case MID_MUSIC_PLAY_STRING:
		{
			g_pMusicMgr->PlayNow(g_pClientDE->ReadFromMessageString(hMessage));
			break;
		}

		case MID_MUSIC_INTENSITY:
		{
			char nIntensity = g_pClientDE->ReadFromMessageByte(hMessage);
			g_pMusicMgr->SetVolume(nIntensity);
			break;
		}

		case MID_MUSIC_GROOVE:
		{
			char nGroove = g_pClientDE->ReadFromMessageByte(hMessage);
			g_pMusicMgr->SetBoundary(nGroove);
			break;
		}

		case MID_MUSIC_TRANSITION:
		{
			char nTransition = g_pClientDE->ReadFromMessageByte(hMessage);
			g_pMusicMgr->SetGroove(nTransition);
			break;
		}

		case MID_MUSIC_FADEOUT:
		{
			g_pMusicMgr->FadeOut(0.5f);
			break;
		}

		case MID_INFO_MESSAGE:
		{
			m_pHudMgr->Command(HUD_INFO, "info_msg", g_pMessageIndices->GetName((char)g_pClientDE->ReadFromMessageByte(hMessage)));
			break;
		}

		case MID_INFO_MESSAGE_STRING:
		{
			m_pHudMgr->Command(HUD_INFO, "info_msg", g_pClientDE->ReadFromMessageString(hMessage));
			break;
		}

		case MID_PLAYER_EXITLEVEL:
		{
			if(IsNetClient())
				break;

			g_LevelStats.ReadAll(hMessage);
			DDWORD nExit = g_pClientDE->ReadFromMessageByte(hMessage);
			if(nExit != 1)
			{
				int i = g_pWorldOrder->FindFile(g_LevelStats.m_LastWorld);
				if(i != -1)
				{
					char *pField = g_pWorldOrder->GetField(i, 0);
					if(pField && stricmp(pField, "WORLDMAP") == 0)
					{
						m_nState = CLIENTSTATE_MENU;
						m_pMenuMgr->Open(2, 2);
						PauseServer(true, false);
						break;
					}
				}
			}

			if(stricmp(g_LevelStats.m_NextWorld, "menu") != 0)
				m_pScreenMgr->Open(SCREEN_LOADING);
			if(nExit == 1)
				StartGame(g_LevelStats.m_NextWorld, 0, 1, 0, 0, 1);
			else
				StartGame(g_LevelStats.m_NextWorld, 0, 4, 0, 0, 1);
			break;
		}

		case MID_ENDWORLD:
		{
			switch(g_pClientDE->ReadFromMessageByte(hMessage))
			{
				case 0:
					ShowMenu(true, 0, false);
					m_pMenuMgr->OpenGameMenu();
					break;

				case 1:
					PlayEndMovie();
					break;
			}
			break;
		}

		case MID_MENU:
		{
			int nMessage = g_pClientDE->ReadFromMessageByte(hMessage);
			if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
				m_pMenuMgr->OnMessage(nMessage);
			else if(nMessage == 4)
			{
				ShowMenu(true, 0, false);
				m_pMenuMgr->OpenGameMenu();
			}
			break;
		}

		case MID_MONSTER_HEALTH_BAR_DATA:
		{
			ReadMonsterHealth(hMessage);
			break;
		}

		case MID_MONSTER_HEALTH_BAR_RESET:
		{
			InitMonsterHealth();
			break;
		}

		case MID_HUD_TIME_SETTIMER:
		{
			HudTimerData data;
			data.m_fElapsed = 0.0f;
			data.m_nTimer = g_pClientDE->ReadFromMessageByte(hMessage);
			data.m_fDuration = g_pClientDE->ReadFromMessageFloat(hMessage);
			if(data.m_nTimer >= 5 && data.m_nTimer <= 6)
			{
				data.m_fElapsed = 15.0f - data.m_fDuration;
				data.m_fDuration = 15.0f;
			}
			m_pHudMgr->Command(HUD_TIMERS, "timer", &data);
			break;
		}

		case MID_HUD_TIME_CLEARTIMER:
		{
			m_pHudMgr->Command(HUD_CHAOS, "clear", (void*)(DDWORD)(DBYTE)g_pClientDE->ReadFromMessageByte(hMessage));
			break;
		}

		case MID_HUD_SETDROWNDMGSTATE:
		{
			m_pHudMgr->Command(HUD_CHAOS, "set", (void*)7);
			break;
		}

		case MID_HUD_CLEARDROWNDMGSTATE:
		{
			m_pHudMgr->Command(HUD_CHAOS, "clear", (void*)7);
			break;
		}

		case MID_TELEPORT_PLAYER:
		{
			DVector vOffset;
			g_pClientDE->ReadFromMessageVector(hMessage, &vOffset);
			m_pMoveMgr->AddOffset(&vOffset);
			break;
		}

		case MID_PLAYER_UPDATE_DATA:
		{
			g_NetClient.ReadPlayerData(hMessage);
			break;
		}

		case MID_PLAYER_UPDATE_CLASS:
		{
			g_NetClient.ReadPlayerClass(hMessage);
			break;
		}

		case MID_HUD_CLUE:
		{
			DBYTE data[2];
			data[0] = g_pClientDE->ReadFromMessageByte(hMessage);
			data[1] = g_pClientDE->ReadFromMessageByte(hMessage);
			m_pHudMgr->Command(HUD_CLUE, "set_clue", data);
			break;
		}

		case MID_HUD_SCORE:
		{
			m_dwFragLimit = g_pClientDE->ReadFromMessageDWord(hMessage);
			break;
		}

		case MID_PAMPHLET:
		{
			g_PamphletViewer.Add((char)g_pClientDE->ReadFromMessageByte(hMessage));
			break;
		}

		case MID_GAME_ACK_PAUSE:
		{
			Pause();
			break;
		}

		case MID_GAME_ACK_UNPAUSE:
		{
			Resume();
			break;
		}

		case MID_FOG_FADE:
		{
			g_FogMgr.ReadMessage(hMessage);
			break;
		}

		case MID_CAN_RENDER:
		{
			m_bReadyToDraw = true;
			StartSavePicture();
			if(m_pScreenMgr->m_nType == SCREEN_CONNECT || m_pScreenMgr->m_nType == SCREEN_INTERMISSION)
				m_pScreenMgr->Close();
			ShowMenu(false, 0, false);
			break;
		}

		case MID_PLAYER_LOADCLIENT:
		{
			Load(hMessage);
			break;
		}

		case MID_PLAYER_RESPAWN:
		{
			if((DBYTE)g_pClientDE->ReadFromMessageByte(hMessage) == 1)
			{
				DBYTE nMode = g_pClientDE->ReadFromMessageByte(hMessage);
				int nRealm, nCharacter, nDifficulty;
				if(ReadSaveInfo("__LastSave", &nRealm, &nCharacter, &nDifficulty) == true)
				{
					g_LevelStats.m_nDifficulty = nDifficulty;
					g_LevelStats.m_nRealm = nRealm;
					g_LevelStats.m_nCharacter = nCharacter;
					StartGame(m_WorldName, "__LastSave", nMode, 0, 0, 0);
				}
			}
			break;
		}

		case MID_SAVE_GAME:
		{
			char *pName = g_pClientDE->ReadFromMessageString(hMessage);
			SaveFolder folder(g_pSettings->m_Group0444[1].m_Text);
			SendSaveGame(g_pSettings->m_Group0444[1].m_Text, pName, 0);
			break;
		}

		case MID_SYNC_TIME:
		{
			g_pClientShell->m_fLevelTime = g_pClientDE->ReadFromMessageFloat(hMessage);
			break;
		}

		case MID_DEATH_MSG:
		{
			DBYTE nKiller = g_pClientDE->ReadFromMessageByte(hMessage);
			DBYTE nVictim = g_pClientDE->ReadFromMessageByte(hMessage);
			int nDeath = g_pClientDE->ReadFromMessageByte(hMessage);

			PlayerViewList *pViews = &g_NetClient.m_Views;
			if(!pViews)
				break;

			PlayerView *pKiller = pViews->Find(nKiller);
			PlayerView *pVictim = pViews->Find(nVictim);
			char *pKillerName = "(None)";
			char *pVictimName = "(None)";
			if(pKiller)
				pKillerName = pKiller->m_Name;
			if(pVictim)
				pVictimName = pVictim->m_Name;

			char text[256];
			int nText = g_DeathTexts[nDeath];
			switch(g_DeathTextTypes[nDeath])
			{
				case 1:
					FormatTableText(nText, text, 255, pKillerName, pVictimName);
					g_ScreenText.Print(text, 5.0f, 0, 1);
					break;

				case 2:
					FormatTableText(nText, text, 255, pVictimName, pKillerName);
					g_ScreenText.Print(text, 5.0f, 0, 1);
					break;

				case 3:
					FormatTableText(nText, text, 255, pVictimName);
					g_ScreenText.Print(text, 5.0f, 0, 1);
					break;

				case 4:
					FormatTableText(nText, text, 255, pKillerName);
					g_ScreenText.Print(text, 5.0f, 0, 1);
					break;

				default:
					g_ScreenText.Print(GetTableString(nText), 5.0f, 0, 1);
					break;
			}
			break;
		}

		default:
		{
			ConsolePrintf("ClientShell::OnMessage: received unhandled message id %d", messageID);
			break;
		}
	}
}


// Runs the file "configs\<user>.cfg".
void CClientShell::RunConfig()
{
	char path[0x110];
	DWORD nLen = sizeof(m_ConfigName);

	GetUserName(m_ConfigName, &nLen);
	if(!m_ConfigName[0])
		return;

	sprintf(path, "configs\\%s.cfg", m_ConfigName);
	if(g_pClientDE->ReadConfigFile(path) == DE_ERROR)
		g_pClientDE->CPrint("Could not execute %s", path);
	else
		g_pClientDE->CPrint("Executed %s", path);

	if(g_pSettings)
		g_pSettings->ReadAll();
}


// The configuration of the player: "profiles\<name>.cfg".
void CClientShell::LoadProfile()
{
	char text[0x40];
	char path[0x100];
	char folder[0x104];

	float fRuns = GetVarFloat("NumRuns");

	if(stricmp("*", g_pSettings->m_Group0444[1].m_Text) == 0)
		return;

	if(g_pClientDE->GetExeDir(folder, sizeof(folder)) != DE_OK)
	{
		if(GetGameFolder(folder, sizeof(folder)) != 0)
		{
			ConsolePrintf("Error: Could not find path to \"default.cfg\" while looking for \"Profiles\" directory.");
			return;
		}
	}
	else
		strcat(folder, "\\");

	sprintf(path, "%sprofiles\\%s.cfg", folder, g_pSettings->m_Group0444[1].m_Text);
#ifdef KISSSRC_MODERN
	// A profile of retail, or of an older build, has no KeyLayout.
	g_pCommonLT->RunConsoleString("\"+KeyLayout\" \"2\"");
#endif
	if(g_pClientDE->ReadConfigFile(path) == DE_ERROR)
		g_pClientDE->CPrint("Could not execute user profile %s", path);
	else
		g_pClientDE->CPrint("Executed user profile %s", path);

#ifdef KISSSRC_MODERN
	ModernKeyLayout();
#endif
	if(g_pSettings)
		g_pSettings->ReadAll();

	_snprintf(text, sizeof(text)-1, "NumRuns %.2f", fRuns);
	g_pCommonLT->RunConsoleString(text);
}


void CClientShell::SaveProfile()
{
	char drive[4];
	char path[0x104];
	char profiles[0x104];
	char dir[0x100];

	if(stricmp("*", g_pSettings->m_Group0444[1].m_Text) == 0)
		return;

	if(g_pClientDE->GetExeDir(path, sizeof(path)) != DE_OK)
	{
		if(GetGameFolder(path, sizeof(path)) != 0)
		{
			ConsolePrintf("Error: Could not find path to \"default.cfg\" while looking for \"Profiles\" directory.");
			return;
		}
	}
	else
		strcat(path, "\\");

	_splitpath(path, drive, dir, 0, 0);
	_snprintf(profiles, 0x103, "%s%sprofiles", drive, dir);
	if(_access(profiles, 0) == -1 && _mkdir(profiles) == -1)
	{
		ConsolePrintf("Error: Could not create \"Profiles\" directory.");
		return;
	}

	sprintf(path, "%s\\%s.cfg", profiles, g_pSettings->m_Group0444[1].m_Text);
	if(g_pClientDE->WriteConfigFile(path) == DE_ERROR)
	{
		g_pClientDE->CPrint("Could not save user profile %s", path);
		return;
	}
	g_pClientDE->CPrint("Saved user profile %s", path);
}


void CClientShell::SpecialEffectNotify(HLOCALOBJ hObj, HMESSAGEREAD hMessage)
{
	if(hObj)
		g_pClientDE->SetObjectClientFlags(hObj, CF_NOTIFYREMOVE);
	CreateSfx(ObjectRef(hObj), hMessage);
}


void CClientShell::ReadEffect(HMESSAGEREAD hRead)
{
	OnSfxMessage(hRead);
}


DRESULT CClientShell::OnObjectMove(HLOCALOBJ hObj, DBOOL bTeleport, DVector *pNewPos)
{
	return m_pMoveMgr->OnObjectMove(hObj, *(bool*)&bTeleport, pNewPos);
}


DRESULT CClientShell::OnObjectRotate(HLOCALOBJ hObj, DBOOL bTeleport, DRotation *pNewRot)
{
	return m_pMoveMgr->OnObjectRotate(hObj, *(bool*)&bTeleport, pNewRot);
}


DRESULT CClientShell::OnTouchNotify(HOBJECT hMain, CollisionInfo *pInfo, float forceMag)
{
	if(m_pTouchFn)
		m_pTouchFn(hMain, pInfo, forceMag);
	return DE_OK;
}


void CClientShell::SetTouchFn(ClientTouchFn pFn)
{
	m_pTouchFn = pFn;
}


// The point is in the view, and there is nothing between the camera and it.
bool CClientShell::IsPointVisible(DVector *pPos)
{
	if(!(DBYTE)g_pSettings->m_Group0a2c[6].m_fValue)
		return false;
	if(!m_pCameraSway)
		return false;

	Rotation rot;
	DVector vPos, vForward;
	GetCameraRotation(&rot);
	GetCameraPos(&vPos);
	rot.GetForward(&vForward);

	Vector3 vDir;
	VEC_SUB(vDir, *pPos, vPos);
	Normalize(&vDir);
	if(VEC_DOT(vDir, vForward) < 0.707f)
		return false;

	TraceInfo hit;
	memset(&hit, 0, sizeof(hit));
	hit.Trace(vPos, *pPos, INTERSECT_OBJECTS | IGNORE_NONSOLID, FilterWorld, 0, 1);
	if(hit.m_fFraction < 1.0f)
		return false;
	return true;
}


void CClientShell::StartFlashCurve(DVector *pPos)
{
	if(IsPointVisible(pPos))
		m_pCameraSway->StartCurve();
}


// A flash at a point: a point that is not near the camera has less effect.
void CClientShell::AddFlash(DVector *pPos, float fRadius, DVector vColor, float fTime)
{
	if(!IsPointVisible(pPos))
		return;

	DVector vPos, vFrom;
	GetCameraPos(&vPos);
	VEC_COPY(vFrom, *pPos);
	VEC_SUB(vPos, vPos, vFrom);

	float fDist = VEC_MAG(vPos) / fRadius;
	if(fDist <= 1.0f)
	{
		float fScale = 1.0f - fDist;
		VEC_MULSCALAR(vColor, vColor, fScale);
		m_pCameraSway->AddFlash(vColor, (1.0f - fDist*fDist) * fTime);
	}
}


// The colors and the fog of the containers that the camera is in.
void CClientShell::UpdateContainers()
{
	DVector vPos, vAdd, vScale;
	HLOCALOBJ objects[MAX_CAMERA_CONTAINERS];

	g_pClientDE->GetObjectPos(m_hCamera, &vPos);
	int nObjects = g_pClientDE->GetPointContainers(&vPos, objects, MAX_CAMERA_CONTAINERS);

	bool bEffects = m_pContainers->m_bEffects;
	bool bFog = m_pContainers->m_bFog;
	m_pContainers->Update(objects, nObjects, &vAdd, &vScale);

	if(m_pContainers->m_bAdd == true)
		m_pCameraSway->SetContainerColor(&vAdd);
	else
		m_pCameraSway->m_bContainer = false;

	if(m_pContainers->m_bScale == true)
		g_pClientDE->SetGlobalLightScale(&vScale);
	else
		g_pClientDE->SetGlobalLightScale(&g_vOne);

	if(m_pContainers->m_bFog == true)
		g_FogMgr.Apply(&m_pContainers->m_Fog);
	else if(bFog == true)
		g_FogMgr.Apply(&g_FogMgr.m_Current);

	if(bEffects == true && !m_pContainers->m_bEffects)
		g_pCommonLT->RunConsoleString("ModelWarble 0");
}


void CClientShell::OnKeyDown(int key, int rep)
{
	char path[0x104];

	if(m_nState == CLIENTSTATE_MOVIES && key == VK_ESCAPE)
	{
		PlayNextMovie();
		return;
	}

	// An empty movie stops the movie at the end of the game.
	if(m_nState == CLIENTSTATE_ENDMOVIE && key == VK_ESCAPE)
	{
		if(g_pClientDE->GetFullFilename("movies\\blank.smk", path, sizeof(path)) == DE_OK)
			g_pClientDE->StartVideo(path, PLAYBACK_FULLSCREEN);
	}

	if(m_nState == CLIENTSTATE_MENU)
	{
		if(!m_pMenuMgr->OnKey(key))
			ShowMenu(false, 0, false);
		return;
	}

	if(g_PamphletViewer.m_bOpen)
	{
#ifdef KISSSRC_MODERN
		MODERN_PAGE
		g_PamphletViewer.OnKey(key);
#else
		g_PamphletViewer.OnKey(key);
#endif
		return;
	}

	if(m_Messages.IsOpen())
		m_Messages.OnKey(key, false);

	if(m_pScreenMgr)
	{
		m_pScreenMgr->OnKey(&key);
		if(key == -1)
			return;
	}

	if(key == VK_ESCAPE)
	{
		if(m_nState == CLIENTSTATE_PLAY && g_pClientDE->GetTime() - m_Messages.m_fCloseTime > 0.5f)
			ShowMenu(true, 1, false);
	}
	else if(key == VK_PAUSE)
	{
		if(IsNetClient() != true && m_nState == CLIENTSTATE_PLAY)
			PauseServer(true, true);
	}
	else if(key == VK_SPACE)
	{
		if(IsSceneOn() == true)
			SkipScene();
	}
}


void CClientShell::OnKeyUp(int key)
{
}


bool CClientShell::IsSpectator()
{
	if(m_pMoveMgr)
		return m_pMoveMgr->m_bSpectator;
	return false;
}


bool CClientShell::IsNoClip()
{
	if(m_pMoveMgr)
		return m_pMoveMgr->m_bNoClip;
	return false;
}


// The value of an item in the information of a level.
bool CClientShell::GetWorldName(char *pWorld, char *pBuffer, int nLen)
{
	char file[260];
	char info[260];
	char args[408];
	char *pArgs[5];
	char *pPos, *pNext;
	DDWORD nInfo;
	int nArgs;

	if(!pWorld || !pBuffer || nLen < 2)
		return false;

	info[0] = 0;
	sprintf(file, "%s.dat", pWorld);
	if(g_pClientDE->GetWorldInfoString(file, info, sizeof(info), &nInfo) != DE_OK || !info[0] || nInfo < 1)
	{
		sprintf(file, "worlds\\%s.dat", pWorld);
		if(g_pClientDE->GetWorldInfoString(file, info, sizeof(info), &nInfo) != DE_OK || !info[0] || nInfo < 1)
			return false;
	}

	pPos = info;
	bool bMore = true;
	while(bMore)
	{
		*(DBYTE*)&bMore = (DBYTE)g_pClientDE->Parse(pPos, &pNext, args, pArgs, &nArgs);
		if(nArgs > 1 && stricmp(pArgs[0], "WORLDNAME") == 0)
		{
			strncpy(pBuffer, pArgs[1], nLen);
			return true;
		}
		pPos = pNext;
	}

	return false;
}


// 0 to 4.
int CClientShell::GetWorldRealm(char *pWorld)
{
	char file[260];
	char info[260];
	char args[408];
	char *pArgs[5];
	char *pPos, *pNext;
	DDWORD nInfo;
	int nArgs;

	if(!pWorld)
		return 0;

	info[0] = 0;
	sprintf(file, "%s.dat", pWorld);
	if(g_pClientDE->GetWorldInfoString(file, info, sizeof(info), &nInfo) != DE_OK || !info[0] || nInfo < 1)
	{
		sprintf(file, "worlds\\%s.dat", pWorld);
		if(g_pClientDE->GetWorldInfoString(file, info, sizeof(info), &nInfo) != DE_OK || !info[0] || nInfo < 1)
			return 0;
	}

	pPos = info;
	bool bMore = true;
	while(bMore)
	{
		*(DBYTE*)&bMore = (DBYTE)g_pClientDE->Parse(pPos, &pNext, args, pArgs, &nArgs);
		if(nArgs > 1 && stricmp(pArgs[0], "REALM") == 0)
		{
			int nRealm = atoi(pArgs[1]) - 1;
			if(nRealm < 0 || nRealm >= 5)
				nRealm = 0;
			return nRealm;
		}
		pPos = pNext;
	}

	return 0;
}


// The state of the client in a saved game: a message in a message.
void CClientShell::Save(HMESSAGEWRITE hWrite)
{
	HMESSAGEWRITE hState = g_pClientDE->StartHMessageWrite();
	SaveLook(hState);
	SaveCamera(hState);
	m_pHudMgr->Save(hState);
	m_pWeaponMgr->Save(hState);
	m_pCameraSway->Save(hState);
	g_FogMgr.Save(hState);
	g_pMusicMgr->Save(hState);
	g_PamphletViewer.Save(hState);
	g_pClientDE->WriteToMessageHMessageWrite(hWrite, hState);
	g_pClientDE->EndHMessageWrite(hState);
}


void CClientShell::Load(HMESSAGEREAD hRead)
{
	HMESSAGEREAD hState = g_pClientDE->ReadFromMessageHMessageRead(hRead);
	LoadLook(hState);
	LoadCamera(hState);
	m_pHudMgr->Load(hState);
	m_pWeaponMgr->Load(hState);
	m_pCameraSway->Load(hState);
	g_FogMgr.Load(hState);
	g_pMusicMgr->Load(hState);
	g_PamphletViewer.Load(hState);
	g_pClientDE->EndHMessageRead(hState);
}


bool CClientShell::StartGame(char *pWorld, char *pSave, int nMode, char *pRecord, char *pDemo, int p6)
{
	char name[52];

	m_nGameMode = nMode;
	ResetCameraShift();
	if(nMode == 2)
		g_PamphletViewer.Reset();
	if(g_pMusicMgr)
	{
		g_pMusicMgr->UnloadSongs(SONG_LEVEL);
		g_pMusicMgr->Reset();
	}
	if(g_pClientShell->m_pHudMgr)
		g_pClientShell->m_pHudMgr->Command(HUD_INFO, "close");
	if(m_hCamera)
		UpdateFOV();
	g_FogMgr.m_fTime = -1.0f;
	PauseServer(false, false);
	ClearEffects();
	g_ScreenText.Clear();

	name[0] = 0;
	GetWorldName(pWorld, name, 50);

	if(pDemo || pRecord || !g_pClientDE->IsConnected() || IsNetClient() == true)
	{
		StartGameRequest request;
		memset(&request, 0, sizeof(request));
		request.m_Type = STARTGAME_NORMAL;

		if(pRecord)
		{
			CopyRequestName(request.m_RecordFilename, pRecord);
			CopyRequestName(request.m_WorldName, pWorld);
		}
		else if(pDemo)
			CopyRequestName(request.m_PlaybackFilename, pDemo);

		if(g_pClientDE->StartGame(&request) != DE_OK)
			return false;
		if(pDemo)
			pWorld = request.m_WorldName;
	}

	SaveFolder folder(g_pSettings->m_Group0444[1].m_Text);
	m_nLoadMode = nMode;
	folder.StartLevel(pSave, pWorld, nMode, p6);
	m_nState = CLIENTSTATE_LOADING;
	strncpy(m_WorldName, folder.m_Unknown10c, 0x103);
	return true;
}


void CClientShell::PreLoadWorld(char *pWorldName)
{
	if(!g_pClientDE)
		return;

	m_pMoveMgr->SetNoClip(false);
	m_pMoveMgr->SetSpectator(false);
	m_pMoveMgr->ClearTarget();
	g_InputLock.Lock(IT_COMMANDS, DISABLE_LOADING, 0.0f);
	g_bUnlockAfterLoad = true;
}


void CClientShell::SendFlags()
{
	if(!g_pClientDE)
		return;

	HLOCALOBJ hObject = m_pMoveMgr->m_hObject;
	if(!hObject)
		return;

	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_PLAYER_FLAGS);
	DBYTE nFlags = GetPlayerFlags(hObject);
	g_pClientDE->WriteToMessageByte(hWrite, nFlags);
	g_pClientDE->EndMessage2(hWrite, 0);
}


void CClientShell::OnObjectRemove(HLOCALOBJ hObj)
{
	g_TickCounters.Start(g_nSFXRemoveTicks);
	OnSfxObjectRemove(ObjectRef(hObj), false);
	g_TickCounters.Stop(g_nSFXRemoveTicks);
}


// Shows or hides the model of the player of this client. (The name is wrong: bHide = true shows it.)
void CClientShell::HidePlayer(bool bHide)
{
	HLOCALOBJ attachments[16];
	DDWORD nAttachments, nTotal;

	HLOCALOBJ hObject = g_pClientDE->GetClientObject();
	if(!hObject)
		return;

	DDWORD dwFlags = g_pClientDE->GetObjectFlags(hObject);
	if(bHide == true)
		dwFlags |= FLAG_VISIBLE;
	else
		dwFlags &= ~FLAG_VISIBLE;
	m_bHidePlayer = bHide;
	g_pClientDE->SetObjectFlags(hObject, dwFlags);

	nAttachments = 0;
	nTotal = 0;
	g_pClientDE->GetAttachments(hObject, attachments, 16, &nAttachments, &nTotal);
	for(int i=0; i < (int)nAttachments; i++)
	{
		dwFlags = g_pClientDE->GetObjectFlags(attachments[i]);
		if(bHide == true)
			dwFlags |= FLAG_VISIBLE;
		else
			dwFlags &= ~FLAG_VISIBLE;
		g_pClientDE->SetObjectFlags(attachments[i], dwFlags);
	}

	PlayerViewList *pViews = &g_NetClient.m_Views;
	if(pViews)
	{
		PlayerView *pView = pViews->Find(g_NetClient.m_nID);
		if(pView)
			pView->Show(bHide);
	}
}


void CClientShell::GetPlayerObject(HLOCALOBJ *phObj)
{
	if(m_pMoveMgr)
		*phObj = m_pMoveMgr->m_hObject;
}


void CClientShell::OnDeathCameraEnd()
{
}


void CClientShell::ReadInfoChange(HMESSAGEREAD hRead)
{
	switch(g_pClientDE->ReadFromMessageByte(hRead))
	{
		case 1:
			m_pHudMgr->m_fHealth = g_pClientDE->ReadFromMessageFloat(hRead);
			break;

		case 2:
			m_pHudMgr->m_Unknown114 = g_pClientDE->ReadFromMessageFloat(hRead);
			break;

		case 3:
			m_pHudMgr->m_Unknown118 = g_pClientDE->ReadFromMessageFloat(hRead);
			break;
	}
}


void CClientShell::OnModelKey(HLOCALOBJ hObj, ArgList *pArgs)
{
	PlayerView *pView = g_NetClient.m_Views.Find(g_NetClient.m_nID);
	if(pView)
		pView->OnModelKey(hObj, pArgs);
	if(m_pWeaponMgr->m_pCurrent)
		m_pWeaponMgr->m_pCurrent->OnModelKey(hObj, pArgs);
	if(m_pMoveMgr)
		m_pMoveMgr->OnModelKey(hObj, pArgs);
}


void CClientShell::Pause()
{
	if(m_nState == CLIENTSTATE_PLAY)
	{
		m_nState = CLIENTSTATE_PAUSED;
		m_pScreenMgr->Open(SCREEN_PAUSE);
	}
	g_pClientDE->PauseSounds();
	g_pClientDE->SetPaused(DTRUE);
	g_InputLock.Lock(IT_COMMANDS, DISABLE_PAUSE, 0.0f);
}


void CClientShell::Resume()
{
	if(m_nState != CLIENTSTATE_MENU && m_nState != CLIENTSTATE_LOADING)
	{
		m_nState = CLIENTSTATE_PLAY;
		m_pScreenMgr->Close();
	}
	g_pClientDE->ResumeSounds();
	g_pClientDE->SetPaused(DFALSE);
	g_InputLock.Unlock(IT_COMMANDS, DISABLE_PAUSE, 0.0f);
}


// The server pauses the game, and sends a message back.
void CClientShell::PauseServer(bool bPause, bool p2)
{
	if(IsNetClient())
		return;
	HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(bPause ? MID_GAME_PAUSE : MID_GAME_UNPAUSE);
	g_pClientDE->EndMessage(hWrite);
}


void CClientShell::GetMoveState(float *pSpeed, bool *pRuns)
{
	*pSpeed = m_fPlayerSpeed;
	*(DBYTE*)pRuns = (DBYTE)(~GetControlFlags() & CONTROL_RUN);
}


void CClientShell::UpdateCamera()
{
	if(m_nState == CLIENTSTATE_MENU)
		return;

	float fFovX = DEG_TO_RAD(g_pSettings->m_Group2220[10].m_fValue);
	float fFovY = fFovX * g_pClientShell->m_pDisplay->m_nHeight / g_pClientShell->m_pDisplay->m_nWidth;
	UpdateCameraState(&m_vCameraPos, &m_rCamera, &fFovX, &fFovY);

	g_pClientDE->SetObjectPos(m_hCamera, &m_vCameraPos);
	g_pClientDE->SetObjectRotation(m_hCamera, &m_rCamera);
	SetViewFOV(fFovX, &m_hCamera);
}


void CClientShell::GetCameraRotation(DRotation *pRot)
{
	ROT_COPY(*pRot, m_rCamera);
}


void CClientShell::GetCameraPos(DVector *pPos)
{
	*pPos = m_vCameraPos;
}


void CClientShell::ClearScreen()
{
	if(g_FogMgr.m_Current.m_bFog == true && g_FogMgr.m_Current.m_bClipping == true)
		m_pDisplay->Clear();
	else if(GetVarFloat("c_ClearScreen") != 0.0f)
		m_pDisplay->Clear();
	else
		g_pClientDE->ClearScreen(DNULL, CLEARSCREEN_RENDER, 0);
}


void CClientShell::Draw()
{
	if(m_bNewDisplay == true)
		m_pDisplay->RequestClear();
	m_bNewDisplay = true;

	if(m_pMenuMgr->m_nState == MENUSTATE_OPEN)
	{
		g_pClientDE->Start3D();
		if(g_pClientDE->StartOptimized2D() == DE_OK)
		{
#ifdef KISSSRC_MODERN
			// The sides of a wide screen, beside the page.
			g_pClientDE->ClearScreen(0, CLEARSCREEN_SCREEN | CLEARSCREEN_RENDER, (HDECOLOR)&g_vZero);
			m_pMenuMgr->Update();
			g_pClientDE->EndOptimized2D();
#else
			m_pMenuMgr->Update();
			g_pClientDE->EndOptimized2D();
#endif
		}
		g_pClientDE->End3D();
		m_pDisplay->Flip(FLIPSCREEN_CANDRAWCONSOLE);
		return;
	}

	if(g_PamphletViewer.m_bOpen)
	{
		g_pClientDE->Start3D();
		if(g_pClientDE->StartOptimized2D() == DE_OK)
		{
#ifdef KISSSRC_MODERN
			g_pClientDE->ClearScreen(0, CLEARSCREEN_SCREEN | CLEARSCREEN_RENDER, (HDECOLOR)&g_vZero);
			MODERN_PAGE
			g_PamphletViewer.Draw();
#else
			g_PamphletViewer.Draw();
#endif
			g_pClientDE->EndOptimized2D();
		}
		g_pClientDE->End3D();
		m_pDisplay->Flip(FLIPSCREEN_CANDRAWCONSOLE);
		return;
	}

	if(g_bUnlockAfterLoad == true)
	{
		g_InputLock.Unlock(IT_COMMANDS, DISABLE_LOADING | 1, 0.0f);
		g_bUnlockAfterLoad = false;
	}

	if(!m_bReadyToDraw)
		return;

	float fTime = g_pClientDE->GetFrameTime();
	if(fTime > 0.2f)
		fTime = 0.2f;

	if(m_nState != CLIENTSTATE_LOADSCREEN)
		ClearScreen();
	UpdateViewRect(&m_hCamera);

	g_pClientDE->Start3D();
	if(m_hCamera && m_nState != CLIENTSTATE_LOADSCREEN)
		g_pClientDE->RenderCamera(m_hCamera);
	m_pHudMgr->Draw(fTime);

	if(g_pClientDE->StartOptimized2D() == DE_OK)
	{
		if(m_nState != CLIENTSTATE_LOADSCREEN)
		{
#ifdef KISSSRC_MODERN
			{
				MODERN_HUD
				m_pDisplay->Draw();
				m_pHudMgr->Update(fTime);
				DrawMonsterHealth();
				DrawMapErrors();
			}
			DrawBlackBars();
#else
			m_pDisplay->Draw();
			m_pHudMgr->Update(fTime);
			DrawMonsterHealth();
			DrawMapErrors();
			DrawBlackBars();
#endif
		}

#ifdef KISSSRC_MODERN
		MODERN_PAGE
		if(m_nState == CLIENTSTATE_LOADSCREEN)
			g_pClientDE->ClearScreen(0, CLEARSCREEN_SCREEN | CLEARSCREEN_RENDER, (HDECOLOR)&g_vZero);
#endif
		bool bDraw = true;
		if(m_nState == CLIENTSTATE_LOADSCREEN && m_pScreenMgr->m_nType == SCREEN_INTERMISSION)
			bDraw = false;
		if(m_pScreenMgr && bDraw)
			m_pScreenMgr->Draw(g_pClientDE->GetScreenSurface());

		g_ScreenText.Draw(g_pClientDE->GetScreenSurface());
		if(m_Messages.IsOpen())
			m_Messages.Draw(m_pDisplay->m_hScreen);
		g_pClientDE->EndOptimized2D();
	}
	g_pClientDE->End3D();
	m_pDisplay->Flip(FLIPSCREEN_CANDRAWCONSOLE);
}


// The server sends the client away.
void CClientShell::ReadDisconnect(HMESSAGEREAD hRead)
{
	switch(g_pClientDE->ReadFromMessageByte(hRead))
	{
		case 0:
		{
			ShowMenu(true, 0, false);
			m_pMenuMgr->SendMessage5();
			m_pMenuMgr->ShowMessage(GetTableString(12));
			break;
		}

		case 2:
		{
			ShowMenu(true, 0, false);
			m_pMenuMgr->ShowMessage(GetTableString(14));
			break;
		}

		case 3:
		{
			ShowMenu(true, 0, false);
			m_pMenuMgr->ShowMessage(GetTableString(14));
			break;
		}

		default:
		{
			ShowMenu(true, 0, false);
			m_pMenuMgr->ShowMessage(GetTableString(15));
			break;
		}
	}
}


// Each buffer gets the picture of the state.
void CClientShell::StartLoading(int bScreen)
{
	if(!g_pClientDE || m_nState == CLIENTSTATE_LOADSCREEN)
		return;

	m_nState = CLIENTSTATE_LOADSCREEN;
	if(bScreen)
		m_pScreenMgr->Open(SCREEN_CONNECT);
	for(int i=0; i < m_pDisplay->m_nBuffers; i++)
		Draw();
}


void CClientShell::StopLoading(int nState)
{
	if(!g_pClientDE || m_nState != CLIENTSTATE_LOADSCREEN)
		return;

	m_nState = nState;
	m_pScreenMgr->Close();
	for(int i=0; i < m_pDisplay->m_nBuffers; i++)
		Draw();
}


void CClientShell::ShowIntermission()
{
	if(!g_pClientDE || !IsNetClient())
		return;
	m_nState = CLIENTSTATE_SCORES;
	m_pScreenMgr->Open(SCREEN_INTERMISSION);
}


void CClientShell::ShowPauseText()
{
	if(!g_pClientDE || !IsNetClient())
		return;
	m_nState = CLIENTSTATE_SCORES;
	m_pScreenMgr->Open(SCREEN_PAUSETEXT);
}


bool CClientShell::AreScoresOn()
{
	if(!m_pScreenMgr)
		return false;
	return m_pScreenMgr->m_nType == SCREEN_SCORES ? true : false;
}


DDWORD CClientShell::GetControlFlags()
{
	return m_pMoveMgr->m_dwFlags;
}


void CClientShell::SetPlayerSpeed(float fSpeed)
{
	m_fPlayerSpeed = fSpeed;
}


void CClientShell::GetPlayerPos(DVector *pPos)
{
	g_pClientDE->GetObjectPos(m_pMoveMgr->m_hObject, pPos);
}


MoveMgr* CClientShell::GetMoveMgr()
{
	return m_pMoveMgr;
}


bool CClientShell::IsInWater()
{
	return m_pContainers->m_bEffects;
}


// For tests: a flare at a point. No function calls it.
void CreateMarker(DVector *pPos)
{
	ObjectCreate create;

	create.m_pStruct->m_ObjectType = OT_SPRITE;
	create.SetFilename("sprites/flares/blueflare.spr");
	create.SetPos(*pPos);
	*create.m_pFlags = FLAG_VISIBLE | 0x200;

	if(!CreateObject(&create))
		ConsolePrintf("Failed to create marker");
}


void CClientShell::DemoSerialize(DStream *pStream, DBOOL bLoad)
{
	if(!g_pSettings)
		return;
	if((DBYTE)bLoad == 1)
		g_pSettings->Load(pStream);
	else
		g_pSettings->Save(pStream);
}


void CClientShell::SRand()
{
	srand(0xa7db);
}


// The first picture of a level is the picture of its automatic save.
void CClientShell::StartSavePicture()
{
	if(IsNetClient())
		return;
	if(m_nLoadMode == 4 || m_nLoadMode == 2 || m_nLoadMode == 3)
	{
		if(g_bWantPicture == true)
		{
			m_bSavePicture = true;
			g_bWantPicture = false;
			g_nPictureFrames = 0;
		}
	}
}


void CClientShell::UpdateSavePicture()
{
	if(m_bSavePicture != true)
		return;

	g_nPictureFrames++;
	if(g_nPictureFrames >= 3)
	{
		char folder[1024];
		char path[1024];
		SaveFolder saves(g_pSettings->m_Group0444[1].m_Text);

		saves.GetFolder("AutoSave", folder, sizeof(folder)-1);
		_snprintf(path, sizeof(path)-1, "%s\\AutoSave.pcx", folder);
		g_pClientDE->RenderUnknownEC(path, (void*)0xf2, (void*)0xb6);
		m_bSavePicture = false;
		g_nPictureFrames = 0;
	}
}


// The player completed the line of a message.
static void OnMessageDone(MessageWindow *pWindow)		// 0x200ce110
{
	g_pClientShell->m_Messages.SetOpen(false);
	g_InputLock.Unlock(IT_COMMANDS, 0x20, 0.1f);
	g_InputLock.Unlock(IT_KEYS, 0x20, 0.1f);

	char *pText = g_pClientShell->m_Messages.m_Text;
	if(pText[0])
	{
		HMESSAGEWRITE hWrite = g_pClientDE->StartMessage(MID_MULTIMSG);
		g_pClientDE->WriteToMessageString(hWrite, pText);
		g_pClientDE->EndMessage(hWrite);
	}
}
