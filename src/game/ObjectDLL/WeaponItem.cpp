// WeaponItem.cpp -- weaponItem_t and the weapons that a player can pick up.
//
// object.lto 0x100ce6b0 to 0x100cf510.

#include "WeaponItem.h"


BEGIN_CLASS(weaponItem_t)
END_CLASS_DEFAULT_FLAGS(weaponItem_t, pickupItem_t, NULL, NULL, 0)


void weaponItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	pickupItem_t::PreCreate(pCreate, nType);
}


BEGIN_CLASS(magmaCannonItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(magmaCannonItem_t, weaponItem_t, NULL, NULL, 0)

IMPLEMENT_GAMECLASS(magmaCannonItem_t)		// 0x100ce930



void magmaCannonItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_MAGMACANNON];
	weaponItem_t::PreCreate(pCreate, nType);
}


BEGIN_CLASS(zeroCannonItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(zeroCannonItem_t, weaponItem_t, NULL, NULL, 0)

IMPLEMENT_GAMECLASS(zeroCannonItem_t)		// 0x100ceb00



void zeroCannonItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_ZEROCANNON];
	weaponItem_t::PreCreate(pCreate, nType);
}


BEGIN_CLASS(scourgeItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(scourgeItem_t, weaponItem_t, NULL, NULL, 0)

IMPLEMENT_GAMECLASS(scourgeItem_t)		// 0x100cecd0



void scourgeItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_SCOURGE];
	weaponItem_t::PreCreate(pCreate, nType);
}


BEGIN_CLASS(windbladeItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(windbladeItem_t, weaponItem_t, NULL, NULL, 0)

IMPLEMENT_GAMECLASS(windbladeItem_t)		// 0x100ceea0



void windbladeItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_WINDBLADE];
	weaponItem_t::PreCreate(pCreate, nType);
}


BEGIN_CLASS(galaxionItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(galaxionItem_t, weaponItem_t, NULL, NULL, 0)


void galaxionItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_GALAXION];
	weaponItem_t::PreCreate(pCreate, nType);
}


BEGIN_CLASS(stargazeItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(stargazeItem_t, weaponItem_t, NULL, NULL, 0)


void stargazeItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_STARGAZE];
	weaponItem_t::PreCreate(pCreate, nType);
}


BEGIN_CLASS(dracoItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(dracoItem_t, weaponItem_t, NULL, NULL, 0)


void dracoItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_DRACO];
	weaponItem_t::PreCreate(pCreate, nType);
}


BEGIN_CLASS(spiritlanceItem_t)
	ADD_VECTORPROP_VAL_FLAG(BoundingBox, 16.0f, 28.0f, 16.0f, PF_HIDDEN | PF_DIMS)
END_CLASS_DEFAULT_FLAGS(spiritlanceItem_t, weaponItem_t, NULL, NULL, 0)


void spiritlanceItem_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	m_pType = &g_ItemTypes[ITEM_SPIRITLANCE];
	weaponItem_t::PreCreate(pCreate, nType);
}
