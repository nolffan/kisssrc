// PickupItem.cpp -- pickupItem_t, and the items that are not weapons, ammo or armor.
//
// object.lto 0x100cb200 to 0x100ce6b0.

#include <string.h>
#include "../Shared/MsgIds.h"
#include "PickupItem.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "ObjectGroup.h"
#include "PropReader.h"
#include "Print.h"
#include "Rotation.h"
#include "Random.h"
#include "CharMgr.h"
#include "IndexFile.h"
#include "PlayerObj.h"
#include "SaveLoad.h"
#include "ServerShell.h"

extern int	g_nDifficulty;								// 0x1015b678 (name ours)
bool		CheckMiscFlags(int nDifficulty, DDWORD dwFlags);	// 0x100f9000 (name ours)

inline bool IsInDifficulty(DDWORD dwFlags)
{
	return CheckMiscFlags(g_nDifficulty, dwFlags);
}

float	g_fWeaponRespawnTime = -1.0f;
float	g_fAmmoRespawnTime = -1.0f;
float	g_fArmorRespawnTime = -1.0f;
float	g_fPickupRespawnTime = -1.0f;
float	g_fPowerupRespawnTime = -1.0f;

int		g_nLevelItems;
int		g_nLevelItemsTaken;
ItemCounts	g_ItemCounts;


BEGIN_CLASS(pickupItem_t)
	ADD_BOOLPROP_FLAG(Respawn, 0, 0)
	ADD_BOOLPROP_FLAG(respawn_on_timer, 1, 0)
	ADD_REALPROP_FLAG(Respawn Time, 10.0f, 0)
	ADD_LONGINTPROP_FLAG(Count, 1, 0)
	ADD_BOOLPROP_FLAG(spawn_immediately, 1, 0)
	ADD_BOOLPROP_FLAG(do_respawn_sequence, 1, 0)
	ADD_BOOLPROP_FLAG(respawn_same_spot, 0, 0)
	ADD_PROP_FLAG(MiscFlags, PT_UNKNOWN9, 7.0f, 0, 0)
	ADD_COLORPROP_FLAG(Color, 0.0f, 255.0f, 0.0f, PF_HIDDEN)
	ADD_BOOLPROP_FLAG(DisableGravity, 0, 0)
END_CLASS_DEFAULT_FLAGS(pickupItem_t, CBaseClass, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(pickupItem_t)		// 0x100cb5a0


inline bool MatchPickupItem(char *pName, pickupItem_t *pItem)		// 0x100ce680
{
	if(!pName || !pItem)
		return false;

	return stricmp(pName, pItem->GetName()) == 0;
}


static PtrList<pickupItem_t>	g_PickupItems(1000);	// 0x1015b090


void AddPickupItem(pickupItem_t *pItem)
{
	if(pItem)
		g_PickupItems.AddItem(pItem);
}


pickupItem_t* FindPickupItem(char *pName)
{
	return g_PickupItems.Find(pName, MatchPickupItem);
}


void RemovePickupItem(pickupItem_t *pItem)
{
	if(pItem)
	{
		int i = g_PickupItems.FindItem(pItem);
		if(i != -1)
			g_PickupItems.RemoveItem(i);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::pickupItem_t   [0x100cb740]
// ----------------------------------------------------------------------- //

pickupItem_t::pickupItem_t(DBYTE nType) : CBaseClass(nType)
{
	m_pType = 0;
	m_bRespawnOnTimer = true;
	m_bSpawnImmediately = true;
	m_bRespawnSequence = true;
	m_bStopNext = false;
	m_bStopped = false;
	m_bWaitRespawn = false;
	m_bRespawn = false;
	m_fRespawnTime = 10.0f;
	m_nCount = 1;
	m_bRespawnSameSpot = false;
	m_nSource = ITEMSOURCE_NONE;
	m_bRemoveAtTime = false;
	m_fRemoveTime = 0.0f;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::~pickupItem_t   [0x100cb820]
// ----------------------------------------------------------------------- //

pickupItem_t::~pickupItem_t()
{
	RemovePickupItem(this);
}


char* pickupItem_t::GetName()
{
	return m_Name.m_Name;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::PreCreate   [0x100cb850]
// ----------------------------------------------------------------------- //

void pickupItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBaseClass::PreCreate(pCreate, nType);

	if(nType == 3)
		return;

	pCreate->m_pStruct->m_ObjectType = OT_MODEL;
	*pCreate->m_pFlags = FLAG_VISIBLE | FLAG_BOXPHYSICS | FLAG_TOUCH_NOTIFY | FLAG_GRAVITY;

	if(m_pType)
	{
		pCreate->SetFilename(m_pType->m_pModel);
		pCreate->SetSkinName(m_pType->m_pSkin);
	}

	PropReader prop;

	if(nType == 1)
	{
		long nFlags = 0;
		prop.GetLong(&nFlags, "MiscFlags");
		if(!IsInDifficulty(nFlags))
		{
			*pCreate->m_pUnknown04 |= 2;
			return;
		}
	}

	prop.GetByte((DBYTE*)&m_bRespawn, "Respawn");
	prop.GetFloat(&m_fRespawnTime, "Respawn Time");
	prop.GetLong(&m_nCount, "Count");
	prop.GetByte((DBYTE*)&m_bSpawnImmediately, "spawn_immediately");
	prop.GetByte((DBYTE*)&m_bRespawnOnTimer, "respawn_on_timer");
	prop.GetByte((DBYTE*)&m_bRespawnSequence, "do_respawn_sequence");
	prop.GetByte((DBYTE*)&m_bRespawnSameSpot, "respawn_same_spot");

	bool bNoGravity = false;
	prop.GetByte((DBYTE*)&bNoGravity, "DisableGravity");
	if(bNoGravity)
		*pCreate->m_pFlags &= ~FLAG_GRAVITY;

	prop.GetString32(m_Name.m_Name, "Name");

	if(nType == 1)
		m_bFromLevel = true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::InitialUpdate   [0x100cba40]
// ----------------------------------------------------------------------- //

void pickupItem_t::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);
	AddPickupItem(this);

	if(nType == 3)
		return;

	if(m_bFromLevel && !m_bRespawn)
	{
		switch(m_pType->m_nID)
		{
			case ITEM_MAGMAAMMO:
			case ITEM_WATERAMMO:
			case ITEM_AIRAMMO:
			case ITEM_EARTHAMMO:
			case ITEM_HEALTH:
			case ITEM_BLOODROSE:
				break;

			default:
				g_nLevelItems++;
				break;
		}
	}

	g_pPhysicsLT->SetClipToFlags(m_hObject, 0x4003);
	g_pPhysicsLT->SetClipFlags(m_hObject, 4);
	g_pServerDE->SetObjectUserFlags2(m_hObject, 0x80000000);
	g_pServerDE->GetObjectPos(m_hObject, &m_vRespawnPos);

	DVector vMin, vMax;
	g_pServerDE->GetModelAnimUserDims(m_hObject, &vMin, &vMax, g_pServerDE->GetModelAnimation(m_hObject));

	vMin.x = -16.0f;
	vMin.y = -28.0f;
	vMin.z = -16.0f;
	vMax.x = 16.0f;
	vMax.y = 28.0f;
	vMax.z = 16.0f;
	g_pPhysicsLT->SetObjectDims(m_hObject, &vMin, &vMax, 0);

	DVector vPos;
	g_pServerDE->GetObjectPos(m_hObject, &vPos);
	if(g_pPhysicsLT->TestBoxInWorld(&vPos, &vMin, &vMax) == DE_INSIDE)
	{
		PropReader prop;
		char *pName;

		prop.GetString(&pName, "Name");
		PrintAll("Pickup item %s is stuck in the world.", pName);
	}

	g_pPhysicsLT->SetForceIgnoreLimit(m_hObject, 0.0f);

	Rotation rot;
	rot.SetEuler(0.0f, 0.0f, 0.0f);
	g_pServerDE->EulerRotateY(&rot, DEG_TO_RAD(RandomInt(359)));
	g_pServerDE->SetObjectRotation(m_hObject, &rot);
	g_pServerDE->SetNextUpdate(m_hObject, 0.05f);

	int nFlags = m_pType->m_Flags;
	int nNumber = (nFlags >> 12) & 0xf;

	if(nFlags & ITEMFLAG_SFX0)
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartSpecialEffectMessage(this);
		g_pServerDE->WriteToMessageByte(hWrite, SFX_ITEM);
		g_pServerDE->WriteToMessageByte(hWrite, 0);
		g_pServerDE->WriteToMessageByte(hWrite, nNumber);
		g_pServerDE->EndMessage(hWrite);
		SetUserFlags(m_hObject, GetUserFlags(m_hObject) | 1);
	}
	else if(nFlags & ITEMFLAG_SFX5)
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartSpecialEffectMessage(this);
		g_pServerDE->WriteToMessageByte(hWrite, SFX_ITEM);
		g_pServerDE->WriteToMessageByte(hWrite, 5);
		g_pServerDE->WriteToMessageByte(hWrite, nNumber);
		g_pServerDE->EndMessage(hWrite);
	}
	else if(nFlags & ITEMFLAG_SFX1)
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartSpecialEffectMessage(this);
		g_pServerDE->WriteToMessageByte(hWrite, SFX_ITEM);
		g_pServerDE->WriteToMessageByte(hWrite, 1);
		g_pServerDE->WriteToMessageByte(hWrite, nNumber);
		g_pServerDE->EndMessage(hWrite);
		SetUserFlags(m_hObject, GetUserFlags(m_hObject) | 1);
	}
	else if(nFlags & ITEMFLAG_SFX2)
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartSpecialEffectMessage(this);
		g_pServerDE->WriteToMessageByte(hWrite, SFX_ITEM);
		g_pServerDE->WriteToMessageByte(hWrite, 2);
		g_pServerDE->WriteToMessageByte(hWrite, nNumber);
		g_pServerDE->EndMessage(hWrite);
		SetUserFlags(m_hObject, GetUserFlags(m_hObject) | 1);
	}
	else if(nFlags & ITEMFLAG_SFX3)
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartSpecialEffectMessage(this);
		g_pServerDE->WriteToMessageByte(hWrite, SFX_ITEM);
		g_pServerDE->WriteToMessageByte(hWrite, 3);
		g_pServerDE->WriteToMessageByte(hWrite, nNumber);
		g_pServerDE->EndMessage(hWrite);
		SetUserFlags(m_hObject, GetUserFlags(m_hObject) | 1);
	}

	SetRespawnSequence(m_bRespawnSequence);
	if(!m_bSpawnImmediately)
		Remove(false);

	m_Timer88.Start(3.0f);

	if(m_pType->m_nID > ITEM_WEAPON_START && m_pType->m_nID < ITEM_WEAPON_END)
		m_bRemoveIfOwned = true;
	else
		m_bRemoveIfOwned = false;

	if(g_pServerShell->GetGameInfo()->m_nType)
	{
		int nID = m_pType->m_nID;

		if(nID > ITEM_WEAPON_START && nID < ITEM_WEAPON_END)
			SetRespawnTime(g_fWeaponRespawnTime);
		else if(nID > ITEM_AMMO_START && nID < ITEM_AMMO_END)
			SetRespawnTime(g_fAmmoRespawnTime);
		else if(nID > ITEM_ARMOR_START && nID < ITEM_ARMOR_END)
			SetRespawnTime(g_fArmorRespawnTime);
		else if(nID == ITEM_ANGELCHARM || nID == ITEM_RAGEORB || nID == ITEM_CHAOSHEART)
			SetRespawnTime(g_fPowerupRespawnTime);
		else if(nID > ITEM_PICKUP_START && nID < ITEM_PICKUP_END)
			SetRespawnTime(g_fPickupRespawnTime);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::Update   [0x100cbf10]
// ----------------------------------------------------------------------- //

void pickupItem_t::Update()
{
	float fTime = g_pServerDE->GetTime();
	float fDelta = fTime - m_fLastTime;
	m_fLastTime = fTime;

	if(m_bRemoveIfOwned)
	{
		if(!g_pServerShell->GetGameInfo()->m_nType)
		{
			HOBJECT hPlayer = g_pCharMgr->GetFirst(CHAR_PLAYER);
			CPlayerObj *pPlayer = CPlayerObj::FromHandle(hPlayer);
			if(pPlayer && pPlayer->m_pInventory && pPlayer->m_pInventory->GetCount(m_pType->m_nID))
			{
				m_bFromLevel = false;
				Remove(true);
				return;
			}
		}
		m_bRemoveIfOwned = false;
	}

	if(m_Timer88.IsDone(fDelta))
		SetUserFlags(m_hObject, GetUserFlags(m_hObject) | 2);

	if(m_bWaitRespawn && m_bRespawnOnTimer)
	{
		m_fRespawnLeft -= fDelta;
		if(m_fRespawnLeft <= 0.0f)
			Respawn();
	}

	if(m_bRemoveAtTime && g_pServerDE->GetTime() >= m_fRemoveTime)
	{
		Remove(true);
		return;
	}

	if(m_LifeTimer.IsActive() && m_LifeTimer.IsDone(fDelta))
	{
		Remove(true);
		return;
	}

	g_pServerDE->SetNextUpdate(m_hObject, 0.05f);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::Respawn   [0x100cc080]
// ----------------------------------------------------------------------- //

void pickupItem_t::Respawn()
{
	SetUserFlags(m_hObject, GetUserFlags(m_hObject) | 1);
	SetFlags(m_hObject, GetFlags(m_hObject) | FLAG_VISIBLE | FLAG_TOUCH_NOTIFY);
	m_bWaitRespawn = false;

	if(m_bRespawnSequence)
	{
		SetUserFlags(m_hObject, GetUserFlags(m_hObject) & ~2);
		m_Timer88.Start(3.0f);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::TouchNotify   [0x100cc120]
// ----------------------------------------------------------------------- //

void pickupItem_t::TouchNotify(ObjectRef hObject, float fForce)
{
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject.m_hObject);
	if(pPlayer && !pPlayer->Unknown24())
	{
		TouchPlayer(pPlayer);
		return;
	}

	if(!m_bStopped)
		Bounce(hObject, fForce);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::TouchPlayer   [0x100cc180]
//
//	NOTE:		The message prints m_Unknown04, which is NULL, and not the name.
// ----------------------------------------------------------------------- //

void pickupItem_t::TouchPlayer(CPlayerObj *pPlayer)
{
	if(m_pType->m_Flags & ITEMFLAG_INSTANT)
	{
		ItemUseFn pfnUse = g_ItemUseFns[m_pType->m_nID];
		if(pfnUse)
		{
			DVector vPos;
			Rotation rot;
			g_pServerDE->GetObjectPos(pPlayer->m_hObject, &vPos);
			g_pServerDE->GetObjectRotation(pPlayer->m_hObject, &rot);
			if(pfnUse(m_hObject, pPlayer, vPos, rot) && m_pType->m_pSound)
			{
				SendPickup(pPlayer);
				Remove(false);
			}
		}
		else
			ConsolePrintf("Instant Item \"%s\" doesn't have a use() function", m_pType->m_Unknown04);
	}
	else if(GiveTo(pPlayer->m_hObject, m_nCount) && m_pType->m_pSound)
	{
		SendPickup(pPlayer);
		Remove(false);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::Bounce   [0x100cc2b0]
// ----------------------------------------------------------------------- //

void pickupItem_t::Bounce(ObjectRef hObject, float fForce)
{
	CollisionInfo info;
	g_pServerDE->GetLastCollision(&info);

	if(!info.m_hObject)
		return;
	if(info.m_Plane.m_Normal.x == 0.0f && info.m_Plane.m_Normal.y == 0.0f && info.m_Plane.m_Normal.z == 0.0f)
		return;

	DVector vVel;
	g_pServerDE->GetVelocity(m_hObject, &vVel);

	if(m_bStopNext)
	{
		vVel = -info.m_vStopVel;
		g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
		m_bStopped = true;
		SetFlags(m_hObject, GetFlags(m_hObject) & ~FLAG_GRAVITY);
		return;
	}

	float fDot = vVel.Dot(info.m_Plane.m_Normal);
	DVector vNormal = info.m_Plane.m_Normal * DVector(fDot, fDot, fDot);
	DVector vBounce = vVel - vNormal * 2.0f;
	vVel = vBounce * 0.45f;
	g_pPhysicsLT->SetVelocity(m_hObject, &vVel);
	g_pPhysicsLT->SetStoppingVelocity(&g_vZero);

	if(vVel.Mag() < 225.0f)
	{
		CollisionInfo standInfo;
		g_pPhysicsLT->GetStandingOn(m_hObject, &standInfo);
		if(standInfo.m_Plane.m_Normal.y > 0.85f)
			m_bStopNext = true;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::GiveTo   [0x100cc530]
// ----------------------------------------------------------------------- //

bool pickupItem_t::GiveTo(ObjectRef hObject, int nCount)
{
	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject.m_hObject);
	if(!pPlayer)
		return false;

	return pPlayer->GiveItem(m_pType->m_nID, nCount, true);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::Remove   [0x100cc570]
//
//	PURPOSE:	Hides the item until it respawns, or removes it.
// ----------------------------------------------------------------------- //

void pickupItem_t::Remove(bool bForce)
{
	SetUserFlags(m_hObject, GetUserFlags(m_hObject) & ~1);
	SetFlags(m_hObject, GetFlags(m_hObject) & ~(FLAG_VISIBLE | FLAG_TOUCH_NOTIFY));
	SetFlags(m_hObject, GetFlags(m_hObject) & ~FLAG_GRAVITY);

	if(m_bRespawn && !bForce)
	{
		m_bWaitRespawn = m_bRespawn;
		m_fRespawnLeft = m_fRespawnTime;
		return;
	}

	if(m_bFromLevel)
	{
		switch(m_pType->m_nID)
		{
			case ITEM_MAGMAAMMO:
			case ITEM_WATERAMMO:
			case ITEM_AIRAMMO:
			case ITEM_EARTHAMMO:
			case ITEM_HEALTH:
			case ITEM_BLOODROSE:
				break;

			default:
				g_nLevelItemsTaken++;
				break;
		}
	}

	if(m_hObject)
		g_pServerDE->RemoveObject(m_hObject);

	if(m_nSource != ITEMSOURCE_NONE)
	{
		g_ItemCounts.m_nSource[m_nSource]--;
		g_ItemCounts.m_nAll--;
	}
}


void pickupItem_t::SetRespawnPos(DVector *pPos)
{
	m_vRespawnPos = *pPos;
	m_bRespawnSameSpot = true;
}


void pickupItem_t::SetRespawnSequence(bool bOn)
{
	m_bRespawnSequence = bOn;

	if(!bOn)
		SetUserFlags(m_hObject, GetUserFlags(m_hObject) | 2);
	else
		SetUserFlags(m_hObject, GetUserFlags(m_hObject) & ~2);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::SendPickup   [0x100cc700]
//
//	PURPOSE:	Tells all the clients which player got the item.
// ----------------------------------------------------------------------- //

void pickupItem_t::SendPickup(CPlayerObj *pPlayer)
{
	HCLIENT hClient = pPlayer->m_hClient;
	if(!hClient)
		return;

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_PICKUPS_SOUND);
	if(!hWrite)
		return;

	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_pType->m_nID);
	DBYTE nClient = (DBYTE)g_pServerDE->GetClientID(hClient);
	g_pServerDE->WriteToMessageByte(hWrite, nClient);
	g_pServerDE->EndMessage(hWrite);
}


void pickupItem_t::SetLifetime(float fTime)
{
	m_LifeTimer.Start(fTime);
}


void pickupItem_t::SetSource(int nSource)
{
	m_nSource = nSource;

	if(nSource != ITEMSOURCE_NONE)
	{
		g_ItemCounts.m_nSource[nSource]++;
		g_ItemCounts.m_nAll++;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::SaveObject   [0x100cc7d0]
// ----------------------------------------------------------------------- //

void pickupItem_t::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBaseClass::SaveObject(hWrite, dwParam);

	g_pServerDE->WriteToMessageString(hWrite, m_Name.m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFromLevel);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRespawn);
	SaveFloat(hWrite, m_fRespawnTime);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nCount);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSpawnImmediately);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRespawnOnTimer);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRespawnSequence);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRespawnSameSpot);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vRespawnPos);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStopped);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStopNext);
	g_pServerDE->WriteToMessageByte(hWrite, m_bWaitRespawn);
	SaveFloat(hWrite, m_fRespawnLeft);
	SaveFloat(hWrite, m_fRemoveTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRemoveAtTime);
	g_pServerDE->WriteToMessageByte(hWrite, m_bRemoveIfOwned);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pickupItem_t::LoadObject   [0x100cc930]
// ----------------------------------------------------------------------- //

void pickupItem_t::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBaseClass::LoadObject(hRead, dwParam);

	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bFromLevel = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bRespawn = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fRespawnTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nCount = g_pServerDE->ReadFromMessageDWord(hRead);
	m_bSpawnImmediately = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bRespawnOnTimer = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bRespawnSequence = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bRespawnSameSpot = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	g_pServerDE->ReadFromMessageVector(hRead, &m_vRespawnPos);
	m_bStopped = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bStopNext = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bWaitRespawn = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_fRespawnLeft = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fRemoveTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bRemoveAtTime = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bRemoveIfOwned = g_pServerDE->ReadFromMessageByte(hRead);

	if(m_bWaitRespawn)
	{
		SetUserFlags(m_hObject, GetUserFlags(m_hObject) & ~1);
		SetFlags(m_hObject, GetFlags(m_hObject) & ~FLAG_VISIBLE);
	}
}


BEGIN_CLASS(healthItem_t)
	ADD_BOOLPROP_FLAG(Small (10), 1, 0)
	ADD_BOOLPROP_FLAG(Medium (30), 0, 0)
	ADD_BOOLPROP_FLAG(Large (60), 0, 0)
	ADD_LONGINTPROP_FLAG(Custom Amount, 0, 0)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(healthItem_t, pickupItem_t, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(healthItem_t)		// 0x100ccd90


healthItem_t::healthItem_t()
{
	m_bLarge = 1;
	m_nCustomAmount = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	healthItem_t::PreCreate   [0x100cce40]
// ----------------------------------------------------------------------- //

void healthItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_HEALTH];
	pickupItem_t::PreCreate(pCreate, nType);

	if(nType == 3)
		return;

	m_nCustomAmount = 0;
	if(nType == 1 || nType == 2)
	{
		PropReader prop;
		prop.GetLong(&m_bSmall, "Small (10)");
		prop.GetLong(&m_bMedium, "Medium (30)");
		prop.GetLong(&m_bLarge, "Large (60)");
		prop.GetLong(&m_nCustomAmount, "Custom Amount");
	}
	else
		m_nCustomAmount = 10;

	if(m_nCustomAmount)
		m_nCount = m_nCustomAmount;
	else if(m_bLarge)
		m_nCount = 60;
	else if(m_bMedium)
		m_nCount = 30;
	else if(m_bSmall)
		m_nCount = 10;
	else
		m_nCount = 10;

	SetModel(pCreate);
}


void healthItem_t::SetModel(ObjectCreate *pCreate)
{
	if(m_nCount < 20)
		return;

	if(m_nCount < 45)
	{
		pCreate->SetFilename("models/pickups/health_medium.abc");
		pCreate->SetSkinName("skins/pickups/health_medium.dtx");
	}
	else
	{
		pCreate->SetFilename("models/pickups/health_large.abc");
		pCreate->SetSkinName("skins/pickups/health_large.dtx");
	}
}


static bool UseHealth(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot)		// 0x100cd070
{
	healthItem_t *pItem = healthItem_t::FromHandle(hItem.m_hObject);
	int nCount;
	if(pItem)
		nCount = pItem->m_nCount;
	else
		nCount = 10;

	return pPlayer->GiveItem(ITEM_HEALTH, nCount, true);
}


void healthItem_t::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	pickupItem_t::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageDWord(hWrite, m_bLarge);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nCustomAmount);
}


void healthItem_t::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	pickupItem_t::LoadObject(hRead, dwParam);
	m_bLarge = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nCustomAmount = g_pServerDE->ReadFromMessageDWord(hRead);
}


BEGIN_CLASS(powerShardItem_t)
END_CLASS_DEFAULT_FLAGS(powerShardItem_t, pickupItem_t, NULL, NULL, 0)


void powerShardItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_BLACKDIAMOND];
	pickupItem_t::PreCreate(pCreate, nType);

	*pCreate->m_pFlags |= FLAG_ENVIRONMENTMAP;
	*pCreate->m_pFlags2 |= 0x20;
	pCreate->SetEnvMapName("textures/metal2.dtx");
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	powerShardItem_t::TouchNotify   [0x100cd2a0]
//
//	PURPOSE:	40 diamonds give a rage orb, or the rage.
// ----------------------------------------------------------------------- //

void powerShardItem_t::TouchNotify(ObjectRef hObject, float fForce)
{
	pickupItem_t::TouchNotify(hObject, fForce);

	CPlayerObj *pPlayer = CPlayerObj::FromHandle(hObject.m_hObject);
	if(!pPlayer)
		return;

	int nCount = pPlayer->m_pInventory->GetCount(ITEM_BLACKDIAMOND);
	if(nCount >= 40)
	{
		pPlayer->m_pInventory->Remove(ITEM_BLACKDIAMOND, nCount);
		if(!pPlayer->m_pInventory->GetCount(ITEM_RAGEORB))
			pPlayer->m_pInventory->AddAndSend(ITEM_RAGEORB);
		else
			pPlayer->StartRage(60.0f);
	}
}


static bool UseBlackDiamond(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot)		// 0x100cd320
{
	int nCount = pPlayer->m_pInventory->GetCount(ITEM_BLACKDIAMOND);
	pPlayer->m_pInventory->Remove(ITEM_BLACKDIAMOND, nCount);
	pPlayer->StartRage((float)(nCount + 1));
	return true;
}


BEGIN_CLASS(bloodRoseItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(bloodRoseItem_t, pickupItem_t, NULL, NULL, 0)


void bloodRoseItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_BLOODROSE];
	pickupItem_t::PreCreate(pCreate, nType);
}


static bool UseBloodRose(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot)		// 0x100cd4e0
{
	return pPlayer->AddBonusHealth(100.0f);
}


BEGIN_CLASS(invulnerabilityItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(invulnerabilityItem_t, pickupItem_t, NULL, NULL, 0)


void invulnerabilityItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_ANGELCHARM];
	pickupItem_t::PreCreate(pCreate, nType);
}


static bool UseAngelCharm(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot)		// 0x100cd670
{
	pPlayer->StartInvulnerability(30.0f);
	return true;
}


BEGIN_CLASS(pamphletItem_t)
	ADD_STRINGPROP_FLAG(Filename, "", 0)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(pamphletItem_t, pickupItem_t, NULL, NULL, 0)


pamphletItem_t::pamphletItem_t()
{
	m_Filename.m_Name[0] = 0;
}


void pamphletItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_PAMPHLET];
	pickupItem_t::PreCreate(pCreate, nType);

	if(nType == 3)
		return;

	PropReader prop;
	prop.GetString256(m_Filename.m_Name, "Filename");
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	pamphletItem_t::GiveTo   [0x100cd8c0]
// ----------------------------------------------------------------------- //

bool pamphletItem_t::GiveTo(ObjectRef hObject, int nCount)
{
	char *pName = m_Filename.m_Name;

	if(!pName || strlen(pName) < 4)
	{
		ConsolePrintf("Pamphlet Error: Invalid filename");
		return false;
	}

	if(!pickupItem_t::GiveTo(hObject, nCount))
		return false;

	char nIndex = g_pPamphletIndices->Find(pName);
	if(nIndex >= 0)
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_PAMPHLET);
		g_pServerDE->WriteToMessageByte(hWrite, nIndex);
		g_pServerDE->EndMessage(hWrite);
	}
	else
	{
		HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_PAMPHLET_STRING);
		g_pServerDE->WriteToMessageString(hWrite, pName);
		g_pServerDE->EndMessage(hWrite);
	}

	return true;
}


void pamphletItem_t::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	pickupItem_t::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageString(hWrite, m_Filename.m_Name);
}


void pamphletItem_t::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	pickupItem_t::LoadObject(hRead, dwParam);
	m_Filename.Set(g_pServerDE->ReadFromMessageString(hRead));
}


BEGIN_CLASS(rageOrbItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(rageOrbItem_t, pickupItem_t, NULL, NULL, 0)


void rageOrbItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_RAGEORB];
	pickupItem_t::PreCreate(pCreate, nType);
}


static bool UseRageOrb(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot)		// 0x100cdc30
{
	pPlayer->StartRage(60.0f);
	return true;
}


BEGIN_CLASS(purifierItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(purifierItem_t, pickupItem_t, NULL, NULL, 0)


void purifierItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->m_pFilename[0] = 0;
	pCreate->m_pSkinName[0] = 0;
	m_pType = &g_ItemTypes[ITEM_PURIFIER];
	pickupItem_t::PreCreate(pCreate, nType);
}


static bool UsePurifier(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot)		// 0x100cdde0
{
	return pPlayer->StartPurifier(30.0f);
}


BEGIN_CLASS(chaosHeartItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(chaosHeartItem_t, pickupItem_t, NULL, NULL, 0)


void chaosHeartItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_CHAOSHEART];
	pickupItem_t::PreCreate(pCreate, nType);
}


static bool UseChaosHeart(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot)		// 0x100cdf80
{
	pPlayer->StartChaosHeart(30.0f);
	return true;
}


BEGIN_CLASS(hawkEyesItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(hawkEyesItem_t, pickupItem_t, NULL, NULL, 0)


void hawkEyesItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_HAWKEYES];
	pickupItem_t::PreCreate(pCreate, nType);

	if(nType != 3 && m_nCount == 1)
		m_nCount = 30;
}


static bool UseHawkEyes(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot)
{
	return true;
}


BEGIN_CLASS(crystalBallItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(crystalBallItem_t, pickupItem_t, NULL, NULL, 0)


void crystalBallItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_CRYSTALBALL];
	pickupItem_t::PreCreate(pCreate, nType);
}


static bool UseCrystalBall(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot)
{
	return true;
}


BEGIN_CLASS(ultimateWeaponItem_t)
END_CLASS_DEFAULT_FLAGS(ultimateWeaponItem_t, pickupItem_t, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(ultimateWeaponItem_t)		// 0x100ce3c0, 0x100ce440


void ultimateWeaponItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_ULTIMATEWEAPON];
	pickupItem_t::PreCreate(pCreate, nType);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ultimateWeaponItem_t::InitialUpdate   [0x100ce4b0]
// ----------------------------------------------------------------------- //

void ultimateWeaponItem_t::InitialUpdate(int nType)
{
	pickupItem_t::InitialUpdate(nType);

	if(nType == 3)
		return;

	g_pServerDE->SetObjectColor(m_hObject, 0.0f, 0.0f, 0.0f, 0.0f);

	HMESSAGEWRITE hWrite = g_pServerDE->StartSpecialEffectMessage(this);
	g_pServerDE->WriteToMessageByte(hWrite, SFX_ITEM);
	g_pServerDE->WriteToMessageByte(hWrite, 7);
	g_pServerDE->WriteToMessageByte(hWrite, m_pType->GetSFXNumber());
	g_pServerDE->EndMessage(hWrite);
	SetUserFlags(m_hObject, GetUserFlags(m_hObject) | 1);
}


// The ultimate weapon of the player's character.
static bool UseUltimateWeapon(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot)		// 0x100ce570
{
	ultimateWeaponItem_t *pItem = ultimateWeaponItem_t::FromHandle(hItem.m_hObject);
	if(!pItem)
		return false;

	int nWeapon;
	switch(pPlayer->m_nCharacter)
	{
		case 0:		nWeapon = ITEM_STARGAZE;		break;
		case 1:		nWeapon = ITEM_SPIRITLANCE;		break;
		case 2:		nWeapon = ITEM_GALAXION;		break;
		case 3:		nWeapon = ITEM_DRACO;			break;
		default:	return false;
	}

	return pPlayer->GiveItem(nWeapon, 1, true);
}


ItemUseFn g_ItemUseFns[NUM_ITEMS] =
{
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,		// the weapons
	0, 0, 0, 0, 0, 0, 0,								// the ammo
	UseHealth,
	UseAngelCharm,
	0,													// the pamphlet
	UseBloodRose,
	UseJackInTheBox,
	UsePickupTrigger,
	UseRageOrb,
	UseBlackDiamond,
	UsePurifier,
	UseChaosHeart,
	UseHawkEyes,
	UseCrystalBall,
	UseUltimateWeapon,
	0, 0, 0,											// the key and the ticket
	UseArmor,
	UseArmor,
	UseArmor,
	UseArmor,
	UseArmor,
	UseArmor,
	0, 0
};


void ItemCounts::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageDWord(hWrite, m_nAll);
	g_pServerDE->WriteToMessageByte(hWrite, NUM_ITEMSOURCES);
	for(int i = 0; i < NUM_ITEMSOURCES; i++)
		g_pServerDE->WriteToMessageDWord(hWrite, m_nSource[i]);
}


void ItemCounts::Load(HMESSAGEREAD hRead)
{
	m_nAll = g_pServerDE->ReadFromMessageDWord(hRead);
	int nCount = g_pServerDE->ReadFromMessageByte(hRead);
	for(int i = 0; i < nCount; i++)
	{
		if(i < NUM_ITEMSOURCES)
			m_nSource[i] = g_pServerDE->ReadFromMessageDWord(hRead);
		else
			g_pServerDE->ReadFromMessageDWord(hRead);
	}
}
