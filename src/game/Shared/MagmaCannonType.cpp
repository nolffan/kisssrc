// MagmaCannonType.cpp -- the data of the weapon MagmaCannon.
//
// The names are ours.

#include "WeaponType.h"


static WeaponModel g_MagmaCannonModels[] =
{
	{
		"models/weapons/magmacannon/magmacannon.abc",
		"skins/weapons/magmacannon/magmacannon.dtx",
		{
			{"ready"}, {"away"}, {"shoota"}, {"amba"}, {0},
			{WEAPONLIST_END}
		}
	},
	{
		"models/weapons/creatures/busterflash.abc",
		"skins/weapons/creatures/busterflash.dtx",
		{
			{"ready"}, {"away"}, {"shoota"}, {WEAPONLIST_END}
		}
	},
	{WEAPONLIST_END}
};

static char *g_MagmaCannonSprites[] =
{
	"sprites/weapons/magmacannon/magflash.spr",
	"sprites/weapons/magmacannon/magmatrail.spr",
	"sprites/particles/smoke.spr",
	"sprites/surface/magmaglass.spr",
	"sprites/surface/magmametal.spr",
	"sprites/surface/magmastone.spr",
	"sprites/surface/magmawood.spr",
	"sprites/surface/magmaburn.spr",
	"sprites/surface/magmahit.spr",
	"sprites/weapons/magmacannon/tpmagmamuzzlebase.spr",
	"sprites/weapons/magmacannon/tpmagmamuzzle.spr",
	WEAPONLIST_END
};

static char *g_MagmaCannonSounds[] =
{
	"sounds/weapons/magmacannon/ready.wav",
	0,
	"sounds/weapons/magmacannon/attack.wav",
	"sounds/weapons/magmacannon/ambient.wav",
	0,
	"sounds/weapons/magmacannon/steam_start.wav",
	"sounds/weapons/magmacannon/steam_middle.wav",
	"sounds/weapons/magmacannon/steam_end.wav",
	"sounds/weapons/magmacannon/steam_short.wav",
	WEAPONLIST_END
};


MagmaCannonType g_MagmaCannon;


// The constructor writes to the global object, not to this.
MagmaCannonType::MagmaCannonType()
{
	g_MagmaCannon.m_nID = ITEM_MAGMACANNON;
	g_MagmaCannon.m_nAmmo = 17;
	g_MagmaCannon.m_Unknown08 = -1;
	g_MagmaCannon.m_Unknown0c = true;
	g_MagmaCannon.m_Unknown10 = 32;
	g_MagmaCannon.m_Unknown20 = DVector(1.0f, 1.0f, 1.0f);
	g_MagmaCannon.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_MagmaCannon.m_Unknown2c = DVector(1.0f, 0.0f, 0.0f);
	g_MagmaCannon.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_MagmaCannon.m_Unknown44 = 0.075f;
	g_MagmaCannon.m_Unknown48 = 3;
	g_MagmaCannon.m_Unknown4c = 0.25f;
	g_MagmaCannon.m_Unknown50 = DVector(0.25f, 0.1372f, 0.0049f);
	g_MagmaCannon.m_Unknown5c = DVector(-3.0f, 0.0f, -2.0f);
	g_MagmaCannon.m_Unknown68 = DVector(-6.0f, 0.0f, 2.0f);
	g_MagmaCannon.m_Unknown74 = 200.0f;
	g_MagmaCannon.m_Unknown78 = DVector(0.95f, 0.91f, 0.72f);
	g_MagmaCannon.m_Unknown84 = DVector(0.0f, 0.0f, 7.0f);
	g_MagmaCannon.m_Unknown90 = 0.25f;
	g_MagmaCannon.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_MagmaCannon.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_MagmaCannon.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_MagmaCannon.m_Unknownb8 = 0.1f;
	g_MagmaCannon.m_Unknownbc = 1;
	g_MagmaCannon.m_Unknownc0 = 2;
	g_MagmaCannon.m_Unknownc4 = 40;
	g_MagmaCannon.m_nAmmoPerShot = 4;
	g_MagmaCannon.m_nShots = 20;
	g_MagmaCannon.m_vSpread = DVector(3.0f, 3.0f, 0.0f);
	g_MagmaCannon.m_fRange = 2000.0f;
	g_MagmaCannon.m_fMinDamage = 2.0f;
	g_MagmaCannon.m_fMaxDamage = 12.0f;
	g_MagmaCannon.m_Unknownf0 = false;
	g_MagmaCannon.m_Unknownf1 = true;
	g_MagmaCannon.m_fRefireTime = 1.524f;
	g_MagmaCannon.m_pModels = g_MagmaCannonModels;
	g_MagmaCannon.m_pSprites = g_MagmaCannonSprites;
	g_MagmaCannon.m_pSounds = g_MagmaCannonSounds;
	ClearAnims();
}
