// PlayerObj.cpp -- CPlayerObj, the player. Not complete.
//
// object.lto 0x100ee700 to 0x100f6000.

#include <math.h>
#include <string.h>
#include "../Shared/MsgIds.h"
#include "BaseAI.h"
#include "BeastClaws.h"
#include "BoundingBox.h"
#include "CharMgr.h"
#include "ContainerCodes.h"
#include "Damage.h"
#include "Draco.h"
#include "ExternalData.h"
#include "Fists.h"
#include "Galaxion.h"
#include "IndexFile.h"
#include "Ladder.h"
#include "LevelStats.h"
#include "MagmaCannon.h"
#include "ModelMgr.h"
#include "MultiMgr.h"
#include "NodeVolume.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "PickupItem.h"
#include "PlayerCommands.h"
#include "PlayerObj.h"
#include "PlayerSounds.h"
#include "PlayerStart.h"
#include "Print.h"
#include "Punisher.h"
#include "Random.h"
#include "RayCast.h"
#include "SaveFile.h"
#include "SaveLoad.h"
#include "Scourge.h"
#include "ServerShell.h"
#include "Sound.h"
#include "SpiritLance.h"
#include "Stargaze.h"
#include "StrCopy.h"
#include "StringTable.h"
#include "ThornBlade.h"
#include "TickCounter.h"
#include "Twister.h"
#include "VecMath.h"
#include "Volume.h"
#include "WeaponItem.h"
#include "WeaponType.h"
#include "WindBlade.h"
#include "ZeroCannon.h"

#define MAX_HEALTH			25.0f
#define MAX_BONUSHEALTH		250.0f
#define MAX_AIR				100.0f
#define GUARANTEED_NAGGLE	(MESSAGE_GUARANTEED | MESSAGE_NAGGLE)

// The commands of the player. The ids are those of autoexec.cfg.
enum
{
	COMMAND_FORWARD		= 0x00,
	COMMAND_BACKWARD	= 0x01,
	COMMAND_USE			= 0x05,
	COMMAND_NOTARGET	= 0x5b,
	COMMAND_GODMODE		= 0x5d
};

// What cshell.dll gives when the player comes into the level.
struct ClientData
{
	float		GetColor()			{return m_fColor;}
	float		GetBrightness()		{return m_fBrightness;}

	int			m_nCharacter;			// +0x00
	char		m_Name[0x7f];			// +0x04
	char		m_Title[0x81];			// +0x83
	float		m_fColor;				// +0x104
	float		m_fBrightness;			// +0x108
	int			m_nTeam;				// +0x10c
};
extern ClientData	g_ClientData;		// 0x1015ba58

extern char			*g_CharacterNames[4];		// 0x1013ff08
extern char			*g_CharacterTitles[4];		// 0x1013ff28
extern int			g_RealmCharacters[4];		// 0x1013ff48
extern int			g_nPlayerUpdateTicks;		// 0x1016de5c
extern DVector		g_vUp;						// 0x1016de48

// A monster. Not complete.
class CFatGub : public CBaseClass
{
	public:
		DECLARE_GAMECLASS(CFatGub)				// 0x1007dc20: Create
		DDWORD		m_Unknown54;
		SafeRef		m_hOwner;					// +0x58
};

DBOOL	CanSee(HOBJECT hFrom, HOBJECT hTo);		// 0x100f88f0

float	g_fAvatarJumpVel = 339.0f;		// 0x101488f8
float	g_fAvatarRunVel = 480.0f;		// 0x101488fc
float	g_fAvatarWalkVel = 240.0f;		// 0x10148900
float	g_fAvatarUnknown904 = 175.0f;
float	g_fAvatarUnknown908 = 10.0f;
float	g_fAvatarUnknown90c = 1.0f;
float	g_fAvatarUnknown910 = 1.0f;

float	g_fAvatarUnknown914 = 5.0f;
float	g_fElderJumpVel = 479.5f;		// 0x10148918
float	g_fElderRunVel = 640.0f;		// 0x1014891c
float	g_fElderWalkVel = 320.0f;		// 0x10148920

#define MAX_PURIFIERS	30.0f

extern char	*g_RedSplats[];				// 0x10141944
void	AddSurfaceSprite(HPOLY hPoly, DPlane *pPlane, DDWORD dwUnknown, DVector *pDir, char *pSprite);	// 0x10102350

static float	s_fLastThrow;					// 0x101686a0


// The compiler uses fld and fstp for a float that a function gives.
inline float Val(float f)	{return f;}


inline DBYTE HasPart(DDWORD dwArmor, int nBit)
{
	return (DBYTE)((dwArmor >> nBit) & 1);
}


inline bool InList(HOBJECT *pList, int nCount, HOBJECT hObject)
{
	for(int i = 0; i < nCount; i++)
	{
		if(pList[i] == hObject)
			return true;
	}
	return false;
}


inline DBYTE GetClientNumber(HCLIENT hClient)
{
	return (DBYTE)g_pServerDE->GetClientID(hClient);
}


inline bool IsKind(HCLASS hObjClass, HCLASS hClass)
{
	if(!hClass)
		return false;
	return g_pServerDE->IsKindOf(hObjClass, hClass) == DTRUE;
}
BEGIN_CLASS(CPlayerObj)
END_CLASS_DEFAULT_FLAGS(CPlayerObj, CBaseClass, NULL, NULL, CF_HIDDEN)

static DVector	s_vDuckDims(20.0f, 14.0f, 20.0f);		// 0x10168640
static DVector	s_vDims(20.0f, 46.0f, 20.0f);			// 0x10168650
static DVector	s_vMin(-20.0f, -46.0f, -20.0f);			// 0x10168660


IMPLEMENT_FROMHANDLE(CPlayerObj)
IMPLEMENT_FROMOBJECT(CPlayerObj)


// This one uses the same static variable as FromHandle.
CPlayerObj* CPlayerObj::Create(ObjectCreateStruct *pStruct)
{
	return (CPlayerObj*)g_pServerDE->CreateObject(GetClassHandle(), pStruct);
}


bool CPlayerObj::IsClass(HOBJECT &hObject)
{
	HCLASS &hClass = GetClassHandle();
	HCLASS hObjClass = g_pServerDE->GetObjectClass(hObject);
	return IsKind(hObjClass, hClass);
}


CPlayerObj::CPlayerObj() : CBaseClass(OT_MODEL)
{
	m_dwFlags = 0x10d2c8b;
	m_Unknown0b4 = g_fAvatarUnknown908;
	m_Unknown0b0 = g_fAvatarUnknown90c;
	m_Unknown0b8 = g_fAvatarUnknown910;
	m_fWalkVel = g_fAvatarWalkVel;
	m_fRunVel = g_fAvatarRunVel;
	m_fJumpVel = g_fAvatarJumpVel;
	m_Unknown0a8 = g_fAvatarUnknown904;
	m_nPosIndex = false;
	m_bStart = true;
	m_bInvulnerable = false;
	m_bGodMode = false;
	m_Unknown140 = false;
	m_dwChanges = 0xb7;
	m_nLiquid = 0;
	m_nLastLiquid = 0;
	m_nLiquidLevel = 0;
	m_nLastLiquidLevel = 0;
	m_Unknown1b4 = 0;
	m_fAir = MAX_AIR;
	m_fLastAir = MAX_AIR;
	m_fKeyTime = 0.0f;
	m_vStartVel.x = m_vStartVel.y = m_vStartVel.z = 0.0f;
	m_vStartPos.x = m_vStartPos.y = m_vStartPos.z = 0.0f;
	m_fMaxHealth = MAX_HEALTH;
	m_fHealth = MAX_HEALTH;
	m_fSentHealth = -1.0f;
	m_fSentAir = MAX_AIR;
	m_pContainers = new ContainerTracker;
	m_pCamera = new PlayerCamera;
	m_hClient = 0;
	m_hNodeVolume = 0;
	m_pWeapon = 0;
	CreateWeapons();
	m_pInventory = new PlayerInventory;
	m_pInventory->SetPlayer(this);
	m_dwMoveFlags = 0;
	m_bForceMove = false;
	m_dwForceMove = 0;
	m_nCharacter = 0;
	SetName(g_CharacterNames[0]);
	strncpy(m_Title, g_CharacterTitles[m_nCharacter], 64);
	m_Title[64] = 0;
	m_nTeam = 0;
	m_nScore = 0;
	m_Unknown254 = 0;
	m_dwArmor = 0;
	m_pAnims = new PlayerAnims;
	m_Unknown268 = 0.0f;
	m_Unknown26c = 0.0f;
	m_Unknown274 = 0.0f;
	m_nWeaponReady = 2;
	m_pSaveFile = new SaveFile;
	m_bCrouch = false;
	m_hLoadMessage = 0;
	m_fNextPain = 0.0f;
	m_fBlendInterval = 0.1f;
	m_fBlend = 0.0f;
	m_fNextBlend = 0.0f;
	m_nChanged = 0;
}


CPlayerObj::~CPlayerObj()
{
	DestroyWeapons();
	m_pInventory->Clear(false);

	if(m_pAnims)
	{
		delete m_pAnims;
		m_pAnims = 0;
	}

	if(m_pContainers)
	{
		delete m_pContainers;
		m_pContainers = 0;
	}

	if(m_pInventory)
	{
		delete m_pInventory;
		m_pInventory = 0;
	}
}


void CPlayerObj::PreCreate(ObjectCreate *pCreate, int nType)
{
	SetupStart(pCreate);

	if(nType != 3)
	{
		pCreate->SetName("BunnyGubber");
		DVector *pPos = pCreate->m_pPos;
		VEC_SET(*pPos, 5.0f, 80.0f, 5.0f);
	}

	for(int i=0; i < 4; i++)
		CacheCharacterSounds(i);
}


void CPlayerObj::InitialUpdate(int nType)
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
	InitContainers();
	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);

	DVector vScale(1.0f, 1.0f, 1.0f);
	g_pServerDE->ScaleObject(m_hObject, &vScale);
	g_pServerDE->SetObjectFlags(m_hObject, m_dwFlags);
	DDWORD dwFlags = g_pServerDE->GetObjectUserFlags2(m_hObject);
	g_pServerDE->SetObjectUserFlags2(m_hObject, dwFlags | 0x40000000);
	g_pPhysicsLT->SetClipToFlags(m_hObject, 0x4007);
	g_pPhysicsLT->SetClipFlags(m_hObject, 2);

	if(nType != 3)
	{
		g_pServerDE->GetObjectPos(m_hObject, &m_vStartPos);
		g_pPhysicsLT->GetVelocity(m_hObject, &m_vStartVel);
		Register_MODEL_SANJURO();
	}
}


void WriteVector(HMESSAGEWRITE hWrite, DVector *pVec)		// 0x100eef30
{
	g_pServerDE->WriteToMessageVector(hWrite, pVec);
}


void CPlayerObj::AddVelocity(DVector *pVel)
{
	if(!m_hClient)
		return;

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(m_hClient, MID_PLAYER_ADD_VELOCITY);
	WriteVector(hWrite, pVel);
	g_pServerDE->EndMessage(hWrite);
}


void CPlayerObj::HandleUpdate(HMESSAGEREAD hMessage)
{
	ServerDE *pServer = g_pServerDE;
	if(!pServer || !g_pServerShell)
		return;

	m_nUpdateFlags = pServer->ReadFromMessageWord(hMessage);
	if(m_nUpdateFlags & 0x20)
		pServer->ReadFromMessageByte(hMessage);

	if((m_nUpdateFlags & 1) && m_nState == PLAYERSTATE_ALIVE)
	{
		DRotation rRot;
		m_fPitch = pServer->ReadFromMessageFloat(hMessage);
		float fYaw = pServer->ReadFromMessageFloat(hMessage);
		m_fYaw = fYaw;
		g_pServerDE->SetupEuler(&rRot, 0.0f, fYaw, 0.0f);
		g_pServerDE->SetupEuler(&m_rAimRot, m_fPitch, m_fYaw, 0.0f);
		pServer->SetObjectRotation(m_hObject, &rRot);
		g_pServerDE->ReadFromMessageCompPosition(hMessage, &m_vAimPos);
	}

	if(m_nUpdateFlags & 0x80)
	{
		DDWORD dwMove = g_pServerDE->ReadFromMessageByte(hMessage);
		m_bForceMove = true;
		m_dwForceMove = dwMove;
	}
	else
		m_bForceMove = false;
}


void CPlayerObj::SetupStart(ObjectCreate *pCreate)
{
	if(g_pServerShell->m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
	{
		if(g_LevelStats.m_nRealm != 4 && g_pServerShell->m_nLoadType != 1)
			g_LevelStats.m_nCharacter = g_RealmCharacters[g_LevelStats.m_nRealm];
		m_nCharacter = g_LevelStats.m_nCharacter;
	}
	else
	{
		m_nCharacter = g_ClientData.m_nCharacter;
		SetName(g_ClientData.m_Name);
		SetTitle(g_ClientData.m_Title);
		m_fColor = g_ClientData.GetColor();
		m_fBrightness = g_ClientData.GetBrightness();
		*pCreate->m_pFlags |= FLAG_MODELTINT;
		m_dwFlags |= FLAG_MODELTINT;
		m_nTeam = g_ClientData.m_nTeam;
	}
}


inline DBYTE CPlayerObj::GetDebugKey()
{
	if(g_pServerDE->IsCommandOn(m_hClient, COMMAND_GODMODE))
		return COMMAND_GODMODE;
	if(g_pServerDE->IsCommandOn(m_hClient, COMMAND_NOTARGET))
		return COMMAND_NOTARGET;

	if(g_pServerDE->IsCommandOn(m_hClient, COMMAND_USE) && g_pServerDE->GetTime() - s_fLastThrow > 0.2f)
	{
		ObjectCreate create;
		CFatGub *pGub = CFatGub::Create(&create);
		if(pGub)
		{
			DVector vPos;
			DVector vVel;

			pGub->m_hOwner.Set(m_hObject);
			g_pServerDE->GetObjectPos(m_hObject, &vPos);
			vPos.y += 34.0f;
			g_pServerDE->SetObjectPos(pGub->m_hObject, &vPos);
			m_rAimRot.GetForward(&vVel);
			VEC_MULSCALAR(vVel, vVel, 800.0f);
			g_pServerDE->SetVelocity(pGub->m_hObject, &vVel);
		}
		s_fLastThrow = g_pServerDE->GetTime();
	}
	return 0;
}


void CPlayerObj::CheckDebugKeys()
{
	float fTime = g_pServerDE->GetTime();
	DBYTE nKey = GetDebugKey();
	if(!nKey)
	{
		m_nLastKey = 0;
		m_fKeyTime = fTime;
		return;
	}

	if(nKey == m_nLastKey)
	{
		if(fTime - m_fKeyTime < 0.25)
			return;
	}
	else
		m_fKeyTime = fTime;
	m_nLastKey = nKey;

	switch(nKey)
	{
		case COMMAND_GODMODE:
			if(g_pServerShell->m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
			{
				if(m_bGodMode == true)
				{
					m_bGodMode = false;
					ConsolePrintf("Invulnerability OFF");
				}
				else
				{
					m_bGodMode = true;
					ConsolePrintf("Invulnerability ON");
				}
			}
			break;

		case COMMAND_NOTARGET:
			m_Unknown140 = !m_Unknown140;
			if(m_Unknown140 == true)
				ConsolePrintf("Notarget ON");
			else
				ConsolePrintf("Notarget OFF");
			break;
	}
}


void CPlayerObj::UpdateMoveFlags()
{
	m_dwMoveFlags = 0;

	if(!m_bForceMove)
	{
		if(g_pServerDE->IsCommandOn(m_hClient, 0x0b))
			m_dwMoveFlags |= 0x0001;
		if(g_pServerDE->IsCommandOn(m_hClient, 0x0d))
			m_dwMoveFlags |= 0x0002;
		if(g_pServerDE->IsCommandOn(m_hClient, 0x02))
			m_dwMoveFlags |= 0x0004;
		if(g_pServerDE->IsCommandOn(m_hClient, 0x00))
			m_dwMoveFlags |= 0x0008;
		if(g_pServerDE->IsCommandOn(m_hClient, 0x01))
			m_dwMoveFlags |= 0x0010;
		if(g_pServerDE->IsCommandOn(m_hClient, 0x14))
			m_dwMoveFlags |= 0x0020;
		if(g_pServerDE->IsCommandOn(m_hClient, 0x15))
			m_dwMoveFlags |= 0x0040;
		if(g_pServerDE->IsCommandOn(m_hClient, 0x21))
			m_dwMoveFlags |= 0x0100;
		if(g_pServerDE->IsCommandOn(m_hClient, 0x04))
			m_dwMoveFlags |= 0x0200;
		if(g_pServerDE->IsCommandOn(m_hClient, 0x03))
			m_dwMoveFlags |= 0x0400;
		if(g_pServerDE->IsCommandOn(m_hClient, 0x1f))
			m_dwMoveFlags |= 0x0800;
		if(g_pServerDE->IsCommandOn(m_hClient, 0x20))
			m_dwMoveFlags |= 0x2000;
		if(g_pServerDE->IsCommandOn(m_hClient, 0x05))
			m_dwMoveFlags |= 0x1000;
	}
	else
		m_dwMoveFlags = m_dwForceMove;

	// With 0x80, to turn is to go to the side.
	if((m_dwMoveFlags & 0x40) && (m_dwMoveFlags & 0x80))
		m_dwMoveFlags |= 0x200;
	if((m_dwMoveFlags & 0x20) && (m_dwMoveFlags & 0x80))
		m_dwMoveFlags |= 0x400;

	CheckDebugKeys();
}


void CPlayerObj::UpdateSlide()
{
	if(m_bSlide == true)
	{
		CollisionInfo info;
		g_pPhysicsLT->GetStandingOn(m_hObject, &info);
		if(info.m_hObject && info.m_Plane.m_Normal.y < 0.76)
		{
			DVector vSide, vDown, vVel, vUp;
			VEC_SET(vUp, 0.0f, 1.0f, 0.0f);
			VEC_CROSS(vSide, info.m_Plane.m_Normal, vUp);
			VEC_NORM(vSide);
			VEC_CROSS(vDown, vSide, info.m_Plane.m_Normal);
			VEC_MULSCALAR(vDown, vDown, g_pServerDE->GetFrameTime() * -1200.0f);
			g_pPhysicsLT->GetVelocity(m_hObject, &vVel);
			VEC_ADD(vVel, vVel, vDown);
			g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
			m_bSlide = false;
		}
	}
}


void CPlayerObj::UpdateAnims(bool bStart)
{
	if(m_hClient)
	{
		UpdateSlide();
		PlayAnims(bStart);
	}
}


void CPlayerObj::PlayAnims(bool bStart)
{
	int nBody, nTorso;
	bool bLoop;

	if(m_pAnims->IsBusy())
		return;

	bLoop = true;
	if(m_nState != PLAYERSTATE_ALIVE)
	{
		m_pAnims->GetDeathAnims(this, &nBody, &nTorso);
		return;
	}

	m_pAnims->GetAnims(this, &nBody, &nTorso, 1, &bLoop);
	m_pAnims->PlayBody(this, nBody, true, bStart);
	m_pAnims->PlayTorso(this, nTorso, bLoop, bStart, false);
}


void CPlayerObj::UpdateCamera()
{
	m_pCamera->UpdateViewPos(m_hClient, m_hObject);
}


void CPlayerObj::FixCamera(DVector *pPos)
{
	m_pCamera->SetFixed(true);
	m_pCamera->SetPos(pPos);
}


void CPlayerObj::FreeCamera()
{
	m_pCamera->SetFixed(false);
}


void CPlayerObj::CheckRespawn()
{
	if(g_pServerShell->m_bIntermission == true)
	{
		if(m_dwMoveFlags & 0x2800)
			g_pServerShell->UpdateIntermission();
		return;
	}

	if(g_pServerShell->m_GameInfo.m_nType != GAMETYPE_SINGLEPLAYER)
	{
		if(m_nState == PLAYERSTATE_DEAD || (m_nState == PLAYERSTATE_DYING && !m_DeathTimer.IsActive()))
		{
			if(m_dwMoveFlags & 0x2800)
			{
				m_pInventory->Clear(true);
				for(int i=0x27; i < 0x2d; i++)
					RemoveArmor(i);
				Respawn();
			}
		}
	}
	else if(m_nState == PLAYERSTATE_DEAD)
	{
		if((m_dwMoveFlags & 0x2800) && g_pServerDE->GetTime() - m_fDeathTime > 0.5f)
			Reload();
	}
}


void CPlayerObj::SendState()
{
	SetState(m_nState);
	SendHealth(true);
	if(m_nWeaponReady)
		SendWeaponReady(m_nWeaponReady);
}


void CPlayerObj::UpdateAir()
{
	ServerDE *pServer = g_pServerDE;
	if(!pServer)
		return;

	m_fLastAir = m_fAir;
	float fTime = pServer->GetFrameTime();

	if(m_nLiquidLevel >= LEVEL_UNDER && (m_nLiquid == 1 || m_nLiquid == 2 || m_nLiquid == 10))
	{
		if(m_nLastLiquidLevel < LEVEL_UNDER)
			EnterLiquid(m_nLiquid);

		m_fAir -= fTime * (100.0f/15.0f);
		if(m_fAir < 0.0f)
		{
			DVector vPos;
			g_pServerDE->GetObjectPos(m_hObject, &vPos);
			m_fAir = 0.0f;
			DamageInfo damage;
			damage.m_hInflictor = damage.m_hAttacker = m_hObject;
			damage.m_fDamage = fTime * 5.0f;
			damage.m_vDir = g_vUp;
			damage.m_vPos = vPos;
			damage.m_bKillInvulnerable = false;
			damage.m_nType = 0x200;
			damage.m_Unknown28 = 1;
			damage.m_Unknown30 = 3;
			Unknown20(&damage);
		}
	}
	else
	{
		if(m_nLastLiquidLevel >= LEVEL_UNDER)
			LeaveLiquid(m_nLiquid);

		if(m_fAir < MAX_AIR)
			m_fAir += fTime * 40.0f;
	}
}


void CPlayerObj::Update()
{
	g_TickCounters.Start(g_nPlayerUpdateTicks);

	m_DeathTimer.Update(g_pServerDE->GetFrameTime());

	if(g_pServerShell->m_GameInfo.m_nType != GAMETYPE_SINGLEPLAYER)
	{
		m_PingTimer.Update(g_pServerDE->GetFrameTime());
		if(!m_PingTimer.IsActive())
		{
			float fPing;
			g_pServerDE->GetClientPing(m_hClient, fPing);
			m_nPing = (int)(fPing * 1000.0f);
			m_PingTimer.Start(1.0f);
			m_nChanged |= PLAYERCHANGE_UNKNOWN10;
		}
	}

	if(m_nChanged)
		g_MultiMgr.SendUpdateToAll(this);

	m_Unknown26c = g_pServerDE->GetTime();
	m_Unknown268 = m_Unknown26c + m_Unknown274;

	bool bNew = false;
	if(m_nNewState == 6 || m_nNewState == 4 || m_nNewState == 5)
	{
		bNew = true;
		m_nNewState = 0;
	}

	DVector vVel, vPos;
	g_pServerDE->Physics()->GetVelocity(m_hObject, &vVel);
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	if(!g_pServerDE || !g_pServerShell)
		return;

	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);

	if(!m_hClient)
		return;

	if(bNew == true)
		SendState();

	UpdateMoveFlags();
	UpdateAnims(m_bStart);
	CheckRespawn();
	UpdateAir();
	SendHealth(false);
	Unknown_100f3250();

	if(!(g_pServerDE->GetServerFlags() & SS_PAUSED))
	{
		if(m_InvulnerableTimer.IsDone(g_pServerDE->GetFrameTime()))
			StopInvulnerability();
		if(m_RageTimer.IsDone(g_pServerDE->GetFrameTime()))
			StopRage();
		if(m_ChaosHeartTimer.IsDone(g_pServerDE->GetFrameTime()))
			StopChaosHeart();
	}

	if(g_pServerShell->m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
		Unknown_100f5590();

	if(m_pWeapon)
		m_pWeapon->Update(g_pServerDE->GetFrameTime());

	if(m_bStart == true)
	{
		SendDirection();
		m_bStart = false;
		GiveItem(2, 1, true);
		if(g_pServerShell->m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
			GiveItem(0x22, 1, true);
	}

	m_nLastLiquid = m_nLiquid;
	m_Unknown13a = m_Unknown13b;
	m_Unknown13b = false;
	m_Unknown13c = false;

	if(bNew == true)
		Unknown_100f3370();
	else
		Unknown_100f33e0();

	SendPhysics();
	UpdateArmorEffects();
	UpdateCamera();
	g_LevelStats.SendChanges();

	g_TickCounters.Stop(g_nPlayerUpdateTicks);
}


void CPlayerObj::SendHealth(bool bForce)
{
	ServerDE *pServer = g_pServerDE;
	if(!pServer || !m_hClient)
		return;

	if(m_fSentHealth != m_fHealth || bForce)
	{
		m_fSentHealth = m_fHealth;
		HMESSAGEWRITE hWrite = StartMessage(MID_PLAYER_INFOCHANGE);
		if(hWrite)
		{
			pServer->WriteToMessageByte(hWrite, 1);
			pServer->WriteToMessageFloat(hWrite, m_fSentHealth);
			pServer->EndMessage2(hWrite, GUARANTEED_NAGGLE);
		}
	}

	if(m_fSentAir != m_fAir || bForce)
	{
		float fAir = m_fAir * 0.01f;
		m_fSentAir = m_fAir;
		HMESSAGEWRITE hWrite = StartMessage(MID_PLAYER_INFOCHANGE);
		if(hWrite)
		{
			pServer->WriteToMessageByte(hWrite, 3);
			pServer->WriteToMessageFloat(hWrite, fAir);
			pServer->EndMessage2(hWrite, GUARANTEED_NAGGLE);
		}
	}
}


void CPlayerObj::WriteMoveParams(HMESSAGEWRITE hWrite)
{
	if(m_dwChanges & MOVECHANGE)
	{
		float fFriction;

		g_pServerDE->WriteToMessageFloat(hWrite, m_fWalkVel);
		g_pServerDE->WriteToMessageFloat(hWrite, m_fRunVel);
		g_pServerDE->WriteToMessageFloat(hWrite, m_Unknown0a8);
		g_pServerDE->WriteToMessageFloat(hWrite, m_fJumpVel);
		g_pServerDE->WriteToMessageFloat(hWrite, m_Unknown0b0);
		g_pServerDE->WriteToMessageFloat(hWrite, m_Unknown0b4);
		g_pServerDE->WriteToMessageFloat(hWrite, m_Unknown0b8);
		g_pPhysicsLT->GetFrictionCoefficient(m_hObject, fFriction);
		g_pServerDE->WriteToMessageFloat(hWrite, fFriction);
	}
}


inline CVolume*	GetVolume(HOBJECT hObject)		{return CVolume::FromHandle(hObject);}
inline CLadder*	GetLadder(HOBJECT hObject)		{return CLadder::FromHandle(hObject);}


void CPlayerObj::WriteContainer(HMESSAGEWRITE hWrite, HOBJECT hContainer, int nCode)
{
	g_pServerDE->WriteToMessageByte(hWrite, nCode);

	CVolume *pVolume = GetVolume(hContainer);
	if(pVolume)
		g_pServerDE->WriteToMessageWord(hWrite, pVolume->m_nID);
	else
		g_pServerDE->WriteToMessageWord(hWrite, 0);

	if(nCode != CC_LADDER)
	{
		int nFriction = 0;
		int nGravity = 3;
		DVector vCurrent;
		vCurrent.x = vCurrent.y = vCurrent.z = 0.0f;
		DBYTE bHidden = 0;

		if(pVolume)
		{
			VEC_COPY(vCurrent, pVolume->m_vCurrent);
			nGravity = pVolume->m_nGravity;
			nFriction = pVolume->m_nFriction;
			bHidden = pVolume->m_bHidden;
		}

		g_pServerDE->WriteToMessageVector(hWrite, &vCurrent);
		g_pServerDE->WriteToMessageByte(hWrite, nGravity);
		g_pServerDE->WriteToMessageByte(hWrite, nFriction);
		g_pServerDE->WriteToMessageByte(hWrite, bHidden);
		g_pServerDE->WriteToMessageByte(hWrite, 5);
		g_pServerDE->WriteToMessageObject(hWrite, hContainer);
	}
	else
	{
		CLadder *pLadder = GetLadder(hContainer);
		if(pLadder)
			g_pServerDE->WriteToMessageByte(hWrite, pLadder->m_nDir);
	}
}


#define FIRST_OTHER_CODE	0x1b		// the codes from here are not for the client


void CPlayerObj::WriteEntered(HMESSAGEWRITE hWrite)
{
	int nCodes[MAX_CONTAINERS];
	HOBJECT hObjects[MAX_CONTAINERS];
	int nCount = 0;

	for(CharNode *pNode=m_pContainers->m_Entered.m_pHead; pNode; pNode=pNode->m_pNext)
	{
		if(nCount >= MAX_CONTAINERS)
			break;

		D_WORD nCode;
		if(!g_pServerDE->GetContainerCode(pNode->m_hObject, &nCode))
			nCode = 0;
		else if(nCode >= FIRST_OTHER_CODE)
			continue;

		hObjects[nCount] = pNode->m_hObject;
		nCodes[nCount] = nCode;
		nCount++;
	}

	g_pServerDE->WriteToMessageByte(hWrite, nCount);
	for(int i=0; i < nCount; i++)
		WriteContainer(hWrite, hObjects[i], nCodes[i]);
}


void CPlayerObj::WriteLeft(HMESSAGEWRITE hWrite)
{
	HOBJECT hObjects[MAX_CONTAINERS];
	int nCodes[MAX_CONTAINERS];
	int nCount = 0;

	for(CharNode *pNode=m_pContainers->m_Left.m_pHead; pNode; pNode=pNode->m_pNext)
	{
		if(nCount >= MAX_CONTAINERS)
			break;

		D_WORD nCode;
		if(!g_pServerDE->GetContainerCode(pNode->m_hObject, &nCode))
			nCode = 0;
		else if(nCode >= FIRST_OTHER_CODE)
			continue;

		hObjects[nCount] = pNode->m_hObject;
		nCodes[nCount] = nCode;
		nCount++;
	}

	g_pServerDE->WriteToMessageByte(hWrite, nCount);
	for(int i=0; i < nCount; i++)
	{
		CVolume *pVolume = GetVolume(hObjects[i]);
		g_pServerDE->WriteToMessageByte(hWrite, nCodes[i]);
		g_pServerDE->WriteToMessageWord(hWrite, pVolume->m_nID);
	}
}


void CPlayerObj::CheckContainers()
{
	CharList *pEntered = &m_pContainers->m_Entered;
	CharList *pLeft = &m_pContainers->m_Left;

	UpdateNodeVolume();

	if(pEntered->m_nCount && !IsOutside(pEntered))
	{
		m_dwChanges |= 0x08;
		return;
	}
	if(pLeft->m_nCount && !IsOutside(pLeft))
		m_dwChanges |= 0x40;
}


void CPlayerObj::SendPhysics()
{
	if(!m_hClient || !m_hObject)
		return;

	CheckContainers();
	if(!m_dwChanges)
		return;

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(m_hClient, MID_PHYSICS_UPDATE);
	if(!hWrite)
		return;

	ServerAppPrintf(1, "Sent MID_PHYSICS_UPDATE to client id #%d.\n", g_pServerDE->GetClientID(m_hClient));
	g_pServerDE->WriteToMessageWord(hWrite, (D_WORD)m_dwChanges);

	if(m_dwChanges & 0x01)
	{
		char model[PATHNAME_LEN+1];
		char skin[PATHNAME_LEN+1];

		g_pServerDE->GetModelFilenames(m_hObject, model, PATHNAME_LEN, skin, PATHNAME_LEN);
		int nModel = g_pModelIndices->FindFile(model);
		int nSkin = g_pSkinIndices->FindFile(skin);
		g_pServerDE->WriteToMessageByte(hWrite, nModel);
		g_pServerDE->WriteToMessageByte(hWrite, nSkin);
		g_pServerDE->WriteToMessageByte(hWrite, 0);
	}

	if(m_dwChanges & 0x04)
	{
		DVector vForce;
		g_pServerDE->GetGlobalForce(&vForce);
		g_pServerDE->WriteToMessageVector(hWrite, &vForce);
	}

	if(m_dwChanges & 0x08)
		WriteEntered(hWrite);
	if(m_dwChanges & 0x40)
		WriteLeft(hWrite);
	WriteMoveParams(hWrite);

	g_pServerDE->EndMessage2(hWrite, MESSAGE_GUARANTEED);
	m_dwChanges = 0;
}


void CPlayerObj::SetState(int nState)
{
	int nBody, nTorso;

	if(nState == PLAYERSTATE_ALIVE)
	{
		if(m_nState == PLAYERSTATE_DEAD || m_nState == PLAYERSTATE_DYING)
			InitContainers();
	}
	else if(nState == PLAYERSTATE_DEAD)
	{
		m_pWeapon = 0;
		m_fDeathTime = g_pServerDE->GetTime();
	}

	m_nState = nState;
	if(nState != PLAYERSTATE_DYING && nState != PLAYERSTATE_DEAD)
	{
		if(nState == PLAYERSTATE_ALIVE)
		{
			DDWORD dwFlags = g_pServerDE->GetObjectUserFlags(m_hObject);
			g_pServerDE->SetObjectUserFlags(m_hObject, dwFlags & ~0x40000);
			SetFlags(m_hObject, GetFlags(m_hObject) | FLAG_VISIBLE);
			dwFlags = g_pPhysicsLT->GetClipFlags(m_hObject);
			g_pPhysicsLT->SetClipFlags(m_hObject, dwFlags | 2);
		}
	}
	else
	{
		if(nState == PLAYERSTATE_DYING)
			m_DeathTimer.Start(0.7f);
		m_pAnims->GetDeathAnims(this, &nBody, &nTorso);
		if(nBody == 0xb1)
			m_nState = PLAYERSTATE_DEAD;
		m_pAnims->PlayBody(this, nBody, false, true);
		m_pAnims->PlayTorso(this, nTorso, false, true, true);
		DDWORD dwFlags = g_pServerDE->GetObjectUserFlags(m_hObject);
		g_pServerDE->SetObjectUserFlags(m_hObject, dwFlags | 0x40000);
		dwFlags = g_pPhysicsLT->GetClipFlags(m_hObject);
		dwFlags &= ~2;
		g_pPhysicsLT->SetClipFlags(m_hObject, (D_WORD)dwFlags);
		StopInvulnerability();
		StopChaosHeart();
		StopRage();
		if(m_pWeapon)
			m_pWeapon->Unknown0();
	}

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(m_hClient, MID_PLAYER_STATE_CHANGE);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nState);
	if(g_pServerShell->m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
		g_pServerDE->WriteToMessageByte(hWrite, g_pServerShell->GetLoadType());
	g_pServerDE->EndMessage(hWrite);
	ServerAppPrintf(1, "Sent MID_PLAYER_STATE_CHANGE to client id #%d.\n", g_pServerDE->GetClientID(m_hClient));
}


PlayerStart* CPlayerObj::FindStart(char *pName)
{
	ObjectList *pList = g_pServerDE->FindNamedObjects("PlayerStart");
	if(!pList || !pList->m_pFirstLink || pList->m_nInList <= 0)
	{
		g_pServerDE->RelinquishList(pList);
		return 0;
	}

	PlayerStart **ppStarts = new PlayerStart*[pList->m_nInList];
	if(!ppStarts)
	{
		g_pServerDE->RelinquishList(pList);
		return 0;
	}

	int nStarts = 0;
	for(ObjectLink *pLink=pList->m_pFirstLink; pLink; pLink=pLink->m_pNext)
	{
		PlayerStart *pStart = (PlayerStart*)g_pServerDE->HandleToObject(pLink->m_hObject);
		if(pStart && pStart->m_nGameType == g_pServerShell->m_GameInfo.m_nType)
		{
			ppStarts[nStarts] = pStart;
			nStarts++;
		}
	}

	PlayerStart *pStart = 0;
	if(nStarts > 0 && nStarts <= pList->m_nInList)
	{
		int nStart = 0;
		int nType = g_pServerShell->m_GameInfo.m_nType;
		if(nType == GAMETYPE_SINGLEPLAYER)
		{
			if(pName)
			{
				for(int i=0; i < nStarts; i++)
				{
					if(ppStarts[i] && ppStarts[i]->GetName() && stricmp(pName, ppStarts[i]->GetName()))
					{
						nStart = i;
						break;
					}
				}
			}
		}
		else if(nType == 1 || nType == 3 || nType == 2 || nType == 4)
			nStart = RandomInt(0, nStarts - 1);

		pStart = ppStarts[nStart];
	}

	delete[] ppStarts;
	g_pServerDE->RelinquishList(pList);
	return pStart;
}


void CPlayerObj::GetStarts(int nNotType, PlayerStart **ppStarts, int *pCount, int nMax)
{
	ObjectList *pList = g_pServerDE->FindNamedObjects("PlayerStart");
	if(!pList || !pList->m_nInList || !pList->m_pFirstLink)
	{
		g_pServerDE->RelinquishList(pList);
		return;
	}

	*pCount = 0;
	for(ObjectLink *pLink=pList->m_pFirstLink; pLink; pLink=pLink->m_pNext)
	{
		if(*pCount >= nMax)
			break;

		PlayerStart *pStart = GetPlayerStart(pLink->m_hObject);
		if(pStart && pStart->m_nGameType != nNotType)
		{
			*ppStarts++ = pStart;
			(*pCount)++;
		}
	}

	g_pServerDE->RelinquishList(pList);
}


PlayerStart* CPlayerObj::RandomStart()
{
	PlayerStart *pStarts[MAX_STARTS];
	int nStarts = 0;

	GetStarts(GAMETYPE_SINGLEPLAYER, pStarts, &nStarts, MAX_STARTS);
	if(!nStarts)
		return 0;

	return pStarts[RandomInt(0, nStarts - 1)];
}


PlayerStart* CPlayerObj::FarthestStart()
{
	PlayerStart *pStarts[MAX_STARTS];
	int nStarts = 0;
	DVector vPos, vStart;

	GetStarts(GAMETYPE_SINGLEPLAYER, pStarts, &nStarts, MAX_STARTS);
	if(!nStarts)
		return 0;

	PlayerStart *pBest = 0;
	float fBest = 0.0f;

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	for(int i=0; i < nStarts; i++)
	{
		PlayerStart *pStart = pStarts[i];
		g_pServerDE->GetObjectPos(pStart->m_hObject, &vStart);
		VEC_SUB(vStart, vStart, vPos);
		float fDist = VEC_MAG(vStart);
		if(fDist > fBest)
		{
			fBest = fDist;
			pBest = pStart;
		}
	}

	return pBest;
}


// Gives a start that the smallest number of players can see.
PlayerStart* CPlayerObj::HiddenStart()
{
	PlayerStart *pStarts[MAX_STARTS];
	PlayerStart *pBest[MAX_STARTS];
	int nSeen[MAX_STARTS];
	int nStarts = 0;
	int i;

	GetStarts(GAMETYPE_SINGLEPLAYER, pStarts, &nStarts, MAX_STARTS);
	if(!nStarts)
		return 0;
	if(nStarts == 1)
		return pStarts[0];

	int nMin = 1000;
	for(i=0; i < nStarts; i++)
	{
		HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
		int nCount = 0;
		while(hObject)
		{
			CPlayerObj *pPlayer = GetPlayer(hObject);
			if(pPlayer->m_nState == PLAYERSTATE_ALIVE)
			{
				if(CanSee(pStarts[i]->m_hObject, hObject))
					nCount++;
			}
			hObject = g_pCharMgr->GetNext(hObject, CHAR_PLAYER);
		}

		nSeen[i] = nCount;
		if(nCount < nMin)
			nMin = nCount;
	}

	int nBest = 0;
	for(i=0; i < nStarts; i++)
	{
		if(nSeen[i] == nMin)
			pBest[nBest++] = pStarts[i];
	}

	if(nBest == 1)
		return pBest[0];
	return pBest[RandomInt(0, nBest - 1)];
}


void CPlayerObj::SelectWeapon(DBYTE nID, int nUnused)
{
	HCLIENT hClient = m_hClient;
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_WEAPON_SELECT);
	g_pServerDE->WriteToMessageByte(hWrite, nID);
	g_pServerDE->EndMessage(hWrite);
}


void CPlayerObj::SendWeaponReady(int nReady)
{
	HCLIENT hClient = m_hClient;
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_WEAPON_FORCEREADY);
	g_pServerDE->WriteToMessageByte(hWrite, nReady);
	g_pServerDE->EndMessage(hWrite);
}


HMESSAGEWRITE CPlayerObj::StartMessage(DBYTE nMessage)
{
	if(m_hClient)
		return g_pServerDE->StartMessage(m_hClient, nMessage);
	return 0;
}


void CPlayerObj::ModelStringKey(void *pData)
{
	ArgList *pArgs = (ArgList*)pData;
	char **ppArg = pArgs->argv;
	int i = 0;
	while(i < pArgs->argc)
	{
		if(stricmp(*ppArg, "animdone") == 0)
		{
			i++;
			ppArg++;
			if(m_nState == PLAYERSTATE_DYING)
				SetState(PLAYERSTATE_DEAD);
		}
		else
		{
			i++;
			ppArg++;
		}
	}
}


CPlayerObj* FindPlayer(HCLIENT hClient)
{
	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);

	while(hObject)
	{
		CPlayerObj *pPlayer = GetPlayer(hObject);
		if(pPlayer && pPlayer->m_hClient == hClient)
			return pPlayer;

		hObject = g_pCharMgr->GetNext(CHAR_PLAYER);
	}

	return 0;
}


bool CPlayerObj::AddHealth(float fHealth)
{
	if(m_fHealth >= m_fMaxHealth)
		return false;

	m_fHealth += fHealth;
	if(m_fHealth > m_fMaxHealth)
		m_fHealth = m_fMaxHealth;
	return true;
}


bool CPlayerObj::AddBonusHealth(float fHealth)
{
	if(m_fHealth >= MAX_BONUSHEALTH)
		return false;

	m_fHealth += 100.0f;
	if(m_fHealth > MAX_BONUSHEALTH)
		m_fHealth = MAX_BONUSHEALTH;
	return true;
}


void CPlayerObj::HandleMultiplayerInit(HCLIENT hClient, HMESSAGEREAD hMessage)
{
	char *pName = g_pServerDE->ReadFromMessageString(hMessage);
	char *pTitle = g_pServerDE->ReadFromMessageString(hMessage);
	SetName(pName);
	SetTitle(pTitle);
	m_fColor = g_pServerDE->ReadFromMessageFloat(hMessage);
	m_fBrightness = g_pServerDE->ReadFromMessageFloat(hMessage);

	DBYTE nTeam = g_pServerDE->ReadFromMessageByte(hMessage);
	if(nTeam > 8)
		nTeam = 0;
	m_nTeam = nTeam;

	DDWORD dwFlags = g_pServerDE->GetObjectFlags(m_hObject);
	g_pServerDE->SetObjectFlags(m_hObject, dwFlags | FLAG_MODELTINT);

	DVector vColor;
	HueToColor(m_fColor, m_fBrightness, &vColor);
	g_pServerDE->SetObjectColor(m_hObject, vColor.x, vColor.y, vColor.z, 1.0f);
}


void CPlayerObj::HandleInitVars(HCLIENT hClient, HMESSAGEREAD hMessage)
{
	g_pServerDE->ReadFromMessageByte(hMessage);
}


void CPlayerObj::HandleSinglePlayerInit(HCLIENT hClient, HMESSAGEREAD hMessage)
{
	SetName(g_CharacterNames[m_nCharacter]);
	SetTitle(g_CharacterTitles[m_nCharacter]);
}


void CPlayerObj::InitContainers()
{
	m_pContainers->Init(m_hObject);
	m_dwChanges &= ~0x48;
	m_dwChanges |= 0x80;
}


bool CPlayerObj::IsOutside(CharList *pList)
{
	D_WORD nCode;
	CharNode *pNode = pList->m_pHead;
	while(pNode)
	{
		if(!g_pServerDE->GetContainerCode(pNode->m_hObject, &nCode))
			return false;
		if(nCode < FIRST_OTHER_CODE)
			return false;
		pNode = pNode->m_pNext;
		if(!pNode)
			break;
	}
	return true;
}


inline CNodeVolume*	GetNode(HOBJECT hObject)	{return CNodeVolume::FromHandle(hObject);}


void CPlayerObj::UpdateNodeVolume()
{
	for(CharNode *pNode=m_pContainers->m_Current.m_pHead; pNode; pNode=pNode->m_pNext)
	{
		CNodeVolume *pVolume = GetNode(pNode->m_hObject);
		if(pVolume)
		{
			m_hNodeVolume = pVolume->m_hObject;
			return;
		}
	}
}


CNodeVolume* CPlayerObj::GetNodeVolume()
{
	if(!m_hNodeVolume)
		return 0;
	return GetNode(m_hNodeVolume);
}


void CPlayerObj::AddBlend(float fDamage)
{
	if(g_pServerShell->m_GameInfo.m_nType == GAMETYPE_SINGLEPLAYER)
		SendBlend(fDamage);
	else
		m_fBlend += fDamage;
}


inline float Clamp(float fValue, float fMin, float fMax)
{
	if(fValue < fMin)
		return fMin;
	if(fValue > fMax)
		return fMax;
	return fValue;
}


inline float GetBlend(float fDamage)
{
	if(fDamage < 10.0f)
		return fDamage * 6.3f;
	return fDamage * 1.92f + 63.0f;
}


void CPlayerObj::SendBlend(float fDamage)
{
	if(fDamage < 0.0f)
		fDamage = 0.0f;
	else if(fDamage > 100.0f)
		fDamage = 100.0f;
	fDamage = fDamage < 10.0f ? fDamage * 6.3f : fDamage * 1.92f + 63.0f;
	DBYTE nBlend = (DBYTE)fDamage;
	if(nBlend < 1)
		nBlend = 1;

	HCLIENT hClient = m_hClient;
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_BLEND_DAMAGE);
	g_pServerDE->WriteToMessageByte(hWrite, nBlend);
	g_pServerDE->EndMessage(hWrite);
}


void CPlayerObj::UpdateFrame()
{
	if(m_fBlend > 0.0f)
	{
		float fTime = g_pServerDE->GetTime();
		if(fTime >= m_fNextBlend)
		{
			SendBlend(m_fBlend);
			m_fBlend = 0.0f;
			m_fNextBlend = fTime + m_fBlendInterval;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::BestStart   [0x100f0d40]
//	PURPOSE:	The start that is far from the other players and from the last place
// ----------------------------------------------------------------------- //

PlayerStart* CPlayerObj::BestStart()
{
	PlayerStart *pStarts[MAX_STARTS];
	float fPlayers[MAX_STARTS];
	float fDists[MAX_STARTS];
	int nStarts = 0;
	int i;

	GetStarts(GAMETYPE_SINGLEPLAYER, pStarts, &nStarts, MAX_STARTS);
	if(!nStarts)
		return 0;

	DVector vStart, vPos;
	float fMaxPlayers = 0.0f;
	float fMinPlayers = 100000.0f;

	for(i=0; i < nStarts; i++)
	{
		HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
		int nPlayers = 0;
		float fTotal = 0.0f;
		g_pServerDE->GetObjectPos(pStarts[i]->m_hObject, &vStart);

		while(hObject)
		{
			CPlayerObj *pPlayer = GetPlayer(hObject);
			if(pPlayer->m_nState == PLAYERSTATE_ALIVE)
			{
				g_pServerDE->GetObjectPos(pPlayer->m_hObject, &vPos);
				VEC_SUB(vPos, vPos, vStart);
				nPlayers++;
				fTotal += VEC_MAG(vPos);
			}
			hObject = g_pCharMgr->GetNext(hObject, CHAR_PLAYER);
		}

		if(!nPlayers)
		{
			fPlayers[i] = 0.0f;
			fMaxPlayers = 1.0f;
			fMinPlayers = 0.0f;
		}
		else
		{
			float fAverage = fTotal / nPlayers;
			fPlayers[i] = fAverage;
			if(fAverage > fMaxPlayers)
				fMaxPlayers = fAverage;
			if(fAverage < fMinPlayers)
				fMinPlayers = fAverage;
		}
	}

	float fMin = 100000.0f;
	float fMax = 0.0f;
	g_pServerDE->GetObjectPos(m_hObject, &vStart);
	for(i=0; i < nStarts; i++)
	{
		g_pServerDE->GetObjectPos(pStarts[i]->m_hObject, &vPos);
		VEC_SUB(vPos, vStart, vPos);
		float fDist = VEC_MAG(vPos);
		fDists[i] = fDist;
		if(fDist < fMin)
			fMin = fDist;
		if(fDist > fMax)
			fMax = fDist;
	}

	fMaxPlayers -= fMinPlayers;
	float fRange = fMax - fMin;
	float fBest = 0.0f;
	int nBest = 0;
	for(i=0; i < nStarts; i++)
	{
		float fScore = (fDists[i] - fMin) / fRange + (fPlayers[i] - fMinPlayers) / fMaxPlayers;
		if(fScore > fBest)
		{
			fBest = fScore;
			nBest = i;
		}
	}

	return pStarts[nBest];
}


PlayerStart* CPlayerObj::NextStart()
{
	static int nLast;		// 0x1016869c

	PlayerStart *pStarts[MAX_STARTS];
	int nStarts = 0;

	GetStarts(GAMETYPE_SINGLEPLAYER, pStarts, &nStarts, MAX_STARTS);
	if(!nStarts)
		return 0;

	nLast++;
	if(nLast >= nStarts)
		nLast = 0;
	return pStarts[nLast];
}


PlayerStart* CPlayerObj::SelectStart()
{
	PlayerStart *pStart = 0;

	switch(g_pServerShell->m_GameInfo.m_nRespawnType)
	{
		case 0:		pStart = RandomStart();		break;
		case 1:		pStart = FarthestStart();	break;
		case 2:		pStart = HiddenStart();		break;
		case 3:		pStart = BestStart();		break;
		case 4:		pStart = NextStart();		break;
	}

	return pStart;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::KillInBox   [0x100f10c0]
//	PURPOSE:	Kill the characters that are in the place where the player starts
// ----------------------------------------------------------------------- //

void CPlayerObj::KillInBox(DVector *pPos, DVector *pMin, DVector *pMax)
{
	DVector vMin, vMax;
	VEC_ADD(vMin, *pMin, *pPos);
	VEC_ADD(vMax, *pMax, *pPos);

	HOBJECT hObject = g_pCharMgr->GetFirst(CHAR_PLAYER);
	while(hObject)
	{
		DVector vObj, vObjMin, vObjMax, vDimsMin, vDimsMax;
		g_pServerDE->GetObjectPos(hObject, &vObj);
		g_pServerDE->GetObjectDims(hObject, &vDimsMin, &vDimsMax);
		VEC_ADD(vObjMax, vObj, vDimsMax);
		VEC_ADD(vObjMin, vObj, vDimsMin);

		if(vMin.x <= vObjMax.x && vMin.y <= vObjMax.y && vMin.z <= vObjMax.z
			&& vObjMin.x <= vMax.x && vMax.y >= vObjMax.y && vMax.z >= vObjMax.z)
		{
			CBaseClass *pObject = CBaseClass::Get(hObject);
			DamageInfo damage(1000.0f, &g_vUp, pPos, m_hObject, m_hObject, 0x20, 1, false, 5);
			pObject->Unknown20(&damage);
		}

		hObject = g_pCharMgr->GetNext(CHAR_PLAYER);
	}
}


void CPlayerObj::Respawn(char *pStartName, int nUnused)
{
	PlayerStart *pStart = SelectStart();
	DVector vPos, vAngles;
	vAngles.x = vAngles.y = 0.0f;
	vPos.x = vPos.y = vPos.z = 0.0f;

	if(!pStart)
	{
		PrintAll("Error!! Could not find any multiplayer start points. Looking for a singleplayer start point.");
		if(!g_pServerShell->m_bServerApp)
			ConsolePrintf("Error!! Could not find any multiplayer start points. Looking for a singleplayer start point.\n");

		GameInfo *pInfo = &g_pServerShell->m_GameInfo;
		int nType = pInfo->m_nType;
		pInfo->m_nType = GAMETYPE_SINGLEPLAYER;
		pStart = FindStart(pStartName);
		pInfo->m_nType = nType;
	}

	if(pStart)
	{
		g_pServerDE->GetObjectPos(pStart->m_hObject, &vPos);
		vAngles = pStart->m_vAngles;
	}
	else
		PrintAll("Error!! Could not find any start points. Spawning at <0 0 0>.");

	m_pAnims->m_fUnknown0c = 0.0f;
	KillInBox(&vPos, &s_vMin, &s_vDims);
	SendAngles(vAngles.x, vAngles.y, 0.0f, true);
	g_pServerDE->TeleportObject(m_hObject, &vPos);
	SendDirection();
	g_pServerDE->SetObjectState(m_hObject, 0);
	g_pServerDE->SetObjectFlags(m_hObject, m_dwFlags);

	ObjectMessage msg(this);
	msg.WriteObject(m_hObject);
	msg.WriteByte(0x60);
	msg.WriteByte((DBYTE)g_pServerDE->GetClientID(m_hClient));
	msg.WriteCompPos(vPos);
	msg.SendToAll(MID_SFX);

	m_fHealth = m_fMaxHealth;
	SetState(PLAYERSTATE_ALIVE);

	GameInfo *pInfo = g_pServerShell->GetGameInfo();
	if(pInfo)
	{
		if(pInfo->m_Unknown3c & 0x001)
			GiveItem(0x27, 1, true);
		if(pInfo->m_Unknown3c & 0x002)
			GiveItem(0x29, 1, true);
		if(pInfo->m_Unknown3c & 0x004)
			GiveItem(0x28, 1, true);
		if(pInfo->m_Unknown3c & 0x008)
			GiveItem(0x2b, 1, true);
		if(pInfo->m_Unknown3c & 0x010)
			GiveItem(0x2a, 1, true);
		if(pInfo->m_Unknown3c & 0x020)
			GiveItem(0x2c, 1, true);
		if(pInfo->m_Unknown3c & 0x040)
			GiveItem(7, 1, true);
		if(pInfo->m_Unknown3c & 0x080)
			GiveItem(9, 1, true);
		if(pInfo->m_Unknown3c & 0x100)
			GiveItem(8, 1, true);
		if(pInfo->m_Unknown3c & 0x200)
			GiveItem(10, 1, true);
		if(pInfo->m_Unknown3c & 0x400)
		{
			if(m_nCharacter == 0)
				GiveItem(14, 1, true);
			else if(m_nCharacter == 1)
				GiveItem(13, 1, true);
			else if(m_nCharacter == 2)
				GiveItem(12, 1, true);
			else if(m_nCharacter == 3)
				GiveItem(11, 1, true);
		}
	}
}


void CPlayerObj::Respawn()
{
	Respawn(0, 0);
}


void CPlayerObj::LoadDefaults(char *pStartName, int nLoadType)
{
	PlayerStart *pStart = FindStart(pStartName);
	DVector vPos, vAngles;
	DRotation rRot;
	vAngles.x = vAngles.y = 0.0f;
	vPos.x = vPos.y = vPos.z = 0.0f;

	if(pStart)
	{
		g_pServerDE->GetObjectPos(pStart->m_hObject, &vPos);
		vAngles = pStart->m_vAngles;
	}
	else
		PrintAll("Error!!  Could not find start point %s!", pStartName);

	KillInBox(&vPos, &s_vMin, &s_vDims);
	SendAngles(vAngles.x, vAngles.y, 0.0f, true);
	g_pServerDE->SetupEuler(&rRot, vAngles.x, vAngles.y, 0.0f);
	g_pServerDE->SetObjectRotation(m_hObject, &rRot);
	g_pServerDE->TeleportObject(m_hObject, &vPos);
	SendDirection();
	g_pServerDE->SetObjectState(m_hObject, 0);
	g_pServerDE->SetObjectFlags(m_hObject, m_dwFlags);

	ObjectMessage msg(this);
	msg.WriteObject(m_hObject);
	msg.WriteByte(5);
	msg.SendToAll(MID_SFX);

	SetState(PLAYERSTATE_ALIVE);
	if(nLoadType == LOADTYPE_RESTORE)
		return;
}


void CPlayerObj::Reload()
{
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_PLAYER_RESPAWN);
	g_pServerDE->WriteToMessageByte(hWrite, 1);
	if(m_nNewState == 1)
		g_pServerDE->WriteToMessageByte(hWrite, 1);
	else
		g_pServerDE->WriteToMessageByte(hWrite, 5);
	g_pServerDE->EndMessage(hWrite);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::LoadSaved   [0x100f17e0]
//	PURPOSE:	Get the state of the player from the file of the saved game
// ----------------------------------------------------------------------- //

void CPlayerObj::LoadSaved(char *pSaveName, int nLoadType)
{
	m_nNewState = nLoadType;
	m_bInvulnerable = false;
	m_bGodMode = false;
	m_Unknown26c = 0.0f;
	g_pCharMgr->Add(m_hObject, CHAR_PLAYER);

	char *pLevel = g_pServerShell->m_Level;
	g_LevelStats.m_fEndTime = 0.0f;
	g_LevelStats.m_fDistance = 0.0f;

	if(nLoadType == 2 || nLoadType == 1)
	{
		if(nLoadType != 3)
			m_pSaveFile->Clear();

		CSaveWorldItem *pWorld = m_pSaveFile->AddWorld(pLevel);
		if(!pWorld)
			return;

		SaveStats(&pWorld->m_Stats[1]);
		pWorld->m_Stats[0].CopyPlayer(&pWorld->m_Stats[1]);
		pWorld->m_Stats[2].CopyPlayer(&pWorld->m_Stats[1]);
		CopyPathName(pWorld->m_World, pLevel);
		CopyPathName(m_pSaveFile->m_Info.m_LastWorld, pLevel);
		m_pSaveFile->Save(pSaveName, g_pServerShell->m_PlayerName, pLevel, nLoadType);
	}
	else if(nLoadType == 4 || nLoadType == 6 || nLoadType == 3)
	{
		m_nNewState = nLoadType;
		LoadGame(pSaveName, g_pServerShell->m_PlayerName, nLoadType);
	}
	else if(nLoadType == 5)
	{
		m_nNewState = nLoadType;
		LoadGame("__LastSave", g_pServerShell->m_PlayerName, nLoadType);
	}

	if(nLoadType == 4 || nLoadType == 5 || nLoadType == 3)
		g_LevelStats.m_nStartScore = m_Unknown254;

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(m_hClient, MID_SYNC_TIME);
	if(m_nNewState == LOADTYPE_RESTORE)
		g_pServerDE->WriteToMessageFloat(hWrite, g_LevelStats.m_fEndTime);
	else
		g_pServerDE->WriteToMessageFloat(hWrite, 0.0f);
	g_pServerDE->EndMessage(hWrite);

	LoadCharacter(false);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::SaveLevel   [0x100f1cf0]
//	PURPOSE:	Put the state of the player in the file of the saved game
// ----------------------------------------------------------------------- //

bool CPlayerObj::SaveLevel(char *pSaveName, char *pLevel, char *pPlayerName, int nLoadType)
{
	SaveFile *pFile = m_pSaveFile;
	char *pLast = pFile->m_Info.m_LastWorld;
	CSaveWorldItem *pWorld;

	if(nLoadType == 4 || nLoadType == 3)
	{
		pWorld = pFile->m_Worlds.Find(pLast);
		if(!pWorld)
			return false;

		PlayerStats *pStats = &pWorld->m_Stats[2];
		SaveStats(pStats);
		pWorld->m_Stats[0].CopyPlayer(pStats);

		pWorld = m_pSaveFile->AddWorld(pLevel);
		if(!pWorld)
			return false;

		if(g_LevelStats.m_nRealm == 4)
		{
			pStats = &pWorld->m_Stats[2];
			SetFullStats(pStats);
			pWorld->m_Stats[1].CopyPlayer(pStats);
			pWorld->m_Stats[0].CopyPlayer(pStats);
		}
		else if(nLoadType == 3)
		{
			SetFirstStats(&pWorld->m_Stats[2]);
			pWorld->m_Stats[1].CopyPlayer(&pWorld->m_Stats[2]);
			pWorld->m_Stats[0].CopyPlayer(&pWorld->m_Stats[1]);
		}
		else
		{
			pWorld->m_Stats[1].CopyPlayer(pStats);
			pWorld->m_Stats[0].CopyPlayer(pStats);
			pWorld->m_Stats[2].CopyPlayer(pStats);
		}
	}
	else if(nLoadType == 0)
	{
		pWorld = pFile->m_Worlds.Find(pLevel);
		if(!pWorld)
			return false;
		SaveStats(&pWorld->m_Stats[0]);
	}
	else if(nLoadType == 1)
		return false;

	return m_pSaveFile->Save(pSaveName, pPlayerName, pLevel, nLoadType);
}


bool CPlayerObj::LoadGame(char *pSaveName, char *pPlayerName, int nLoadType)
{
	char *pLevel = g_pServerShell->m_Level;

	m_pSaveFile->~SaveFile();
	if(!m_pSaveFile->Load(pSaveName, pPlayerName, (int)pLevel, nLoadType))
		return false;

	CSaveWorldItem *pWorld = m_pSaveFile->m_Worlds.Find(pLevel);
	if(!pWorld)
		return false;

	if(nLoadType == LOADTYPE_RESTORE)
	{
		LoadStats(&pWorld->m_Stats[0]);
		g_LevelStats.LevelStats::Copy(&pWorld->m_Stats[0]);
	}
	else if(nLoadType == 4 || nLoadType == 2 || nLoadType == 5)
		LoadStats(&pWorld->m_Stats[1]);
	else if(nLoadType == 3)
	{
		m_Unknown268 = pWorld->m_Stats[2].GetStartTime();
		LoadStats(&pWorld->m_Stats[1]);
		g_LevelStats.m_nArmor = pWorld->m_Stats[1].m_nArmor;
		g_LevelStats.m_Unknown190 = pWorld->m_Stats[1].m_Unknown190;
		g_LevelStats.m_nStartScore = pWorld->m_Stats[1].m_nStartScore;
		g_LevelStats.m_nEndScore = pWorld->m_Stats[1].m_nEndScore;
		g_LevelStats.m_nPlayerKills = 0;
		g_LevelStats.m_nFoundItems = 0;
		g_LevelStats.m_nFoundSecrets = 0;
		g_LevelStats.m_nShotsFired = 0;
		g_LevelStats.m_nShotsHit = 0;
		g_LevelStats.m_nDeaths = 0;
		g_LevelStats.m_fDistance = 0.0f;
	}

	SetTimes(pWorld, nLoadType);
	return true;
}


void CPlayerObj::SetTimes(CSaveWorldItem *pWorld, int nLoadType)
{
	switch(nLoadType)
	{
		case 1:
		case 2:
		case 7:
			m_Unknown26c = m_Unknown274 = m_Unknown268 = 0.0f;
			break;

		case 5:
			m_Unknown268 = m_Unknown274 = Val(pWorld->m_Stats[1].m_fStartTime);
			m_Unknown26c = 0.0f;
			break;

		case 3:
		case 4:
			m_Unknown268 = m_Unknown274 = Val(pWorld->m_Stats[1].m_fStartTime);
			m_Unknown26c = 0.0f;
			break;

		case 6:
			m_Unknown268 = m_Unknown274 = Val(pWorld->m_Stats[1].m_fStartTime);
			m_Unknown26c = Val(pWorld->m_Stats[0].m_fEndTime);
			break;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::LoadCharacter   [0x100f2090]
//	PURPOSE:	Set the model and the skin of the character
// ----------------------------------------------------------------------- //

void CPlayerObj::LoadCharacter(bool bLocal)
{
	char *pModel = 0;
	char *pTorso = 0;
	char *pSkin = 0;

	switch(m_nCharacter)
	{
		case 0:
			pModel = "models/player/starbearer/pablo.abc";
			pSkin = "skins/player/starbearer/pablo_m.dtx";
			pTorso = "models/player/starbearer/pablo_torso.abc";
			if(!g_pServerShell->IsMultiplayer())
				pSkin = "skins/player/starbearer/pablo.dtx";
			m_pGibInfo = g_ModelMgr.AddKnown(10);
			break;

		case 1:
			pModel = "models/player/beastking/patrick.abc";
			pSkin = "skins/player/beastking/patrick_m.dtx";
			pTorso = "models/player/beastking/patrick_torso.abc";
			if(!g_pServerShell->IsMultiplayer())
				pSkin = "skins/player/beastking/patrick.dtx";
			m_pGibInfo = g_ModelMgr.AddKnown(11);
			break;

		case 2:
			pModel = "models/player/celestial/andy.abc";
			pSkin = "skins/player/celestial/andy_m.dtx";
			pTorso = "models/player/celestial/andy_torso.abc";
			if(!g_pServerShell->IsMultiplayer())
				pSkin = "skins/player/celestial/andy.dtx";
			m_pGibInfo = g_ModelMgr.AddKnown(12);
			break;

		case 3:
			pModel = "models/player/demon/gabe.abc";
			pSkin = "skins/player/demon/gabe_m.dtx";
			pTorso = "models/player/demon/gabe_torso.abc";
			if(!g_pServerShell->IsMultiplayer())
				pSkin = "skins/player/demon/gabe.dtx";
			m_pGibInfo = g_ModelMgr.AddKnown(13);
			break;
	}

	SetModelFiles(m_hObject, pModel, pSkin, 0);
	m_dwChanges |= 1;
	m_pAnims->Load(m_hObject, m_nCharacter, ANIMPART_BODY);

	// The torso is an object for a moment only, to find its animations.
	ObjectCreate create;
	create.m_pStruct->m_ObjectType = OT_MODEL;
	create.SetFilename(pTorso);
	create.SetSkinName(pSkin);
	*create.m_pFlags = 0;

	CBaseClass *pObject = CBaseClass::Create(&create);
	if(pObject)
	{
		m_pAnims->Load(pObject->m_hObject, m_nCharacter, ANIMPART_TORSO);
		g_pServerDE->RemoveObject(pObject->m_hObject);
	}
	else
		m_pAnims->Load(pObject->m_hObject, m_nCharacter, ANIMPART_TORSO);

	m_pAnims->PlayBody(this, ANIM_STAND, true, true);
	m_pAnims->PlayTorso(this, ANIM_STAND, true, true, false);

	if(bLocal == true)
		g_MultiMgr.SendCharacter(0, this);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::UpdateArmor   [0x100f22e0]
//	PURPOSE:	Set what the parts of the armor give
// ----------------------------------------------------------------------- //

void CPlayerObj::UpdateArmor(DDWORD dwOld)
{
	DBYTE bGauntlets = HasArmor(0x27);
	DBYTE bBoots = HasArmor(0x28);
	DBYTE bBelt = HasArmor(0x29);
	DBYTE bOldArmor2a = HasPart(dwOld, 29);
	DBYTE bArmor2a = HasArmor(0x2a);
	DBYTE bOldArmor2c = HasPart(dwOld, 31);
	DBYTE bArmor2c = HasArmor(0x2c);

	float fHealth = 0.0f;
	if(!HasPart(dwOld, 28) && !HasPart(dwOld, 27) && !HasPart(dwOld, 26) && (bBelt || bBoots || bGauntlets))
		fHealth = 100.0f;
	if(!bOldArmor2a && bArmor2a)
		fHealth = 200.0f;
	if(!bOldArmor2c && bArmor2c)
		fHealth = 250.0f;

	float fMax = MAX_HEALTH;
	if(m_dwArmor)
		fMax = 100.0f;
	if(bArmor2a == true)
		fMax = 200.0f;
	if(bArmor2c == true)
		fMax = 250.0f;
	m_fMaxHealth = fMax;

	if(fHealth > m_fHealth)
		m_fHealth = fHealth;

	if(bGauntlets == true)
	{
		if(m_nCharacter == 0)
			GiveItem(5, 1, true);
		else if(m_nCharacter == 1)
			GiveItem(3, 1, true);
		else if(m_nCharacter == 2)
			GiveItem(6, 1, true);
		else if(m_nCharacter == 3)
			GiveItem(4, 1, true);
	}

	if(bBoots == true)
	{
		if(m_fJumpVel != g_fElderJumpVel)
		{
			m_fJumpVel = 479.5f;
			m_dwChanges |= MOVECHANGE;
		}
	}
	else
	{
		if(m_fJumpVel != g_fAvatarJumpVel)
		{
			m_fJumpVel = 339.0f;
			m_dwChanges |= MOVECHANGE;
		}
	}

	if(bBelt == true)
	{
		if(m_fRunVel != g_fElderRunVel || m_fWalkVel != g_fElderWalkVel)
		{
			m_fRunVel = g_fElderRunVel;
			m_fWalkVel = g_fElderWalkVel;
			m_dwChanges |= MOVECHANGE;
		}
	}
	else
	{
		if(m_fRunVel != g_fAvatarRunVel || m_fWalkVel != g_fAvatarWalkVel)
		{
			m_fRunVel = g_fAvatarRunVel;
			m_fWalkVel = g_fAvatarWalkVel;
			m_dwChanges |= MOVECHANGE;
		}
	}
}


void CPlayerObj::GiveArmor(int nID)
{
	if(nID > 0x26 && nID < 0x2d)
	{
		DDWORD dwOld = m_dwArmor;
		switch(nID)
		{
			case 0x27:	m_dwArmor |= ARMOR_27;	break;
			case 0x28:	m_dwArmor |= ARMOR_28;	break;
			case 0x29:	m_dwArmor |= ARMOR_29;	break;
			case 0x2a:	m_dwArmor |= ARMOR_2A;	break;
			case 0x2b:	m_dwArmor |= ARMOR_2B;	break;
			case 0x2c:	m_dwArmor |= ARMOR_2C;	break;
		}
		UpdateArmor(dwOld);
	}
}


DBYTE CPlayerObj::HasArmor(int nID)
{
	if(nID > 0x26 && nID < 0x2d)
	{
		switch(nID)
		{
			case 0x27:	return (DBYTE)((m_dwArmor >> 26) & 1);
			case 0x28:	return (DBYTE)((m_dwArmor >> 27) & 1);
			case 0x29:	return (DBYTE)((m_dwArmor >> 28) & 1);
			case 0x2a:	return (DBYTE)((m_dwArmor >> 29) & 1);
			case 0x2b:	return (DBYTE)((m_dwArmor >> 30) & 1);
			case 0x2c:	return (DBYTE)((m_dwArmor >> 31) & 1);
		}
	}
	return 0;
}


void CPlayerObj::RemoveArmor(int nID)
{
	if(nID > 0x26 && nID < 0x2d)
	{
		DDWORD dwOld = m_dwArmor;
		switch(nID)
		{
			case 0x27:	m_dwArmor &= ~ARMOR_27;	break;
			case 0x28:	m_dwArmor &= ~ARMOR_28;	break;
			case 0x29:	m_dwArmor &= ~ARMOR_29;	break;
			case 0x2a:	m_dwArmor &= ~ARMOR_2A;	break;
			case 0x2b:	m_dwArmor &= ~ARMOR_2B;	break;
			case 0x2c:	m_dwArmor &= ~ARMOR_2C;	break;
		}
		UpdateArmor(dwOld);
	}
}


// What the user flags of the player tell the clients.
struct PlayerFlags
{
	unsigned int	m_nPitch : 8;
	unsigned int	m_nYaw : 8;
	unsigned int	m_nOther : 16;
};

void CPlayerObj::PackPitch(float fPitch, DDWORD *pFlags)
{
	int nPitch;
	if(fPitch < 0.0f)
		nPitch = (int)(fPitch * 80.850708f);
	else
		nPitch = (int)(fPitch * 80.850708f);
	((PlayerFlags*)pFlags)->m_nPitch = (DBYTE)nPitch;
}


void CPlayerObj::PackYaw(float fYaw, DDWORD *pFlags)
{
	fYaw += MATH_PI;
	if(fYaw > MATH_CIRCLE)
		fYaw -= (float)floor(fYaw * (1.0f / MATH_CIRCLE)) * MATH_CIRCLE;
	else if(fYaw < 0.0f)
		fYaw -= ((float)floor(fYaw * (1.0f / MATH_CIRCLE)) - 1.0f) * MATH_CIRCLE;

	DBYTE nYaw = (DBYTE)(int)(fYaw * 40.5845108f);
	*pFlags = (*pFlags & 0xffff00ff) | (nYaw << 8);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::UpdateArmorEffects   [0x100f2840]
//	PURPOSE:	Put the weapon, the armor and the direction in the user flags
// ----------------------------------------------------------------------- //

void CPlayerObj::UpdateArmorEffects()
{
	DBYTE nWeapon = 0;

	if(!m_pWeapon)
		nWeapon = 0;
	else
	{
		switch(m_pWeapon->GetID())
		{
			case 2:		nWeapon = 0;	break;
			case 3:		nWeapon = 1;	break;
			case 4:		nWeapon = 2;	break;
			case 5:		nWeapon = 3;	break;
			case 6:		nWeapon = 4;	break;
			case 7:		nWeapon = 5;	break;
			case 8:		nWeapon = 6;	break;
			case 9:		nWeapon = 7;	break;
			case 10:	nWeapon = 8;	break;
			case 11:	nWeapon = 9;	break;
			case 12:	nWeapon = 10;	break;
			case 13:	nWeapon = 11;	break;
			case 14:	nWeapon = 12;	break;
		}
	}

	DDWORD dwArmor = m_dwArmor | (nWeapon << 22);
	DDWORD dwFlags = (g_pServerDE->GetObjectUserFlags(m_hObject) & 0x3fffff) | dwArmor;
	PackPitch(m_fPitch, &dwFlags);
	PackYaw(m_fYaw, &dwFlags);
	if(m_dwMoveFlags & MOVE_ATTACK)
		dwFlags |= 0x100000;
	else
		dwFlags &= ~0x100000;
	SetUserFlags(m_hObject, dwFlags);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::HandlePosition   [0x100f2990]
//	PURPOSE:	The client moves the player. Damage a player that fell far
// ----------------------------------------------------------------------- //

void CPlayerObj::HandlePosition(HMESSAGEREAD hMessage)
{
	DVector vPos, vVel, vOld, vNow;

	DBYTE nIndex = g_pServerDE->ReadFromMessageByte(hMessage);
	g_pServerDE->ReadFromMessageVector(hMessage, &vPos);
	vVel.x = (float)(short)g_pServerDE->ReadFromMessageWord(hMessage);
	vVel.y = (float)(short)g_pServerDE->ReadFromMessageWord(hMessage);
	vVel.z = (float)(short)g_pServerDE->ReadFromMessageWord(hMessage);
	DBYTE nFlags = g_pServerDE->ReadFromMessageByte(hMessage);

	if(m_nPosIndex != nIndex)
		return;

	DDWORD dwFlags = g_pServerDE->GetObjectFlags(m_hObject);
	if(nFlags & 0x01)
		dwFlags |= 0x2000;
	else
		dwFlags &= ~0x2000;
	if(nFlags & 0x02)
		dwFlags |= FLAG_GOTHRUWORLD;
	else
		dwFlags &= ~FLAG_GOTHRUWORLD;
	g_pServerDE->SetObjectFlags(m_hObject, dwFlags);

	if((nFlags & 0x10) && !m_bCrouch)
	{
		g_pServerDE->SetObjectDims(m_hObject, &s_vMin, &s_vDuckDims);
		m_bCrouch = true;
	}
	else if(!(nFlags & 0x10) && m_bCrouch == true)
	{
		g_pServerDE->SetObjectDims(m_hObject, &s_vMin, &s_vDims);
		m_bCrouch = false;
	}

	bool bOldSlide = m_bSlide;
	m_bSlide = (nFlags >> 5) & 1;
	UpdateSlide();

	g_pServerDE->Physics()->SetVelocity(m_hObject, &vVel);
	g_pServerDE->GetObjectPos(m_hObject, &vOld);
	nFlags &= 0x08;
	if(nFlags)
		g_pServerDE->Physics()->MoveObject(m_hObject, &vPos, 1);
	else
		g_pServerDE->Physics()->MoveObject(m_hObject, &vPos, 0);

	DVector vMove;
	VEC_SUB(vMove, vPos, vOld);
	g_LevelStats.m_fDistance += VEC_MAG(vMove);

	if(!bOldSlide)
	{
		if(m_bSlide == true && !nFlags)
		{
			g_pServerDE->GetObjectPos(m_hObject, &vNow);
			float fFall = m_vStartPos.y - vNow.y - 510.0f;
			if(fFall > 0.0f)
			{
				float fDamage = fFall * 0.162760422f;
				if(fDamage > 0.0f)
				{
					if(HasArmor(0x28) == true)
						fDamage *= 0.5f;

					DamageInfo damage(fDamage, &g_vUp, &vNow, 0, m_hObject, 0x1000, 1, false, 1);
					Unknown20(&damage);
					DebugPrintf("Fall did %f.2 points of damage", fDamage);
				}
			}
		}
	}
	else if(bOldSlide == true && !m_bSlide)
	{
		VEC_COPY(m_vStartPos, vOld);
	}

	VEC_COPY(m_vStartVel, vVel);

	DVector vNow2, vMove2;
	g_pServerDE->GetObjectPos(m_hObject, &vNow2);
	VEC_SUB(vMove2, vPos, vNow2);
	float fDist = VEC_MAG(vMove2);
	if(fDist > 0.001f)
	{
		if(!(g_pServerDE->GetObjectUserFlags(m_hObject) & 1) && fDist >= 256.0f)
		{
			DebugPrintf("Client/Server disparity %f.", fDist);
			SendDirection();
		}
	}
}


void CPlayerObj::HandleFlags(HMESSAGEREAD hMessage)
{
	DBYTE nFlags = g_pServerDE->ReadFromMessageByte(hMessage);

	DDWORD dwFlags = g_pServerDE->GetObjectFlags(m_hObject);
	if(nFlags & 0x01)
		dwFlags |= 0x2000;
	else
		dwFlags &= ~0x2000;
	if(nFlags & 0x02)
		dwFlags |= 0x200000;
	else
		dwFlags &= ~0x200000;
	g_pServerDE->SetObjectFlags(m_hObject, dwFlags);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::HandleUseAction   [0x100f2e00]
//	PURPOSE:	The player uses the object that is in front
// ----------------------------------------------------------------------- //

void CPlayerObj::HandleUseAction(HMESSAGEREAD hMessage)
{
	DVector vPos, vForward, vEnd;
	Rotation rRot;

	g_pServerDE->ReadFromMessageVector(hMessage, &vPos);
	g_pServerDE->ReadFromMessageRotation(hMessage, &rRot);
	rRot.GetForward(&vForward);
	VEC_ADDSCALED(vEnd, vPos, vForward, 150.0f);

	TraceInfo trace;
	trace.Trace(vPos, vEnd, INTERSECT_OBJECTS | INTERSECT_HPOLY, TraceFilterObject, m_hObject, 0x6003);

	HOBJECT hObject = trace.m_hObject;
	if(hObject)
	{
		CBaseClass *pObject = CBaseClass::FromHandle(hObject);
		if(pObject)
			pObject->Unknown18((DDWORD)this);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::SendDirection   [0x100f3130]
//	PURPOSE:	Force the client to put the player where the server has it
// ----------------------------------------------------------------------- //

void CPlayerObj::SendDirection()
{
	ServerDE *pServerDE = g_pServerDE;
	if(!pServerDE)
		return;

	DVector vPos;
	pServerDE->GetObjectPos(m_hObject, &vPos);
	m_nPosIndex++;
	HMESSAGEWRITE hWrite = pServerDE->StartMessage(m_hClient, MID_PLAYER_SERVER_FORCE_POS);
	pServerDE->WriteToMessageByte(hWrite, m_nPosIndex);
	pServerDE->WriteToMessageVector(hWrite, &vPos);
	pServerDE->EndMessage(hWrite);

	ServerAppPrintf(1, "Sent MID_PLAYER_SERVER_FORCE_POS to client id #%d, position (%.2f, %.2f, %.2f)\n",
		g_pServerDE->GetClientID(m_hClient), vPos.x, vPos.y, vPos.z);

	g_pServerDE->SetVelocity(m_hObject, &g_vZero);
	g_pServerDE->SetAcceleration(m_hObject, &g_vZero);
	g_pServerDE->GetObjectPos(m_hObject, &m_vStartPos);
	g_pPhysicsLT->GetVelocity(m_hObject, &m_vStartVel);
}


void CPlayerObj::Unknown_100f3250()
{
	DDWORD dwFlags = g_pServerDE->GetObjectUserFlags(m_hObject);
	if(m_dwMoveFlags & 0x02)
		dwFlags |= 0x80000;
	else
		dwFlags &= ~0x80000;
	g_pServerDE->SetObjectUserFlags(m_hObject, dwFlags);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::UpdateLiquid   [0x100f32a0]
//	PURPOSE:	Find the liquid that the player is in
// ----------------------------------------------------------------------- //

void CPlayerObj::UpdateLiquid()
{
	m_nLastLiquidLevel = m_nLiquidLevel;
	m_nLiquid = 0;

	CharNode *pNode = m_pContainers->m_Current.m_pHead;
	while(pNode)
	{
		HOBJECT hContainer = pNode->m_hObject;
		if(hContainer)
		{
			D_WORD nWord;
			g_pServerDE->GetContainerCode(hContainer, &nWord);
			int nCode = nWord;
			if((g_pServerDE->GetObjectUserFlags(hContainer) & 2) && nCode > 0 && nCode <= 15)
			{
				m_nLiquid = nCode;
				g_pServerDE->GetObjectPos(m_hObject, &m_vStartPos);
				m_nLiquidLevel = GetLiquidLevel(hContainer);
				return;
			}
			if(nCode == 0x17)
				g_pServerDE->GetObjectPos(m_hObject, &m_vStartPos);
		}
		pNode = pNode->m_pNext;
	}
}


void CPlayerObj::Unknown_100f3370()
{
	if(m_pContainers)
	{
		m_pContainers->m_Entered.Copy(&m_pContainers->m_Current);
		UpdateLiquid();
		m_dwChanges |= 0x80;
	}
}


void CPlayerObj::Unknown_100f33e0()
{
	if(m_hObject)
	{
		m_pContainers->Update(0);
		UpdateLiquid();
	}
}


// It has no effect.
void CPlayerObj::RemoveHealth(float fHealth)
{
	if(fHealth >= 0.0f)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::GiveItem   [0x100f3440]
//	PURPOSE:	Give an item to the player. False if the player cannot use it
// ----------------------------------------------------------------------- //

bool CPlayerObj::GiveItem(int nID, int nCount, bool bSend)
{
	InventoryNode *pNode = m_pInventory->Find(nID);

	if(nID > 1 && nID < 0x0f)
	{
		bool bAdded = false;

		if(nID != 2 && !HasArmor(0x27))
			return false;

		WeaponType *pType = m_Weapons[nID - 2]->m_pType;
		if(pType->m_Unknown08 != m_nCharacter && !pType->m_Unknown0c)
			return false;

		if(!pNode)
		{
			((Inventory*)m_pInventory)->Add(nID, nCount);
			bAdded = true;
		}

		bool bAmmo = false;
		if(pType->m_Unknownc4)
			bAmmo = GiveItem(pType->m_nAmmo, pType->m_Unknownc4, true);

		if(bSend == true)
		{
			HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(m_hClient, MID_WEAPON_PICKUP);
			g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)nID);
			g_pServerDE->EndMessage(hWrite);
		}

		return bAdded || bAmmo;
	}
	else if(nID > 0x10 && nID < 0x15)
	{
		if(!HasArmor(0x27))
			return false;

		bool bAdded = false;
		int nMax = 100;
		for(int i=0x27; i < 0x2d; i++)
		{
			if(HasArmor(i))
				nMax += 100;
		}

		int nHave = m_pInventory->GetCount(nID);
		if(nHave < nMax)
		{
			nHave += nCount;
			if(nHave > nMax)
				nCount += nMax - nHave;
			((Inventory*)m_pInventory)->Add(nID, nCount);
			bAdded = true;
		}
		return bAdded;
	}
	else if(nID > 0x26 && nID < 0x2d)
	{
		GiveArmor(nID);
		return true;
	}
	else if(nID > 0x16 && nID < 0x2e)
	{
		if(nID == 0x17)
			return AddHealth((float)nCount);

		if(nID == 0x21)
		{
			int nHave = m_pInventory->GetCount(nID);
			if((float)(nHave + nCount) > MAX_PURIFIERS)
				nCount = (int)(MAX_PURIFIERS - nHave);
		}
		((Inventory*)m_pInventory)->Add(nID, nCount);
		return true;
	}

	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::DropWeapon   [0x100f3660]
//	PURPOSE:	Leave the weapon as an item, for 10 seconds
// ----------------------------------------------------------------------- //

bool CPlayerObj::DropWeapon(int nID)
{
	ObjectCreate create;
	pickupItem_t *pItem;

	switch(nID)
	{
		case 9:		pItem = zeroCannonItem_t::Create(&create);		break;
		case 8:		pItem = magmaCannonItem_t::Create(&create);		break;
		case 7:		pItem = scourgeItem_t::Create(&create);			break;
		case 10:	pItem = windbladeItem_t::Create(&create);		break;
		case 11:
		case 12:
		case 13:
		case 14:	pItem = ultimateWeaponItem_t::Create(&create);	break;
		default:	return false;
	}

	if(!pItem)
		return false;

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	g_pServerDE->SetObjectPos(pItem->m_hObject, &vPos);
	pItem->SetLifetime(10.0f);
	pItem->m_bRespawn = false;
	return true;
}


void CPlayerObj::HandleInvUse(int nItem, DVector vPos, DRotation rRot)
{
	if(m_pInventory->Find(nItem) && !Unknown24())
	{
		ItemUseFn pUse = g_ItemUseFns[nItem];
		if(pUse)
		{
			m_pInventory->RemoveAndSend(nItem);
			pUse(m_hObject, this, vPos, rRot);
		}
		else
			ConsolePrintf("Instant Item \"???\" doesn't have a use() function");
	}
}


bool CPlayerObj::CanTakeItem(pickupItem_t *pItem)
{
	if(pItem && pItem->m_pType)
	{
		int nID = pItem->m_pType->m_nID;
		InventoryNode *pNode = m_pInventory->Find(nID);

		if(nID > 0x10 && nID < 0x15)
		{
			if(!pNode || pNode->m_nCount <= 0)
				return true;
		}
		else if(nID > 2 && nID < 0x0f)
			return pNode ? false : true;
		else if(nID > 0x26 && nID < 0x2d)
			return HasArmor(nID) == true ? false : true;
	}
	return false;
}


void CPlayerObj::DamageTouch()
{
	DamageInfo damage;
	damage.m_fDamage = 25.0f;
	Unknown20(&damage);
}


void CPlayerObj::DamageRing()
{
	DamageInfo damage;
	damage.m_fDamage = 35.0f;
	Unknown20(&damage);
}


void CPlayerObj::PlayVoice(char *pName)
{
	SoundInfo sound;
	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	sound.PlayClientLocal(m_hObject, pName, &vPos, 2, SOUNDRADIUS_LARGE, 0);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::Unknown20   [0x100f3bc0]
//	PURPOSE:	Damage the player
// ----------------------------------------------------------------------- //

void CPlayerObj::Unknown20(DamageInfo *pDamage)
{
	if(pDamage->m_bKillInvulnerable == true)
	{
		if(m_bGodMode == true)
			return;
	}
	else if(m_bInvulnerable == true || m_bGodMode == true)
		return;

	// A player cannot hurt the own team.
	if(g_pServerShell->m_GameInfo.m_nTeams == 1)
	{
		HOBJECT hAttacker = pDamage->m_hAttacker;
		if(hAttacker == m_hObject)
			return;
		if(hAttacker)
		{
			CPlayerObj *pAttacker = GetPlayer(hAttacker);
			if(pAttacker && pAttacker->m_nTeam == m_nTeam)
				return;
		}
	}

	if(m_nState == PLAYERSTATE_ALIVE)
	{
		if(g_pServerShell->IsMultiplayer())
			SendHit(pDamage);

		m_fHealth -= pDamage->m_fDamage;
		if(!(g_pServerDE->GetTime() < m_fNextPain) && !(m_fHealth < 1.0f))
		{
			char *pName;
			if(pDamage->m_nType & 2)
				pName = g_CharacterSounds[m_nCharacter].m_PainWater[0];
			else
				pName = g_CharacterSounds[m_nCharacter].m_Pain[RandomInt(0, 2)];
			m_fNextPain = g_pServerDE->GetTime() + 1.0f;
			PlayVoice(pName);
		}
		AddBlend(pDamage->m_fDamage);
	}

	if(m_fHealth < 1.0f && m_nState == PLAYERSTATE_ALIVE)
	{
		m_fHealth = 0.0f;
		PlayVoice(g_CharacterSounds[m_nCharacter].m_Death[RandomInt(0, 2)]);

		bool bGib = false;
		if(pDamage->m_fDamage > m_fGibDamage && RandomInt(0, 99) < 50)
		{
			SetState(PLAYERSTATE_DYING);
			bGib = true;

			DVector vPos;
			g_pServerDE->GetObjectPos(m_hObject, &vPos);
			HMESSAGEWRITE hWrite = g_pServerDE->StartInstantSpecialEffectMessage(&vPos);
			g_pServerDE->WriteToMessageByte(hWrite, 0x5f);
			DBYTE nClient = (DBYTE)g_pServerDE->GetClientID(m_hClient);
			g_pServerDE->WriteToMessageByte(hWrite, nClient);
			g_pServerDE->EndMessage(hWrite);
			g_pServerDE->SetObjectFlags(m_hObject, g_pServerDE->GetObjectFlags(m_hObject) & ~FLAG_VISIBLE);
		}
		else if(m_nState == PLAYERSTATE_ALIVE)
			SetState(PLAYERSTATE_DYING);

		if(g_pServerShell->IsMultiplayer())
		{
			CPlayerObj *pKiller = GetPlayer(pDamage->m_hAttacker);
			if(pKiller)
			{
				bool bLowest = false;
				bool bHighest = false;
				int nPoints = g_MultiMgr.GetPoints(pKiller, this, &bHighest, &bLowest);
				if(g_pServerShell->m_GameInfo.m_nType == GAMETYPE_CONQUER)
				{
					if(bLowest == true)
						pDamage->m_Unknown30 = 8;
					else if(bHighest == true)
						pDamage->m_Unknown30 = 7;
				}
				pKiller->m_nScore += nPoints;
				g_MultiMgr.SendFrag(pKiller->m_hClient, nPoints);
				g_MultiMgr.CheckScore(pKiller);
			}
		}

		SendDeath(pDamage, bGib);

		if(g_pServerShell->IsMultiplayer() && m_pWeapon)
			DropWeapon(m_pWeapon->GetID());
	}
}


void CPlayerObj::SendHit(DamageInfo *pDamage)
{
	CPlayerObj *pAttacker = GetPlayer(pDamage->m_hAttacker);
	if(pAttacker)
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(pAttacker->m_hClient, MID_PLAYERHIT_SOUND);
		if(hWrite)
			g_pServerDE->EndMessage(hWrite);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::SendDeath   [0x100f3f80]
//	PURPOSE:	Send the text that tells how the player died
// ----------------------------------------------------------------------- //

void CPlayerObj::SendDeath(DamageInfo *pDamage, bool bGib)
{
	CPlayerObj *pKiller = GetPlayer(pDamage->m_hAttacker);

	if(!g_pServerShell->IsMultiplayer())
	{
		HCLIENT hClient = m_hClient;
		PrintColor2(hClient, 1, 5.0f, GetTableString(0x25));
		return;
	}

	int nKind = 6;
	if(pKiller != this)
		nKind = pDamage->m_Unknown30;

	int nText = 0;
	switch(nKind)
	{
		case 0:
			if(!pKiller)
				return;
			nText = 1;
			break;
		case 1:		nText = RandomInt(3) + 2;		break;
		case 2:		nText = RandomInt(2) + 6;		break;
		case 3:		nText = RandomInt(3) + 9;		break;
		case 4:		nText = RandomInt(1) + 13;		break;
		case 5:
			if(!pKiller)
				return;
			nText = RandomInt(3) + 15;
			break;
		case 6:		nText = RandomInt(2) + 19;		break;
		case 7:		nText = RandomInt(2) + 22;		break;
		case 8:		nText = RandomInt(2) + 25;		break;
	}

	DBYTE nClient = GetClientNumber(m_hClient);
	DBYTE nKiller = nClient;
	if(pKiller)
		nKiller = GetClientNumber(pKiller->m_hClient);

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_DEATH_MSG);
	g_pServerDE->WriteToMessageByte(hWrite, nKiller);
	g_pServerDE->WriteToMessageByte(hWrite, nClient);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)nText);
	g_pServerDE->EndMessage(hWrite);
}


void CPlayerObj::AddSplat(SplatInfo *pInfo)
{
	if(pInfo->m_hPoly == INVALID_HPOLY || pInfo->m_fDist > 128.0f)
		return;

	if(pInfo->m_hObject)
	{
		D_WORD nType;
		g_pServerDE->Common()->GetObjectType(pInfo->m_hObject, (DDWORD*)&nType);
		if(nType == OT_WORLDMODEL)
		{
			HOBJECT hObject = pInfo->m_hObject;
			if(g_pServerDE->GetWorldObject() != hObject)
				return;
		}
	}

	DDWORD dwFlags;
	g_pServerDE->GetPolyTextureFlags(pInfo->m_hPoly, &dwFlags);
	if(!(dwFlags & 0x7fff) && !dwFlags)
		return;

	DPlane plane = pInfo->m_Plane;
	DVector vDir = pInfo->m_vDir;
	AddSurfaceSprite(pInfo->m_hPoly, &plane, pInfo->m_Unknown04, &vDir, g_RedSplats[RandomInt(0, 4)]);
}


void CPlayerObj::StartInvulnerability(float fTime)
{
	HCLIENT hClient = m_hClient;
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_HUD_TIME_SETTIMER);
	g_pServerDE->WriteToMessageByte(hWrite, 0);
	g_pServerDE->WriteToMessageFloat(hWrite, fTime);
	g_pServerDE->EndMessage(hWrite);

	m_InvulnerableTimer.Start(fTime);
	m_bInvulnerable = true;
	SetUserFlags2(m_hObject, g_pServerDE->GetObjectUserFlags2(m_hObject) | 0x2000000);
}


void CPlayerObj::StopInvulnerability()
{
	m_bInvulnerable = false;
	m_InvulnerableTimer.SetActive(false);
	SetUserFlags2(m_hObject, g_pServerDE->GetObjectUserFlags2(m_hObject) & ~0x2000000);
}


void CPlayerObj::StartRage(float fTime)
{
	HCLIENT hClient = m_hClient;
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_HUD_TIME_SETTIMER);
	g_pServerDE->WriteToMessageByte(hWrite, 1);
	g_pServerDE->WriteToMessageFloat(hWrite, fTime);
	g_pServerDE->EndMessage(hWrite);

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	SoundInfo sound;
	sound.PlayLocalVolume("sounds/pickups/rage.wav", 1, 255, 0);
	m_RageTimer.Start(fTime);
}


void CPlayerObj::StopRage()
{
	m_RageTimer.SetActive(false);
}


bool CPlayerObj::EnterLiquid(int nLiquid)
{
	HCLIENT hClient = m_hClient;
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_HUD_TIME_SETTIMER);
	if(nLiquid == 10)
		g_pServerDE->WriteToMessageByte(hWrite, 6);
	else
		g_pServerDE->WriteToMessageByte(hWrite, 5);
	g_pServerDE->WriteToMessageFloat(hWrite, m_fAir * 0.15f);
	g_pServerDE->EndMessage(hWrite);
	return true;
}


void CPlayerObj::LeaveLiquid(int nLiquid)
{
	HCLIENT hClient = m_hClient;
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_HUD_TIME_CLEARTIMER);
	if(nLiquid == 10)
		g_pServerDE->WriteToMessageByte(hWrite, 6);
	else
		g_pServerDE->WriteToMessageByte(hWrite, 5);
	g_pServerDE->EndMessage(hWrite);
}


bool CPlayerObj::StartPurifier(float fTime)
{
	HCLIENT hClient = m_hClient;
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_HUD_TIME_SETTIMER);
	g_pServerDE->WriteToMessageByte(hWrite, 3);
	g_pServerDE->WriteToMessageFloat(hWrite, fTime);
	g_pServerDE->EndMessage(hWrite);
	return true;
}


void CPlayerObj::StartChaosHeart(float fTime)
{
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(m_hClient, MID_HUD_TIME_SETTIMER);
	g_pServerDE->WriteToMessageByte(hWrite, 2);
	g_pServerDE->WriteToMessageFloat(hWrite, fTime);
	g_pServerDE->EndMessage(hWrite);
	m_ChaosHeartTimer.Start(fTime);

	if(g_pServerShell->IsMultiplayer())
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		DBYTE nClient = (DBYTE)g_pServerDE->GetClientID(m_hClient);
		hWrite = g_pServerDE->StartInstantSpecialEffectMessage(&vPos, m_hClient, DTRUE);
		g_pServerDE->WriteToMessageByte(hWrite, 0x44);
		g_pServerDE->WriteToMessageByte(hWrite, nClient);
		g_pServerDE->WriteToMessageByte(hWrite, 0x81);
		g_pServerDE->EndMessage(hWrite);
	}
}


void CPlayerObj::StopChaosHeart()
{
	m_ChaosHeartTimer.SetActive(false);

	if(g_pServerShell->IsMultiplayer())
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(m_hObject, &vPos);
		DBYTE nClient = (DBYTE)g_pServerDE->GetClientID(m_hClient);
		HMESSAGEWRITE hWrite = g_pServerDE->StartInstantSpecialEffectMessage(&vPos, m_hClient, DTRUE);
		g_pServerDE->WriteToMessageByte(hWrite, 0x44);
		g_pServerDE->WriteToMessageByte(hWrite, nClient);
		g_pServerDE->WriteToMessageByte(hWrite, 0x01);
		g_pServerDE->EndMessage(hWrite);
	}
}


void CPlayerObj::OnNextLevel()
{
	m_nScore = 0;
	m_Unknown254 = 0;
	if(g_pServerShell->m_GameInfo.m_Unknown38 != 1)
	{
		m_pWeapon = 0;
		CreateWeapons();
		m_pInventory->SetPlayer(this);
	}
}


void CPlayerObj::SaveStats(PlayerStats *pStats)
{
	pStats->ClearItems();
	pStats->Copy(&g_LevelStats);

	for(InventoryNode *pNode = m_pInventory->m_pHead; pNode; pNode = pNode->m_pNext)
		pStats->m_Items.Add(pNode->m_nID, pNode->m_nCount);

	pStats->m_nCharacter = m_nCharacter;
	pStats->m_nEndScore = m_Unknown254;
	pStats->m_fEndTime = Val(m_Unknown26c);
	pStats->m_fStartTime = Val(m_Unknown268);
	pStats->m_fDistance = g_LevelStats.GetDistance();
	pStats->m_nPlayerArmor = m_dwArmor;
	pStats->m_fHealth = m_fHealth;
	if(m_pWeapon && m_pWeapon->m_pType)
		pStats->m_nWeapon = m_pWeapon->m_pType->m_nID;
	else
		pStats->m_nWeapon = 2;
}


// The state for the last realm: all the armor and all the weapons.
void CPlayerObj::SetFullStats(PlayerStats *pStats)
{
	pStats->ClearItems();
	pStats->Copy(&g_LevelStats);

	pStats->m_nPlayerKills = 0;
	pStats->m_nMaxKills = 0;
	pStats->m_nFoundItems = 0;
	pStats->m_nMaxItems = 0;
	pStats->m_nFoundSecrets = 0;
	pStats->m_nMaxSecrets = 0;
	pStats->m_nShotsFired = 0;
	pStats->m_nShotsHit = 0;
	pStats->m_nDeaths = 0;
	pStats->m_fEndTime = 0.0f;
	pStats->m_fDistance = 0.0f;
	pStats->m_nPlayerArmor = pStats->m_nArmor = ARMOR_ALL;

	pStats->m_Items.Clear();
	pStats->m_Items.Add(2, 1);
	pStats->m_Items.Add(7, 1);
	pStats->m_Items.Add(8, 1);
	pStats->m_Items.Add(9, 1);
	pStats->m_Items.Add(10, 1);
	pStats->m_Items.Add(0x12, 200);
	pStats->m_Items.Add(0x14, 200);
	pStats->m_Items.Add(0x13, 200);
	pStats->m_Items.Add(0x11, 200);
	pStats->m_Items.Add(0x22, 1);

	switch(g_LevelStats.GetCharacter())
	{
		case 0:
			pStats->m_Items.Add(5, 1);
			pStats->m_Items.Add(14, 1);
			pStats->m_nWeapon = 5;
			break;
		case 1:
			pStats->m_Items.Add(3, 1);
			pStats->m_Items.Add(13, 1);
			pStats->m_nWeapon = 3;
			break;
		case 2:
			pStats->m_Items.Add(6, 1);
			pStats->m_Items.Add(12, 1);
			pStats->m_nWeapon = 6;
			break;
		case 3:
			pStats->m_Items.Add(4, 1);
			pStats->m_Items.Add(11, 1);
			pStats->m_nWeapon = 4;
			break;
	}

	pStats->m_nCharacter = g_LevelStats.GetCharacter();
	pStats->m_nEndScore = m_Unknown254;
	pStats->m_fEndTime = 0.0f;
	pStats->m_fStartTime = m_Unknown268;
	pStats->m_fDistance = 0.0f;
	pStats->m_fHealth = 250.0f;
}


// The state for the start of a realm: no armor and no weapon but the fists.
void CPlayerObj::SetFirstStats(PlayerStats *pStats)
{
	pStats->ClearItems();
	pStats->Copy(&g_LevelStats);

	pStats->m_nPlayerKills = 0;
	pStats->m_nMaxKills = 0;
	pStats->m_nFoundItems = 0;
	pStats->m_nMaxItems = 0;
	pStats->m_nFoundSecrets = 0;
	pStats->m_nMaxSecrets = 0;
	pStats->m_nShotsFired = 0;
	pStats->m_nShotsHit = 0;
	pStats->m_nDeaths = 0;
	pStats->m_fEndTime = 0.0f;
	pStats->m_fDistance = 0.0f;
	pStats->m_nPlayerArmor = pStats->m_nArmor = 0;

	pStats->m_Items.Clear();
	pStats->m_Items.Add(2, 1);
	pStats->m_Items.Add(0x22, 1);

	pStats->m_nCharacter = g_LevelStats.GetCharacter();
	pStats->m_nEndScore = m_Unknown254;
	pStats->m_fEndTime = 0.0f;
	pStats->m_fStartTime = Val(m_Unknown268);
	pStats->m_fDistance = 0.0f;
	pStats->m_fHealth = MAX_HEALTH;
}


void CPlayerObj::LoadStats(PlayerStats *pStats)
{
	m_pInventory->Clear(true);
	m_nCharacter = pStats->m_nCharacter;
	m_Unknown268 = Val(pStats->m_fStartTime);
	m_Unknown254 = pStats->m_nEndScore;

	for(SaveItem *pItem = pStats->m_Items.m_pFirst; pItem; pItem = pItem->m_pNext)
		((Inventory*)m_pInventory)->Add(pItem->m_nID, pItem->m_nCount);

	if(pStats->m_nPlayerArmor & ARMOR_27)
		GiveArmor(0x27);
	if(pStats->m_nPlayerArmor & ARMOR_28)
		GiveArmor(0x28);
	if(pStats->m_nPlayerArmor & ARMOR_29)
		GiveArmor(0x29);
	if(pStats->m_nPlayerArmor & ARMOR_2B)
		GiveArmor(0x2b);
	if(pStats->m_nPlayerArmor & ARMOR_2A)
		GiveArmor(0x2a);
	if(pStats->m_nPlayerArmor & ARMOR_2C)
		GiveArmor(0x2c);

	m_fHealth = pStats->m_fHealth;
	m_nWeaponReady = pStats->m_nWeapon;
	g_LevelStats.m_fDistance = Val(pStats->m_fDistance);

	HCLIENT hClient = m_hClient;
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_HUD_SCORE);
	g_pServerDE->WriteToMessageDWord(hWrite, m_Unknown254);
	g_pServerDE->EndMessage(hWrite);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::GetLiquidLevel   [0x100f5300]
//	PURPOSE:	How deep the player is in a liquid: 0 to LEVEL_UNDER
// ----------------------------------------------------------------------- //

int CPlayerObj::GetLiquidLevel(HOBJECT hLiquid)
{
	DVector vPos, vFeet;
	HOBJECT hList[8];

	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	vFeet.x = vPos.x;
	vFeet.y = vPos.y + s_vMin.y;
	vFeet.z = vPos.z;
	g_pServerDE->GetPointContainers(&vFeet, hList, 8);

	if(!InList(hList, 8, hLiquid))
		return 0;

	DVector vMin, vMax, vLiquid;
	g_pPhysicsLT->GetObjectDims(hLiquid, &vMin, &vMax);
	g_pServerDE->GetObjectPos(hLiquid, &vLiquid);
	vPos.y = vLiquid.y + vMax.y;
	float fDepth = vPos.y - vFeet.y;
	if(fDepth <= 0.0f)
		return 0;

	float fHeight = s_vDims.y - s_vMin.y;
	if(fDepth > fHeight)
		return LEVEL_UNDER;

	int nLevel = (int)(fDepth / (fHeight * 0.2f)) + 1;
	if(nLevel > LEVEL_UNDER)
		nLevel = LEVEL_UNDER;
	if(nLevel >= LEVEL_UNDER && m_vAimPos.y > vPos.y)
		nLevel = LEVEL_UNDER - 1;
	return nLevel;
}


void CPlayerObj::GetEyeOffset(DVector *pOffset)
{
	if(!m_bCrouch)
	{
		VEC_COPY(*pOffset, s_vDims);
		pOffset->y -= 12.0f;
	}
	else
	{
		VEC_COPY(*pOffset, s_vDuckDims);
		pOffset->y -= 6.0f;
	}
}


void CPlayerObj::AddKillScore(int nScore)
{
	m_Unknown254 += nScore;

	HCLIENT hClient = m_hClient;
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_HUD_SCORE);
	g_pServerDE->WriteToMessageDWord(hWrite, m_Unknown254);
	g_pServerDE->EndMessage(hWrite);
}


// The objects that a player can aim at.
DBOOL AimFilter(HOBJECT hObject, void *pUserData)
{
	if(!hObject)
		return DFALSE;
	if(hObject == (HOBJECT)pUserData)
		return DFALSE;

	DDWORD nType;
	g_pCommonLT->GetObjectType(hObject, &nType);
	if(nType == OT_CONTAINER)
		return DFALSE;

	CBaseClass *pObject = CBaseClass::FromHandle(hObject);
	if(!pObject)
		return DFALSE;

	if(!(g_pServerDE->GetObjectFlags(hObject) & FLAG_VISIBLE) && !pObject->Unknown25())
		return DFALSE;
	return DTRUE;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CPlayerObj::Unknown_100f5590
//	PURPOSE:	Tell the client the health of the object that the player aims at
// ----------------------------------------------------------------------- //

void CPlayerObj::Unknown_100f5590()
{
	DVector vForward;
	HOBJECT hObject = 0;

	m_rAimRot.GetForward(&vForward);

	RayHit hit;
	hit.Cast(m_vAimPos, vForward, 2500.0f, INTERSECT_OBJECTS | INTERSECT_HPOLY, AimFilter, 0, 0x6007);
	hObject = hit.m_hObject;

	if(hObject && hObject != g_pServerDE->GetWorldObject())
	{
		CBoundingBox *pBox = CBoundingBox::FromHandle(hObject);
		if(pBox && pBox->m_hOwner)
			hObject = pBox->m_hOwner;

		CBaseClass *pObject = CBaseClass::FromHandle(hObject);
		if(pObject)
		{
			DBYTE nHealth = pObject->Unknown26();
			if(nHealth != 0xff)
			{
				DBYTE nOther = pObject->Unknown27();
				HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(m_hClient, MID_HUD_CLUE);
				g_pServerDE->WriteToMessageByte(hWrite, nHealth);
				g_pServerDE->WriteToMessageByte(hWrite, nOther);
				g_pServerDE->EndMessage(hWrite);
			}
		}
	}
}


void LoadPlayerVelocities()
{
	float fVal = 0.0f;

	if(g_ExternalData.GetFloat("Player", "ElderJumpVel", &fVal) == true)
		g_fElderJumpVel = fVal;
	if(g_ExternalData.GetFloat("Player", "ElderRunVel", &fVal) == true)
		g_fElderRunVel = fVal;
	if(g_ExternalData.GetFloat("Player", "ElderWalkVel", &fVal) == true)
		g_fElderWalkVel = fVal;
	if(g_ExternalData.GetFloat("Player", "AvatarJumpVel", &fVal) == true)
		g_fAvatarJumpVel = fVal;
	if(g_ExternalData.GetFloat("Player", "AvatarRunVel", &fVal) == true)
		g_fAvatarRunVel = fVal;
	if(g_ExternalData.GetFloat("Player", "AvatarWalkVel", &fVal) == true)
		g_fAvatarWalkVel = fVal;
}


void CPlayerObj::SendYaw()
{
	Rotation rRot;
	DVector vForward;
	rRot.SetEuler(m_fYaw, 0.0f, 0.0f);
	rRot.GetForward(&vForward);
	SendForward(&vForward, true);
}


void CPlayerObj::SendForward(DVector *pForward, bool bForce)
{
	Rotation rRot;
	float fYaw, fPitch;
	rRot.Align(pForward, &g_vUp);
	rRot.GetYawPitch(&fYaw, &fPitch);
	SendAngles(fPitch, fYaw, 0.0f, bForce);
}


void CPlayerObj::SendAngles(float fPitch, float fYaw, float fRoll, DBYTE bForce)
{
	DVector vAngles;
	VEC_SET(vAngles, fPitch, fYaw, fRoll);

	HCLIENT hClient = m_hClient;
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(hClient, MID_PLAYER_ORIENTATION);
	g_pServerDE->WriteToMessageVector(hWrite, &vAngles);
	g_pServerDE->WriteToMessageByte(hWrite, bForce);
	g_pServerDE->EndMessage(hWrite);
}


void CPlayerObj::Crush(ObjectRef hRef)
{
	HOBJECT hObject = hRef.m_hObject;
	DDWORD nType;
	g_pCommonLT->GetObjectType(hObject, &nType);
	if(nType == OT_WORLDMODEL)
	{
		DVector vVel, vPos;
		g_pPhysicsLT->GetVelocity(hObject, &vVel);
		VEC_NORM(vVel);
		g_pServerDE->GetObjectPos(m_hObject, &vPos);

		DamageInfo damage(0.0f, &vVel, &vPos, hObject, hObject, 0x2000, 1);
		damage.m_fDamage = g_pServerDE->GetFrameTime() * 125.0f;
		damage.m_Unknown30 = 2;
		Unknown20(&damage);
	}
}


void CPlayerObj::Unknown16()
{
	ConsolePrintf("Player object was removed.");
}


void CPlayerObj::Unknown_100f5d20(HMESSAGEREAD hMessage)
{
	m_hLoadMessage = hMessage;
}


bool CPlayerObj::Unknown24()
{
	return m_nState == PLAYERSTATE_DEAD || m_nState == PLAYERSTATE_DYING;
}


bool CPlayerObj::Unknown21()
{
	return g_pServerShell->m_GameInfo.m_nType ? true : false;
}


void CPlayerObj::CreateWeapons()
{
	memset(m_Weapons, 0, sizeof(m_Weapons));

	m_Weapons[6] = new MagmaCannonWeapon(this);
	m_Weapons[2] = new PunisherWeapon(this);
	m_Weapons[7] = new ZeroCannonWeapon(this);
	m_Weapons[3] = new ThornBladeWeapon(this);
	m_Weapons[0] = new FistsWeapon(this);
	m_Weapons[1] = new BeastClawsWeapon(this);
	m_Weapons[4] = new TwisterWeapon(this);
	m_Weapons[5] = new ScourgeWeapon(this);
	m_Weapons[8] = new WindBladeWeapon(this);
	m_Weapons[9] = new DracoWeapon(this);
	m_Weapons[10] = new GalaxionWeapon(this);
	m_Weapons[11] = new SpiritLanceWeapon(this);
	m_Weapons[12] = new StargazeWeapon(this);
}


void CPlayerObj::DestroyWeapons()
{
	m_pWeapon = 0;
	for(int i = 0; i < NUM_PLAYERWEAPONS; i++)
	{
		if(m_Weapons[i])
		{
			delete m_Weapons[i];
			m_Weapons[i] = 0;
		}
	}
}


void CPlayerObj::Trigger(char *pText)
{
	PlayerCommands commands;
	commands.Run(this, pText);
}


// Turns the player to a position.
void CPlayerObj::LookAt(DVector *pTarget, bool bForce)
{
	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	DVector vOffset;
	GetEyeOffset(&vOffset);
	DVector vEye;
	VEC_ADD(vEye, vPos, vOffset);

	DVector vDir;
	VEC_SUB(vDir, *pTarget, vEye);
	VEC_NORM(vDir);
	SendForward(&vDir, bForce);
}


void CPlayerObj::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageHMessageRead(hWrite, m_hLoadMessage);
	g_ItemCounts.Save(hWrite);
	SaveFloat(hWrite, m_fWalkVel);
	SaveFloat(hWrite, m_fRunVel);
	SaveFloat(hWrite, m_Unknown0a8);
	SaveFloat(hWrite, m_fJumpVel);
	SaveFloat(hWrite, m_Unknown0b0);
	SaveFloat(hWrite, m_Unknown0b4);
	SaveFloat(hWrite, m_Unknown0b8);
	SaveFloat(hWrite, m_Unknown0bc);
	SaveFloat(hWrite, m_Unknown0c0);
	SaveFloat(hWrite, m_Unknown0c4);
	SaveFloat(hWrite, m_fPitch);
	SaveFloat(hWrite, m_fYaw);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vAimPos);
	g_pServerDE->WriteToMessageRotation(hWrite, &m_rAimRot);
	g_pServerDE->WriteToMessageDWord(hWrite, (DDWORD)m_hClient);
	g_pServerDE->WriteToMessageDWord(hWrite, m_dwFlags);
	g_pServerDE->WriteToMessageWord(hWrite, m_nUpdateFlags);
	g_pServerDE->WriteToMessageByte(hWrite, m_bForceMove);
	g_pServerDE->WriteToMessageDWord(hWrite, m_dwForceMove);
	g_pServerDE->WriteToMessageDWord(hWrite, m_dwChanges);
	g_pServerDE->WriteToMessageDWord(hWrite, m_dwMoveFlags);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSlide);
	g_pServerDE->WriteToMessageByte(hWrite, m_Unknown13a);
	g_pServerDE->WriteToMessageByte(hWrite, m_Unknown13c);
	g_pServerDE->WriteToMessageByte(hWrite, m_Unknown13d);
	g_pServerDE->WriteToMessageByte(hWrite, m_bInvulnerable);
	g_pServerDE->WriteToMessageByte(hWrite, m_bGodMode);
	g_pServerDE->WriteToMessageByte(hWrite, m_Unknown140);
	g_pServerDE->WriteToMessageByte(hWrite, m_Unknown141);
	m_InvulnerableTimer.Save(hWrite);
	m_RageTimer.Save(hWrite);
	SaveFloat(hWrite, m_Unknown180);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nState);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nLiquid);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nLastLiquid);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nNewState);
	g_pServerDE->WriteToMessageByte(hWrite, m_nPosIndex);
	SaveFloat(hWrite, m_Unknown1b4);
	SaveFloat(hWrite, m_fAir);
	m_pCamera->Save(hWrite, dwParam);
	m_pContainers->Save(hWrite);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hNodeVolume);
	SaveFloat(hWrite, m_fMaxHealth);
	SaveFloat(hWrite, m_fHealth);
	SaveFloat(hWrite, m_fGibDamage);
	SaveFloat(hWrite, m_fSentHealth);
	SaveFloat(hWrite, m_fSentAir);
	SaveFloat(hWrite, m_fKeyTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_nLastKey);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_Title);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nTeam);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nScore);
	g_pServerDE->WriteToMessageDWord(hWrite, m_Unknown254);
	SaveFloat(hWrite, m_fColor);
	SaveFloat(hWrite, m_fBrightness);
	g_pServerDE->WriteToMessageDWord(hWrite, m_dwArmor);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nCharacter);
	SaveFloat(hWrite, m_Unknown268);
	SaveFloat(hWrite, m_Unknown26c);
	SaveFloat(hWrite, m_Unknown274);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nWeaponReady);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vStartVel);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vStartPos);
	SaveFloat(hWrite, m_fDeathTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_Unknown29c);
	g_pServerDE->WriteToMessageByte(hWrite, m_bCrouch);

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
}


void CPlayerObj::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_hLoadMessage = g_pServerDE->ReadFromMessageHMessageRead(hRead);
	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_PLAYER_LOADCLIENT);
	g_pServerDE->WriteToMessageHMessageRead(hWrite, m_hLoadMessage);
	g_pServerDE->EndHMessageRead(m_hLoadMessage);
	g_pServerDE->EndMessage(hWrite);

	g_ItemCounts.Load(hRead);
	m_fWalkVel = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fRunVel = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown0a8 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fJumpVel = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown0b0 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown0b4 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown0b8 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown0bc = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown0c0 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown0c4 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fPitch = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fYaw = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vAimPos);
	g_pServerDE->ReadFromMessageRotation(hRead, &m_rAimRot);
	m_hClient = (HCLIENT)g_pServerDE->ReadFromMessageDWord(hRead);
	m_dwFlags = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nUpdateFlags = g_pServerDE->ReadFromMessageWord(hRead);
	LoadBool(hRead, &m_bForceMove);
	m_dwForceMove = g_pServerDE->ReadFromMessageDWord(hRead);
	m_dwChanges = g_pServerDE->ReadFromMessageDWord(hRead);
	m_dwMoveFlags = g_pServerDE->ReadFromMessageDWord(hRead);
	LoadBool(hRead, &m_bSlide);
	LoadBool(hRead, &m_Unknown13a);
	LoadBool(hRead, &m_Unknown13c);
	LoadBool(hRead, &m_Unknown13d);
	LoadBool(hRead, &m_bInvulnerable);
	LoadBool(hRead, &m_bGodMode);
	LoadBool(hRead, &m_Unknown140);
	LoadBool(hRead, &m_Unknown141);
	m_InvulnerableTimer.Load(hRead);
	m_RageTimer.Load(hRead);
	m_Unknown180 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nState = g_pServerDE->ReadFromMessageByte(hRead);
	m_nLiquid = g_pServerDE->ReadFromMessageByte(hRead);
	m_nLastLiquid = g_pServerDE->ReadFromMessageByte(hRead);
	m_nNewState = g_pServerDE->ReadFromMessageByte(hRead);
	m_nPosIndex = g_pServerDE->ReadFromMessageByte(hRead);
	m_Unknown1b4 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fAir = g_pServerDE->ReadFromMessageFloat(hRead);
	m_pCamera->Load(hRead, dwParam);
	m_pContainers->Load(hRead);
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &m_hNodeVolume);
	m_fMaxHealth = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fHealth = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fGibDamage = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSentHealth = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSentAir = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fKeyTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nLastKey = g_pServerDE->ReadFromMessageByte(hRead);
	SetName(g_pServerDE->ReadFromMessageString(hRead));
	SetTitle(g_pServerDE->ReadFromMessageString(hRead));
	m_nTeam = g_pServerDE->ReadFromMessageByte(hRead);
	m_nScore = g_pServerDE->ReadFromMessageDWord(hRead);
	m_Unknown254 = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fColor = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fBrightness = g_pServerDE->ReadFromMessageFloat(hRead);
	m_dwArmor = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nCharacter = g_pServerDE->ReadFromMessageByte(hRead);
	m_Unknown268 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown26c = g_pServerDE->ReadFromMessageFloat(hRead);
	m_Unknown274 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nWeaponReady = g_pServerDE->ReadFromMessageByte(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vStartVel);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vStartPos);
	m_fDeathTime = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadBool(hRead, &m_Unknown29c);
	LoadBool(hRead, &m_bCrouch);

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);

	m_nPosIndex++;
	m_dwChanges |= 0x15;
}
