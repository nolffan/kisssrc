// ItemTypes.h -- the table of the item types.
//
// object.lto 0x10141e38. The names of the types are in the retail binary.
// The other names are ours.

#ifndef __ITEMTYPES_H__
#define __ITEMTYPES_H__

#include "cpp_server_de.h"

enum ItemID
{
	ITEM_NONE,
	ITEM_WEAPON_START,
	ITEM_FISTS,
	ITEM_BEASTCLAWS,
	ITEM_PUNISHER,
	ITEM_THORNBLADE,
	ITEM_TWISTER,
	ITEM_SCOURGE,
	ITEM_MAGMACANNON,
	ITEM_ZEROCANNON,
	ITEM_WINDBLADE,
	ITEM_DRACO,
	ITEM_GALAXION,
	ITEM_SPIRITLANCE,
	ITEM_STARGAZE,
	ITEM_WEAPON_END,
	ITEM_AMMO_START,
	ITEM_MAGMAAMMO,
	ITEM_WATERAMMO,
	ITEM_AIRAMMO,
	ITEM_EARTHAMMO,
	ITEM_AMMO_END,
	ITEM_PICKUP_START,
	ITEM_HEALTH,
	ITEM_ANGELCHARM,
	ITEM_PAMPHLET,
	ITEM_BLOODROSE,
	ITEM_JACKINTHEBOX,
	ITEM_PICKUPTRIGGER,
	ITEM_RAGEORB,
	ITEM_BLACKDIAMOND,
	ITEM_PURIFIER,
	ITEM_CHAOSHEART,
	ITEM_HAWKEYES,
	ITEM_CRYSTALBALL,
	ITEM_ULTIMATEWEAPON,
	ITEM_KEY,
	ITEM_TICKET,
	ITEM_ARMOR_START,
	ITEM_GAUNTLETS,
	ITEM_BOOTS,
	ITEM_BELT,
	ITEM_BREASTPLATE,
	ITEM_SHOULDERPLATES,
	ITEM_MASK,
	ITEM_ARMOR_END,
	ITEM_PICKUP_END,
	NUM_ITEMS
};

// The bits of ItemType::m_Flags. Bits 12 to 15 are a number, which goes to
// the client with the effect of the item.
#define ITEMFLAG_INSTANT	(1<<1)		// The item works when the player touches it.
#define ITEMFLAG_SFX5		(1<<3)
#define ITEMFLAG_SFX0		(1<<4)
#define ITEMFLAG_SFX1		(1<<5)
#define ITEMFLAG_SFX3		(1<<6)
#define ITEMFLAG_SFX2		(1<<7)
#define ITEMFLAG_NOLIST		(1<<11)		// The command ListItems does not show the item.

// The size is 0x20.
struct ItemType
{
	void		Clear();			// 0x100dd260: does not set m_Unknown18

	int			GetSFXNumber()	{return (m_Flags >> 12) & 0xf;}

	int			m_nID;				// +0x00
	char		*m_Unknown04;		// +0x04: NULL in the table
	char		*m_pName;			// +0x08
	char		*m_pModel;			// +0x0c
	char		*m_pSkin;			// +0x10
	char		*m_pSound;			// +0x14
	DBYTE		m_Unknown18;		// +0x18
	int			m_Flags;			// +0x1c
};

#define NUM_CHARACTERS			4
#define NUM_CHARACTER_WEAPONS	6

#define NUM_ARMOR_PARTS			6

struct ArmorModel
{
	char	*m_pModel;
	char	*m_pSkin;
};

extern ArmorModel	g_ArmorModels[NUM_CHARACTERS][NUM_ARMOR_PARTS];	// 0x10143718
extern ItemType	g_ItemTypes[NUM_ITEMS];		// 0x10141e38
extern int			g_CharacterWeapons[NUM_CHARACTERS][NUM_CHARACTER_WEAPONS];	// 0x10142418

#endif  // __ITEMTYPES_H__
