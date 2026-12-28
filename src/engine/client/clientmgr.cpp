//------------------------------------------------------------------
//
//	FILE	  : clientmgr.cpp
//
//	PURPOSE	  : CClientMgr: the client manager of Client.exe. It
//              starts the engine, runs one frame of the client, starts
//              and ends the connection to a server, and adds and
//              removes the client objects.
//
//	CREATED	  : Client.exe 0x40d980..0x40fc72 (Client only).
//
//	NOTE	  : The names are from the LithTech 3.x engine
//              (client/src/clientmgr.cpp) where 3.x has the same
//              function. Other names are ours.
//
//              The file ends with CMoArray<DBYTE>::Insert (Client
//              0x40fbb0), a COMDAT that StartShell makes (the inline
//              CPacket::WriteType). Client 0x40fc80 (the CClientShell
//              constructor) starts clientshell.cpp.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "clientmgr.h"
#include "reflist.h"
#include "clientshell.h"
#include "servermgr.h"
#include "netmgr.h"
#include "packet.h"
#include "console.h"
#include "counter.h"
#include "filemgr.h"
#include "objectmgr.h"
#include "de_objects.h"
#include "de_world.h"
#include "shellbind.h"
#include "dhashtable.h"
#include "packetdefs.h"
#include "collision.h"
#include "ltmessage.h"
#include "clientshell_de.h"
#include "render.h"
#include "stringmgr.h"
#include "engine_vars.h"
#include "videomgr.h"
#include "bindmgr.h"
#include "demomgr.h"
#include "soundmgr.h"
#include "input.h"
#include "sprite.h"
#ifdef KISSSRC_MODERN
#include "m20_perf.h"
M20_DEFINE();
#endif


// ------------------------------------------------------------------ //
// Defined in other files (to headers at integration)
// ------------------------------------------------------------------ //

	// The engine variables: engine_vars.h.

	// render.cpp. Client 0x48c0d8.
	extern RenderStruct g_RenderStruct;

	// client_ticks.cpp (the 3.x names).
	extern DDWORD	g_Ticks_Render_WorldModels;			// Client 0x48a64c
	extern DDWORD	g_Ticks_Render_Models;				// Client 0x48a650
	extern DDWORD	g_Ticks_Total;						// Client 0x48a654
	extern DDWORD	g_Ticks_Sound;						// Client 0x48a658
	extern DDWORD	g_Ticks_Lighting;					// Client 0x48a65c
	extern DDWORD	g_Ticks_Render_ParticleSystems;		// Client 0x48a664
	extern DDWORD	g_Ticks_Render_Sprites;				// Client 0x48a668
	extern DDWORD	g_Ticks_Render;						// Client 0x48a66c
	extern DDWORD	g_Ticks_Render_Objects;				// Client 0x48a674
	void	ctik_ResetCounters();								// Client 0x404840
	void	ctik_ShowTickStatus();								// Client 0x404880

	// The command line: __argc and __argv of the C library (Client
	// 0x48cc60, 0x48cc64).

	// The model reference type of objectmgr.cpp (name ours). Client
	// 0x484090 = {0x43ee10, 0}.

	// clientde_impl.cpp.
	ClientDE*	ci_CreateClientDE(CClientMgr *pClientMgr);		// Client 0x404a70
	void		ci_TermSurfaces();								// Client 0x40ab80 (a jmp to 0x40d490)

	// c_util.cpp (cdecl; names ours): clientmgr.h.

	// client_filemgr.cpp.
	void*		cfm_GetFileIdentifier(ClientFileMgr *pMgr, FileRef *pRef, int typeCode);	// Client 0x4044e0

	// de_memory.cpp.
	typedef void (*MemHandlerFn)(void *pUser);
	void		dm_AddMemoryHandler(MemHandlerFn fn, void *pUser);	// Client 0x41b7d0
	DDWORD		dm_GetBytesAllocated();							// Client 0x41b7b0
	DDWORD		dm_GetNumAllocations();							// Client 0x41b7c0

	// consolecommands.cpp.
	void		c_InitConsoleCommands();						// Client 0x417000
	void		c_TermConsoleCommands();						// Client 0x417080
	void		c_CommandHandler(char *pCommand, DDWORD owner, DDWORD setter, DDWORD create);				// Client 0x417090

	// dsys_interface.cpp (the 3.x names where it has them).
	DRESULT		dsi_InitClientShellDE(CClientMgr *pClientMgr);	// Client 0x420db0
	void		dsi_ClientSleep(DDWORD ms);						// Client 0x4210c0
	BOOL		dsi_IsInputEnabled();							// Client 0x4210d0
	D_WORD		dsi_NumKeyDowns();								// Client 0x4210e0
	DDWORD		dsi_GetKeyDown(DDWORD i);						// Client 0x421100
	void		dsi_ClearKeyDowns();							// Client 0x421130
	void		dsi_ClearKeyUps();								// Client 0x421140
	void		dsi_ClearKeyMessages();							// Client 0x421150
	extern DDWORD	g_LastLButtonUp, g_LastMButtonUp, g_LastRButtonUp;	// client.cpp
	void		dsi_SetConsoleUp(BOOL bUp);						// Client 0x4211d0
	void		dsi_SetConsoleEnabled(BOOL bEnabled);				// KISS client 0x1cc8780
	int			dsi_IsClientActive();							// Client 0x4211e0
	void*		dsi_GetInstanceHandle();						// Client 0x421280
	void*		dsi_GetMainWindow();							// Client 0x421290

	// dutil.cpp (name ours). Client 0x421e20.
	void		du_FreeSurfaceEffects(CClientMgr *pClientMgr);

	// errorlog.cpp (names ours).
	void		InitErrorLog();									// Client 0x421f10
	void		CloseErrorLog();								// Client 0x421f60

	// memorywatch.cpp.
	void		mw_ResetWatches();								// Client 0x434100
	void		mw_ShowMemoryWatches();							// Client 0x434120

	// model.cpp (the 3.x name). Client 0x4353b0.
	void		model_Delete(Model *pModel);
	Model*		model_Create();

	// moveobject.cpp (names from 3.x).
	void		DetachObjectStanding(LTObject *pObj);			// Client 0x437590
	void		DetachObjectsStandingOn(LTObject *pObj);		// Client 0x4375e0
	void		InitialWorldModelRotate(LTObject *pObj);		// Client 0x4379f0

	// bindmgr.cpp: bindmgr.h.

	// musicdriver.cpp (the 3.x names). The return codes of
	// music_InitDriver.
	#define MUSICDRIVER_OK					0
	#define MUSICDRIVER_CANTLOADLIBRARY		1
	#define MUSICDRIVER_INVALIDDLL			2
	#define MUSICDRIVER_INVALIDOPTIONS		3
	int			music_InitDriver(char *pDriverDLL, struct SMusicMgr_t *pMusicMgr);	// Client 0x43bdb0
	void		music_TermDriver();								// Client 0x43be60

	// objectmgr.cpp.
	DRESULT		om_Init(ObjectMgr *pMgr, BOOL bClient);		// Client 0x43f4d0
	DRESULT		om_Term(ObjectMgr *pMgr);						// Client 0x43f650
	DRESULT		om_CreateObject(ObjectMgr *pMgr, ObjectCreateStruct *pStruct, LTObject **ppObject);	// Client 0x43f6d0
	DRESULT		om_DestroyObject(ObjectMgr *pMgr, LTObject *pObject);	// Client 0x43f920
	D_WORD		om_GetNextFrameCode(ObjectMgr *pMgr);			// Client 0x43fb90

	// render.cpp: render.h.

	// setupobject.cpp. Client 0x455a40.
	struct InternalObjectSetup
	{
		FileRef				m_Filename;			// +0x00
		FileRef				m_SkinName;			// +0x0c
		FileRef				m_EnvMapName;		// +0x18 KISS: new
		ObjectCreateStruct	*m_pSetup;			// +0x24
	};
	DRESULT		so_ExtraInit(CClientMgr *pClientMgr, LTObject *pObject, InternalObjectSetup *pSetup, BOOL bLocalFromServer);

	// InputMgr, in_CreateInputMgr: input.h.

	// cmoveabstract.cpp: the move abstraction of the client (the 3.x
	// name). Vtable Client 0x47b63c, 12 slots (Client 0x411a10 ..
	// 0x411ac0). CreateClientMgr expands the constructor.
	class CMoveAbstract : public MoveAbstract
	{
	public:
						CMoveAbstract(CClientMgr *pClientMgr)	{m_pClientMgr = pClientMgr;}

		virtual void			SetObjectChangeFlags(LTObject *pObj, DDWORD flags);
		virtual CollisionInfo*&	GetCollisionInfo();
		virtual void			DoTouchNotify(LTObject *pMain, LTObject *pTouching, DVector &stopVel, float force);
		virtual void			PutObjectInContainer(LTObject *pObj, LTObject *pContainer);
		virtual void			BreakContainerLinks(LTObject *pObj);
		virtual void			MoveAttachments(MoveState *pState);
		virtual BOOL			ShouldPushObject(MoveState *pState, LTObject *pPusher, LTObject *pPushee);
		virtual void			DoCrush(LTObject *pObject, LTObject *pCrusher);
		virtual void			CheckMaxPos(MoveState *pState, DVector *pPos);
		virtual DDWORD			IsServer();
		virtual BOOL			CanOptimizeObject(LTObject *pObject);
		virtual char*			GetObjectClassName(LTObject *pObject);
		virtual BOOL			ShouldClip(LTObject *pObj, LTObject *pOther);

	public:

		CClientMgr		*m_pClientMgr;		// +0x04
	};

	// cmoveabstract.cpp: the CMsgObjectIO of the client (name ours).
	// 8 bytes, vtable Client 0x47b6a0, constructor Client 0x4114b0.
	class CClientObjectIO : public CMsgObjectIO
	{
	public:
						CClientObjectIO(CClientMgr *pClientMgr);

		virtual DRESULT	ReadObject(LMessageImpl *pMsg, HOBJECT &hObj);
		virtual DRESULT	WriteObject(LMessageImpl *pMsg, HOBJECT hObj);
		virtual DRESULT	WriteHStringArgList(LMessageImpl *pMsg, int messageCode, va_list *pList);
		virtual DRESULT	GetPosRef(CPosRef **ppRef);

	public:

		CClientMgr		*m_pClientMgr;		// +0x04
	};

	// spr_Destroy: sprite.h.

	// stringmgr.cpp.

	// timemgr.cpp. Client 0x464310.
	float		time_GetTime();

	// The demo manager (demomgr.cpp), 0x1c bytes at CClientMgr+0x109c:
	// demomgr.h.

	// The sound manager (soundmgr.cpp), 0x644 bytes at CClientMgr+0x284:
	// soundmgr.h.

	// The music driver (musicdriver.cpp), 0x5c bytes at CClientMgr+0x8d0,
	// and the two flags after it. The parts that this file uses.
	struct MusicMgr
	{
		DBYTE		m_Unknown_0x00[0x48];
		void		(*Pause)(DDWORD flags);			// +0x48
		void		(*Resume)();					// +0x4c
		DBYTE		m_Unknown_0x50[0x5c - 0x50];
		DBYTE		m_bValid;						// +0x5c (CClientMgr+0x924)
		char		m_bEnabled;						// +0x5d (CClientMgr+0x925)
	};

	// shellnet.cpp: CSkyDef (clientmgr.h).

	// The scene description of RenderStruct::RenderScene (render.h
	// +0x90). The layout is from cm_Render (Client 0x40f440); names
	// from the 3.x SceneDesc where it has them.
	struct SceneDesc
	{
		int			m_DrawMode;						// +0x00
		DDWORD		*m_pTicks_Render_Objects;		// +0x04
		DDWORD		*m_pTicks_Render_Models;		// +0x08
		DDWORD		*m_pTicks_Render_Sprites;		// +0x0c
		DDWORD		*m_pTicks_Render_WorldModels;	// +0x10
		DDWORD		*m_pTicks_Render_ParticleSystems;	// +0x14
		DDWORD		*m_pTicks_Lighting;				// +0x18
		DVector		m_ModelAdd;						// +0x1c
		DVector		m_ModelDirAdd;					// +0x28
		void		*m_pRenderContext;				// +0x34 the render context of the world
		DVector		m_GlobalLightDirAdd;			// +0x38 CClientMgr+0x26c (name ours)
		DVector		m_GlobalLightAdd;				// +0x44 CClientMgr+0x260
		DVector		m_GlobalLightScale;				// +0x50
		DVector		m_CameraLightAdd;				// +0x5c
		float		m_FrameTime;					// +0x68
		D_WORD		m_FrameCode;					// +0x6c
		D_WORD		m_Unknown_0x6e;
		SkyDef		m_SkyDef;						// +0x70
		LTObject	**m_pSkyObjects;				// +0xa0
		int			m_nSkyObjects;					// +0xa4
		DRect		m_Rect;							// +0xa8
		float		m_xFov;							// +0xb8
		float		m_yFov;							// +0xbc
		float		m_FarZ;							// +0xc0
		DVector		m_Pos;							// +0xc4
		DRotation	m_Rotation;						// +0xd0
		LTObject	**m_pObjectList;				// +0xe0
		int			m_ObjectListSize;				// +0xe4
		void		*m_ModelHookFn;					// +0xe8
		void		*m_ModelHookUser;				// +0xec
		LTObject	*m_SkyObjects[MAX_SKYOBJECTS];	// +0xf0
	};
	typedef char __check_SceneDesc[(sizeof(SceneDesc) == 0x168) ? 1 : -1];


// ------------------------------------------------------------------ //
// Definitions.
// ------------------------------------------------------------------ //

#define CMD_USERCOMMAND			1		// LTExtraCommandStruct::flags: a command of the game DLL

// ClientRecord (the 3.x object map): clientmgr.h.

// The client file data of a model (setupobject.cpp's FileData).
struct ModelFileData
{
	void		*m_pModel;			// +0x00
};

#define CM_SOUNDMGR(pMgr)		(&(pMgr)->m_SoundMgr)
#define CM_NETMGR(pMgr)			(&(pMgr)->m_NetMgr)
#define CM_MUSICMGR(pMgr)		((MusicMgr*)(pMgr)->m_MusicDriver)
#define CM_DEMOMGR(pMgr)		(&(pMgr)->m_DemoMgr)
#define CM_OBJECTMGR(pMgr)		(&(pMgr)->m_ObjectMgr)
#define CM_FPSTRACKER(pMgr)		(&(pMgr)->m_FrameRateTracker)
#define CM_OBJECTMAP(pMgr)		((ClientRecord*)(pMgr)->m_Unknown_0xd7c)
#define CM_LIGHTADD(pMgr)		(*(DVector*)&(pMgr)->m_Unknown_0x260[0])	// +0x260
#define CM_LIGHTDIRADD(pMgr)	(*(DVector*)&(pMgr)->m_Unknown_0x260[3])	// +0x26c
#define CM_SKYOBJECTS(pMgr)		((D_WORD*)(pMgr)->m_Unknown_0xd04)			// +0xcb4 the server IDs of the sky objects
#define CM_SURFACESPRITES(pMgr)	(*(SurfaceSprite**)&(pMgr)->m_Unknown_0xda0)	// +0xd50
#define WORLD_RENDERCONTEXT(pWorld)	(*(void**)&(pWorld)->m_Unknown_0xc0[0xc])	// +0xcc
#define SHELL_LASTWORLD(pShell)			((pShell)->m_Unknown_0x90)		// +0x90 (clientshell.cpp has the same names)
#define SHELL_CLIENTOBJECTID(pShell)	((pShell)->m_Unknown_0x8c)		// +0x8c
#define SHELL_WORLDOPENED(pShell)		((pShell)->m_Unknown_0xa0)		// +0xa0
#define SHELL_FRAMECLIENTOBJECT(pShell)	((pShell)->m_Unknown_0xac)		// +0xac
#define BSP_WORLDMODEL(pBsp)	((pBsp)->m_WorldModels[0])				// +0xd8

// A sprite of a world surface (clientshell.cpp has the same
// declaration). Only the link is used here.
struct SurfaceSprite
{
	void			*m_pSurface;		// +0x00
	SurfaceSprite	*m_pNext;			// +0x04
};


// ------------------------------------------------------------------ //
// Globals.
// ------------------------------------------------------------------ //

// The client manager (clientmgr.h). Client 0x48a898.
CClientMgr *g_pClientMgr;


DRESULT cm_ModelRefFn(ObjRefList *pList, ObjRef *pRef, DDWORD a1, void *a2);
void so_RemoveModel(CClientMgr *pClientMgr, Model *pModel, void **ppFileModel);	// setupobject.cpp
void ClientStringWhine(char *pString, void *pUser);
void cm_FreeModelList(DLink *pListHead);
void cm_FreeSpriteList(DList *pList);
void cm_OnEnterServer(CClientMgr *pClientMgr);
void cm_OnExitServer(CClientMgr *pClientMgr, CClientShell *pShell);
void cm_RunCommandLine(CClientMgr *pClientMgr, DDWORD flags);
void cm_RunDefaultConfig(CClientMgr *pClientMgr, char *pFilename, DDWORD flags);
#ifdef KISSSRC_MODERN
void cm_ClearDefaultKeys(CClientMgr *pClientMgr, char *pConfigFile);
#endif
void cm_RunAutoConfig(CClientMgr *pClientMgr, char *pFilename, DDWORD flags);
DRESULT so_OnModelLoaded(CClientMgr *pClientMgr, Model *pModel, ClientFileIdent *pFile);	// setupobject.cpp
void cm_SaveAutoConfig(CClientMgr *pClientMgr, char *pFilename);
void cm_RemoveObjectsInList(CClientMgr *pClientMgr, DList *pList, BOOL bServerOnly);
void cm_FreeSurfaceSprites(CClientMgr *pClientMgr);
void cm_OnLoadWorldProgress(CClientMgr *pClientMgr);
void cm_EmptyMemoryHandler(void *pUser);

// Client 0x1d402a0: m_pNext is 0x1d430a0, as retail.
ObjRefType g_ModelRefType = {cm_ModelRefFn, &g_FileObjRefType};


// ------------------------------------------------------------------ //
// Functions.
// ------------------------------------------------------------------ //

// Client 0x40d980.
void _GetRModeFromConsoleVariables(RMode *pMode)
{
	LTCommandVar *pVar;

	memset(pMode, 0, sizeof(*pMode));
	pMode->m_Width = g_ScreenWidth;
	pMode->m_Height = g_ScreenHeight;
#ifdef KISSSRC_MODERN
	// M-5 (docs/MODERN.md): the bit depth of "ScreenDepth" (the launcher
	// writes it), 32 if it is not 16. Retail always asks for 16.
	pVar = cc_FindConsoleVar(&g_ClientConsoleState, "screendepth");
	pMode->m_BitDepth = (pVar && (int)pVar->floatVal == 16) ? 16 : 32;
#else
	pMode->m_BitDepth = 16;
#endif

	// The render DLL.
	pVar = cc_FindConsoleVar(&g_ClientConsoleState, "renderdll");
	if (pVar)
		strncpy(pMode->m_RenderDLL, pVar->pStringVal, sizeof(pMode->m_RenderDLL)-1);
	else
		strcpy(pMode->m_RenderDLL, "d3d.ren");

	// Use a specific card description if they want.
	pVar = cc_FindConsoleVar(&g_ClientConsoleState, "carddesc");
	if (pVar && pVar->pStringVal)
		strncpy(pMode->m_InternalName, pVar->pStringVal, sizeof(pMode->m_InternalName)-1);
}


// Draws the console over everything when ForceConsole is set (name
// ours). Client 0x40da40.
void cm_DrawForcedConsole(CClientMgr *pClientMgr)
{
	if (g_CV_ForceConsole && g_RenderStruct.m_bInitted)
	{
		con_Draw();
		g_RenderStruct.SwapBuffers();
	}
}


// Client 0x40da60.
DRESULT CClientMgr::Init(char **pResTrees, DDWORD nResTrees, char *pConfigFile)
{
	char cmd[50];
	TreeType treeTypes[MAX_RESTREES];
	int nTreesLoaded;
	DRESULT dResult;
	RMode defaultMode;

	r_InitRenderStruct(TRUE);
	mw_ResetWatches();
	SetGlobals();

	m_Unknown_0xff0 = 10;
	m_Unknown_0x1014 = 1;
	m_Unknown_0x1018 = 0;

	// Init our ClientDE interface..
	m_pClientDE = ci_CreateClientDE(this);

	// Setup some default data.
	m_Unknown_0xff4 = m_Unknown_0xff8 = m_Unknown_0xffc = 0;
	memset(m_Commands, 0, sizeof(m_Commands));
	m_iCurInputSlot = 0;

	// Add files to the file manager.
	if (nResTrees > MAX_RESTREES)
		nResTrees = MAX_RESTREES;

	if (nResTrees == 0)
	{
		cm_SetupError(this, LT_NOGAMERESOURCES);
		c_ProcessError(this, LT_NOGAMERESOURCES | ERROR_SHUTDOWN);
		RETURN_ERROR(1, CClientMgr::Init, LT_NOGAMERESOURCES);
	}

	memcpy(m_ResTrees, pResTrees, sizeof(m_ResTrees));
	m_nResTrees = nResTrees;

	cfm_AddResourceTrees(m_hFileMgr, pResTrees, nResTrees, treeTypes, &nTreesLoaded);
	if (nTreesLoaded == 0)
	{
		cm_SetupError(this, DE_CANTLOADGAMERESOURCES, pResTrees[0]);
		c_ProcessError(this, DE_CANTLOADGAMERESOURCES);
		RETURN_ERROR(1, CClientMgr::Init, DE_CANTLOADGAMERESOURCES);
	}

	// Setup the ClientShellDE.
	dResult = dsi_InitClientShellDE(this);
	if (dResult != DE_OK)
	{
		c_ProcessError(this, dResult | ERROR_SHUTDOWN);
		return dResult;
	}

	c_InitConsoleCommands();
	con_InitBare();

	// Add the version console variable..
	sprintf(cmd, "Version %s", "25.1NMC");
	cc_HandleCommand(&g_ClientConsoleState, cmd, VAROWNER_CLIENT, VARSETTER_CLIENT, VARCREATE_ALL);

	// Initialize input.
	if (dsi_IsInputEnabled())
	{
		if (!m_InputMgr->Init(m_InputMgr, &g_ClientConsoleState))
		{
			c_ProcessError(this, DE_CANTINITIALIZEINPUT | ERROR_SHUTDOWN);
			RETURN_ERROR(1, CClientMgr::Init, DE_CANTINITIALIZEINPUT);
		}
	}

	// Run the config file with variables only.
	g_pConClientMgr = this;
	m_pClientShell->OnEvent(m_pClientShell, 7, 0);
	cm_RunDefaultConfig(this, "default.cfg", CC_NOCOMMANDS);
	cm_RunAutoConfig(this, pConfigFile, CC_NOCOMMANDS);
	cm_RunCommandLine(this, CC_NOCOMMANDS);

	// Open up the error log.
	InitErrorLog();

	// Init some music stuff..
	m_Unknown_0x930 = (DDWORD)dsi_GetMainWindow();
	m_Unknown_0x934 = (DDWORD)dsi_GetInstanceHandle();

	if (g_CV_NullRender)
	{
		dsi_ConsolePrint("Warning: NullRender is ON.");
	}

	// Rerun the config stuff with commands only.
	cm_RunDefaultConfig(this, "default.cfg", CC_NOVARS);
#ifdef KISSSRC_MODERN
	cm_ClearDefaultKeys(this, pConfigFile);
#endif
	cm_RunAutoConfig(this, pConfigFile, CC_NOVARS);
	cm_RunCommandLine(this, CC_NOVARS);
	m_bCanSaveConfigFile = TRUE;

	m_Unknown_0x48 = 0;

	// Tell the client shell that we are ready to rock!
	_GetRModeFromConsoleVariables(&defaultMode);
	dResult = m_pClientShell->OnEngineInitialized(m_pClientShell, &defaultMode, &CM_NETMGR(this)->m_Guid);

	return dResult;
}


// Client 0x40dd60.
void CClientMgr::TermClientShellDE()
{
	LTExtraCommandStruct *pCommand;
	DLink *pCur, *pNext;
	void *pCreateFn;
	DeleteClientShellFn pDeleteFn;

	// Clear rendering hooks.
	m_Unknown_0x1050 = 0;

	// Remove their console programs.
	pCur = g_ClientConsoleState.m_ExtraCommands.m_pNext;
	while (pCur && (pCur != &g_ClientConsoleState.m_ExtraCommands))
	{
		pNext = pCur->m_pNext;

		pCommand = (LTExtraCommandStruct*)pCur->m_pData;
		if (pCommand->flags & CMD_USERCOMMAND)
		{
			cc_RemoveCommand(&g_ClientConsoleState, pCommand);
		}

		pCur = pNext;
	}

	if (m_pClientShell)
	{
		shb_GetFunctions((ShellBinding*)m_hShellModule, &pCreateFn, (void**)&pDeleteFn);
		pDeleteFn(m_pClientShell);
		m_pClientShell = DNULL;
	}

	if (m_hShellModule)
	{
		shb_UnloadModule((ShellBinding*)m_hShellModule);
		m_hShellModule = DNULL;
	}

	if (m_hClientResourceModule)
	{
		bm_UnbindModule(m_hClientResourceModule);
		m_hClientResourceModule = DNULL;
	}
}


// Client 0x40de10.
void CClientMgr::OnEnterWorld(CClientShell *pShell)
{
	if (m_pClientShell)
		m_pClientShell->OnEnterWorld(m_pClientShell);
}


// Client 0x40de30.
void CClientMgr::OnExitWorld(CClientShell *pShell)
{
	if (m_pClientShell)
		m_pClientShell->OnExitWorld(m_pClientShell);
}


// Client 0x40de50, KISS client 0x1cb2d40.
DRESULT CClientMgr::StartShell(StartGameRequest *pRequest)
{
	CClientShell *pShell;
	DRESULT dResult;
	char errorString[256];
	CBaseDriver *pDriver;
	char *pWorldName;
	char playbackWorldName[256];
	CPacketRef cPacket;

	// Kill the old server connection if there is one.
	EndShell();

	pShell = new CClientShell;

	// Start a shell.
	pShell->m_StartType = pRequest->m_Type;
	pShell->Init(this);

	dsi_SetConsoleUp(FALSE);
	dsi_SetConsoleEnabled(TRUE);

	switch (pRequest->m_Type)
	{
		case STARTGAME_CLIENT:
		{
			// Use the first net driver..
			pDriver = CM_NETMGR(this)->m_pMainDriver;
			if (!pDriver)
			{
				RETURN_ERROR(1, StartGame, LT_NOTINITIALIZED);
			}

			// Try to actually connect...
			if (pRequest->m_flags & SG_LOBBY)
			{
				if (!pDriver->_v4c())
				{
					RETURN_ERROR(1, StartGame, DE_ERROR);
				}
			}
			else
			{
				if (!pRequest->m_pNetSession)
				{
					RETURN_ERROR_PARAM(1, StartGame, DE_INVALIDPARAMS, "Missing m_pNetSession");
				}

				dResult = pDriver->JoinSession(pRequest->m_pNetSession);
				if (dResult != DE_OK)
					return dResult;
			}

			// Setup the shell.
			dResult = pShell->SetDriver(pDriver);
			if (dResult != DE_OK)
				return dResult;
		}
		break;

		case STARTGAME_CLIENTTCP:
		{
			pDriver = CM_NETMGR(this)->GetDriver("internet");
			if (!pDriver)
			{
				RETURN_ERROR(1, StartGame, LT_NOTINITIALIZED);
			}

			// Connect to the given address.
			dResult = pDriver->ConnectTCP(pRequest->m_TCPAddress);
			if (dResult != DE_OK)
				return dResult;

			// Setup the shell.
			dResult = pShell->SetDriver(pDriver);
			if (dResult != DE_OK)
				return dResult;
		}
		break;

		default:
		{
			pDriver = DNULL;
			if (pRequest->m_Type == STARTGAME_HOST)
			{
				pDriver = CM_NETMGR(this)->m_pMainDriver;
				if (!pDriver)
				{
					RETURN_ERROR(1, StartGame, LT_NOTINITIALIZED);
				}

				if (pRequest->m_flags & SG_LOBBY)
				{
					if (pDriver->HostLobbyLaunchSession(&pRequest->m_HostInfo) != DE_OK)
					{
						RETURN_ERROR(1, StartGame, DE_ERROR);
					}
				}
				else
				{
					dResult = pDriver->HostSession(&pRequest->m_HostInfo);
					if (dResult != DE_OK)
						return dResult;
				}
			}

			// Record or play a demo.
			pWorldName = pRequest->m_WorldName;
			if (pRequest->m_RecordFilename[0] != 0)
			{
				dResult = CM_DEMOMGR(this)->StartRecording(pWorldName, pRequest->m_RecordFilename);
				if (dResult != DE_OK)
				{
					delete pShell;
					return dResult;
				}

				pWorldName[0] = 0;
			}
			else if (pRequest->m_PlaybackFilename[0] != 0)
			{
				dResult = CM_DEMOMGR(this)->StartPlayback(pRequest->m_PlaybackFilename, playbackWorldName, sizeof(playbackWorldName));
				if (dResult != DE_OK)
				{
					delete pShell;
					return dResult;
				}

				pWorldName[0] = 0;
			}

			// Setup the shell.
			dResult = pShell->StartupLocal(pRequest, pRequest->m_Type == STARTGAME_HOST, pDriver);
			if (dResult != DE_OK)
			{
				delete pShell;
				return dResult;
			}

			dResult = DE_OK;
			if (pWorldName[0] != 0)
			{
				dResult = pShell->m_pServerMgr->DoStartWorld(pWorldName, 3, m_CurTime);
			}

			if (dResult != DE_OK)
			{
				pShell->m_pServerMgr->GetErrorString(errorString, 256);
				cm_SetupError(this, DE_SERVERERROR, errorString);
				delete pShell;
				RETURN_ERROR_PARAM(1, CClientMgr::StartShell, DE_SERVERERROR, "error loading world");
			}

			// If they asked for a playdemo, fill in the world name.
			if (pRequest->m_PlaybackFilename[0] != 0)
			{
				strncpy(pWorldName, playbackWorldName, sizeof(pRequest->m_WorldName)-1);
				pRequest->m_WorldName[sizeof(pRequest->m_WorldName)-1] = 0;
			}
		}
		break;
	}

	// 'Enter' the server.
	m_pCurShell = pShell;
	cm_OnEnterServer(this);

	// Send the hello message.
	if (m_pCurShell)
	{
		cPacket = packet_Get();
		cPacket->WriteType((D_WORD)pRequest->m_ClientDataLen);
		cPacket->WriteRaw(pRequest->m_pClientData, (D_WORD)pRequest->m_ClientDataLen);
		cPacket->m_Data[0] = CMSG_HELLO;
		CM_NETMGR(this)->SendPacket(cPacket, m_pCurShell->m_pServerConn, 0x80);
	}

	return DE_OK;
}


// Client 0x40e3d0.
void CClientMgr::EndShell()
{
	CM_DEMOMGR(this)->Term();

	if (m_pCurShell)
	{
		delete m_pCurShell;
		m_pCurShell = DNULL;
	}
}


// Client 0x40e400.
DRESULT CClientMgr::InitMusic(char *pMusicDLL)
{
	if (!g_bMusicEnable)
		RETURN_ERROR(1, CClientMgr::AppInitMusic, DE_ERROR);

	if (pMusicDLL)
		strncpy(m_MusicDLLName, pMusicDLL, sizeof(m_MusicDLLName)-1);
	else
		strncpy(m_MusicDLLName, "cdaudio.dll", sizeof(m_MusicDLLName)-1);
	m_MusicDLLName[sizeof(m_MusicDLLName)-1] = 0;

	// Initialize music...
	switch (music_InitDriver(m_MusicDLLName, (struct SMusicMgr_t*)m_MusicDriver))
	{
		case MUSICDRIVER_CANTLOADLIBRARY:
			cm_SetupError(this, DE_MISSINGMUSICDLL, m_MusicDLLName);
			RETURN_ERROR(1, CClientMgr::AppInitMusic, DE_MISSINGMUSICDLL);
			break;

		case MUSICDRIVER_INVALIDDLL:
			cm_SetupError(this, DE_INVALIDMUSICDLL, m_MusicDLLName);
			RETURN_ERROR(1, CClientMgr::AppInitMusic, DE_INVALIDMUSICDLL);
			break;

		case MUSICDRIVER_INVALIDOPTIONS:
			cm_SetupError(this, DE_UNABLETOINITMUSICDLL, m_MusicDLLName);
			RETURN_ERROR(1, CClientMgr::AppInitMusic, DE_UNABLETOINITMUSICDLL);
			break;
	}

	return DE_OK;
}


// Client 0x40e570.
void CClientMgr::AppTermMusic()
{
	music_TermDriver();
}


// Client 0x40e580.
BOOL CClientMgr::BindClientShellWorlds()
{
	if (m_pCurShell)
		m_pCurShell->BindWorlds();

	return TRUE;
}


// Client 0x40e5a0.
void CClientMgr::UnbindClientShellWorlds()
{
	if (m_pCurShell)
		m_pCurShell->UnbindWorlds();
}


// Client 0x40e5b0.
void CClientMgr::BindSharedTextures()
{
	DLink *pCur, *pListHead;

	// Read in the latest console variables..
	if (g_RenderStruct.m_bInitted && g_RenderStruct.ReadConsoleVariables)
		g_RenderStruct.ReadConsoleVariables();

	pListHead = &m_SharedTextures.m_Head;
	for (pCur=pListHead->m_pNext; pCur != pListHead; pCur=pCur->m_pNext)
	{
		r_BindTexture((SharedTexture*)pCur->m_pData, FALSE);
		cm_OnLoadWorldProgress(this);
	}
}


// Client 0x40e600.
void CClientMgr::UnbindSharedTextures()
{
	DLink *pCur, *pListHead;

	pListHead = &m_SharedTextures.m_Head;
	for (pCur=pListHead->m_pNext; pCur != pListHead; pCur=pCur->m_pNext)
	{
		r_UnbindTexture((SharedTexture*)pCur->m_pData);
	}
}


// Client 0x40e630.
void CClientMgr::InitConsole()
{
	DRect rect;

	rect.left = 0;
	rect.top = 0;
	rect.right = g_RenderStruct.m_Width;
	rect.bottom = g_RenderStruct.m_Height / 2;

	// Init the console.
	con_Term(FALSE);
	con_Init(&rect, c_CommandHandler, &g_RenderStruct);
}


// Client 0x40e680.
void CClientMgr::TermConsole()
{
	con_Term(FALSE);
}


// Client 0x40e690.
void CClientMgr::SetGlobals()
{
	g_pClientMgr = this;
	g_pConClientMgr = this;
}


#ifdef KISSSRC_MODERN
#include <mmsystem.h>

// M-10 (docs/MODERN.md): the frame limiter of the modern build. The
// limit is FramerateLimit (0: none; the game's display options set 60,
// 120, 144 or 240) or the retail MaxFPS (10 to 200), the lower of the two
// that are set. The retail limiter measured only the time in
// CClientMgr::Update and slept in steps of a scheduler tick, so it did
// not get near the limit above about 60. This one measures the time
// from the end of the previous frame with the performance counter,
// sleeps in steps of 1 ms while more than 2 ms remain, and then waits in
// a loop. It keeps the cadence: a frame that is a little late does not
// make the next one late. After a long frame (a hitch, a load) it starts
// again from now. The game time does not depend on the limit (the frame
// time is measured), only the frame rate does.
void cm_HandleMaxFPS(DDWORD frameTicks)
{
	static BOOL bInit = FALSE;
	static BOOL bHaveLast = FALSE;
	static LARGE_INTEGER freq, last;
	LARGE_INTEGER now;
	float limit;
	LONGLONG period, target, leftMs;

	if (!bInit)
	{
		bInit = TRUE;
		if (!QueryPerformanceFrequency(&freq) || freq.QuadPart <= 0)
			freq.QuadPart = 0;

		// Sleep(1) then sleeps about 1 ms, not a full scheduler tick.
		// For the life of the process.
		timeBeginPeriod(1);
	}

	limit = (g_CV_FramerateLimit > 0) ? (float)g_CV_FramerateLimit : 0.0f;
	if (g_CV_MaxFPS != 0.0f)
	{
		if (g_CV_MaxFPS < 10.0f)
			g_CV_MaxFPS = 10.0f;
		else if (g_CV_MaxFPS > 200.0f)
			g_CV_MaxFPS = 200.0f;

		if (limit == 0.0f || g_CV_MaxFPS < limit)
			limit = g_CV_MaxFPS;
	}

	if (limit == 0.0f || !freq.QuadPart)
	{
		// No limit: start again when a limit comes back.
		bHaveLast = FALSE;
		return;
	}

	QueryPerformanceCounter(&now);
	if (!bHaveLast)
	{
		last = now;
		bHaveLast = TRUE;
		return;
	}

	period = (LONGLONG)((double)freq.QuadPart / (double)limit);
	target = last.QuadPart + period;
	while (now.QuadPart < target)
	{
		leftMs = ((target - now.QuadPart) * 1000) / freq.QuadPart;
		Sleep(leftMs > 2 ? 1 : 0);
		QueryPerformanceCounter(&now);
	}

	if (now.QuadPart - target > period)
		last = now;
	else
		last.QuadPart = target;
}
#else
// Waits at the end of a frame for the MaxFPS limit. Client 0x40e6a0.
void cm_HandleMaxFPS(DDWORD frameTicks)
{
	float minFrameTime, frameTime, startTime;
	DDWORD i;

	if (g_CV_MaxFPS != 0.0f)
	{
		if (g_CV_MaxFPS < 10.0f)
			g_CV_MaxFPS = 10.0f;
		else if (g_CV_MaxFPS > 200.0f)
			g_CV_MaxFPS = 200.0f;

		minFrameTime = 1.0f / g_CV_MaxFPS;
		frameTime = (float)frameTicks / (float)cnt_NumTicksPerSecond();
		if (frameTime < minFrameTime)
		{
			startTime = time_GetTime();
			frameTime = minFrameTime - frameTime;
			for (i=0; i < 500; i++)
			{
				if ((time_GetTime() - startTime) > frameTime)
					break;

				dsi_ClientSleep(1);
			}
		}
	}
}
#endif


// KISS client 0x1cb3660.
void CClientMgr::ProcessLoaderMessage(LThreadMessage *pMsg)
{
	if (pMsg->m_ID == 0 && pMsg->m_FileType == 0)
	{
		so_OnModelLoaded(this, (Model*)pMsg->m_pData, (ClientFileIdent*)pMsg->m_pFile);
	}
}


// KISS client 0x1cb3690.
void CClientMgr::ProcessLoaderMessages()
{
	LThreadMessage msg;

	while (m_LoaderThread.m_OutQueue.GetMessage(&msg, FALSE) == DE_OK)
	{
		ProcessLoaderMessage(&msg);
	}
}


// Client 0x40e790.
DRESULT CClientMgr::Update()
{
	Counter totalCounter;
	Counter cnt;
	DRESULT dResult;
	D_WORD i;
	DDWORD frameTicks;

	SetGlobals();

	ctik_ResetCounters();
	cnt_StartCounter(totalCounter);

	ProcessLoaderMessages();

	if (m_pVideoMgr)
		m_pVideoMgr->Update();

	// Hack while there's a bug in Shogo..
	if (g_CV_FullLightScale)
	{
		VEC_SET(m_GlobalLightScale, 1, 1, 1);
	}

	// Update framerate (don't want to update it if the client's not active).
	if (dsi_IsClientActive())
	{
		CM_DEMOMGR(this)->Update();
	}

	// Sleep in between frames.. helpful for debugging so it doesn't hog
	// all the processor time.
	dsi_ClientSleep(g_ClientSleepMS);

	// Pause music if disabled...
	if (CM_MUSICMGR(this)->m_bValid)
	{
		if (g_bMusicEnable != CM_MUSICMGR(this)->m_bEnabled)
		{
			CM_MUSICMGR(this)->m_bEnabled = (char)g_bMusicEnable;
			if (!g_bMusicEnable)
				CM_MUSICMGR(this)->Pause(0);
			else
				CM_MUSICMGR(this)->Resume();
		}
	}

	// Pause sound if disabled...
	if (CM_SOUNDMGR(this)->m_bValid)
	{
		if (g_bSoundEnable != CM_SOUNDMGR(this)->m_bInited)
		{
			CM_SOUNDMGR(this)->m_bInited = g_bSoundEnable;
			if (!g_bSoundEnable)
				CM_SOUNDMGR(this)->PauseSounds();
			else
				CM_SOUNDMGR(this)->ResumeSounds();
		}
	}

	// Forward windows messages to the scripts.
	if (!CM_DEMOMGR(this)->IsConsoleUp())
	{
		ForwardMessagesToScript();
	}

	// Gather and send current input.
#ifdef KISSSRC_MODERN
	M20_BEGIN(m20Input);
#endif
	if (dsi_IsClientActive())
	{
		ProcessAllInput(FALSE);
	}
#ifdef KISSSRC_MODERN
	M20_END(m20Input, 0, "input");
#endif

	// Update client shells.
#ifdef KISSSRC_MODERN
	M20_BEGIN(m20Shell);
#endif
	if (m_pCurShell)
	{
		dResult = m_pCurShell->Update();
		if (dResult != DE_OK)
			return c_ProcessError(this, dResult);
	}
	else if (m_pClientShell)
	{
		// If we don't have any client shells right now, do a 'fake' update.
		m_pClientShell->PreUpdate(m_pClientShell);
		m_pClientShell->Update(m_pClientShell);
		UpdateObjects();
		m_pClientShell->PostUpdate(m_pClientShell);
	}

#ifdef KISSSRC_MODERN
	M20_END(m20Shell, 1, "shell");
	M20_BEGIN(m20Sound);
#endif
	// Update all sounds.
	cnt_StartCounter(cnt);
	UpdateAllSounds(m_FrameTime);
	g_Ticks_Sound += cnt_EndCounter(cnt);
#ifdef KISSSRC_MODERN
	M20_END(m20Sound, 2, "sound");
#endif

	// Update the console if it's up.
	if (CM_DEMOMGR(this)->IsConsoleUp())
	{
		for (i=0; i < dsi_NumKeyDowns(); i++)
		{
			con_OnKeyPress((char)dsi_GetKeyDown(i));
		}

		dsi_ClearKeyDowns();
		dsi_ClearKeyUps();
	}

	if (g_CV_ShowFrameRate)
	{
		con_Printf(CONRGB(255,100,100), 0, "FPS: %.2f", CM_FPSTRACKER(this)->m_Total / CM_FPSTRACKER(this)->m_Time);
	}

	// Memory stats.
	if (g_bShowMemStats)
	{
		con_WhitePrintf("Memory allocated: %dk", dm_GetBytesAllocated() / 1000);
		con_WhitePrintf("Number of allocations: %d", dm_GetNumAllocations());
	}

	// Tick counts.
	frameTicks = cnt_EndCounter(totalCounter);
	g_Ticks_Total += frameTicks;
	ctik_ShowTickStatus();
	mw_ShowMemoryWatches();

	cm_DrawForcedConsole(this);
#ifdef KISSSRC_MODERN
	M20_BEGIN(m20Wait);
#endif
	cm_HandleMaxFPS(frameTicks);	// Lock framerate if they want.
#ifdef KISSSRC_MODERN
	M20_END(m20Wait, 3, "limiter");
	M20_Frame("perf-client.log");
#endif

	return DE_OK;
}


// Client 0x40ea20.
void CClientMgr::ProcessAllInput(BOOL bForceClear)
{
	DDWORD nCommandsOn, nChanges;
	DDWORD changes[MAX_CLIENT_COMMANDS];
	DDWORD commandsOn[MAX_CLIENT_COMMANDS];

	CM_DEMOMGR(this)->ProcessInput(changes, &nChanges, commandsOn, &nCommandsOn,
		bForceClear || CM_DEMOMGR(this)->IsConsoleUp());

	ForwardCommandChanges((int*)changes, nChanges);

	if (m_pCurShell && m_pCurShell->m_Unknown_0xa0)
	{
		SendUpdate(CM_NETMGR(this), m_pCurShell->m_pServerConn, (int*)commandsOn, nCommandsOn);
	}
}


// Client 0x40eac0. KISS client 0x1cb3a20.
DRESULT CClientMgr::ClearInput()
{
	DDWORD doubleClickTime;

	if (CM_DEMOMGR(this)->m_State == 0)
	{
		ProcessAllInput(TRUE);
		dsi_ClearKeyDowns();
		dsi_ClearKeyUps();
		dsi_ClearKeyMessages();
		m_InputMgr->ClearInput();

		// The next click is not a double click.
		doubleClickTime = 2 * GetDoubleClickTime();
		g_LastLButtonUp = timeGetTime() - doubleClickTime;
		g_LastMButtonUp = timeGetTime() - doubleClickTime;
		g_LastRButtonUp = timeGetTime() - doubleClickTime;
	}

	return DE_OK;
}


// KISS client 0x1d4acd4 (name ours). The console was on the screen in the
// last frame.
static BOOL g_bConsoleWasUp;


// Client 0x40eaf0.
void CClientMgr::ShowDrawSurface(DDWORD flags)
{
	if (flags)
	{
		if (CM_DEMOMGR(this)->IsConsoleUp())
		{
			con_Draw();
		}
		else if (g_CV_NumConsoleLines > 0)
		{
			con_DrawTextOnly(g_CV_NumConsoleLines);
			m_pClientShell->OnEvent(m_pClientShell, LTEVENT_CONSOLETEXT, 0);
		}
		else if (g_bConsoleWasUp == TRUE)
		{
			m_pClientShell->OnEvent(m_pClientShell, LTEVENT_CONSOLETEXT, 0);
		}

		g_bConsoleWasUp = CM_DEMOMGR(this)->IsConsoleUp();
	}

	if (g_RenderStruct.m_bInitted)
		g_RenderStruct.SwapBuffers();
}


// Client 0x40eb40.
DRESULT CClientMgr::PlaySound(PlaySoundInfo *pPlaySoundInfo, FileRef *pFile, float startOffsetTime)
{
	ClientFileIdent *pIdent;
	char *pFileName;

	if (!pPlaySoundInfo || !CM_SOUNDMGR(this)->m_bValid || !CM_SOUNDMGR(this)->m_bInited)
		return DE_ERROR;

	pIdent = (ClientFileIdent*)cfm_GetFileIdentifier(m_hFileMgr, pFile, 4);
	if (!pIdent)
	{
		pFileName = cfm_GetFilename(m_hFileMgr, pFile);
		if (g_DebugLevel >= 2)
		{
			dsi_ConsolePrint("Missing sound file %s", pFileName);
		}

		return DE_ERROR;
	}

	return CM_SOUNDMGR(this)->PlaySound(pPlaySoundInfo, pIdent, (DDWORD)(startOffsetTime * 1000.0f + 0.5f));
}


// Client 0x40ebe0.
void CClientMgr::UpdateAllSounds(float frameTime)
{
	if (!CM_SOUNDMGR(this)->m_bValid || !CM_SOUNDMGR(this)->m_bInited)
		return;

	CM_SOUNDMGR(this)->Update();

	if (g_CV_DebugNumSounds)
	{
		con_Printf(CONRGB(255,0,0), 0, "Sounds: playing:%d, heard:%d",
			CM_SOUNDMGR(this)->m_dwNumSoundInstances, CM_SOUNDMGR(this)->m_nNumSoundsHeard);
	}
}


// The constructor (inline in CreateClientMgr, Client 0x40ec5e).
inline CClientMgr::CClientMgr()
{
}


// Client 0x40ec40.
CClientMgr* CreateClientMgr()
{
	CClientMgr *pMgr;
	ObjectCreateStruct theStruct;

	pMgr = new CClientMgr;
	pMgr->m_pVideoMgr = CreateVideoMgr(pMgr, "SMACKER");

	CM_DEMOMGR(pMgr)->m_pClientMgr = pMgr;
	pMgr->m_Unknown_0xd7c = DNULL;
	pMgr->m_Unknown_0xd80 = 0;
	pMgr->m_Unknown_0x130 = 0;
	dm_AddMemoryHandler(cm_EmptyMemoryHandler, pMgr);

	pMgr->m_Unknown_0x105c = 1;
	pMgr->m_pCurShell = DNULL;
	pMgr->m_pClientShell = DNULL;
	pMgr->m_hShellModule = DNULL;
	pMgr->m_hClientResourceModule = DNULL;
	strcpy(pMgr->m_MusicDLLName, "cdaudio.dll");
	CM_MUSICMGR(pMgr)->m_bValid = FALSE;
	pMgr->m_Unknown_0xfec = 0;
	pMgr->m_bCanSaveConfigFile = FALSE;
	dl_TieOff(&pMgr->m_Sprites.m_Head);
	pMgr->m_Sprites.m_nElements = 0;
	dl_TieOff(&pMgr->m_Models);
	pMgr->m_Unknown_0xda0 = 0;
	VEC_SET(pMgr->m_GlobalLightScale, 1, 1, 1);
	VEC_SET(CM_LIGHTADD(pMgr), 0, 0, 0);
	VEC_SET(CM_LIGHTDIRADD(pMgr), 0, 0, 0);

	pMgr->m_hFileMgr = cfm_Init(pMgr);
	om_Init(CM_OBJECTMGR(pMgr), TRUE);

	theStruct.Clear();
	om_CreateObject(CM_OBJECTMGR(pMgr), &theStruct, (LTObject**)&pMgr->m_Unknown_0xd74);

	sb_Init2(&pMgr->m_FileIDInfoBank, 10, 0x20, 0x20);
	pMgr->m_SharedTextureBank.Init(0x40, 0x40);

	dl_TieOff(&pMgr->m_SharedTextures.m_Head);
	pMgr->m_SharedTextures.m_nElements = 0;
	in_CreateInputMgr(&pMgr->m_InputMgr);
	CM_NETMGR(pMgr)->Init("Player");

	pMgr->m_Unknown_0x1058 = 0;
	pMgr->m_Unknown_0xd40 = 0;
	pMgr->m_Unknown_0xd78 = 0;
	pMgr->m_Unknown_0xd9c = 0;
	pMgr->m_LastTime = 0;
	pMgr->m_CurTime = 0;
	pMgr->m_iCurInputSlot = 0;
	pMgr->m_Unknown_0xfe8 = 0;
	pMgr->m_Unknown_0x100c = 0;
	pMgr->m_Unknown_0x1014 = 0;
	pMgr->m_Unknown_0x1018 = 0;
	pMgr->m_Unknown_0x1050 = 0;
	pMgr->m_Unknown_0x1054 = 0;
	pMgr->m_nResTrees = 0;
	pMgr->m_Unknown_0x101c = 0;
	memset(pMgr->m_Unknown_0x1020, 0, sizeof(pMgr->m_Unknown_0x1020));
	pMgr->m_bPaused = 0;
	pMgr->m_Unknown_0x1138 = DNULL;
	memset(pMgr->m_Unknown_0x1038, 0, sizeof(pMgr->m_Unknown_0x1038));

	pMgr->m_pDefaultModel = model_Create();
	pMgr->m_MoveAbstract = new CMoveAbstract(pMgr);
	pMgr->m_pObjectIO = new CClientObjectIO(pMgr);

	if (!pMgr->m_pObjectIO || !pMgr->m_pDefaultModel || !pMgr->m_MoveAbstract ||
		!pMgr->m_LoaderThread.Init(pMgr) || pMgr->m_LoaderThread.Start(0) != DE_OK)
	{
		delete pMgr;
		return DNULL;
	}

	return pMgr;
}


// Client 0x40efe0.
CClientMgr::~CClientMgr()
{
	int i;

	m_LoaderThread.Term(TRUE);
	ProcessLoaderMessages();

	m_Unknown_0x105c = 0;

	cm_FreeSurfaceSprites(this);

	if (m_pClientShell)
	{
		m_pClientShell->OnEngineTerm(m_pClientShell);
	}

	EndShell();
	TermClientShellDE();

	cm_SaveAutoConfig(this, "autoexec.cfg");

	m_InputMgr->Term(m_InputMgr);
	du_FreeSurfaceEffects(this);

	memset(m_Unknown_0xd04, 0xff, sizeof(m_Unknown_0xd04));

	CM_SOUNDMGR(this)->Term(TRUE);
	AppTermMusic();

	cm_FreeModelList(&m_Models);
	cm_FreeSpriteList(&m_Sprites);

	con_Term(TRUE);
	CM_NETMGR(this)->Term();
	r_TermRender(this, 2);
	cm_FreeSharedTextures(this);
	c_TermConsoleCommands();

	// Remove all the objects.
	for (i=0; i < NUM_OBJECTTYPES; i++)
	{
		cm_RemoveObjectsInList(this, &CM_OBJECTMGR(this)->m_ObjectLists[i], FALSE);
	}

	m_Unknown_0xd74 = 0;
	om_Term(CM_OBJECTMGR(this));

	if (m_Unknown_0xd7c)
	{
		dfree(m_Unknown_0xd7c);
		m_Unknown_0xd7c = DNULL;
	}
	m_Unknown_0xd80 = 0;

	sb_Term(&m_FileIDInfoBank);
	ci_TermSurfaces();

	str_ShowAllStringsAllocated(ClientStringWhine, DNULL);

	if (m_hFileMgr)
	{
		cfm_Term(m_hFileMgr);
	}

	CloseErrorLog();

	if (m_pClientDE)
	{
		delete m_pClientDE;
		m_pClientDE = DNULL;
	}

	if (m_MoveAbstract)
	{
		delete m_MoveAbstract;
		m_MoveAbstract = DNULL;
	}

	if (m_pObjectIO)
	{
		delete m_pObjectIO;
		m_pObjectIO = DNULL;
	}

	if (m_pDefaultModel)
	{
		model_Delete(m_pDefaultModel);
		m_pDefaultModel = DNULL;
	}
}


// The string manager calls it for each string that is not freed (name
// ours). Client 0x40f1a0.
void ClientStringWhine(char *pString, void *pUser)
{
	con_WhitePrintf("Unfreed string: %s", pString);
}


// Frees each model in the list (name ours). Client 0x40f1c0.
void cm_FreeModelList(DLink *pListHead)
{
	DLink *pCur, *pNext;

	pCur = pListHead->m_pNext;
	while (pCur != pListHead)
	{
		pNext = pCur->m_pNext;
		model_Delete((Model*)pCur->m_pData);
		pCur = pNext;
	}

	dl_TieOff(pListHead);
}


// Frees each sprite in the list (name ours). Client 0x40f200.
void cm_FreeSpriteList(DList *pList)
{
	DLink *pCur, *pNext;

	pCur = pList->m_Head.m_pNext;
	while (pCur != &pList->m_Head)
	{
		pNext = pCur->m_pNext;
		spr_Destroy((Sprite*)pCur->m_pData);
		pCur = pNext;
	}

	dl_TieOff(&pList->m_Head);
	pList->m_nElements = 0;
}


// Client 0x40f240.
CPacket* CClientMgr::AllocPacket()
{
	CPacketRef cPacket;

	cPacket = packet_Get();
	cPacket->AddRef();
	cPacket->m_Msg.m_pObjectIO = m_pObjectIO;
	return cPacket;
}


// Client 0x40f290.
void CClientMgr::SetupPacketIO(CPacket *pPacket)
{
	pPacket->m_Msg.m_pObjectIO = m_pObjectIO;
}


// Called when the client connects to a server (name ours). Client
// 0x40f2a0.
void cm_OnEnterServer(CClientMgr *pClientMgr)
{
	cfm_OnConnect(pClientMgr->m_hFileMgr, pClientMgr->m_pCurShell->m_pServerConn);

	pClientMgr->m_Unknown_0xfe8 = 0;
}


// Called when a client shell disconnects (name ours). Client 0x40f300.
void cm_OnExitServer(CClientMgr *pClientMgr, CClientShell *pShell)
{
	if (pShell == pClientMgr->m_pCurShell)
	{
		memset(pClientMgr->m_Unknown_0xd04, 0xff, sizeof(pClientMgr->m_Unknown_0xd04));
		cfm_OnDisconnect(pClientMgr->m_hFileMgr);
	}
}


// Runs the "+name value" pairs of the command line as console commands
// (name ours). Client 0x40f340.
void cm_RunCommandLine(CClientMgr *pClientMgr, DDWORD flags)
{
	int i;
	char tempStr[256];

	for (i=0; i < (__argc-1); i++)
	{
		if (__argv[i][0] == '+')
		{
#ifdef KISSSRC_MODERN
			// M-B23 (docs/MODERN.md): a pair that is longer than the
			// buffer is not used.
			if (strlen(&__argv[i][1]) + strlen(__argv[i+1]) + 6 > sizeof(tempStr))
				continue;

#endif
			sprintf(tempStr, "\"%s\" \"%s\"", &__argv[i][1], __argv[i+1]);
			cc_HandleCommand2(&g_ClientConsoleState, tempStr, flags, VAROWNER_CLIENT, VARSETTER_CLIENT, VARCREATE_ALL);
		}
	}
}


#ifdef KISSSRC_MODERN
// M-19 (docs/MODERN.md): the config file with KeyLayout 1 has all the keys
// of the player, but no line for a key that the player cleared. Without
// this, such a key gets the action of default.cfg again at each start.
void cm_ClearDefaultKeys(CClientMgr *pClientMgr, char *pConfigFile)
{
	LTCommandVar *pVar;
	DeviceBinding *pBindings, *pBinding;

	pVar = cc_FindConsoleVar(&g_ClientConsoleState, "KeyLayout");
	if (!pVar || pVar->floatVal != 1.0f || !pConfigFile || GetFileAttributes(pConfigFile) == 0xFFFFFFFF)
		return;

	pBindings = pClientMgr->m_InputMgr->GetDeviceBindings(DEVICETYPE_KEYBOARD);
	for (pBinding=pBindings; pBinding; pBinding=pBinding->pNext)
		pClientMgr->m_InputMgr->ClearBindings(pClientMgr->m_InputMgr, pBinding->strDeviceName, pBinding->strRealName);
	if (pBindings)
		pClientMgr->m_InputMgr->FreeDeviceBindings(pBindings);
}
#endif
// KISS client 0x1cb4600 (name ours). Runs a config file. It is not the
// file that the client saves.
void cm_RunDefaultConfig(CClientMgr *pClientMgr, char *pFilename, DDWORD flags)
{
	g_pConClientMgr = pClientMgr;
	cc_RunConfigFile(&g_ClientConsoleState, pFilename, flags, 0);
}


// Runs the config file (name ours). Client 0x40f3b0.
void cm_RunAutoConfig(CClientMgr *pClientMgr, char *pFilename, DDWORD flags)
{
	g_pConClientMgr = pClientMgr;
#ifdef KISSSRC_MODERN
	// M-5 (docs/MODERN.md): the first start, with no autoexec.cfg yet: a
	// borderless window with the size of the desktop. The command line
	// comes later, thus it can change this. (+: the engine saves it.)
	if (!cc_RunConfigFile(&g_ClientConsoleState, pFilename, flags, VARFLAG_SAVE) && (flags & CC_NOCOMMANDS))
	{
		static const char *pNames[] = { "+ScreenWidth", "+ScreenHeight", "+Windowed", "+WindowMode" };
		int nValues[4], i;
		char tempStr[64];

		nValues[0] = GetSystemMetrics(SM_CXSCREEN);
		nValues[1] = GetSystemMetrics(SM_CYSCREEN);
		nValues[2] = 1;
		nValues[3] = 2;
		for (i=0; i < 4; i++)
		{
			sprintf(tempStr, "\"%s\" \"%d\"", pNames[i], nValues[i]);
			cc_HandleCommand2(&g_ClientConsoleState, tempStr, flags, VAROWNER_CLIENT, VARSETTER_CLIENT, VARCREATE_ALL);
		}
	}
#else
	cc_RunConfigFile(&g_ClientConsoleState, pFilename, flags, VARFLAG_SAVE);
#endif
}


// Saves the config file (name ours). Client 0x40f3e0.
void cm_SaveAutoConfig(CClientMgr *pClientMgr, char *pFilename)
{
	if (pClientMgr->m_bCanSaveConfigFile)
	{
		cc_SaveConfigFile(&g_ClientConsoleState, pFilename);
	}
}


// Starts the renderer with the mode of the console variables (name
// ours). Client 0x40f410.
DRESULT cm_StartRenderFromGlobals(CClientMgr *pClientMgr)
{
	RMode mode;

	_GetRModeFromConsoleVariables(&mode);
	return r_InitRender(pClientMgr, &mode);
}


// Draws the scene of a camera (name ours; ClientDE::RenderCamera and
// RenderObjects call it). Client 0x40f440.
// The sky object loop stores each result before the test, as retail.
// The count is set to 0 before the list pointer (retail store order).
// NEAR: retail increments m_nSkyObjects through a register copy
// (mov eax,ecx; inc eax); ours increments the stack slot. The order
// of the stores at the end also differs (scheduling). Tried: "= n + 1",
// an index local, the array element as the test.
BOOL cm_Render(CClientMgr *pClientMgr, LTObject *pCameraObj, int drawMode, LTObject **pObjects, int nObjects)
{
	CameraInstance *pCamera = (CameraInstance*)pCameraObj;
	Counter cTicks;
	SceneDesc sceneDesc;
	DDWORD i;
	LTObject *pObject;
	DDWORD screenWidth, screenHeight;

	if (!g_RenderStruct.m_bInitted || pClientMgr->m_Unknown_0x1058)
		return FALSE;

	sceneDesc.m_DrawMode = drawMode;
	screenWidth = g_RenderStruct.m_Width;
	screenHeight = g_RenderStruct.m_Height;

	if (pClientMgr->m_pCurShell && pClientMgr->m_pCurShell->m_pWorld)
		sceneDesc.m_pRenderContext = WORLD_RENDERCONTEXT(pClientMgr->m_pCurShell->m_pWorld);
	else
		sceneDesc.m_pRenderContext = DNULL;

	VEC_COPY(sceneDesc.m_Pos, pCamera->m_Pos);
	ROT_COPY(sceneDesc.m_Rotation, pCamera->m_Rotation);
	sceneDesc.m_xFov = pCamera->m_xFov;
	sceneDesc.m_yFov = pCamera->m_yFov;

	if (pCamera->m_bFullScreen)
	{
		sceneDesc.m_Rect.left = 0;
		sceneDesc.m_Rect.top = 0;
		sceneDesc.m_Rect.right = screenWidth;
		sceneDesc.m_Rect.bottom = screenHeight;
	}
	else
	{
		sceneDesc.m_Rect.left = pCamera->m_Left;
		sceneDesc.m_Rect.top = pCamera->m_Top;
		sceneDesc.m_Rect.right = pCamera->m_Right;
		sceneDesc.m_Rect.bottom = pCamera->m_Bottom;
	}

	sceneDesc.m_FarZ = g_CV_FarZ;

	VEC_COPY(sceneDesc.m_GlobalLightDirAdd, CM_LIGHTDIRADD(pClientMgr));
	VEC_COPY(sceneDesc.m_GlobalLightAdd, CM_LIGHTADD(pClientMgr));
	VEC_COPY(sceneDesc.m_GlobalLightScale, pClientMgr->m_GlobalLightScale);
	VEC_COPY(sceneDesc.m_CameraLightAdd, pCamera->m_LightAdd);
	VEC_COPY(sceneDesc.m_ModelAdd, g_ConsoleModelAdd);
	VEC_COPY(sceneDesc.m_ModelDirAdd, g_ConsoleModelDirAdd);
	sceneDesc.m_FrameTime = pClientMgr->m_FrameTime;

	sceneDesc.m_pTicks_Render_Objects = &g_Ticks_Render_Objects;
	sceneDesc.m_pTicks_Render_Models = &g_Ticks_Render_Models;
	sceneDesc.m_pTicks_Render_Sprites = &g_Ticks_Render_Sprites;
	sceneDesc.m_pTicks_Render_WorldModels = &g_Ticks_Render_WorldModels;
	sceneDesc.m_pTicks_Render_ParticleSystems = &g_Ticks_Render_ParticleSystems;
	sceneDesc.m_pTicks_Lighting = &g_Ticks_Lighting;

	sceneDesc.m_pObjectList = pObjects;
	sceneDesc.m_ObjectListSize = nObjects;

	sceneDesc.m_FrameCode = om_GetNextFrameCode(CM_OBJECTMGR(pClientMgr));
	sceneDesc.m_SkyDef = pClientMgr->m_SkyDef;

	// Setup the sky objects.
	sceneDesc.m_nSkyObjects = 0;
	sceneDesc.m_pSkyObjects = sceneDesc.m_SkyObjects;
	for (i=0; i < MAX_SKYOBJECTS; i++)
	{
		pObject = cm_FindObject(pClientMgr, CM_SKYOBJECTS(pClientMgr)[i]);
		sceneDesc.m_SkyObjects[sceneDesc.m_nSkyObjects] = pObject;
		if (pObject)
			sceneDesc.m_nSkyObjects++;
	}

	sceneDesc.m_ModelHookFn = (void*)pClientMgr->m_Unknown_0x1050;
	sceneDesc.m_ModelHookUser = (void*)pClientMgr->m_Unknown_0x1054;

	pClientMgr->m_Unknown_0x1058 = TRUE;

	cnt_StartCounter(cTicks);
	g_RenderStruct.RenderScene(&sceneDesc);
	g_Ticks_Render += cnt_EndCounter(cTicks);

	pClientMgr->m_Unknown_0x1058 = FALSE;
	CM_DEMOMGR(pClientMgr)->m_nFrames++;
	g_RenderStruct.m_ObjectChanges = 0;

	return TRUE;
}


// Binds the shared textures again (name ours). Client 0x40f780.
void cm_RebindTextures(CClientMgr *pClientMgr)
{
	pClientMgr->UnbindSharedTextures();
	pClientMgr->BindSharedTextures();
}


// Makes a client object and puts it into the world (name ours).
// Client 0x40f7a0.
DRESULT cm_AddObjectToClientWorld(CClientMgr *pClientMgr, D_WORD objectID, InternalObjectSetup *pSetup,
	LTObject **ppObject, BOOL bMove, BOOL bRotate)
{
	LTObject *pObject;
	DRESULT dResult;

	*ppObject = DNULL;

	dResult = om_CreateObject(CM_OBJECTMGR(pClientMgr), pSetup->m_pSetup, &pObject);
	if (dResult != DE_OK)
		return dResult;

	dResult = so_ExtraInit(pClientMgr, pObject, pSetup, FALSE);
	if (dResult != DE_OK)
	{
		om_DestroyObject(CM_OBJECTMGR(pClientMgr), pObject);
		return dResult;
	}

	// Set it in the object map.
	pObject->m_ObjectID = objectID;
	if (pObject->m_ObjectID != (D_WORD)-1)
	{
		cm_AddToObjectMap(pClientMgr, pObject->m_ObjectID);

		CM_OBJECTMAP(pClientMgr)[pObject->m_ObjectID].m_nRecordType = RECORDTYPE_LTOBJECT;
		CM_OBJECTMAP(pClientMgr)[pObject->m_ObjectID].m_pRecordData = pObject;
	}

	if (bMove)
	{
		if (bRotate)
			cm_MoveAndRotateObject(pClientMgr, pObject, &pSetup->m_pSetup->m_Pos, &pSetup->m_pSetup->m_Rotation);
		else
			cm_MoveObject(pClientMgr, pObject, &pSetup->m_pSetup->m_Pos, TRUE);
	}
	else if (bRotate)
	{
		cm_RotateObject(pClientMgr, pObject, &pSetup->m_pSetup->m_Rotation);
	}

	if (*(DDWORD*)&pSetup->m_pSetup->m_Scale.x != 0x3f800000 ||
		*(DDWORD*)&pSetup->m_pSetup->m_Scale.y != 0x3f800000 ||
		*(DDWORD*)&pSetup->m_pSetup->m_Scale.z != 0x3f800000)
	{
		cm_ScaleObject(pClientMgr, pObject, &pSetup->m_pSetup->m_Scale);
	}

	pObject->m_Radius = g_ObjectTypeFns[pObject->m_ObjectType].m_GetRadiusFn(pObject);

	if (pObject->m_ObjectType == OT_WORLDMODEL || pObject->m_ObjectType == OT_CONTAINER)
	{
		BSP_WORLDMODEL(((WorldModelInstance*)pObject)->m_pWorldData->m_pOriginalBsp) = pObject;
		InitialWorldModelRotate(pObject);
	}

	*ppObject = pObject;
	g_RenderStruct.m_ObjectChanges |= OBJECTS_ADDED;
	return DE_OK;
}


// Removes a client object (name ours). Client 0x40f930.
DRESULT cm_RemoveObject(CClientMgr *pClientMgr, LTObject *pObject)
{
	// KISS: a breakpoint when an object is removed two times.
	if (pObject->m_Flags2 & 0x80000000)
		__asm int 3

	DetachObjectStanding(pObject);
	DetachObjectsStandingOn(pObject);

	if (pObject->m_ObjectType == OT_WORLDMODEL || pObject->m_ObjectType == OT_CONTAINER)
	{
		BSP_WORLDMODEL(((WorldModelInstance*)pObject)->m_pWorldData->m_pOriginalBsp) = DNULL;
	}

	// Tell the client shell.
	if ((pObject->cd.m_ClientFlags & CF_NOTIFYREMOVE) && pClientMgr->m_pClientShell)
	{
		pClientMgr->m_pClientShell->OnObjectRemove(pClientMgr->m_pClientShell, pObject);
	}

	if (pObject->m_ObjectID != (D_WORD)-1)
	{
		cm_ClearObjectMapEntry(pClientMgr, pObject->m_ObjectID);
	}

	om_DestroyObject(CM_OBJECTMGR(pClientMgr), pObject);

	pObject->m_Flags2 |= 0x80000000;
	g_RenderStruct.m_ObjectChanges |= OBJECTS_REMOVED;
	return DE_OK;
}


// Removes the objects of a list. With bServerOnly, it removes only the
// objects that have a server object ID (name ours). Client 0x40f9b0.
void cm_RemoveObjectsInList(CClientMgr *pClientMgr, DList *pList, BOOL bServerOnly)
{
	DLink *pCur, *pNext, *pListHead;
	LTObject *pObject;

	pListHead = &pList->m_Head;
	pCur = pListHead->m_pNext;
	while (pCur != pListHead)
	{
		pNext = pCur->m_pNext;

		pObject = (LTObject*)pCur->m_pData;
		if (!bServerOnly || pObject->m_ObjectID != (D_WORD)-1)
		{
			cm_RemoveObject(pClientMgr, pObject);
		}

		pCur = pNext;
	}
}


// Frees the sprites of the world surfaces (name ours). Client 0x40fa00.
void cm_FreeSurfaceSprites(CClientMgr *pClientMgr)
{
	SurfaceSprite *pCur, *pNext;

	pCur = CM_SURFACESPRITES(pClientMgr);
	while (pCur)
	{
		pNext = pCur->m_pNext;
		dfree(pCur);
		pCur = pNext;
	}

	CM_SURFACESPRITES(pClientMgr) = DNULL;
}


// The model of a file goes away: remove the client objects that use it
// (name ours; g_ModelRefType). Client 0x1cb4d00.
DRESULT cm_ModelRefFn(ObjRefList *pList, ObjRef *pRef, DDWORD a1, void *a2)
{
	ModelFileData *pData;

	if (!a1)
	{
		pData = (ModelFileData*)pRef->m_pUser;
		if (pData && pData->m_pModel)
		{
			so_RemoveModel(g_pClientMgr, (Model*)pData->m_pModel, (void**)pData);
		}
	}

	return DE_OK;
}


// Sets the master palette (name ours). Client 0x40fab0.
void cm_SetMasterPalette(CClientMgr *pClientMgr, char *pFilename)
{
	FileRef ref;
	SharedTexture *pTexture;

	if (pFilename)
	{
		ref.m_FileType = FILE_ANYFILE;
		ref.m_pFilename = pFilename;
		pTexture = cm_GetSharedTexture(pClientMgr, &ref, TRUE);
		if (pTexture)
		{
			if (pClientMgr->m_Unknown_0x101c != (DDWORD)pTexture && g_RenderStruct.m_bInitted && g_RenderStruct.SetMasterTexture)
			{
				pClientMgr->UnbindSharedTextures();

				if ((DBOOL)g_RenderStruct.SetMasterTexture(pTexture))
				{
					pClientMgr->m_Unknown_0x101c = (DDWORD)pTexture;
					pClientMgr->BindSharedTextures();
				}
				else
				{
					dsi_ConsolePrint("Unable to set master palette");
					pClientMgr->BindSharedTextures();
				}
			}
		}
		else
		{
			dsi_ConsolePrint("Can't find texture file '%s'", pFilename);
		}
	}
	else
	{
		pClientMgr->UnbindSharedTextures();

		if (g_RenderStruct.SetMasterTexture)
			g_RenderStruct.SetMasterTexture(DNULL);

		pClientMgr->BindSharedTextures();
		pClientMgr->m_Unknown_0x101c = 0;
		dsi_ConsolePrint("Master palette cleared");
	}
}


// ------------------------------------------------------------------ //
// MOVE TO OTHER FILES: the empty functions that the linker folds. They
// are here only for the link (the stand-ins do not have them yet).
// ------------------------------------------------------------------ //

// KISS client 0x1cb4e40 (name ours). Tells the server about a new shared
// variable of the console.
void cm_NewConsoleVar(ConsoleState *pState, LTCommandVar *pVar, DDWORD setter)
{
	if (g_pConClientMgr && g_pConClientMgr->m_pCurShell && setter == VARSETTER_CLIENT && pVar->m_Owner)
	{
		g_pConClientMgr->m_pCurShell->SendConsoleVar(pVar->pVarName, pVar->pStringVal,
			(DBYTE)pVar->m_Owner, (DBYTE)pVar->m_VarFlags);
	}
}


// KISS client 0x1cb4e80 (name ours).
void cm_ConsoleVarChange(ConsoleState *pState, LTCommandVar *pVar, DDWORD setter)
{
	if (setter == VARSETTER_CLIENT && pVar->m_Owner)
		cm_NewConsoleVar(pState, pVar, VARSETTER_CLIENT);
}


// Client 0x446920 (an empty function).
void cm_OnLoadWorldProgress(CClientMgr *pClientMgr)
{
}

// Client 0x446920 (an empty function; c_util.cpp calls it when it
// binds a texture). It can be the same function as
// cm_OnLoadWorldProgress: the arguments are the same.
void cm_OnTextureBound(CClientMgr *pClientMgr)
{
}

// Client 0x402a70 (an empty function).
void cm_EmptyMemoryHandler(void *pUser)
{
}

