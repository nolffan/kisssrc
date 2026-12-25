// ArmorItem.cpp -- armorItem_t and the pieces of armor.
//
// object.lto 0x100c8020 to 0x100c8e10.

#include "ArmorItem.h"
#include "ObjectCreate.h"
#include "ObjectFlags.h"
#include "PlayerObj.h"
#include "PropReader.h"
#include "ServerShell.h"

// The value of the item that the player touches, for UseArmor.
static bool	g_bGiveArmor = true;			// 0x1013e1b8


BEGIN_CLASS(armorItem_t)
	ADD_BOOLPROP_FLAG(ReallyGiveArmor, 0, 0)
END_CLASS_DEFAULT_FLAGS(armorItem_t, pickupItem_t, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(armorItem_t)		// 0x100c8170


// ----------------------------------------------------------------------- //
//	ROUTINE:	armorItem_t::PreCreate   [0x100c81f0]
// ----------------------------------------------------------------------- //

void armorItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	pickupItem_t::PreCreate(pCreate, nType);

	if(nType == 1 || nType == 2)
	{
		PropReader prop;
		prop.GetByte((DBYTE*)&m_bReallyGiveArmor, "ReallyGiveArmor");
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	armorItem_t::InitialUpdate   [0x100c8240]
// ----------------------------------------------------------------------- //

void armorItem_t::InitialUpdate(int nType)
{
	pickupItem_t::InitialUpdate(nType);

	if(nType == 3)
		return;

	g_pServerDE->SetObjectColor(m_hObject, 0.0f, 0.0f, 0.0f, 0.0f);

	HMESSAGEWRITE hWrite = g_pServerDE->StartSpecialEffectMessage(this);
	g_pServerDE->WriteToMessageByte(hWrite, SFX_ITEM);
	g_pServerDE->WriteToMessageByte(hWrite, 6);
	g_pServerDE->WriteToMessageByte(hWrite, m_pType->GetSFXNumber());
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_pType->m_nID);
	g_pServerDE->EndMessage(hWrite);
	SetUserFlags(m_hObject, GetUserFlags(m_hObject) | 1);
}


bool UseArmor(ObjectRef hItem, CPlayerObj *pPlayer, DVector vPos, DRotation rRot)
{
	armorItem_t *pItem = armorItem_t::FromHandle(hItem.m_hObject);
	if(pItem && g_bGiveArmor == true)
		pPlayer->GiveArmor(pItem->m_pType->m_nID);

	return true;
}


void armorItem_t::TouchNotify(ObjectRef hObject, float fForce)
{
	if(g_pServerShell->GetGameInfo()->m_nType)
		g_bGiveArmor = true;
	else
		g_bGiveArmor = m_bReallyGiveArmor;

	pickupItem_t::TouchNotify(hObject, fForce);
}


BEGIN_CLASS(gauntletsArmorItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(gauntletsArmorItem_t, armorItem_t, NULL, NULL, 0)


void gauntletsArmorItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_GAUNTLETS];
	armorItem_t::PreCreate(pCreate, nType);
}


void gauntletsArmorItem_t::Update()
{
	GameInfo *pInfo = g_pServerShell->GetGameInfo();
	if(pInfo->m_nType && pInfo && (pInfo->m_dwFlags3c & 0x1))
	{
		Remove(true);
		return;
	}

	armorItem_t::Update();
}


BEGIN_CLASS(bootsArmorItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(bootsArmorItem_t, armorItem_t, NULL, NULL, 0)


void bootsArmorItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_BOOTS];
	armorItem_t::PreCreate(pCreate, nType);
}


void bootsArmorItem_t::Update()
{
	GameInfo *pInfo = g_pServerShell->GetGameInfo();
	if(pInfo->m_nType && pInfo && (pInfo->m_dwFlags3c & 0x4))
	{
		Remove(true);
		return;
	}

	armorItem_t::Update();
}


BEGIN_CLASS(beltArmorItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(beltArmorItem_t, armorItem_t, NULL, NULL, 0)


void beltArmorItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_BELT];
	armorItem_t::PreCreate(pCreate, nType);
}


void beltArmorItem_t::Update()
{
	GameInfo *pInfo = g_pServerShell->GetGameInfo();
	if(pInfo->m_nType && pInfo && (pInfo->m_dwFlags3c & 0x2))
	{
		Remove(true);
		return;
	}

	armorItem_t::Update();
}


BEGIN_CLASS(breastplateArmorItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(breastplateArmorItem_t, armorItem_t, NULL, NULL, 0)


void breastplateArmorItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_BREASTPLATE];
	armorItem_t::PreCreate(pCreate, nType);
}


void breastplateArmorItem_t::Update()
{
	GameInfo *pInfo = g_pServerShell->GetGameInfo();
	if(pInfo->m_nType && pInfo && (pInfo->m_dwFlags3c & 0x10))
	{
		Remove(true);
		return;
	}

	armorItem_t::Update();
}


BEGIN_CLASS(shoulderplatesArmorItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(shoulderplatesArmorItem_t, armorItem_t, NULL, NULL, 0)


void shoulderplatesArmorItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_SHOULDERPLATES];
	armorItem_t::PreCreate(pCreate, nType);
}


void shoulderplatesArmorItem_t::Update()
{
	GameInfo *pInfo = g_pServerShell->GetGameInfo();
	if(pInfo->m_nType && pInfo && (pInfo->m_dwFlags3c & 0x8))
	{
		Remove(true);
		return;
	}

	armorItem_t::Update();
}


BEGIN_CLASS(maskArmorItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(maskArmorItem_t, armorItem_t, NULL, NULL, 0)


void maskArmorItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_MASK];
	armorItem_t::PreCreate(pCreate, nType);
}


void maskArmorItem_t::Update()
{
	GameInfo *pInfo = g_pServerShell->GetGameInfo();
	if(pInfo->m_nType && pInfo && (pInfo->m_dwFlags3c & 0x20))
	{
		Remove(true);
		return;
	}

	armorItem_t::Update();
}
