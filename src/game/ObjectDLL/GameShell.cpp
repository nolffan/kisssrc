// GameShell.cpp -- the server shell: the players, the levels and the messages.
//
// object.lto 0x100fdb30 to 0x10100dd0. ServerShell.cpp has the start and the end.
// The names are ours, but for the virtual functions.

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../Shared/MsgIds.h"
#include "CacheList.h"
#include "CharMgr.h"
#include "ExternalData.h"
#include "IndexFile.h"
#include "MarkerList.h"
#include "MultiMgr.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "Print.h"
#include "Rotation.h"
#include "ServerShell.h"
#include "SessionName.h"
#include "StringTable.h"
#include "TickCounter.h"

DVector	g_vUp(0.0f, 1.0f, 0.0f);			// 0x1016de48
DVector	g_vAxisX(1.0f, 0.0f, 0.0f);			// 0x1016de38
DVector	g_vAxisY(0.0f, 1.0f, 0.0f);			// 0x1016de28
DVector	g_vAxisZ(0.0f, 0.0f, 1.0f);			// 0x1016de18
DVector	g_vDown(0.0f, -1.0f, 0.0f);			// 0x1016de08
DVector	g_vZero(0.0f, 0.0f, 0.0f);			// 0x1016ddf8
DVector	g_vHalf(0.5f, 0.5f, 0.5f);			// 0x1016dde8
DVector	g_vQuarter(0.25f, 0.25f, 0.25f);	// 0x1016ddd8
DVector	g_vEighth(0.125f, 0.125f, 0.125f);	// 0x1016ddc8
DVector	g_vSixteenth(0.0625f, 0.0625f, 0.0625f);	// 0x1016ddb8

#define MAX_PRESTART	200

typedef void (*PreStartFn)();

static PreStartFn	s_PreStart[MAX_PRESTART];	// 0x1016da98
static int			s_nPreStart;				// 0x1016de88
static bool			s_Unknown;					// 0x1016de74

extern bool			g_Unknown101587e4;
extern int			g_nPlayerUpdateTicks;
extern int			g_nObjectVisibleTicks;
extern char			*g_GameTypeNames[];			// 0x1013fed4
extern char			*g_MessageNames[];			// 0x10142c24
extern char			*g_GibModels[4];			// 0x10141924
extern char			*g_GibSkins[4];				// 0x10141934

// What cshell.dll gives when the player comes into the level.
struct ClientData {DDWORD m_Data[68];};
extern ClientData	g_ClientData;				// 0x1015ba58

// 0x1015a5b8: the items that come back.
class RespawnList
{
	public:
		void	Clear();						// 0x100ca6a0
		void	Remove(ObjectRef hObject);		// 0x100ca6c0
};
extern RespawnList	g_RespawnList;

// 0x1015b4e8: the items that the player takes to the next level.
class CarryOver
{
	public:
		void	Load(HMESSAGEREAD hMessage, bool bUnknown);	// 0x100d1a30
		void	Unknown_100d1810();

		DDWORD	m_Unknown00;
		int		m_nCharacter;					// +0x04
};
extern CarryOver	g_CarryOver;

// The folder of the saved games of one player.
class SaveFolder
{
	public:
				SaveFolder(char *pPlayerName);	// 0x100cfb60
				~SaveFolder();					// 0x100cfbf0
		void	Prepare(char *pSaveName);		// 0x100cffa0
		void	GetFolder(char *pSaveName, char *pBuf, int nLen);	// 0x100d0040

		DDWORD	m_Unknown00[68];
};

// 0x10156ed8: a list with a fixed number of items.
class PoolItem
{
	public:
		virtual void	Destroy()=0;
		virtual void	Free()=0;

		bool		m_bUsed;					// +0x04
		PoolItem	*m_pNextFree;				// +0x08
		DDWORD		m_Unknown0c[3];
		PoolItem	*m_pNext;					// +0x18
};

class Pool
{
	public:

		void Release(PoolItem *pItem)
		{
			if(pItem - m_pItems < m_nMax)
			{
				pItem->Free();
				if(pItem)
				{
					pItem->m_pNextFree = m_pFree;
					pItem->m_bUsed = false;
					m_pFree = pItem;
				}
			}
		}

		void Clear()
		{
			PoolItem *pItem = m_pHead;
			while(pItem)
			{
				PoolItem *pNext = pItem->m_pNext;
				Release(pItem);
				pItem = pNext;
			}
			m_pHead = 0;
			m_pTail = 0;
			m_nUsed = 0;
		}

		void	RemoveObjects(ObjectList *pList);	// 0x1007d7a0

		int			m_nMax;						// +0x00
		PoolItem	*m_pItems;					// +0x04
		PoolItem	*m_pFree;					// +0x08
		PoolItem	*m_pHead;					// +0x0c
		PoolItem	*m_pTail;					// +0x10
		int			m_nUsed;					// +0x14
};
extern Pool	g_Pool;

// 0x10152868
class Unknown10152868
{
	public:
		void	Clear();						// 0x100399e0
		void	RemoveObjects(ObjectList *pList);	// 0x10039cc0
};
extern Unknown10152868	g_Unknown10152868;

// 0x10164298: the models and their gibs.
class ModelMgr
{
	public:
		void	AddKnown(int nModel);			// 0x100ddf30
		void	Clear();						// 0x10100d10

		int		m_nMax;							// +0x00
		int		m_nModels;						// +0x04
		void	**m_pModels;					// +0x08
};
extern ModelMgr	g_ModelMgr;

// 0x1015bb94
class Unknown1015bb94
{
	public:
		void	Update();						// 0x100d6c60
};
extern Unknown1015bb94	g_Unknown1015bb94;

// 0x1015bcc8
struct Unknown1015bcc8
{
	void	Clear()
	{
		m_Unknown10 = 0;
		m_Unknown[0] = m_Unknown[1] = m_Unknown[2] = m_Unknown[3] = 0;
	}

	DDWORD	m_Unknown[4];
	DDWORD	m_Unknown10;
};
extern Unknown1015bcc8	g_Unknown1015bcc8;

// The data of a weapon type: 0x10053eb0 adds its files to the cache list.
class WeaponType
{
	public:
		void	Cache();						// 0x10053eb0
		DBYTE	m_Unknown00[0x108];
};
extern WeaponType	g_StarbearerWeapon1;		// 0x10156578
extern WeaponType	g_StarbearerWeapon2;		// 0x10156470
extern WeaponType	g_BeastKingWeapon1;			// 0x10155ba0
extern WeaponType	g_BeastKingWeapon2;			// 0x10156338
extern WeaponType	g_CelestialWeapon1;			// 0x10156680
extern WeaponType	g_CelestialWeapon2;			// 0x10155f18
extern WeaponType	g_DemonWeapon1;				// 0x10156128
extern WeaponType	g_DemonWeapon2;				// 0x10155cd8
extern WeaponType	g_BeastClaws;				// 0x10155de0
extern WeaponType	g_WeaponType10156230;
extern WeaponType	g_WeaponType10156020;
extern WeaponType	g_WeaponType101568c0;
extern WeaponType	g_WeaponType101567b8;

// The table of the item types at 0x10141e40. The size is 0x20.
struct ItemType
{
	char	*m_pName;							// +0x00
	char	*m_pModel;							// +0x04
	char	*m_pSkin;							// +0x08
	char	*m_pSound;							// +0x0c
	DDWORD	m_Unknown10[4];
};
#define NUM_ITEM_TYPES	47
extern ItemType	g_ItemTypes[NUM_ITEM_TYPES];

// The models and sounds at 0x10143718.
struct ItemEffect
{
	char	*m_pModel;
	char	*m_pSound;
};
extern ItemEffect	g_ItemEffects[4][6];

extern int		g_nAmmoPerShot;					// 0x10156400: SpiritLance
extern float	g_fWeaponRespawn;				// 0x1013e5c0
extern float	g_fAmmoRespawn;
extern float	g_fArmorRespawn;
extern float	g_fItemsRespawn;
extern float	g_fArtifactsRespawn;

void	CacheCharacterSounds(int nCharacter);	// 0x100f7070
void	WriteGameInfo(HMESSAGEWRITE hWrite);	// 0x100eac20
void	HandleConsoleCommand(HCLIENT hClient, HMESSAGEREAD hMessage);	// 0x100fb910

void	Unknown_1009c0e0();
void	Unknown_100c5830(HMESSAGEREAD hMessage);
void	Unknown_100c5d40(ObjectList *pList);
void	Unknown_1003eb70(ObjectList *pList);
void	Unknown_100c4fc0();
void	Unknown_1003e270();
void	Unknown_100bccf0();
void	Unknown_100bcd20();
void	Unknown_10007d40();
void	Unknown_100d9810();
void	Unknown_1006bd20(int nUnknown);
void	Unknown_1006bd40(int nUnknown);
void	Unknown_100c5630(float fTime);
void	Unknown_100ea6d0(float fTime);


// Copies a path. Each '\\' becomes one '/'.
inline void CopyPath(char *pDst, char *pSrc, DDWORD nMax)
{
	DDWORD i = 0, j = 0;

	for(; i < nMax; i++, j++)
	{
		if(!pSrc[i])
			break;

		if(pSrc[i] == '\\')
		{
			pDst[j] = '/';
			if(pSrc[i+1] == '\\')
				i++;
		}
		else
			pDst[j] = pSrc[i];
	}

	if(i < nMax)
		pDst[j] = 0;
	else
		pDst[nMax] = 0;
}


inline float ServerTime()
{
	return g_pServerDE->GetTime();
}


void ServerShell::InitGame()
{
	void *pData;
	DDWORD nLen;

	InitGameInfo(&m_GameInfo);

	nLen = sizeof(GameInfo);
	g_pServerDE->GetGameInfo(&pData, &nLen);
	if(pData)
		m_GameInfo = *(GameInfo*)pData;

	g_MultiMgr.SetLevel(0);

	if(g_pCommonLT)
	{
		char szCommand[256];
		_snprintf(szCommand, 255, "gametype_name %s", g_GameTypeNames[m_GameInfo.m_nType]);
		g_pCommonLT->RunConsoleString(szCommand);
	}
}


DRESULT ServerShell::ServerAppMessageFn(char *pMsg)
{
	if(!pMsg)
		return LT_OK;

	if(strcmp(pMsg, "GAMEINIT") == 0)
	{
		InitGame();
		return LT_OK;
	}

	if(strcmp(pMsg, "NEXTLEVEL") == 0)
	{
		NextLevel();
		return LT_OK;
	}

	if(strcmp(pMsg, "SERVHOST") == 0)
	{
		m_bServerApp = true;
		return LT_OK;
	}

	if(strstr(pMsg, "SAY:") == pMsg)
	{
		PrintText(0, 0, 5, 5.0f, pMsg + 4);
		return LT_OK;
	}

	if(strstr(pMsg, "MSG:") == pMsg)
		PrintColor2(0, 1, 5.0f, pMsg + 4);

	return LT_OK;
}


void ServerShell::OnAddClient(HCLIENT hClient)
{
	ServerAppPrintf(1, "OnAddClient: id #%d", g_pServerDE->GetClientID(hClient));
}


void ServerShell::OnRemoveClient(HCLIENT hClient)
{
	ServerAppPrintf(1, "OnRemoveClient: id #%d", g_pServerDE->GetClientID(hClient));
}


void ServerShell::InitClient(CPlayerObj *pPlayer, HCLIENT hClient)
{
	if(!pPlayer || !hClient)
		return;

	pPlayer->m_hClient = hClient;
	g_pServerDE->SetClientUserData(hClient, pPlayer);

	GameInfo *pInfo = &m_GameInfo;
	DBYTE nMsg = MID_PLAYER_MULTIPLAYER_INIT;
	if(pInfo->m_nType == GAMETYPE_SINGLEPLAYER)
	{
		if(m_nLoadType != LOADTYPE_RESTORE)
			pPlayer->LoadDefaults(m_PlayerModel, m_nLoadType);
		nMsg = MID_PLAYER_SINGLEPLAYER_INIT;
	}

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, nMsg);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)pPlayer->m_nCharacter);
	DBYTE nId = (DBYTE)g_pServerDE->GetClientID(pPlayer->m_hClient);
	g_pServerDE->WriteToMessageByte(hWrite, nId);
	if(nMsg == MID_PLAYER_MULTIPLAYER_INIT)
		pInfo->Write(hWrite);
	g_pServerDE->EndMessage(hWrite);
}


CPlayerObj* ServerShell::CreatePlayer(HCLIENT hClient)
{
	char szName[100] = "";
	char szRefName[100];
	CPlayerObj *pPlayer;

	szName[0] = 0;
	g_pServerDE->GetClientName(hClient, szName, 99);

	// The player can be in the level from a saved game.
	HCLIENTREF hRef = g_pServerDE->GetNextClientRef(0);
	while(hRef)
	{
		if((g_pServerDE->GetClientRefInfoFlags(hRef) & CIF_LOCAL) ||
			(g_pServerDE->GetClientRefName(hRef, szRefName, 99) && szName[0] && szRefName[0] &&
			stricmp(szName, szRefName) == 0))
		{
			HOBJECT hObject = g_pServerDE->GetClientRefObject(hRef);
			pPlayer = CPlayerObj::FromHandle(hObject);
			if(pPlayer)
			{
				InitClient(pPlayer, hClient);
				pPlayer->LoadSaved(m_SaveName, m_nLoadType);
				return pPlayer;
			}
		}

		hRef = g_pServerDE->GetNextClientRef(hRef);
	}

	ObjectCreateStruct create;
	pPlayer = CPlayerObj::Create(&create);
	if(pPlayer)
	{
		ObjectMessage msg(pPlayer);
		msg.WriteByte(12);
		DBYTE nId = (DBYTE)g_pServerDE->GetClientID(hClient);
		msg.WriteByte(nId);
		msg.WriteByte((DBYTE)pPlayer->m_nCharacter);
		msg.SetSFXMessage();

		ServerAppPrintf(1, "Created Player with id #%d\n", nId);
		InitClient(pPlayer, hClient);
	}

	pPlayer->LoadSaved(m_SaveName, m_nLoadType);
	return pPlayer;
}


LPBASECLASS ServerShell::OnClientEnterWorld(HCLIENT hClient, void *pClientData, DDWORD clientDataLen)
{
	ServerAppPrintf(1, "OnClientEnterWorld: client id #%d\n", g_pServerDE->GetClientID(hClient));

	if(pClientData)
		g_ClientData = *(ClientData*)pClientData;

	CPlayerObj *pPlayer = CreatePlayer(hClient);

	DDWORD dwFlags = g_pServerDE->GetClientInfoFlags(hClient);
	if(m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
		dwFlags |= 0x20;
	g_pServerDE->SetClientInfoFlags(hClient, dwFlags);

	return (LPBASECLASS)pPlayer;
}


void ServerShell::OnClientExitWorld(HCLIENT hClient)
{
	g_MultiMgr.SendRemoved(hClient);

	if(m_GameInfo.m_nType)
		UpdateSessionName();

	CPlayerObj *pPlayer = (CPlayerObj*)g_pServerDE->GetClientUserData(hClient);
	if(pPlayer)
	{
		g_RespawnList.Remove(pPlayer->m_hObject);
		g_pCharMgr->Remove(pPlayer->m_hObject, CHAR_PLAYER);
		g_pServerDE->RemoveObject(pPlayer->m_hObject);
		g_pServerDE->SetClientUserData(hClient, 0);
	}
}


void ServerShell::OnMessage(HCLIENT hSender, DBYTE messageID, HMESSAGEREAD hMessage)
{
	ServerDE *pServerDE = g_pServerDE;
	CPlayerObj *pPlayer;

	if(!pServerDE)
		return;

	HCONSOLEVAR hVar = g_pCommonLT->GetConVar("s_DebugMessages");
	if(hVar && g_pCommonLT->GetVarValueFloat(hVar) != 0.0f)
		ConsolePrintf("Server OnMessage: %i %s", messageID, g_MessageNames[messageID]);

	switch(messageID)
	{
		case MID_PLAYER_UPDATE:
			HandleUpdate(hSender, hMessage);
			break;

		case MID_PLAYER_POSITION:
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			if(pPlayer)
				pPlayer->HandlePosition(hMessage);
			break;

		case MID_PLAYER_USE_ACTION:
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			if(pPlayer)
				pPlayer->HandleUseAction(hMessage);
			break;

		case MID_PLAYER_FLAGS:
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			if(pPlayer)
				pPlayer->HandleFlags(hMessage);
			break;

		case MID_PLAYER_INITVARS:
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			if(pPlayer)
				pPlayer->HandleInitVars(hSender, hMessage);
			break;

		case MID_WEAPON_SELECT:
		{
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			int nWeapon = pServerDE->ReadFromMessageByte(hMessage);
			if(pPlayer && pPlayer->m_nState == 1 && pPlayer->m_pWeapon)
				pPlayer->m_pWeapon->Select(nWeapon, 0);
			break;
		}

		case MID_WEAPON_SELECTREADY:
		{
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			int nWeapon = pServerDE->ReadFromMessageByte(hMessage);
			if(pPlayer && pPlayer->m_nState == 1)
				((PlayerWeapon**)&pPlayer->m_pInventory)[nWeapon]->SelectReady(0);
			break;
		}

		case MID_WEAPON_STOP_ATTACK:
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			if(pPlayer && pPlayer->m_pWeapon)
				pPlayer->m_pWeapon->StopAttack();
			break;

		case MID_WEAPON_ATTACK:
		{
			DVector vPos, vForward;
			Rotation rRot;
			HOBJECT hTarget;
			int nCharge;

			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);

			DBYTE nWeapon = g_pServerDE->ReadFromMessageByte(hMessage);
			g_pServerDE->ReadFromMessageVector(hMessage, &vPos);
			g_pServerDE->ReadFromMessageVector(hMessage, &vForward);
			rRot.Align(&vForward, &g_vUp);

			DBYTE nFlags = g_pServerDE->ReadFromMessageByte(hMessage);

			hTarget = 0;
			if(nFlags & ATTACK_OBJECT)
			{
				hTarget = g_pServerDE->ReadFromMessageObject(hMessage);
				if(g_pServerDE->GetObjectUserFlags2(hTarget) & 0x20000000)
				{
					hTarget = 0;
					nFlags &= ~ATTACK_OBJECT;
				}
			}

			nCharge = 0;
			if(nFlags & ATTACK_CHARGE)
				nCharge = g_pServerDE->ReadFromMessageWord(hMessage);

			if(nFlags & ATTACK_VECTORS)
			{
				g_pServerDE->ReadFromMessageVector(hMessage, &pPlayer->m_pWeapon->m_Unknown58);
				g_pServerDE->ReadFromMessageVector(hMessage, &pPlayer->m_pWeapon->m_Unknown64);
			}

			if(nFlags & ATTACK_ALTERNATE)
			{
				int nValue = g_pServerDE->ReadFromMessageWord(hMessage);
				if(pPlayer && pPlayer->m_pWeapon)
					pPlayer->m_pWeapon->m_Unknown74 = nValue;
			}

			AimFrame aim;
			g_pServerDE->GetRotationVectors(&rRot, &aim.m_vUp, &aim.m_vRight, &aim.m_vForward);
			aim.m_vPos = vPos;
			aim.m_rRot = rRot;

			if(pPlayer && pPlayer->m_pWeapon && pPlayer->m_nState == 1)
			{
				double fWhole;
				pPlayer->m_fCharge = (float)(1.0 - modf(nCharge * (1.0f/65535.0f) * 30.0f, &fWhole));
				pPlayer->m_fAttackTime = g_pServerDE->GetTime();

				WeaponAttack attack;
				attack.m_Aim = aim;
				attack.m_nWeapon = nWeapon;
				attack.m_nFlags = nFlags;
				attack.m_hTarget = hTarget;
				pPlayer->m_pWeapon->Attack(&attack);
			}
			break;
		}

		case MID_START_GRAPPLE_SOUNDS:
		{
			DVector vPos;
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			DBYTE nId = (DBYTE)g_pServerDE->GetClientID(pPlayer->m_hClient);
			HMESSAGEWRITE hWrite = g_pServerDE->StartInstantSpecialEffectMessage(&vPos);
			g_pServerDE->WriteToMessageByte(hWrite, 0x40);
			g_pServerDE->WriteToMessageByte(hWrite, 13);
			g_pServerDE->WriteToMessageByte(hWrite, nId);
			g_pServerDE->EndMessage(hWrite);
			break;
		}

		case MID_STOP_GRAPPLE_SOUNDS:
		{
			DVector vPos;
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			DBYTE nId = (DBYTE)g_pServerDE->GetClientID(pPlayer->m_hClient);
			HMESSAGEWRITE hWrite = g_pServerDE->StartInstantSpecialEffectMessage(&vPos);
			g_pServerDE->WriteToMessageByte(hWrite, 0x40);
			g_pServerDE->WriteToMessageByte(hWrite, 14);
			g_pServerDE->WriteToMessageByte(hWrite, nId);
			g_pServerDE->EndMessage(hWrite);
			break;
		}

		case MID_INVENTORY_REMOVE_MULTI:
		{
			int nItem = g_pServerDE->ReadFromMessageByte(hMessage);
			char nCount = (char)g_pServerDE->ReadFromMessageByte(hMessage);
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			if(pPlayer && pPlayer->m_pInventory)
				pPlayer->m_pInventory->Add(nItem, nCount, 0);
			break;
		}

		case MID_UFLAG2_WP_TRIGGER:
		{
			HOBJECT hObject = pServerDE->ReadFromMessageObject(hMessage);
			g_pServerDE->SetObjectUserFlags2(hObject, g_pServerDE->GetObjectUserFlags2(hObject) & ~0x4000000);
			break;
		}

		case MID_CON_COMMAND:
			HandleConsoleCommand(hSender, hMessage);
			break;

		case MID_GAME_PAUSE:
			SetPause(true);
			ServerAppPrintf(0, "Server Paused...\n");
			break;

		case MID_GAME_UNPAUSE:
			SetPause(false);
			ServerAppPrintf(0, "Server Unpaused...\n");
			break;

		case MID_CINEMATIC:
			Unknown_100c5830(hMessage);
			break;

		case MID_PLAYER_SINGLEPLAYER_INIT:
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			if(pPlayer)
			{
				pPlayer->HandleSinglePlayerInit(hSender, hMessage);
				g_MultiMgr.SendPlayer(0, pPlayer);
				if(!s_Unknown)
					SendCanRender(hSender);
			}
			break;

		case MID_PLAYER_MULTIPLAYER_INIT:
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			if(pPlayer)
			{
				ServerAppPrintf(1, "Got MID_PLAYER_MULTIPLAYER_INIT from client.\n");
				pPlayer->HandleMultiplayerInit(hSender, hMessage);
				g_MultiMgr.SendPlayer(0, pPlayer);
				UpdateSessionName();

				HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
				while(hObject)
				{
					HOBJECT hOther = hObject;
					CPlayerObj *pOther = CPlayerObj::FromHandle(hOther);
					if(pOther && pOther != pPlayer)
						g_MultiMgr.SendPlayer(pPlayer->m_hClient, pOther);
					hObject = g_pCharMgr->GetNext(hObject, CHAR_PLAYER);
				}

				pPlayer->Unknown_100f12a0(m_PlayerModel, 0);

				if(m_bServerApp == true)
				{
					char szText[256];
					memset(szText, 0, sizeof(szText));
					HCONSOLEVAR hMotd = g_pCommonLT->GetConVar("motd");
					if(hMotd)
						_snprintf(szText, 254, "%s", g_pCommonLT->GetVarValueString(hMotd));
					PrintColor2(pPlayer->m_hClient, 1, 5.0f, szText);
				}

				SendCanRender(hSender);
			}
			break;

		case MID_LOAD_GAME:
			HandleLoadGame(hSender, hMessage);
			break;

		case MID_SAVE_GAME:
			HandleSaveGame(hSender, hMessage);
			break;

		case MID_ENDWORLD:
			HandleEndWorld(hSender, hMessage);
			break;

		case MID_HUD_INV_USE:
		{
			pPlayer = (CPlayerObj*)g_pServerDE->GetClientUserData(hSender);
			if(pPlayer)
			{
				DVector vPos;
				Rotation rRot;
				int nItem = g_pServerDE->ReadFromMessageByte(hMessage);
				g_pServerDE->ReadFromMessageVector(hMessage, &vPos);
				g_pServerDE->ReadFromMessageRotation(hMessage, &rRot);
				pPlayer->HandleInvUse(nItem, vPos, rRot);
			}
			break;
		}

		case MID_DEBUG1:
			pPlayer = (CPlayerObj*)g_pServerDE->GetClientUserData(hSender);
			if(pPlayer)
				pPlayer->m_pCamera->Toggle(hSender);
			break;

		case MID_DEBUG2:
			g_pCharMgr->GetFirst(CHAR_PLAYER);
			break;

		case MID_PLAYERCAM_TARGET:
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			if(pPlayer)
				pPlayer->m_pCamera->FindTarget(hSender);
			break;

		case MID_MULTIMSG:
			pPlayer = (CPlayerObj*)pServerDE->GetClientUserData(hSender);
			if(pPlayer)
			{
				PrintCenter(0, 0.0f, "[%s]  %s", pPlayer->m_Name, g_pServerDE->ReadFromMessageString(hMessage));
			}
			break;

		case MID_SINGLEPLAYER_START:
			break;

		default:
			ConsolePrintf("ServerShell::OnMessage: received unhandled %s message.", g_MessageNames[messageID]);
			break;
	}
}


void ServerShell::HandleUpdate(HCLIENT hClient, HMESSAGEREAD hMessage)
{
	if(!g_pServerDE)
		return;

	CPlayerObj *pPlayer = (CPlayerObj*)g_pServerDE->GetClientUserData(hClient);
	if(pPlayer)
		pPlayer->HandleUpdate(hMessage);
}


void ServerShell::HandleEndWorld(HCLIENT hClient, HMESSAGEREAD hMessage)
{
	DBYTE nExit = g_pServerDE->ReadFromMessageByte(hMessage);

	ServerAppPrintf(1, "Recieved MID_END_WORLD from client id #%d.\n", g_pServerDE->GetClientID(hClient));

	if(g_pServerDE->GetClientInfoFlags(hClient) & CIF_LOCAL)
		EndWorld(nExit);
}


void ServerShell::HandleSaveGame(HCLIENT hClient, HMESSAGEREAD hMessage)
{
	ObjectList *pList = g_pServerDE->CreateObjectList();

	CopyPath(m_PlayerName, g_pServerDE->ReadFromMessageString(hMessage), 31);
	CopyPath(m_SaveName, g_pServerDE->ReadFromMessageString(hMessage), 126);
	DBYTE bMenu = g_pServerDE->ReadFromMessageByte(hMessage);
	HMESSAGEREAD hData = g_pServerDE->ReadFromMessageHMessageRead(hMessage);

	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(pPlayer->IsDead() == true)
	{
		if(bMenu == 1)
			SendMenu(hClient, 6);
		else
			PrintColor(hClient, 1, 3.0f, GetTableString(38));
	}
	else
	{
		if(pPlayer)
			pPlayer->Unknown_100f5d20(hData);

		if(m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
		{
			if(!pList)
			{
				if(bMenu == 1)
					SendMenu(hClient, 1);
				else
					PrintColor(hClient, 1, 3.0f, GetTableString(10));
				goto Done;
			}

			HOBJECT hObject = g_pServerDE->GetNextObject(0);
			while(hObject)
			{
				g_pServerDE->AddObjectToList(pList, hObject);
				hObject = g_pServerDE->GetNextObject(hObject);
			}
			hObject = g_pServerDE->GetNextInactiveObject(0);
			while(hObject)
			{
				g_pServerDE->AddObjectToList(pList, hObject);
				hObject = g_pServerDE->GetNextInactiveObject(hObject);
			}

			RemoveUnsaved(pList);

			if(pList->m_nInList > 0 && pList->m_pFirstLink)
			{
				char szFolder[260];
				char szFile[260];
				char szDir[256];
				char szDrive[4];

				if(GetGameFolder(szFolder, 259))
				{
					if(bMenu == 1)
						SendMenu(hClient, 1);
					else
						PrintColor(hClient, 1, 3.0f, GetTableString(9));
				}

				_splitpath(szFolder, szDrive, szDir, 0, 0);
				sprintf(szFile, "%s%ssave\\%s\\%s\\objects.nco", szDrive, szDir, m_PlayerName, m_SaveName);

				SaveFolder folder(m_PlayerName);
				folder.Prepare(m_SaveName);

				if(g_pServerDE->SaveObjects(szFile, pList, 6, 3) != LT_OK)
				{
					if(bMenu == 1)
						SendMenu(hClient, 1);
					else
						PrintColor(hClient, 1, 3.0f, GetTableString(9));
				}
				else
				{
					if(bMenu == 1)
						SendMenu(hClient, 0);
					else
						PrintColor(hClient, 1, 3.0f, GetTableString(8));
				}
			}

			if(pPlayer)
				pPlayer->Unknown_100f1cf0(m_SaveName, m_Level, m_PlayerName, 0);
		}
	}

	if(pList)
		g_pServerDE->RelinquishList(pList);

Done:
	if(hData)
		g_pServerDE->EndHMessageRead(hData);
}


void ServerShell::HandleLoadGame(HCLIENT hClient, HMESSAGEREAD hMessage)
{
	g_RespawnList.Clear();

	m_nLoadType = g_pServerDE->ReadFromMessageByte(hMessage);
	g_CarryOver.Load(hMessage, m_nLoadType == LOADTYPE_2);

	char *pLevel = g_pServerDE->ReadFromMessageString(hMessage);
	CopyPath(m_Level, pLevel, 126);
	CopyPath(m_SaveName, g_pServerDE->ReadFromMessageString(hMessage), 126);

	if(m_nLoadType != LOADTYPE_7)
	{
		strncpy(m_PlayerName, g_pServerDE->ReadFromMessageString(hMessage), 31);
		m_PlayerName[31] = 0;
	}
	else
		memset(m_PlayerName, 0, sizeof(m_PlayerName));

	CPlayerObj *pPlayer = FindPlayer(hClient);
	if(pPlayer)
		pPlayer->Unknown_100f5d20(0);

	if(stricmp(m_SaveName, "AutoSave") == 0 && m_nLoadType == LOADTYPE_RESTORE)
		m_nLoadType = 5;

	bool bLoadObjects = false;
	bool bSave = false;
	bool bRestore = false;

	if(m_nLoadType == LOADTYPE_2)
		bLoadObjects = true;
	else if(m_nLoadType == 4 || m_nLoadType == 3)
	{
		bLoadObjects = true;
		bSave = true;
	}
	else if(m_nLoadType == 5)
		bLoadObjects = true;
	else if(m_nLoadType == LOADTYPE_RESTORE)
		bRestore = true;
	else if(m_nLoadType == 1)
		bLoadObjects = true;

	if(!m_Level[0])
	{
		SendDialog(hClient, 0);
		ConsolePrintf("Load Game Error: Invalid name passed to HandleLoadGameMessage!");
		return;
	}

	if(bSave == true)
	{
		pPlayer = FindPlayer(hClient);
		if(pPlayer)
			pPlayer->Unknown_100f1cf0(m_SaveName, pLevel, m_PlayerName, m_nLoadType);
		else
			PrintColor(hClient, 1, 3.0f, GetTableString(11));
	}

	g_CarryOver.Unknown_100d1810();

	DDWORD dwFlags = LOADWORLD_RUNWORLD;
	dwFlags = 4;
	if(bLoadObjects == true)
		dwFlags = 5;

	if(g_pServerDE->LoadWorld(pLevel, dwFlags) != LT_OK)
	{
		if(stricmp(pLevel, "menu") == 0)
		{
			SendMenu(hClient, 4);
			return;
		}

		SendDialog(hClient, 0);
		PrintColor(hClient, 1, 3.0f, GetTableString(12));
		return;
	}

	if(bRestore == true)
	{
		char szFolder[260];
		char szFile[260];

		SaveFolder folder(m_PlayerName);
		folder.GetFolder(m_SaveName, szFolder, 259);
		_snprintf(szFile, 259, "%s\\objects.nco", szFolder);

		if(g_pServerDE->RestoreObjects(szFile, m_nLoadType, 1) != LT_OK)
		{
			SendDialog(hClient, 0);
			PrintColor(hClient, 1, 3.0f, GetTableString(13));
			return;
		}
	}

	if(g_pServerDE->RunWorld() != LT_OK)
	{
		SendDialog(hClient, 0);
		PrintColor(hClient, 1, 3.0f, GetTableString(14));
	}
}


void ServerShell::RemoveUnsaved(ObjectList *pList)
{
	Unknown_100c5d40(pList);
	g_pObjectGroupMgr->RemoveObjects(pList);
	g_Pool.RemoveObjects(pList);
	Unknown_1003eb70(pList);
	g_Unknown10152868.RemoveObjects(pList);
}


ServerShell* ServerShell::AddPreStart(void (*pFn)())
{
	if(s_nPreStart < MAX_PRESTART && pFn)
		s_PreStart[s_nPreStart++] = pFn;
	return this;
}


void ServerShell::PreStartWorld(DBOOL bSwitchingWorlds)
{
	srand(42971);

	g_Pool.Clear();
	Unknown_100c4fc0();
	Unknown_1003e270();

	for(int i=0; i < s_nPreStart; i++)
		s_PreStart[i]();

	Unknown_100bccf0();

	if(m_GameInfo.m_nType)
		g_ExternalData.GetInt("SpiritLance", "DeathmatchAmmoPerShot", &g_nAmmoPerShot);
	else
		g_ExternalData.GetInt("SpiritLance", "AmmoPerShot", &g_nAmmoPerShot);

	g_ExternalData.GetFloat("Deathmatch", "WeaponRespawn", &g_fWeaponRespawn);
	g_ExternalData.GetFloat("Deathmatch", "AmmoRespawn", &g_fAmmoRespawn);
	g_ExternalData.GetFloat("Deathmatch", "ArmorRespawn", &g_fArmorRespawn);
	g_ExternalData.GetFloat("Deathmatch", "ItemsRespawn", &g_fItemsRespawn);
	g_ExternalData.GetFloat("Deathmatch", "ArtifactsRespawn", &g_fArtifactsRespawn);
}


void ServerShell::OnLoadWorld(DDWORD param1, DDWORD param2)
{
	s_Unknown = false;
	g_Unknown101587e4 = true;

	Unknown_10007d40();
	g_Unknown10152868.Clear();
	g_CacheList.Start();

	int nModels = g_ModelMgr.m_nModels;
	g_ModelMgr.Clear();
	ConsolePrintf("Unregistered %i models.", nModels);

	if(g_pCharMgr)
		g_pCharMgr->Clear();
	if(g_pObjectGroupMgr)
		g_pObjectGroupMgr->DeleteAll();
	if(g_pMarkerList)
		g_pMarkerList->DeleteAll();

	g_Unknown1015bcc8.Clear();
	m_bIntermission = false;

	if(g_pServerShell->m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
	{
		if(g_CarryOver.m_nCharacter == 0)
			g_ModelMgr.AddKnown(10);
		else if(g_CarryOver.m_nCharacter == 1)
			g_ModelMgr.AddKnown(11);
		else if(g_CarryOver.m_nCharacter == 2)
			g_ModelMgr.AddKnown(12);
		else if(g_CarryOver.m_nCharacter == 3)
			g_ModelMgr.AddKnown(13);
	}
	else
	{
		g_ModelMgr.AddKnown(10);
		g_ModelMgr.AddKnown(11);
		g_ModelMgr.AddKnown(12);
		g_ModelMgr.AddKnown(13);
	}

	g_pCommonLT->SetConVar2("ShowServerTicks", "0", 3);
	g_pCommonLT->SetConVar2("s_DebugMessages", "0", 1);

	Unknown_1006bd20(0);
	Unknown_1006bd40(0);

	g_MultiMgr.m_Unknown00 = false;
	g_MultiMgr.m_Unknown01 = false;
	g_MultiMgr.m_Unknown02 = false;
	g_MultiMgr.m_fUnknown04 = 0.0f;
}


void ServerShell::Update(DFLOAT timeElapsed)
{
	g_Unknown1015bb94.Update();

	float fTime = timeElapsed;
	if(timeElapsed > 0.2f)
		fTime = 0.2f;

	Unknown_100c5630(fTime);
	Unknown_100ea6d0(fTime);
	g_MultiMgr.Update();
	CheckNextLevel();

	HCONSOLEVAR hVar = g_pCommonLT->GetConVar("ShowServerTicks");
	if(hVar && g_pCommonLT->GetVarValueFloat(hVar) != 0.0f)
	{
		ConsolePrintf("------------- Server Ticks -------------");
		ConsolePrintf("  %s: % 5d", g_TickCounters.GetName(g_nPlayerUpdateTicks), g_TickCounters.GetTicks(g_nPlayerUpdateTicks));
		ConsolePrintf("  %s: % 5d", g_TickCounters.GetName(g_nObjectVisibleTicks), g_TickCounters.GetTicks(g_nObjectVisibleTicks));
		g_TickCounters.Reset(g_nPlayerUpdateTicks);
		g_TickCounters.Reset(g_nObjectVisibleTicks);
	}

	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
	while(hObject)
	{
		HOBJECT hPlayer = hObject;
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer)
			pPlayer->UpdateFrame();
		hObject = g_pCharMgr->GetNext(CHAR_PLAYER);
	}

	Unknown_100bcd20();
}


void ServerShell::PostStartWorld()
{
	Unknown_1009c0e0();
	UpdateSessionName();
}


void ServerShell::CacheFiles()
{
	CacheWeapons();
	CacheItems();
	CacheSprites();
	CacheModels();
	CacheSkins();
	CacheSounds();
	Unknown_100d9810();
	g_CacheList.CacheAll();
}


void ServerShell::CacheWeapons()
{
	int nCharacter = g_CarryOver.m_nCharacter;

	g_BeastClaws.Cache();

	if(nCharacter == 0 || m_GameInfo.m_nType)
	{
		g_StarbearerWeapon1.Cache();
		g_StarbearerWeapon2.Cache();
	}
	if(nCharacter == 1 || m_GameInfo.m_nType)
	{
		g_BeastKingWeapon1.Cache();
		g_BeastKingWeapon2.Cache();
	}
	if(nCharacter == 2 || m_GameInfo.m_nType)
	{
		g_CelestialWeapon1.Cache();
		g_CelestialWeapon2.Cache();
	}
	if(nCharacter == 3 || m_GameInfo.m_nType)
	{
		g_DemonWeapon1.Cache();
		g_DemonWeapon2.Cache();
	}

	g_WeaponType10156230.Cache();
	g_WeaponType10156020.Cache();
	g_WeaponType101568c0.Cache();
	g_WeaponType101567b8.Cache();
}


void ServerShell::CacheItems()
{
	int i;

	for(i=0; i < NUM_ITEM_TYPES; i++)
	{
		if(g_ItemTypes[i].m_pModel)
			g_CacheList.Add(FT_MODEL, g_ItemTypes[i].m_pModel);
		if(g_ItemTypes[i].m_pSkin)
			g_CacheList.Add(FT_TEXTURE, g_ItemTypes[i].m_pSkin);
		if(g_ItemTypes[i].m_pSound)
			g_CacheList.Add(FT_SOUND, g_ItemTypes[i].m_pSound);
	}

	for(i=0; i < 4; i++)
	{
		for(int j=0; j < 6; j++)
		{
			g_CacheList.Add(FT_MODEL, g_ItemEffects[i][j].m_pModel);
			g_CacheList.Add(FT_SOUND, g_ItemEffects[i][j].m_pSound);
		}
	}

	g_CacheList.Add(FT_SOUND, "sounds/pickups/jackinthebox/jackthrow.wav");
	g_CacheList.Add(FT_SOUND, "sounds/pickups/jackinthebox/jackpop.wav");
	g_CacheList.Add(FT_SOUND, "sounds/pickups/jackinthebox/jackpeep.wav");
	g_CacheList.Add(FT_SOUND, "sounds/pickups/jackinthebox/jackclose.wav");
	g_CacheList.Add(FT_MODEL, "models/pickups/ammo_med.abc");
	g_CacheList.Add(FT_MODEL, "models/pickups/ammo_large.abc");
	g_CacheList.Add(FT_TEXTURE, "skins/pickups/ammo_med.dtx");
	g_CacheList.Add(FT_TEXTURE, "skins/pickups/ammo_large.dtx");
}


// 0x100fff80
void CachePowerupSprites(int nCharacter)
{
	if(nCharacter == 0)
	{
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/Starbearer_beam.spr");
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/Starbearer_blast.spr");
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/Starbearer_flare.spr");
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/Starbearer_flash.spr");
	}
	else if(nCharacter == 1)
	{
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/BeastKing_beam.spr");
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/BeastKing_blast.spr");
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/BeastKing_flare.spr");
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/BeastKing_flash.spr");
	}
	else if(nCharacter == 2)
	{
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/Celestial_beam.spr");
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/Celestial_blast.spr");
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/Celestial_flare.spr");
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/Celestial_flash.spr");
	}
	else if(nCharacter == 3)
	{
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/Demon_beam.spr");
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/Demon_blast.spr");
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/Demon_flare.spr");
		g_CacheList.Add(FT_SPRITE, "sprites/powerup/Demon_flash.spr");
	}
}


void ServerShell::CacheSprites()
{
	g_CacheList.Add(FT_SPRITE, "sprites/particles/bloodmist.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/particles/blood1.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/particles/blood2.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/particles/BloodCloud.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/particles/explode.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/misc/hudinvbackground.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/pickups/fx/flare.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/surface/MagmaBurn.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/surface/MagmaHit.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/surface/MagmaMetal.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/credits/lightning.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/flares/whiteflare.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/particles/flame1.spr");
	g_CacheList.Add(FT_SPRITE, "sprites/particles/smoke.spr");

	if(m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
		CachePowerupSprites(g_CarryOver.m_nCharacter);
	else
	{
		for(int i=0; i < 4; i++)
			CachePowerupSprites(i);

		g_CacheList.Add(FT_SPRITE, "sprites/effects/grinderdeath.spr");
	}
}


void ServerShell::CacheModels()
{
	g_CacheList.Add(FT_MODEL, "models/player/sanjuro.abc");
	g_CacheList.Add(FT_MODEL, "models/default.abc");

	if(m_GameInfo.m_nType)
	{
		g_ModelMgr.AddKnown(10);
		g_ModelMgr.AddKnown(11);
		g_ModelMgr.AddKnown(12);
		g_ModelMgr.AddKnown(13);

		g_CacheList.Add(FT_MODEL, "models/player/weapons/3rdDraco.abc");
		g_CacheList.Add(FT_MODEL, "models/player/weapons/3rdGalaxion.abc");
		g_CacheList.Add(FT_MODEL, "models/player/weapons/3rdLClaw.abc");
		g_CacheList.Add(FT_MODEL, "models/player/weapons/3rdRClaw.abc");
		g_CacheList.Add(FT_MODEL, "models/player/weapons/3rdLTwister.abc");
		g_CacheList.Add(FT_MODEL, "models/player/weapons/3rdRTwister.abc");
		g_CacheList.Add(FT_MODEL, "models/player/weapons/3rdPunisher.abc");
		g_CacheList.Add(FT_MODEL, "models/player/weapons/3rdSpiritlance.abc");
		g_CacheList.Add(FT_MODEL, "models/player/weapons/3rdThornblade.abc");
	}

	g_CacheList.Add(FT_MODEL, "models/player/weapons/3rdMagmaCannon.abc");
	g_CacheList.Add(FT_MODEL, "models/player/weapons/3rdZeroCannon.abc");
	g_CacheList.Add(FT_MODEL, "models/player/weapons/3rdScourge.abc");
	g_CacheList.Add(FT_MODEL, "models/player/weapons/3rdWindblade.abc");

	for(int i=0; i < 4; i++)
		g_CacheList.Add(FT_MODEL, g_GibModels[i]);

	if(m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
	{
		g_CacheList.Add(FT_MODEL, "models/player/raven/ravenball.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/player/raven/ravenball.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/player/raven/raventable.dtx");
	}
}


void ServerShell::CacheSkins()
{
	if(m_GameInfo.m_nType)
	{
		g_CacheList.Add(FT_TEXTURE, "skins/player/weapons/3rdDraco.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/player/weapons/3rdGalaxion.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/player/weapons/3rdBeastClaws.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/player/weapons/3rdTwister.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/player/weapons/3rdPunisher.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/player/weapons/3rdSpiritlance.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/player/weapons/3rdThornblade.dtx");
	}

	g_CacheList.Add(FT_TEXTURE, "skins/player/weapons/3rdMagmaCannon.dtx");
	g_CacheList.Add(FT_TEXTURE, "skins/player/weapons/3rdZeroCannon.dtx");

	for(int i=0; i < 4; i++)
		g_CacheList.Add(FT_TEXTURE, g_GibSkins[i]);
}


void ServerShell::CacheSounds()
{
	if(m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
		CacheCharacterSounds(g_CarryOver.m_nCharacter);
	else
	{
		for(int i=0; i < 4; i++)
			CacheCharacterSounds(i);

		g_CacheList.Add(FT_SOUND, "sounds/pickups/itemspawn.wav");
		g_CacheList.Add(FT_SOUND, "sounds/player/playerhit.wav");
	}
}


void ServerShell::SetPause(bool bPause)
{
	LMessage *pMsg;
	DDWORD dwFlags = g_pServerDE->GetServerFlags();

	if(bPause)
	{
		dwFlags |= SS_PAUSED;
		g_pCommonLT->CreateMessage(pMsg);
		g_pServerDE->SendToClient(*pMsg, MID_GAME_ACK_PAUSE, 0, DTRUE);
		pMsg->Release();
		g_pServerDE->SetServerFlags(dwFlags);
	}
	else
	{
		dwFlags &= ~SS_PAUSED;
		g_pCommonLT->CreateMessage(pMsg);
		g_pServerDE->SendToClient(*pMsg, MID_GAME_ACK_UNPAUSE, 0, DTRUE);
		pMsg->Release();
		g_pServerDE->SetServerFlags(dwFlags);
	}
}


void ServerShell::SendDialog(HCLIENT hClient, DBYTE nDialog)
{
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_CLIENT_DIALOG);
	g_pServerDE->WriteToMessageByte(hWrite, nDialog);
	g_pServerDE->EndMessage(hWrite);
}


void ServerShell::SendMenu(HCLIENT hClient, DBYTE nMenu)
{
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_MENU);
	g_pServerDE->WriteToMessageByte(hWrite, nMenu);
	g_pServerDE->EndMessage(hWrite);
}


void ServerShell::NextLevel()
{
	char *pLevel = g_MultiMgr.GetNextLevel();

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_CHANGING_LEVELS);
	g_pServerDE->EndMessage(hWrite);

	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
	while(hObject)
	{
		HOBJECT hPlayer = hObject;
		CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
		if(pPlayer)
			pPlayer->OnNextLevel();
		hObject = g_pCharMgr->GetNext(hObject, CHAR_PLAYER);
	}

	LoadLevel(pLevel);
}


int ServerShell::LoadLevel(char *pLevel)
{
	if(m_bServerApp == true)
		g_pCommonLT->RunConsoleString("mapname none");

	DBYTE nError;
	if(!pLevel || !pLevel[0])
		nError = 3;
	else if(g_pServerDE->LoadWorld(pLevel, 3) != LT_OK)
		nError = 2;
	else
	{
		if(m_bServerApp == true)
		{
			char szName[256];
			char szCommand[256];
			_splitpath(pLevel, 0, 0, szName, 0);
			_snprintf(szCommand, 255, "mapname %s", szName);
			g_pCommonLT->RunConsoleString(szCommand);
		}
		return 0;
	}

	SendDialog(0, nError);
	return 1;
}


void ServerShell::CheckNextLevel()
{
	if(m_bNextLevel != true)
		return;

	if(m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
	{
		Unknown_1009c0e0();
		m_bNextLevel = false;
	}
	else
	{
		NextLevel();
		m_bNextLevel = false;
	}
}


void ServerShell::StartIntermission()
{
	if(m_bIntermission == true)
		return;

	m_fIntermission = g_pServerDE->GetTime();

	HMESSAGEWRITE hWrite;
	if(m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
		hWrite = g_pServerDE->StartMessage(0, MID_SINGLE_INTERMISSION);
	else
		hWrite = g_pServerDE->StartMessage(0, MID_MULTI_INTERMISSION);
	g_pServerDE->EndMessage(hWrite);

	m_bIntermission = true;
}


void ServerShell::UpdateIntermission()
{
	if(!m_bIntermission)
		return;

	float fTime = g_pServerDE->GetTime() - m_fIntermission;
	if(m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
	{
		if(fTime > 0.5f)
		{
			m_bIntermission = false;
			m_bNextLevel = true;
		}
	}
	else
	{
		if(fTime > 3.0f)
		{
			m_bIntermission = false;
			m_bNextLevel = true;
			PrintColor(0, 1, 5.0f, GetTableString(7));
		}
	}
}


bool ServerShell::GetWorldTitle(char *pWorld, char *pTitle, int nLen)
{
	char szFile[256];
	char szInfo[260];
	char szBuffer[400];
	char *pArgs[5];
	char *pPos;
	int nArgs;
	DDWORD nInfoLen;

	if(!pWorld || !pTitle || nLen < 2)
		return false;

	szInfo[0] = 0;
	sprintf(szFile, "%s.dat", pWorld);
	if(g_pServerDE->GetWorldInfoString(szFile, szInfo, sizeof(szInfo), &nInfoLen) != LT_OK ||
		!szInfo[0] || nInfoLen < 1)
	{
		sprintf(szFile, "worlds\\%s.dat", pWorld);
		if(g_pServerDE->GetWorldInfoString(szFile, szInfo, sizeof(szInfo), &nInfoLen) != LT_OK ||
			!szInfo[0] || nInfoLen < 1)
			return false;
	}

	pPos = szInfo;
	DBYTE bMore;
	do
	{
		bMore = (DBYTE)g_pServerDE->Parse(pPos, &pPos, szBuffer, pArgs, &nArgs);
		if(nArgs > 1 && stricmp(pArgs[0], "WORLDNAME") == 0)
		{
			strncpy(pTitle, pArgs[1], nLen);
			return true;
		}
	} while(bMore);

	return false;
}


void ServerShell::UpdateSessionName()
{
	char szSession[256];
	char szName[256];

	g_pServerDE->GetSessionName(szSession, 256);
	GetSessionValue(szName, szSession, "NAME");

	GameInfo *pInfo = &g_pServerShell->m_GameInfo;
	if(!pInfo)
		return;

	char szTitle[256];
	char *pLevel = g_MultiMgr.GetLevel(pInfo);
	if(pLevel)
	{
		char szFile[260];
		char szDrive[4];
		char szDir[256];

		g_pServerDE->GetFullFilename("default.cfg", szFile, 259);
		_splitpath(szFile, szDrive, szDir, 0, 0);
		_snprintf(szFile, 259, "%s%s%s", szDrive, szDir, pLevel);

		if(!GetWorldTitle(szFile, szTitle, 255))
			_splitpath(pLevel, 0, 0, szTitle, 0);
	}
	else
		strcpy(szTitle, "Unknown");

	MakeSessionName(szSession, 255, szName, "FIXME", szTitle, pInfo->m_nType, g_pCharMgr->m_Players.m_List.m_nCount, pInfo->m_nMaxPlayers);
	g_pServerDE->UpdateSessionName(szSession);
}


// server.dll asks for the data of a client, for dedicated.exe.
DRESULT ServerShell::GetClientInfo(int index, void *pData)
{
	ClientInfo *pInfo = (ClientInfo*)pData;
	memset(pInfo, 0, sizeof(ClientInfo));

	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
	CPlayerObj *pPlayer;
	HCLIENT hClient;

	while(hObject)
	{
		HOBJECT hPlayer = hObject;
		pPlayer = CPlayerObj::FromHandle(hPlayer);
		hClient = pPlayer->m_hClient;
		if(g_pServerDE->GetClientID(hClient) == (DDWORD)index)
			break;
		hObject = g_pCharMgr->GetNext(CHAR_PLAYER);
	}

	if(!hObject || !pPlayer)
		return LT_ERROR;

	pInfo->m_Unknown64 = pPlayer->m_Unknown250;
	pInfo->m_Unknown68 = pPlayer->m_Unknown254;
	pInfo->m_Unknown74 = 0;
	pInfo->m_nCharacter = pPlayer->m_nCharacter;
	pInfo->m_Unknown80 = pPlayer->m_Unknown24c;

	float fPing;
	g_pServerDE->GetClientPing(hClient, fPing);
	pInfo->m_nPing = (int)fPing;

	strncpy(pInfo->m_Name, pPlayer->m_Name, 32);
	pInfo->m_Name[32] = 0;
	strncpy(pInfo->m_Unknown21, pPlayer->m_Unknown209, 64);
	pInfo->m_Unknown21[64] = 0;

	return LT_OK;
}


static char	s_ServerAppText[0x800];		// 0x1016e68c
static char	s_ServerAppLine[0x800];		// 0x1016de8c

void ServerAppPrintf(int nType, char *pFormat, ...)
{
	if(!g_pServerShell || !g_pServerShell->m_bServerApp)
		return;

	va_list args;
	va_start(args, pFormat);
	_vsnprintf(s_ServerAppText, 0x7ff, pFormat, args);
	_snprintf(s_ServerAppLine, 0x7ff, "% 2d %s", nType, s_ServerAppText);
	g_pServerDE->SendToServerApp(s_ServerAppLine);
}
