// PlayerObj.cpp -- CPlayerObj, the player. Not complete.
//
// object.lto 0x100ee700 to 0x100f6000.

#include <math.h>
#include <string.h>
#include "../Shared/MsgIds.h"
#include "CharMgr.h"
#include "ContainerCodes.h"
#include "Damage.h"
#include "IndexFile.h"
#include "Ladder.h"
#include "LevelStats.h"
#include "NodeVolume.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectMessage.h"
#include "PlayerObj.h"
#include "PlayerSounds.h"
#include "PlayerStart.h"
#include "Print.h"
#include "Random.h"
#include "SaveFile.h"
#include "ServerShell.h"
#include "MultiMgr.h"
#include "StrCopy.h"
#include "TickCounter.h"
#include "VecMath.h"
#include "Volume.h"
#include "WeaponType.h"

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

// 0x10164298: the models and their gibs.
class ModelMgr
{
	public:
		void	AddSanjuro();			// 0x100e01a0
};
extern ModelMgr		g_ModelMgr;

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

static float	s_fLastThrow;					// 0x101686a0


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


// The four functions use one static variable.
inline HCLASS& GetPlayerClass()
{
	static HCLASS hClass = g_pServerDE->GetClass("CPlayerObj");
	return hClass;
}


CPlayerObj* CPlayerObj::FromHandle(HOBJECT &hObject)
{
	HCLASS &hClass = GetPlayerClass();
	HCLASS hObjClass = g_pServerDE->GetObjectClass(hObject);
	if(IsKind(hObjClass, hClass))
		return (CPlayerObj*)g_pServerDE->HandleToObject(hObject);
	return 0;
}


CPlayerObj* CPlayerObj::Create(ObjectCreateStruct *pStruct)
{
	return (CPlayerObj*)g_pServerDE->CreateObject(GetPlayerClass(), pStruct);
}


CPlayerObj* CPlayerObj::FromObject(CBaseClass *pObject)
{
	if(pObject)
	{
		HCLASS &hClass = GetPlayerClass();
		HCLASS hObjClass = g_pServerDE->GetObjectClass(pObject->m_hObject);
		if(g_pServerDE->IsKindOf(hObjClass, hClass))
			return (CPlayerObj*)pObject;
	}
	return 0;
}


bool CPlayerObj::IsClass(HOBJECT &hObject)
{
	HCLASS &hClass = GetPlayerClass();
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
	m_Unknown1b0 = false;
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
	m_Unknown09c = 0;
	m_Unknown2a8 = 0;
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
		g_ModelMgr.AddSanjuro();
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
	PlayerStart *pBest = 0;
	DVector vPos, vStart;

	GetStarts(GAMETYPE_SINGLEPLAYER, pStarts, &nStarts, MAX_STARTS);
	if(!nStarts)
		return 0;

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
