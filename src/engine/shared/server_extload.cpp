//------------------------------------------------------------------
//
//	FILE	  : server_extload.cpp
//
//	PURPOSE	  : The server loads the "extra data" of an object: the
//              model of a model, the world model of a world model or a
//              container, the sprite of a sprite. g_ExtraDataStructs
//              has the functions for each object type
//              (server_extradata.cpp calls them).
//
//	RANGES	  : Client.exe 0x44a8f0..0x44ae28 (6 functions),
//              server.dll 0x1001fc6e..0x100200d3 (6 functions).
//              g_ExtraDataStructs: Client 0x484608, server 0x10048560
//              (.data, before the strings of this file).
//
//	NOTE	  : The survey's name for this file is ?server_load.cpp.
//              Our name keeps the link order (before
//              server_extradata.cpp). The function names are from
//              the strings ("se_LoadModel", "se_InitModel",
//              "se_InitSprite", "se_InitWorldModel"), from 3.x
//              (g_ExtraDataStructs, se_InitContainer), or ours
//              (sm_GetModel).
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "servermgr.h"
#include "de_objects.h"
#include "de_world.h"
#include "filemgr.h"
#include "moveobject.h"
#include "smoveabstract.h"
#include "model.h"

#ifdef LT_CLIENT_BUILD
	#include "clientshell.h"
#endif


// Defined in other files (to headers at integration)

// animtracker.cpp. Client 0x401000, server 0x10001000.

// de_mainworld.cpp: w_FindWorldModel (de_world.h).

// moveobject.cpp. Client 0x43a880, server 0x1001775b.
int	ChangeObjectDimensions(MoveState *pState, DVector *pNewMin, DVector *pNewMax, BOOL bCollide, BOOL bTrivialReject);


// The functions of one object type (the 3.x name). 8 bytes.
struct ExtraDataStruct
{
	DRESULT	(*Init)(CServerMgr *pServerMgr, LTObject *pObj, ObjectCreateStruct *pStruct);
	DRESULT	(*Term)(CServerMgr *pServerMgr, LTObject *pObj);
};


static DRESULT se_InitModel(CServerMgr *pServerMgr, LTObject *pObj, ObjectCreateStruct *pStruct);
static DRESULT se_InitSprite(CServerMgr *pServerMgr, LTObject *pObj, ObjectCreateStruct *pStruct);
static DRESULT se_InitWorldModel(CServerMgr *pServerMgr, LTObject *pObj, ObjectCreateStruct *pStruct);
static DRESULT se_InitContainer(CServerMgr *pServerMgr, LTObject *pObj, ObjectCreateStruct *pStruct);


// Client 0x484608, server 0x10048560. Index: LTObject::m_ObjectType.
ExtraDataStruct g_ExtraDataStructs[NUM_OBJECTTYPES] =
{
	DNULL, DNULL,					// OT_NORMAL
	se_InitModel, DNULL,			// OT_MODEL
	se_InitWorldModel, DNULL,		// OT_WORLDMODEL
	se_InitSprite, DNULL,			// OT_SPRITE
	DNULL, DNULL,					// OT_LIGHT
	DNULL, DNULL,					// OT_CAMERA
	DNULL, DNULL,					// OT_PARTICLESYSTEM
	DNULL, DNULL,					// OT_POLYGRID
	DNULL, DNULL,					// OT_LINESYSTEM
	se_InitContainer, DNULL,		// OT_CONTAINER
	se_InitSprite, DNULL			// OT_UNKNOWN_10 (KISS)
};


// Loads a model file. KISS: the loader thread calls it
// (sloaderthread.cpp). KISS server 0x100223d6.
DRESULT se_LoadModel(CServerMgr *pServerMgr, char *pFilename, UsedFile *pFile, Model **ppModel)
{
	DStream *pStream;
	Model *pModel;

	*ppModel = DNULL;

	pStream = sfm_OpenUsedFile(&pServerMgr->m_FileMgr, pFile);
	if (!pStream)
	{
		if (g_DebugLevel >= 1)
		{
			dsi_PrintToConsole("Couldn't open model file %s", pFilename);
		}

		RETURN_ERROR_PARAM(1, se_LoadModel, DE_MISSINGFILE, pFilename);
	}

	pModel = model_Load(pStream);
	if (!pModel)
	{
		pStream->Release();
		RETURN_ERROR_PARAM(1, se_LoadModel, DE_INVALIDMODELFILE, pFilename);
	}

	pStream->Release();

	pModel->m_pFilename = model_AddString(pModel, pFilename);
	pModel->m_FileID = pFile->m_FileID;

	*ppModel = pModel;
	return DE_OK;
}


// Puts a loaded model in the model table, and in the objects that wait
// for it. KISS server 0x100224ab (name ours).
DRESULT sm_ModelLoaded(CServerMgr *pServerMgr, Model *pModel, UsedFile *pFile)
{
	HHashElement *hElement;
	DLink *pCur, *pListHead;
	LTObject *pObj;

	if (g_DebugLevel >= 2)
	{
		dsi_PrintToConsole("(Server) loaded model: %s", pModel->m_pFilename);
	}

	hElement = hs_AddElement(pServerMgr->m_hUnknownTable, pModel->m_pFilename, strlen(pModel->m_pFilename));
	hs_SetElementUserData(hElement, pModel);

#ifdef LT_CLIENT_BUILD
	// The client uses the models of the local server.
	clienthack_InheritModel(pModel);
#endif

	if (pFile->m_Flags & UFF_WAITINGOBJECTS)
	{
		pListHead = &pServerMgr->m_ObjectMgr.m_ObjectLists[OT_MODEL].m_Head;
		for (pCur=pListHead->m_pNext; pCur != pListHead; pCur=pCur->m_pNext)
		{
			pObj = (LTObject*)pCur->m_pData;
			if (pObj->sd->m_pModelFile == pFile)
			{
				((ModelInstance*)pObj)->m_AnimTracker.m_wFlags &= ~AT_NOANIMCHECK;
				((ModelInstance*)pObj)->m_AnimTracker.m_pModel = pModel;
			}
		}
	}

	pFile->m_Flags &= ~UFF_WAITINGOBJECTS;

	return hElement == DNULL;
}


// The model from the model table. If it is not there and bThread is
// TRUE, the loader thread loads it: with bWait, waits for it; without,
// returns LT_INPROGRESS. KISS server 0x10022541.
DRESULT sm_GetModel(CServerMgr *pServerMgr, char *pFilename, Model **ppModel, UsedFile **ppFile, BOOL bThread, BOOL bWait)
{
	LThreadMessage msg;
	HHashElement *hElement;

	*ppModel = DNULL;
	*ppFile = DNULL;

	hElement = hs_FindElement(pServerMgr->m_hUnknownTable, pFilename, strlen(pFilename));
	if (hElement)
	{
		*ppModel = (Model*)hs_GetElementUserData(hElement);
		return DE_OK;
	}

	if (!sfm_AddUsedFile(&pServerMgr->m_FileMgr, pFilename, 0, ppFile))
	{
		RETURN_ERROR_PARAM(1, se_LoadModel, DE_MISSINGFILE, pFilename);
	}

	if (bThread)
	{
		if (!pServerMgr->m_LoaderThread.IsFileQueued(*ppFile))
		{
			msg.m_ID = 0;
			msg.m_FileType = 0;
			msg.m_pFile = *ppFile;
			pServerMgr->m_LoaderThread.m_InQueue.PostMessage(&msg);
		}

		if (bWait)
			return pServerMgr->m_LoaderThread.WaitForFile(*ppFile, ppModel);
	}

	return LT_INPROGRESS;
}


// Frees a model. Its objects get the empty model and wait. KISS server
// 0x10022629 (name ours).
DRESULT sm_FreeModel(CServerMgr *pServerMgr, char *pFilename, UsedFile *pFile)
{
	HHashElement *hElement;
	Model *pModel;
	DLink *pCur, *pListHead;
	ModelInstance *pInstance;
	int nObjects;

	hElement = hs_FindElement(pServerMgr->m_hUnknownTable, pFilename, strlen(pFilename));
	if (!hElement)
		return DE_NOTFOUND;

	pModel = (Model*)hs_GetElementUserData(hElement);
	model_Delete(pModel);
	hs_RemoveElement(pServerMgr->m_hUnknownTable, hElement);

	nObjects = 0;
	pListHead = &pServerMgr->m_ObjectMgr.m_ObjectLists[OT_MODEL].m_Head;
	for (pCur=pListHead->m_pNext; pCur != pListHead; pCur=pCur->m_pNext)
	{
		pInstance = (ModelInstance*)pCur->m_pData;
		if (pInstance->m_AnimTracker.m_pModel == pModel)
		{
			pInstance->m_AnimTracker.m_wFlags |= AT_NOANIMCHECK;
			nObjects++;
			pInstance->m_AnimTracker.m_pModel = pServerMgr->m_pDefaultModel;
		}
	}

	if (nObjects)
		pFile->m_Flags |= UFF_WAITINGOBJECTS;

	return DE_OK;
}


// OT_MODEL. KISS server 0x100226ca.
static DRESULT se_InitModel(CServerMgr *pServerMgr, LTObject *pObj, ObjectCreateStruct *pStruct)
{
	ModelInstance *pInstance = (ModelInstance*)pObj;
	char *pFilename;
	UsedFile *pFile;
	Model *pModel;
	DRESULT dResult;
	BOOL bThread;

	pFilename = pStruct->m_Filename;

	if (!sfm_AddUsedFile(&pServerMgr->m_FileMgr, pFilename, 0, (UsedFile**)&pObj->sd->m_pModelFile))
	{
		if (g_DebugLevel >= 1)
		{
			dsi_PrintToConsole("Couldn't find model file %s.  Trying models/default.abc", pFilename);
		}

		if (!sfm_AddUsedFile(&pServerMgr->m_FileMgr, "models\\default.abc", 0, (UsedFile**)&pObj->sd->m_pModelFile))
		{
			RETURN_ERROR_PARAM(1, se_InitModel, DE_MISSINGFILE, pFilename);
		}

		pFilename = "models\\default.abc";
	}

	if (pStruct->m_SkinName[0] != 0)
	{
		if (!sfm_AddUsedFile(&pServerMgr->m_FileMgr, pStruct->m_SkinName, 0, (UsedFile**)&pObj->sd->m_pSkinFile))
		{
			dsi_PrintToConsole("Couldn't find model skin %s.", pStruct->m_SkinName);
			sfm_AddUsedFile(&pServerMgr->m_FileMgr, "skins\\default.dtx", 0, (UsedFile**)&pObj->sd->m_pSkinFile);
		}
	}

	// KISS: the environment map.
	if (pStruct->m_EnvMapName[0] != 0)
	{
		if (!sfm_AddUsedFile(&pServerMgr->m_FileMgr, pStruct->m_EnvMapName, 0, (UsedFile**)&pObj->sd->m_pEnvMapFile))
		{
			dsi_PrintToConsole("Couldn't find model env map %s.", pStruct->m_EnvMapName);
			sfm_AddUsedFile(&pServerMgr->m_FileMgr, "skins\\default.dtx", 0, (UsedFile**)&pObj->sd->m_pEnvMapFile);
		}
	}

	bThread = pStruct->m_Unknown_0x04 & 1;
	VEC_INIT(pInstance->m_Unknown_0x1a0);

	dResult = sm_GetModel(pServerMgr, pFilename, &pModel, &pFile, bThread, bThread);
	if (dResult == DE_OK)
	{
		trk_Init(&pInstance->m_AnimTracker, pModel, 0);
	}
	else if (dResult == LT_INPROGRESS)
	{
		// An empty model until the model is loaded.
		trk_Init(&pInstance->m_AnimTracker, pServerMgr->m_pDefaultModel, 0);
		pInstance->m_AnimTracker.m_wFlags |= AT_NOANIMCHECK;
		((UsedFile*)pObj->sd->m_pModelFile)->m_Flags |= UFF_WAITINGOBJECTS;
	}
	else
	{
		return dResult;
	}

	pInstance->m_AnimTracker.m_wFlags |= AT_DOCALLBACKS;
	pInstance->m_AnimTracker.m_pUser1 = pInstance;
	return DE_OK;
}


// OT_SPRITE. Client 0x44ac10, server 0x1001ff03.
static DRESULT se_InitSprite(CServerMgr *pServerMgr, LTObject *pObj, ObjectCreateStruct *pStruct)
{
	ServerFileMgr *pFileMgr;
	char *pFilename;

	pFilename = pStruct->m_Filename;
	((SpriteInstance*)pObj)->m_ClipperPoly = INVALID_HPOLY;
	((SpriteInstance*)pObj)->m_Unknown_0x160 = 0.0f;
	pFileMgr = &pServerMgr->m_FileMgr;

	if (!sfm_AddUsedFile(pFileMgr, pFilename, 0, (UsedFile**)&pObj->sd->m_pModelFile))
	{
		if (g_DebugLevel >= 1)
		{
			dsi_PrintToConsole("Couldn't find sprite file %s, using sprites/default.spr.", pFilename);
		}

		if (!sfm_AddUsedFile(pFileMgr, "sprites\\default.spr", 0, (UsedFile**)&pObj->sd->m_pModelFile))
		{
			RETURN_ERROR_PARAM(1, se_InitSprite, DE_MISSINGFILE, "sprites\\default.spr");
		}
	}

	return DE_OK;
}


// OT_WORLDMODEL: the world model of the world with the name of the
// object. Client 0x44acd0, server 0x1001ffa6.
static DRESULT se_InitWorldModel(CServerMgr *pServerMgr, LTObject *pObj, ObjectCreateStruct *pStruct)
{
	WorldData *pData;
	WorldBsp *pBsp;
	DVector newDims, minDims;
	MoveState moveState;

	pData = w_FindWorldModel(&pServerMgr->m_pWorldData->m_WorldDataList.m_Head, pStruct->m_Filename);
	if (pData)
	{
		pBsp = pData->m_pOriginalBsp;
		((WorldModelInstance*)pObj)->m_pWorldData = pData;
		pData->m_pOriginalBsp->m_WorldModels[1] = pObj;

		VEC_COPY(pObj->m_Pos, pBsp->m_WorldTranslation);

		VEC_SUB(newDims, pBsp->m_MaxBox, pBsp->m_MinBox);
		VEC_MULSCALAR(newDims, newDims, 0.5f);
		VEC_MULSCALAR(minDims, newDims, -1.0f);

		moveState.Setup(pServerMgr->m_pWorldData->m_pWorldBsp, pServerMgr->m_MoveAbstract, pObj, pObj->m_BPriority);
		ChangeObjectDimensions(&moveState, &minDims, &newDims, FALSE, TRUE);
		return DE_OK;
	}

	RETURN_ERROR(1, se_InitWorldModel, DE_MISSINGWORLDMODEL);
}


// OT_CONTAINER. Client 0x44ae10, server 0x100200be.
static DRESULT se_InitContainer(CServerMgr *pServerMgr, LTObject *pObj, ObjectCreateStruct *pStruct)
{
	return se_InitWorldModel(pServerMgr, pObj, pStruct);
}
