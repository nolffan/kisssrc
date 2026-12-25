// AmmoItem.cpp -- ammoItem_t and the four types of ammo.
//
// object.lto 0x100c7550 to 0x100c8020.

#include "AmmoItem.h"
#include "ObjectCreate.h"
#include "PropReader.h"


BEGIN_CLASS(ammoItem_t)
	ADD_BOOLPROP_FLAG(Small (10), 1, 0)
	ADD_BOOLPROP_FLAG(Medium (40), 0, 0)
	ADD_BOOLPROP_FLAG(Large (100), 0, 0)
	ADD_LONGINTPROP_FLAG(Custom Amount, 0, 0)
END_CLASS_DEFAULT_FLAGS(ammoItem_t, pickupItem_t, NULL, NULL, 0)


// ----------------------------------------------------------------------- //
//	ROUTINE:	ammoItem_t::PreCreate   [0x100c75d0]
// ----------------------------------------------------------------------- //

void ammoItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	pickupItem_t::PreCreate(pCreate, nType);

	if(nType == 3)
		return;

	m_nCustomAmount = 0;
	if(nType == 1 || nType == 2)
	{
		PropReader prop;
		prop.GetBool(&m_bSmall, "Small (10)");
		prop.GetBool(&m_bMedium, "Medium (40)");
		prop.GetBool(&m_bLarge, "Large (100)");
		prop.GetLong(&m_nCustomAmount, "Custom Amount");
	}
	else
		m_nCustomAmount = 10;

	if(m_nCustomAmount)
		m_nCount = m_nCustomAmount;
	else if(m_bLarge)
		m_nCount = 100;
	else if(m_bMedium)
		m_nCount = 40;
	else if(m_bSmall)
		m_nCount = 10;
	else
		m_nCount = 10;
}


void ammoItem_t::SetModel(ObjectCreate *pCreate)
{
	if(m_nCount < 25)
		return;

	if(m_nCount < 70)
		pCreate->SetFilename("models/pickups/ammo_med.abc");
	else
		pCreate->SetFilename("models/pickups/ammo_large.abc");
}


void ammoItem_t::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	pickupItem_t::SaveObject(hWrite, dwParam);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSmall);
	g_pServerDE->WriteToMessageByte(hWrite, m_bMedium);
	g_pServerDE->WriteToMessageByte(hWrite, m_bLarge);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nCustomAmount);
}


void ammoItem_t::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	pickupItem_t::LoadObject(hRead, dwParam);
	m_bSmall = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bMedium = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_bLarge = g_pServerDE->ReadFromMessageByte(hRead) != 0;
	m_nCustomAmount = g_pServerDE->ReadFromMessageDWord(hRead);
}


BEGIN_CLASS(waterAmmoItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(waterAmmoItem_t, ammoItem_t, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(waterAmmoItem_t)		// 0x100c79d0


void waterAmmoItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_WATERAMMO];
	ammoItem_t::PreCreate(pCreate, nType);

	if(nType != 3)
		SetModel(pCreate);
}


BEGIN_CLASS(fireAmmoItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(fireAmmoItem_t, ammoItem_t, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(fireAmmoItem_t)		// 0x100c7bb0


void fireAmmoItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_MAGMAAMMO];
	ammoItem_t::PreCreate(pCreate, nType);

	if(nType != 3)
		SetModel(pCreate);
}


BEGIN_CLASS(airAmmoItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(airAmmoItem_t, ammoItem_t, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(airAmmoItem_t)		// 0x100c7db0


void airAmmoItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_AIRAMMO];
	ammoItem_t::PreCreate(pCreate, nType);

	if(nType != 3)
		SetModel(pCreate);
}


BEGIN_CLASS(earthAmmoItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(earthAmmoItem_t, ammoItem_t, NULL, NULL, 0)


IMPLEMENT_GAMECLASS(earthAmmoItem_t)		// 0x100c7f90


void earthAmmoItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_EARTHAMMO];
	ammoItem_t::PreCreate(pCreate, nType);

	if(nType != 3)
		SetModel(pCreate);
}
