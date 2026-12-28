// setupobject.cpp -- package P10 (src/engine/SPLIT.md).
// Client.exe 0x4554c0..0x455a6b (8 functions).
//------------------------------------------------------------------
//
//	FILE	  : setupobject.cpp
//
//	PURPOSE	  : The client loads the files of a new object (the
//              model, the sprite, the world model) and sets up the
//              parts of the object that are special to its type.
//
//	NOTE	  : The names are from the LithTech 3.x engine
//              (client/src/setupobject.cpp) where the code is the
//              same. The RETURN_ERROR strings give the Shogo names
//              ("LoadSprite", "LoadModel", "WorldModelExtraInit").
//              The file starts at Client 0x4554c0: Client 0x455460 and
//              0x4554b0 are servermgr.cpp code. Client 0x455a40
//              (so_ExtraInit) is the last function of this file: its
//              table (Client 0x485178) is the first data of this file.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "clientmgr.h"
#include "reflist.h"
#include "clientshell.h"
#include "de_objects.h"
#include "de_world.h"
#include "model.h"
#include "filemgr.h"
#include "sprite.h"
#include "spritecontrolimpl.h"
#include "objectmgr.h"


// ------------------------------------------------------------------ //
// Defined in other files (to headers at integration)
// ------------------------------------------------------------------ //

// The setup of a new client object (the 3.x InternalObjectSetup).
// 0x1c bytes (ClientDE::CreateObject, Client 0x409360). clientde_impl.cpp
// has the same definition.
struct InternalObjectSetup
{
	FileRef				m_Filename;			// +0x00
	FileRef				m_SkinName;			// +0x0c
	FileRef				m_EnvMapName;		// +0x18 KISS: new
	ObjectCreateStruct	*m_pSetup;			// +0x24
};

// The record that the client file manager keeps for each file
// (FileIdentifier::m_pData, a 0x20-byte record). Its first dword is the
// loaded model or sprite (Client 0x455505, 0x4556a1).
struct FileData
{
	void		*m_pData;				// +0x00
};


extern ObjRefType	g_ModelRefType;		// Client 0x1d402a0 (clientmgr.cpp)

// client_filemgr.cpp (names ours). Client 0x404430, 0x4044e0, 0x404700.
// cfm_GetFileIdentifier gives the FileData of the file, or NULL.
void*		cfm_GetFileIdentifier(ClientFileMgr *pMgr, FileRef *pRef, int typeCode);
DStream*	cfm_OpenFile(ClientFileMgr *pMgr, FileRef *pFileRef);

// c_util.cpp: cm_SetupError, cm_GetSharedTexture (clientmgr.h).
// cm_SetupError keeps the error code and its string in CClientMgr
// (+0x12c, +0x130).

// animtracker.cpp (the 3.x name). Client 0x401000.

// sprite.cpp: sprite.h.

// model.cpp (names ours). Client 0x434370: loads a model from the
// stream. Client 0x436890: adds a string to the string list of the
// model.
Model*		model_Load(DStream *pStream);
DStream*	cfm_OpenFileIdent(ClientFileMgr *pMgr, ClientFileIdent *pIdent);
void		model_Delete(Model *pModel);

DRESULT		cm_RemoveObject(CClientMgr *pClientMgr, LTObject *pObject);	// clientmgr.cpp
char*		model_AddString(Model *pModel, char *pString);

// de_mainworld.cpp: w_FindWorldModel (de_world.h).


// ------------------------------------------------------------------ //
// Typedefs.
// ------------------------------------------------------------------ //

typedef DRESULT (*ExtraInitFn)(CClientMgr *pClientMgr, LTObject *pObject,
	InternalObjectSetup *pSetup, BOOL bLocalFromServer);


// ------------------------------------------------------------------ //
// Interface functions.
// ------------------------------------------------------------------ //

// Client 0x4554c0 (LoadSprite).
DRESULT spr_Load(CClientMgr *pClientMgr, FileRef *pFilename, Sprite **ppSprite)
{
	Sprite *pSprite;
	DStream *pStream;
	FileData *pFileData;
	char *pFilenameString;

	*ppSprite = DNULL;

	pFilenameString = cfm_GetFilename(pClientMgr->m_hFileMgr, pFilename);

	// Get the sprite.
	pFileData = (FileData*)cfm_GetFileIdentifier(pClientMgr->m_hFileMgr, pFilename, 2);
	if (pFileData)
	{
		if (pFileData->m_pData)
		{
			pSprite = (Sprite*)pFileData->m_pData;
		}
		else
		{
			// KISS: "&" and the name of a texture makes a sprite of this
			// texture.
			if (pFilename->m_FileType != FILE_SERVERFILE && pFilename->m_pFilename &&
				pFilename->m_pFilename[0] == '&')
			{
				pSprite = spr_CreateFromTexture(pClientMgr, pFilename->m_pFilename+1);
			}
			else
			{
				// Create the sprite.
				pStream = cfm_OpenFile(pClientMgr->m_hFileMgr, pFilename);
				if (!pStream)
				{
					cm_SetupError(pClientMgr, DE_MISSINGSPRITEFILE, pFilenameString);
					RETURN_ERROR_PARAM(1, LoadSprite, DE_MISSINGSPRITEFILE, pFilenameString);
				}

				if (g_DebugLevel >= 2)
				{
					dsi_ConsolePrint("Loading sprite: %s\n", cfm_GetFilename(pClientMgr->m_hFileMgr, pFilename));
				}

				pSprite = spr_Create(pClientMgr, pStream);
				pStream->Release();
			}

			if (!pSprite)
			{
#ifdef KISSSRC_MODERN
				pStream->Release();	// M-B29 (docs/MODERN.md)
#endif
				cm_SetupError(pClientMgr, DE_INVALIDSPRITEFILE, pFilenameString);
				RETURN_ERROR_PARAM(1, LoadSprite, DE_INVALIDSPRITEFILE, pFilenameString);
			}

			// Successfully created...
			pFileData->m_pData = pSprite;
			dl_AddHead(&pClientMgr->m_Sprites, &pSprite->m_Link, pSprite);
		}
	}
	else
	{
		cm_SetupError(pClientMgr, DE_MISSINGSPRITEFILE, pFilenameString);
		RETURN_ERROR_PARAM(1, LoadSprite, DE_MISSINGSPRITEFILE, pFilenameString);
	}

	*ppSprite = pSprite;
	return DE_OK;
}


// KISS client 0x1d08d70 (name ours). Gives the file to the loader
// thread. If bWait is TRUE, waits for the model.
static DRESULT so_QueueModel(CClientMgr *pClientMgr, ClientFileIdent *pFile, Model **ppModel, BOOL bWait)
{
	LThreadMessage msg;

	if (!pClientMgr->m_LoaderThread.IsFileQueued(pFile))
	{
		if (g_DebugLevel >= 2)
		{
			dsi_ConsolePrint("(Client) loading model: %s", pFile->m_Filename);
		}

		msg.m_ID = 0;
		msg.m_FileType = 0;
		msg.m_pFile = (UsedFile*)pFile;
		pClientMgr->m_LoaderThread.m_InQueue.PostMessage(&msg);
	}

	if (bWait)
		return pClientMgr->m_LoaderThread.WaitForFile(pFile, ppModel);

	return LT_INPROGRESS;
}


// KISS client 0x1d08e00. Gets the model of a file. LT_INPROGRESS: the
// model is not in memory.
DRESULT LoadModel2(CClientMgr *pClientMgr, FileRef *pFilename, Model **ppModel, ClientFileIdent **ppFile, BOOL bLoad, BOOL bWait)
{
	ClientFileIdent *pFile;

	pFile = (ClientFileIdent*)cfm_GetFileIdentifier(pClientMgr->m_hFileMgr, pFilename, 1);
	*ppFile = pFile;
	if (pFile)
	{
		if (pFile->m_pData)
		{
			*ppModel = (Model*)pFile->m_pData;
			return DE_OK;
		}

		if (bLoad)
			return so_QueueModel(pClientMgr, pFile, ppModel, bWait);

		return LT_INPROGRESS;
	}

	RETURN_ERROR(1, LoadModel2, DE_MISSINGFILE);
}


// KISS client 0x1d08ea0. Loads a model file. The loader thread calls it.
DRESULT cm_LoadModelData(CClientMgr *pClientMgr, char *pFilename, ClientFileIdent *pFile, Model **ppModel)
{
	DStream *pStream;

	pStream = cfm_OpenFileIdent(pClientMgr->m_hFileMgr, pFile);
	if (!pStream)
	{
		cm_SetupError(pClientMgr, DE_MISSINGMODELFILE, pFilename);
		RETURN_ERROR_PARAM(1, cm_LoadModelData, DE_MISSINGMODELFILE, pFilename);
	}

	*ppModel = model_Load(pStream);
	if (!*ppModel)
	{
		cm_SetupError(pClientMgr, DE_INVALIDMODELFILE, pFilename);
		RETURN_ERROR_PARAM(1, cm_LoadModelData, DE_INVALIDMODELFILE, pFilename);
	}

	pStream->Release();
	(*ppModel)->m_pFilename = model_AddString(*ppModel, pFilename);

	// The file data forgets the model when the model goes away.
	AddObjRef(&(*ppModel)->m_ObjectRefs, CreateObjRef(&g_ModelRefType, pFile));
	return DE_OK;
}


// KISS client 0x1d08fa0 (name ours). The loader thread loaded a model.
// The objects that wait for it get it.
DRESULT so_OnModelLoaded(CClientMgr *pClientMgr, Model *pModel, ClientFileIdent *pFile)
{
	DLink *pCur, *pListHead;
	ModelInstance *pInstance;

	dl_Insert(&pClientMgr->m_Models, &pModel->m_Link);
	pFile->m_pData = pModel;

	if (pFile->m_Flags & CFI_OBJECTSWAIT)
	{
		pListHead = &pClientMgr->m_ObjectMgr.m_ObjectLists[OT_MODEL].m_Head;
		for (pCur=pListHead->m_pNext; pCur != pListHead; pCur=pCur->m_pNext)
		{
			pInstance = (ModelInstance*)pCur->m_pData;
			if (pInstance->m_Unknown_0x140 == (DDWORD)pFile)
				pInstance->m_AnimTracker.m_pModel = pModel;
		}

		pFile->m_Flags &= ~CFI_OBJECTSWAIT;
	}

	return DE_OK;
}


// Client 0x1d09010. A client file still has a reference to the model.
static BOOL so_IsModelReferenced(CClientMgr *pClientMgr, Model *pModel)
{
	return pModel->m_ObjectRefs.Find(&g_ModelRefType) != DNULL;
}


// Client 0x1d09030. Removes the client objects that use the model of a
// file, then the model.
void so_RemoveModel(CClientMgr *pClientMgr, Model *pModel, void **ppFileModel)
{
	DLink *pCur, *pNext, *pListHead;
	ModelInstance *pInstance;

	pListHead = &(&pClientMgr->m_ObjectMgr)->m_ObjectLists[OT_MODEL].m_Head;
	for (pCur=pListHead->m_pNext; pCur != pListHead; pCur=pNext)
	{
		pNext = pCur->m_pNext;
		pInstance = (ModelInstance*)pCur->m_pData;
		if (pInstance->m_AnimTracker.m_pModel == pModel)
		{
			cm_RemoveObject(pClientMgr, pInstance);
		}
	}

	*ppFileModel = DNULL;

	if (!so_IsModelReferenced(pClientMgr, pModel))
	{
		dl_Remove(&pModel->m_Link);
		model_Delete(pModel);
	}
}


// ------------------------------------------------------------------ //
// Static functions to implement the table functions.
// ------------------------------------------------------------------ //

// Client 0x455860, KISS client 0x1d090a0.
static DRESULT ModelExtraInit(CClientMgr *pClientMgr, LTObject *pObject,
	InternalObjectSetup *pSetup, BOOL bLocalFromServer)
{
	ModelInstance *pInstance;
	Model *pModel;
	ClientFileIdent *pFile;
	DRESULT dResult;
	BOOL bWait;

	pInstance = (ModelInstance*)pObject;
	bWait = pSetup->m_pSetup->m_Unknown_0x04 & 1;
	pInstance->m_Unknown_0x1a0.z = pInstance->m_Unknown_0x1a0.y = pInstance->m_Unknown_0x1a0.x = 0.0f;

	if (!bLocalFromServer)
	{
		dResult = LoadModel2(pClientMgr, &pSetup->m_Filename, &pModel, &pFile, bWait, bWait);
		if (dResult == DE_OK)
		{
			trk_Init(&pInstance->m_AnimTracker, pModel, 0);
		}
		else if (dResult == LT_INPROGRESS)
		{
			// Use the default model until the thread has loaded it.
			pModel = pClientMgr->m_pDefaultModel;
			trk_Init(&pInstance->m_AnimTracker, pModel, 0);
			pInstance->m_AnimTracker.m_Flags |= 8;
			pInstance->m_Unknown_0x140 = (DDWORD)pFile;
			pFile->m_Flags |= CFI_OBJECTSWAIT;
		}
		else
		{
			return dResult;
		}
	}

	// The skin.
	dResult = cm_GetSharedTexture2(pClientMgr, &pSetup->m_SkinName, (SharedTexture**)&pInstance->m_Unknown_0x128, bWait);
	if (dResult != DE_OK && dResult == LT_INPROGRESS && pInstance->m_Unknown_0x128)
	{
		((SharedTexture*)pInstance->m_Unknown_0x128)->m_pFile->m_Flags |= CFI_OBJECTSWAIT;
		pInstance->m_Unknown_0x144 = (DDWORD)pInstance->m_Unknown_0x128;
		pInstance->m_Unknown_0x128 = DNULL;
	}

	// The environment map.
	dResult = cm_GetSharedTexture2(pClientMgr, &pSetup->m_EnvMapName, (SharedTexture**)&pInstance->m_Unknown_0x19c, bWait);
	if (dResult != DE_OK && dResult == LT_INPROGRESS && pInstance->m_Unknown_0x19c)
	{
		((SharedTexture*)pInstance->m_Unknown_0x19c)->m_pFile->m_Flags |= CFI_OBJECTSWAIT;
		pInstance->m_Unknown_0x198 = pInstance->m_Unknown_0x19c;
		pInstance->m_Unknown_0x19c = 0;
	}

	return DE_OK;
}


// Client 0x4558c0.
static DRESULT WorldModelExtraInit(CClientMgr *pClientMgr, LTObject *pObject,
	InternalObjectSetup *pSetup, BOOL bLocalFromServer)
{
	WorldModelInstance *pInstance;
	MainWorld *pWorld;
	WorldData *pData;

	if (!bLocalFromServer)
	{
		pInstance = (WorldModelInstance*)pObject;

		pWorld = pClientMgr->m_pCurShell->m_pWorld;
		if (!pWorld)
		{
			cm_SetupError(pClientMgr, DE_MISSINGWORLDMODEL, pSetup->m_pSetup->m_Filename);
			RETURN_ERROR_PARAM(1, WorldModelExtraInit, DE_MISSINGWORLDMODEL, pSetup->m_pSetup->m_Filename);
		}

		pData = w_FindWorldModel(&pWorld->m_WorldDataList.m_Head, pSetup->m_pSetup->m_Filename);
		if (!pData)
		{
			cm_SetupError(pClientMgr, DE_MISSINGWORLDMODEL, pSetup->m_pSetup->m_Filename);
			RETURN_ERROR_PARAM(1, WorldModelExtraInit, DE_MISSINGWORLDMODEL, pSetup->m_pSetup->m_Filename);
		}

		pInstance->m_pWorldData = pData;
	}

	return DE_OK;
}


// Client 0x4559b0.
static DRESULT SpriteExtraInit(CClientMgr *pClientMgr, LTObject *pObject,
	InternalObjectSetup *pSetup, BOOL bLocalFromServer)
{
	Sprite *pSprite;
	DRESULT dResult;

	pObject->m_ColorR = pObject->m_ColorG = pObject->m_ColorB = 255;

	dResult = spr_Load(pClientMgr, &pSetup->m_Filename, &pSprite);
	if (dResult != DE_OK)
		return dResult;

	spr_InitTracker(&((SpriteInstance*)pObject)->m_SpriteTracker, pSprite);

	// The object has no constructor: copy the vtable pointer of the
	// SpriteControl of the object.
	static SpriteControlImpl s_Control;
	((SpriteInstance*)pObject)->m_SpriteControl_vfptr = *(void**)&s_Control;
	return DE_OK;
}


// Client 0x455a00.
static DRESULT ContainerExtraInit(CClientMgr *pClientMgr, LTObject *pObject,
	InternalObjectSetup *pSetup, BOOL bLocalFromServer)
{
	DRESULT dResult;

	if (!bLocalFromServer)
	{
		dResult = WorldModelExtraInit(pClientMgr, pObject, pSetup, FALSE);
		if (dResult != DE_OK)
			return dResult;

		((ContainerInstance*)pObject)->m_ContainerCode = pSetup->m_pSetup->m_ContainerCode;
	}

	return DE_OK;
}


// ------------------------------------------------------------------ //
// Interface functions.
// ------------------------------------------------------------------ //

// KISS client 0x1d09390: new. The lines of a line system can have a sprite
// as their texture. A sprite that does not load is not an error.
static DRESULT LineSystemExtraInit(CClientMgr *pClientMgr, LTObject *pObject,
	InternalObjectSetup *pSetup, BOOL bLocalFromServer)
{
	#define LS_TRACKER	((SpriteTrackerFields*)&((LineSystem*)pObject)->m_SpriteTracker)
	Sprite *pSprite;

	((LineSystem*)pObject)->m_MinPos = ((LineSystem*)pObject)->m_MaxPos = pObject->m_Pos;
	((LineSystem*)pObject)->m_SystemCenter = pObject->m_Pos;
	LS_TRACKER->m_pCurFrame = DNULL;
	LS_TRACKER->m_pCurAnim = DNULL;

	if (pObject->m_Flags & FLAG_LINESYSTEMSPRITE)
	{
		pObject->m_ColorR = pObject->m_ColorG = pObject->m_ColorB = 255;

		// The sprite is the skin of the object.
		if (spr_Load(pClientMgr, &pSetup->m_SkinName, &pSprite) != DE_OK)
		{
			LS_TRACKER->m_pCurFrame = DNULL;
			LS_TRACKER->m_pCurAnim = DNULL;
			return DE_OK;
		}

		spr_InitTracker(&((LineSystem*)pObject)->m_SpriteTracker, pSprite);
	}

	return DE_OK;
}


// The extra init function of each object type. Client 0x485178.
ExtraInitFn g_ExtraInitFns[NUM_OBJECTTYPES] =
{
	DNULL,					// OT_NORMAL
	ModelExtraInit,			// OT_MODEL
	WorldModelExtraInit,	// OT_WORLDMODEL
	SpriteExtraInit,		// OT_SPRITE
	DNULL,					// OT_LIGHT
	DNULL,					// OT_CAMERA
	DNULL,					// OT_PARTICLESYSTEM
	DNULL,					// OT_POLYGRID
	LineSystemExtraInit,	// OT_LINESYSTEM (KISS: new)
	ContainerExtraInit,		// OT_CONTAINER
	SpriteExtraInit			// OT_CANVAS (KISS: new)
};


// Client 0x455a40.
DRESULT so_ExtraInit(CClientMgr *pClientMgr, LTObject *pObject,
	InternalObjectSetup *pSetup, BOOL bLocalFromServer)
{
	ExtraInitFn fn;

	fn = g_ExtraInitFns[pObject->m_ObjectType];
	if (fn)
		return fn(pClientMgr, pObject, pSetup, bLocalFromServer);

	return DE_OK;
}
