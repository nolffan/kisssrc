// ItemTypes.cpp -- the table of the item types, and the inventory of a player.
//
// object.lto 0x100dd060 to 0x100dd280. The names are ours, but for the
// strings.

#include "ItemTypes.h"
#include "Inventory.h"


ItemType g_ItemTypes[NUM_ITEMS] =
{
	{ITEM_NONE, 0, "None", 0, 0, 0, 0, 0x800},
	{ITEM_WEAPON_START, 0, "WEAPON_START", 0, 0, 0, 0, 0x800},
	{ITEM_FISTS, 0, "Fists", 0, 0, "sounds/pickups/weaponpickup.wav", 7, 0x41},
	{ITEM_BEASTCLAWS, 0, "BeastClaws", 0, 0, "sounds/pickups/weaponpickup.wav", 7, 0x8041},
	{ITEM_PUNISHER, 0, "Punisher", 0, 0, "sounds/pickups/weaponpickup.wav", 7, 0x1041},
	{ITEM_THORNBLADE, 0, "Thornblade", 0, 0, "sounds/pickups/weaponpickup.wav", 7, 0x2041},
	{ITEM_TWISTER, 0, "Twister", 0, 0, "sounds/pickups/weaponpickup.wav", 7, 0x4041},
	{ITEM_SCOURGE, 0, "Scourge", "models/pickups/pu_scourge.abc", "skins/player/weapons/3rdscourge.dtx", "sounds/pickups/weaponpickup.wav", 7, 0x41},
	{ITEM_MAGMACANNON, 0, "MagmaCannon", "models/pickups/pu_magmacannon.abc", "skins/player/weapons/3rdmagmacannon.dtx", "sounds/pickups/weaponpickup.wav", 7, 0x41},
	{ITEM_ZEROCANNON, 0, "ZeroCannon", "models/pickups/pu_zerocannon.abc", "skins/player/weapons/3rdzerocannon.dtx", "sounds/pickups/weaponpickup.wav", 7, 0x41},
	{ITEM_WINDBLADE, 0, "Windblade", "models/pickups/pu_windblade.abc", "skins/player/weapons/3rdwindblade.dtx", "sounds/pickups/weaponpickup.wav", 7, 0x41},
	{ITEM_DRACO, 0, "Draco", "models/pickups/pu_draco.abc", "skins/weapons/draco/draco.dtx", "sounds/pickups/weaponpickup.wav", 7, 0x41},
	{ITEM_GALAXION, 0, "Galaxion", "models/pickups/pu_galaxion.abc", "skins/player/weapons/3rdgalaxion.dtx", "sounds/pickups/weaponpickup.wav", 7, 0x41},
	{ITEM_SPIRITLANCE, 0, "SpiritLance", "models/pickups/pu_spiritlance.abc", "skins/player/weapons/3rdspiritlance.dtx", "sounds/pickups/weaponpickup.wav", 7, 0x41},
	{ITEM_STARGAZE, 0, "Stargaze", "models/pickups/pu_stargaze.abc", "skins/player/weapons/3rdstargaze.dtx", "sounds/pickups/weaponpickup.wav", 7, 0x41},
	{ITEM_WEAPON_END, 0, "WEAPON_END", 0, 0, 0, 0, 0x800},
	{ITEM_AMMO_START, 0, "AMMO_START", 0, 0, 0, 0, 0x800},
	{ITEM_MAGMAAMMO, 0, "MagmaAmmo", "models/pickups/ammo.abc", "skins/pickups/ammo_f.dtx", "sounds/pickups/instantpickup1.wav", 0, 0x1021},
	{ITEM_WATERAMMO, 0, "WaterAmmo", "models/pickups/ammo.abc", "skins/pickups/ammo_w.dtx", "sounds/pickups/instantpickup1.wav", 0, 0x2021},
	{ITEM_AIRAMMO, 0, "AirAmmo", "models/pickups/ammo.abc", "skins/pickups/ammo_a.dtx", "sounds/pickups/instantpickup1.wav", 0, 0x4021},
	{ITEM_EARTHAMMO, 0, "EarthAmmo", "models/pickups/ammo.abc", "skins/pickups/ammo_e.dtx", "sounds/pickups/instantpickup1.wav", 0, 0x8021},
	{ITEM_AMMO_END, 0, "AMMO_END", 0, 0, 0, 0, 0x800},
	{ITEM_PICKUP_START, 0, "PICKUP_START", 0, 0, 0, 0, 0x800},
	{ITEM_HEALTH, 0, "Health", "models/pickups/health_small.abc", "skins/pickups/health_small.dtx", "sounds/pickups/instantpickup1.wav", 1, 0x82},
	{ITEM_ANGELCHARM, 0, "AngelCharm", "models/pickups/angelcharm.abc", "skins/pickups/angelcharm.dtx", "sounds/pickups/instantpickup1.wav", 2, 0x22},
	{ITEM_PAMPHLET, 0, "Pamphlet", "models/pickups/pamphlet.abc", "skins/pickups/pamphlet.dtx", "sounds/pickups/invpickup1.wav", 5, 0x10},
	{ITEM_BLOODROSE, 0, "BloodRose", "models/pickups/bloodrose.abc", "skins/pickups/bloodrose.dtx", "sounds/pickups/instantpickup1.wav", 1, 0x82},
	{ITEM_JACKINTHEBOX, 0, "JackInTheBox", "models/pickups/jackinbox.abc", "skins/pickups/jackinbox.dtx", "sounds/pickups/invpickup1.wav", 0, 0x10},
	{ITEM_PICKUPTRIGGER, 0, "PickupTrigger", 0, 0, 0, 255, 0x2},
	{ITEM_RAGEORB, 0, "RageOrb", "models/pickups/rageskull.abc", "skins/pickups/rageorb.dtx", "sounds/pickups/invpickup1.wav", 2, 0x1010},
	{ITEM_BLACKDIAMOND, 0, "BlackDiamond", "models/pickups/blackdiamond.abc", "skins/pickups/blackdiamond.dtx", "sounds/pickups/diamond.wav", 2, 0x8},
	{ITEM_PURIFIER, 0, "Purifier", 0, 0, "sounds/pickups/invpickup1.wav", 2, 0x40},
	{ITEM_CHAOSHEART, 0, "ChaosHeart", "models/pickups/chaosheart.abc", "skins/pickups/chaosheart.dtx", "sounds/pickups/invpickup1.wav", 2, 0x22},
	{ITEM_HAWKEYES, 0, "HawkEyes", "models/pickups/hawkeyes.abc", "skins/pickups/hawkeyes.dtx", "sounds/pickups/invpickup1.wav", 2, 0x140},
	{ITEM_CRYSTALBALL, 0, "CrystalBall", "models/pickups/crystalball.abc", "skins/player/raven/raventable.dtx", "sounds/pickups/invpickup1.wav", 2, 0x120},
	{ITEM_ULTIMATEWEAPON, 0, "UltimateWeapon", 0, 0, "sounds/pickups/weaponpickup.wav", 7, 0x42},
	{ITEM_KEY, 0, "Key", "models/pickups/key.abc", "skins/pickups/key.dtx", "sounds/pickups/invpickup1.wav", 2, 0x20},
	{ITEM_TICKET, 0, "Ticket", "models/pickups/ticket.abc", "skins/pickups/ticket.dtx", "sounds/pickups/invpickup1.wav", 2, 0x20},
	{ITEM_ARMOR_START, 0, "ARMOR_START", 0, 0, 0, 0, 0x800},
	{ITEM_GAUNTLETS, 0, "Gauntlets", 0, 0, "sounds/pickups/armorpickup2.wav", 4, 0x42},
	{ITEM_BOOTS, 0, "Boots", 0, 0, "sounds/pickups/armorpickup2.wav", 4, 0x42},
	{ITEM_BELT, 0, "Belt", 0, 0, "sounds/pickups/armorpickup2.wav", 4, 0x42},
	{ITEM_BREASTPLATE, 0, "Breastplate", 0, 0, "sounds/pickups/armorpickup2.wav", 4, 0x42},
	{ITEM_SHOULDERPLATES, 0, "ShoulderPlates", 0, 0, "sounds/pickups/armorpickup2.wav", 4, 0x42},
	{ITEM_MASK, 0, "Mask", 0, 0, "sounds/pickups/armorpickup2.wav", 4, 0x42},
	{ITEM_ARMOR_END, 0, "ARMOR_END", 0, 0, 0, 0, 0x800},
	{ITEM_PICKUP_END, 0, "PICKUP_END", 0, 0, 0, 0, 0x800},
};

// The weapons of each character.
int g_CharacterWeapons[NUM_CHARACTERS][NUM_CHARACTER_WEAPONS] =
{
	{ITEM_THORNBLADE, ITEM_SCOURGE, ITEM_ZEROCANNON, ITEM_MAGMACANNON, ITEM_WINDBLADE, ITEM_STARGAZE},
	{ITEM_BEASTCLAWS, ITEM_SCOURGE, ITEM_ZEROCANNON, ITEM_MAGMACANNON, ITEM_WINDBLADE, ITEM_SPIRITLANCE},
	{ITEM_TWISTER, ITEM_SCOURGE, ITEM_ZEROCANNON, ITEM_MAGMACANNON, ITEM_WINDBLADE, ITEM_GALAXION},
	{ITEM_PUNISHER, ITEM_SCOURGE, ITEM_ZEROCANNON, ITEM_MAGMACANNON, ITEM_WINDBLADE, ITEM_DRACO},
};


InventoryKey::InventoryKey()
{
	m_pName = 0;
	m_nID = 0;
}


InventoryNode::InventoryNode()
{
	m_nCount = 0;
	m_pPrev = 0;
	m_pNext = 0;
}


Inventory::Inventory()
{
	m_pTail = 0;
	m_pHead = 0;
	m_nTypes = 0;
}


Inventory::~Inventory()
{
}


#ifdef CLIENTSHELL

void Inventory::Init()
{
	if(m_pHead)
		Clear();
	m_pTail = 0;
	m_pHead = 0;
	m_nTypes = 0;
}

#endif


void Inventory::AddOne(int nID)
{
	InventoryNode *pNode = Find(nID);
	if(!pNode)
		pNode = AddNode(nID);

	pNode->m_nCount++;
}


InventoryNode* Inventory::Add(int nID, int nCount)
{
	InventoryNode *pNode = Find(nID);
	if(!pNode)
		pNode = AddNode(nID);

	pNode->m_nCount = pNode->m_nCount + nCount;
	return pNode;
}


bool Inventory::RemoveOne(int nID)
{
	return Remove(nID, 1);
}


bool Inventory::Remove(int nID, int nCount)
{
	InventoryNode *pNode = Find(nID);
	if(!pNode)
		return false;

	pNode->m_nCount -= nCount;
	if(pNode->m_nCount <= 0)
		RemoveNode(pNode);

	return true;
}


#ifdef CLIENTSHELL

void Inventory::Clear()
{
	while(m_pHead)
		Remove(m_pHead->m_nID, m_pHead->m_nCount);
}

#endif


InventoryNode* Inventory::Find(int nID)
{
	for(InventoryNode *pNode = m_pHead; pNode; pNode = pNode->m_pNext)
	{
		if(pNode->m_nID == nID)
			return pNode;
	}

	return 0;
}


int Inventory::GetCount(int nID)
{
	InventoryNode *pNode = Find(nID);
	if(pNode)
		return pNode->m_nCount;

	return 0;
}


#ifdef CLIENTSHELL

void Inventory::SetCount(int nID, int nCount)
{
	InventoryNode *pNode = Find(nID);
	if(!pNode)
	{
		pNode = AddNode(nID);
		pNode->m_nCount = nCount;
	}
	else
		pNode->m_nCount = nCount;
}

#endif


InventoryNode* Inventory::AddNode(int nID)
{
	InventoryNode *pNode = new InventoryNode;

	if(!m_pHead)
		m_pHead = pNode;

	pNode->m_pNext = 0;
	pNode->m_pPrev = m_pTail;
	if(m_pTail)
		m_pTail->m_pNext = pNode;
	m_pTail = pNode;

	pNode->m_pName = g_ItemTypes[nID].m_Unknown04;
	pNode->m_nID = nID;
	m_nTypes++;
	return pNode;
}


#ifdef CLIENTSHELL

void Inventory::RemoveAll(int nID)
{
	RemoveNode(Find(nID));
}

#endif


void Inventory::RemoveNode(InventoryNode *pNode)
{
	if(!pNode)
		return;

	if(pNode->m_pPrev)
		pNode->m_pPrev->m_pNext = pNode->m_pNext;
	if(pNode->m_pNext)
		pNode->m_pNext->m_pPrev = pNode->m_pPrev;
	if(pNode == m_pHead)
		m_pHead = pNode->m_pNext;
	if(pNode == m_pTail)
		m_pTail = pNode->m_pPrev;

	delete pNode;
	m_nTypes--;
}


void ItemType::Clear()
{
	m_nID = 0;
	m_Unknown04 = 0;
	m_pName = 0;
	m_pModel = 0;
	m_pSkin = 0;
	m_pSound = 0;
	m_Flags = 0;
}
