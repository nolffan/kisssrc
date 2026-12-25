//------------------------------------------------------------------
//
//	FILE	  : s_concommand.cpp
//
//	PURPOSE	  : The server console: the server console commands, the
//              console state of the server, and the callbacks that send
//              the console variables to the clients.
//
//	NOTE	  : In both binaries. Client.exe 0x446510..0x446c1f,
//              server.dll 0x1001d39b..0x1001d973. The name is from the
//              LithTech 3.x engine (server/src/s_concommand.cpp).
//              The file starts with the two memory callbacks of the
//              console state (Client 0x446510, 0x446520; SPLIT.md
//              calls them operator new and delete). Server
//              0x1001d2ec..0x1001d39b is s_client.cpp code.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "servermgr.h"
#include "s_client.h"
#include "de_objects.h"
#include "de_world.h"
#include "console.h"
#include "packet.h"
#include "packetdefs.h"
#include "dhashtable.h"
#include "filemgr.h"
#include "intersect_line.h"
#include "boxtrace.h"


// Defined in other files (to headers at integration)

	// The engine variables (the 3.x names). Client 0x421eb0, server
	// 0x1000ae23; Client 0x421ec0, server 0x1000ae29.
	LTEngineVar*	GetEngineVars();
	int				GetNumEngineVars();

	// timemgr.cpp. Client 0x464310, server 0x1002b537.
	float			time_GetTime();

	// servermgr.cpp (names ours).
	DRESULT			sm_SetPortalFlags(CServerMgr *pServerMgr, char *pPortalName, DDWORD flags);	// Client 0x454e10, server 0x100280f8
	void			sm_ResetDeactivationTimers(CServerMgr *pServerMgr);				// Client 0x454c50, server 0x10027fce

	// s_net.cpp (names ours). Client 0x447af0, server 0x1001de48.
	void			sm_SendToAllClients(CServerMgr *pServerMgr, DBYTE packetID, CPacket *pPacket, DDWORD flags);


// The number of classes that objectinfo shows.
#define MAX_INFOCLASSES		500
#define MAX_INFOCLASSNAME	50


// ------------------------------------------------------------------ //
// Main globals.
// ------------------------------------------------------------------ //

// Each server console command can return a status by setting this.
// Client 0x48c208, server 0x1004e0a0.
static DRESULT g_CommandStatus;


// ------------------------------------------------------------------ //
// Helpers.
// ------------------------------------------------------------------ //

// The memory functions of the console state. Client 0x446510,
// server 0x1001d39b. They are not static: the linker (/OPT:ICF) does not
// fold a static function into an external one, and in Client.exe these
// two are also the operator new and operator delete (s_client.cpp).
void* sm_ConsoleAlloc(unsigned long size)
{
	return dalloc(size);
}

// Client 0x446520, server 0x1001d3a6.
void sm_ConsoleFree(void *ptr)
{
	dfree(ptr);
}


// ------------------------------------------------------------------ //
// Command functions.
// ------------------------------------------------------------------ //

// Portal <name> <flags>. Client 0x446530, server 0x1001d3b1.
static void con_Portal(int argc, char *argv[])
{
	if (argc >= 2)
	{
		sm_SetPortalFlags(g_pServerMgr, argv[0], atoi(argv[1]));
	}
}

// Client 0x446560, server 0x1001d3d8.
static void con_ShowUsedFiles(int argc, char *argv[])
{
	HHashIterator *hIterator;
	HHashElement *hElement;

	if (g_pServerMgr)
	{
		hIterator = hs_GetFirstElement(g_pServerMgr->m_FileMgr.m_hFileTable);
		while (hIterator)
		{
			hElement = hs_GetNextElement(hIterator);
			sm_BroadcastPrint("Used file: %s", (char*)hs_GetElementKey(hElement, DNULL));
		}
	}
}

// Client 0x4465b0, server 0x1001d41f.
static void con_ShowGameVars(int argc, char *argv[])
{
	LTCommandVar *pCurVar;
	HHashIterator *hIterator;
	HHashElement *hElement;
	ConsoleState *pState;

	if (g_pServerMgr)
	{
		pState = &g_pServerMgr->m_ConsoleState;
		dsi_ConsolePrint("Game vars --------------------");

		hIterator = hs_GetFirstElement(pState->m_VarHash);
		while (hIterator)
		{
			hElement = hs_GetNextElement(hIterator);
			if (!hElement)
				continue;

			pCurVar = (LTCommandVar*)hs_GetElementUserData(hElement);
			cc_PrintVarDescription(pState, pCurVar);
		}
	}
}

// world <name> [loadobjects]. Client 0x446610, server 0x1001d475.
static void con_ServerWorld(int argc, char *argv[])
{
	DDWORD flags;

	if (argc >= 1)
	{
		flags = 3;
		if (argc >= 2 && !atoi(argv[1]))
			flags = 2;

		g_CommandStatus = g_pServerMgr->DoStartWorld(argv[0], flags, time_GetTime());
	}
}

// Client 0x446880, server 0x1001d69b.
static int _FindClassInList(char *pClassName, char classNames[MAX_INFOCLASSES][MAX_INFOCLASSNAME], int nClassNames, int *pIndex)
{
	int i;

	for (i=0; i < nClassNames; i++)
	{
		if (strcmp(pClassName, classNames[i]) == 0)
		{
			*pIndex = i;
			return TRUE;
		}
	}

	return FALSE;
}

// Client 0x446700, server 0x1001d537.
static void con_ObjectInfo(int argc, char *argv[])
{
	DLink *pCur, *pListHead;
	LTObject *pObj;
	char classNames[MAX_INFOCLASSES][MAX_INFOCLASSNAME];
	int classCounts[MAX_INFOCLASSES], nActiveClassCounts[MAX_INFOCLASSES], classBytes[MAX_INFOCLASSES];
	int totalBytes, nClassNames, index, i;
	DDWORD dwNumActiveObjects;

	// Count them up.
	nClassNames = 0;
	memset(classCounts, 0, sizeof(classCounts));
	memset(nActiveClassCounts, 0, sizeof(nActiveClassCounts));
	memset(classBytes, 0, sizeof(classBytes));
	dwNumActiveObjects = 0;

	pListHead = &g_pServerMgr->m_Objects.m_Head;
	for (pCur=pListHead->m_pNext; pCur != pListHead; pCur=pCur->m_pNext)
	{
		pObj = (LTObject*)pCur->m_pData;

		if (!_FindClassInList(pObj->sd->m_pClass->m_ClassName, classNames, nClassNames, &index))
		{
			if (nClassNames >= MAX_INFOCLASSES)
				continue;

			index = nClassNames;
			strncpy(classNames[nClassNames], pObj->sd->m_pClass->m_ClassName, MAX_INFOCLASSNAME-1);
			++nClassNames;
		}

		++classCounts[index];
		classBytes[index] += pObj->sd->m_pClass->m_ClassObjectSize;

		if (!(pObj->m_InternalFlags & 0x38))
		{
			nActiveClassCounts[index]++;
			dwNumActiveObjects++;
		}
	}

	// Show the list.
	totalBytes = 0;
	for (i=0; i < nClassNames; i++)
	{
		totalBytes += classBytes[i];
		dsi_ConsolePrint("%d (%d) instance(s) of '%s' (%d bytes)",
			classCounts[i], nActiveClassCounts[i], classNames[i], classBytes[i]);
	}

	dsi_ConsolePrint("--- Total objects: %d (Active: %d) (Bytes: %d) ---",
		g_pServerMgr->m_Objects.m_nElements, dwNumActiveObjects, totalBytes);
}

// Client 0x4468f0, server 0x1001d6d2.
static void con_DisableWMPhysics(int argc, char *argv[])
{
	DLink *pCur, *pListHead;
	LTObject *pObj;

	pListHead = &g_pServerMgr->m_Objects.m_Head;
	for (pCur=pListHead->m_pNext; pCur != pListHead; pCur=pCur->m_pNext)
	{
		pObj = (LTObject*)pCur->m_pData;
		pObj->m_Flags |= FLAG_BOXPHYSICS;
	}
}

// Client 0x446920, server 0x1001d6f4 (one `ret`; the linker folds
// other empty functions into it).
static void con_ExhaustMemory(int argc, char *argv[])
{
}

// SpawnObject <class name> "spawn args". Client 0x446930, server
// 0x1001d6f5.
static void con_SpawnObject(int argc, char *argv[])
{
	HCLASS hClass;
	LPBASECLASS pRet;
	ObjectCreateStruct theStruct;
	Client *pClient;
	char *pSpawnArgs;

	if (argc == 0 || !g_pServerMgr || !g_pServerMgr->m_pServerDE ||
		g_pServerMgr->m_Clients.m_nElements == 0)
	{
		dsi_ConsolePrint("SpawnObject <class name> \"spawn args\"");
		return;
	}

	if (argc >= 2)
		pSpawnArgs = argv[1];
	else
		pSpawnArgs = "";

	hClass = g_pServerMgr->m_pServerDE->GetClass(argv[0]);
	if (!hClass)
	{
		dsi_ConsolePrint("Can't find class %s", argv[0]);
		return;
	}

	// Put it near the first client.
	INIT_OBJECTCREATESTRUCT(theStruct);

	pClient = (Client*)g_pServerMgr->m_Clients.m_Head.m_pNext->m_pData;
	theStruct.m_Pos = pClient->m_ViewPos;
	theStruct.m_Pos.z += 200.0f;

	pRet = g_pServerMgr->m_pServerDE->CreateObjectProps(hClass, &theStruct, pSpawnArgs);
	if (pRet)
	{
		dsi_ConsolePrint("%s spawned successfully", argv[0]);
	}
	else
	{
		dsi_ConsolePrint("Error in CreateObjectProps");
	}
}


// ------------------------------------------------------------------ //
// Tables.
// ------------------------------------------------------------------ //

// Client 0x484330, server 0x10048258.
LTCommandStruct g_ServerConsoleCommands[] =
{
	{ "Portal", con_Portal, 0 },
	{ "ShowGameVars", con_ShowGameVars, 0 },
	{ "ShowUsedFiles", con_ShowUsedFiles, 0 },
	{ "world", con_ServerWorld, 0 },
	{ "objectinfo", con_ObjectInfo, 0 },
	{ "DisableWMPhysics", con_DisableWMPhysics, 0 },
	{ "ExhaustMemory", con_ExhaustMemory, 0 },
	{ "SpawnObject", con_SpawnObject, 0 },
};

#define NUM_SERVERCOMMANDSTRUCTS	(sizeof(g_ServerConsoleCommands) / sizeof(LTCommandStruct))


// ------------------------------------------------------------------ //
// Console callbacks.
// ------------------------------------------------------------------ //

// Sends the variable to all the clients. Client 0x446a70, server
// 0x1001d805.
static void sm_NewVar(ConsoleState *pState, LTCommandVar *pVar, DDWORD setter)
{
	CPacketRef cPacket;

	if (pState->m_pUser)
	{
		if (stricmp(pVar->pVarName, "AutoDeactivate") == 0)
		{
			sm_ResetDeactivationTimers(g_pServerMgr);
		}

		if (setter == VARSETTER_SERVER && pVar->m_Owner != VAROWNER_SERVERONLY)
		{
			cPacket = packet_Get();

			cPacket->Reset();
			cPacket->WriteString(pVar->pVarName);
			cPacket->WriteString(pVar->pStringVal);
			cPacket->WriteType((DBYTE)pVar->m_Owner);
			cPacket->WriteType((DBYTE)pVar->m_VarFlags);
			sm_SendToAllClients((CServerMgr*)pState->m_pUser, SMSG_CONSOLEVAR, cPacket, 0x80);
		}
	}
}

// Client 0x446b20, server 0x1001d8a7.
static void sm_VarChange(ConsoleState *pState, LTCommandVar *pVar, DDWORD setter)
{
	if (setter == VARSETTER_SERVER && pVar->m_Owner != VAROWNER_SERVERONLY)
		sm_NewVar(pState, pVar, VARSETTER_SERVER);
}


// ------------------------------------------------------------------ //
// Interface functions.
// ------------------------------------------------------------------ //

// Client 0x446b40, server 0x1001d8b7.
void sm_InitConsoleCommands(CServerMgr *pServerMgr, ConsoleState *pState)
{
	memset(pState, 0, sizeof(ConsoleState));

	pState->m_SaveFns = DNULL;
	pState->m_nSaveFns = 0;

	pState->m_pEngineVars = GetEngineVars();
	pState->m_nEngineVars = GetNumEngineVars();

	pState->m_pCommandStructs = g_ServerConsoleCommands;
	pState->m_nCommandStructs = NUM_SERVERCOMMANDSTRUCTS;

	pState->ConsolePrint = dsi_ConsolePrint;

	pState->Alloc = sm_ConsoleAlloc;
	pState->Free = sm_ConsoleFree;

	pState->NewVar = sm_NewVar;
	pState->VarChange = sm_VarChange;

	pState->m_pUser = pServerMgr;

	cc_InitState(pState, VAROWNER_SERVERONLY, 2);
}

// Client 0x446bb0, server 0x1001d920.
void sm_TermConsoleCommands(ConsoleState *pState)
{
	cc_TermState(pState);
}

// Client 0x446bc0, server 0x1001d92b.
DRESULT sm_HandleCommand(ConsoleState *pState, char *pCommand)
{
	g_CommandStatus = DE_OK;
	cc_HandleCommand(pState, pCommand, VAROWNER_SERVERONLY, VARSETTER_SERVER, VARCREATE_NONE);
	return g_CommandStatus;
}


// ------------------------------------------------------------------ //
// ServerDE::IntersectSegment. In LithTech 3.x it is in
// s_intersect.cpp; here it is between s_concommand.cpp and s_net.cpp in
// both binaries (it can be a file of its own: s_intersect.cpp).
// ------------------------------------------------------------------ //

// Client 0x446bf0, server 0x1001d947.
DBOOL si_IntersectSegment(IntersectQuery *pQuery, IntersectInfo *pInfo)
{
	if (g_pServerMgr && g_pServerMgr->m_pWorldData)
	{
		return i_IntersectSegment(pQuery, pInfo, g_pServerMgr->m_pWorldData->m_pWorldBsp, TRUE);
	}

	return FALSE;
}


// KISS client 0x1d4c778, server 0x10049d28.
static BoxTrace g_BoxTrace;


// KISS client 0x1cf8110, server 0x100202ed (name ours). It is the same as
// ci_TraceBox of the client.
DBOOL si_IntersectBox(DVector *pFrom, DVector *pTo, DVector *pMin, DVector *pMax,
	D_WORD mask, BoxTraceInfo *pInfo)
{
	MainWorld *pWorld;
	WorldBsp *pBsp;

	if (g_pServerMgr && (pWorld = g_pServerMgr->m_pWorldData))
	{
		pBsp = pWorld->m_pWorldBsp;
		BoxTraceResult result;

		g_BoxTrace.Trace(pFrom, pTo, pMin, pMax, pBsp, pBsp->m_RootNode, mask, &result);

		pInfo->m_bAllSolid = (DBYTE)result.m_bAllSolid;
		pInfo->m_bStartSolid = (DBYTE)result.m_bStartSolid;
		pInfo->m_Fraction = result.m_Fraction;
		pInfo->m_EndPos.x = result.m_EndPos.x;
		pInfo->m_EndPos.y = result.m_EndPos.y;
		pInfo->m_EndPos.z = result.m_EndPos.z;
		pInfo->m_Normal.x = result.m_Normal.x;
		pInfo->m_Normal.y = result.m_Normal.y;
		pInfo->m_Normal.z = result.m_Normal.z;
		pInfo->m_Dist = result.m_Dist;
		pInfo->m_Unknown_0x28 = result.m_Unknown_0x34;
		pInfo->m_hPoly = (HPOLY)((pBsp->m_Index << 16) | (result.m_pNode - pBsp->m_Nodes));
		pInfo->m_SurfaceFlags = result.m_SurfaceFlags;
		pInfo->m_SurfaceMask = result.m_SurfaceMask;
		return TRUE;
	}

	return FALSE;
}
