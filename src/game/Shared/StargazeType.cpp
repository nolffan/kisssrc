// StargazeType.cpp -- the data of the weapon Stargaze.
//
// The names are ours.

#include "WeaponType.h"


static WeaponModel g_StargazeModels[] =
{
	{
		"models/weapons/stargaze/stargaze.abc",
		"skins/weapons/spiritlance/spiritlance.dtx",
		{
			{"ready"}, {"away"}, {"attack"}, {0}, {"ambc"},
			{WEAPONLIST_END}
		}
	},
	{
		0,
		0,
		{
			{WEAPONLIST_END}
		}
	},
	{WEAPONLIST_END}
};

static char *g_StargazeSprites[] =
{
	"sprites/weapons/zerocannon/zeroflash.spr",
	"sprites/weapons/stargaze/center.spr",
	"sprites/weapons/stargaze/star.spr",
	"sprites/weapons/stargaze/firefly.spr",
	"sprites/weapons/stargaze/shockwave.spr",
	"sprites/weapons/stargaze/blast.spr",
	WEAPONLIST_END
};

static char *g_StargazeSounds[] =
{
	0,
	0,
	"sounds/weapons/stargaze/attack.wav",
	0,
	"sounds/weapons/stargaze/ambient.wav",
	"sounds/weapons/stargaze/explode.wav",
	WEAPONLIST_END
};


StargazeType g_Stargaze;


// The constructor writes to the global object, not to this.
StargazeType::StargazeType()
{
	g_Stargaze.m_nID = ITEM_STARGAZE;
	g_Stargaze.m_nAmmo = 18;
	g_Stargaze.m_Unknown08 = 0;
	g_Stargaze.m_Unknown0c = false;
	g_Stargaze.m_Unknown10 = 0;
	g_Stargaze.m_Unknown20 = DVector(4.0f, 4.0f, 4.0f);
	g_Stargaze.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_Stargaze.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_Stargaze.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_Stargaze.m_Unknown44 = 0.1f;
	g_Stargaze.m_Unknown4c = 0.3f;
	g_Stargaze.m_Unknown50 = DVector(0.2284f, 0.1019f, 0.2039f);
	g_Stargaze.m_Unknown5c = DVector(-3.0f, 0.0f, -2.0f);
	g_Stargaze.m_Unknown68 = DVector(-6.0f, 0.0f, 2.0f);
	g_Stargaze.m_Unknown74 = 0.0f;
	g_Stargaze.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_Stargaze.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_Stargaze.m_Unknown90 = 0.25f;
	g_Stargaze.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_Stargaze.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_Stargaze.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_Stargaze.m_Unknownb8 = 0.1f;
	g_Stargaze.m_Unknownbc = 1;
	g_Stargaze.m_Unknownc0 = 0;
	g_Stargaze.m_Unknownc4 = 200;
	g_Stargaze.m_nAmmoPerShot = 20;
	g_Stargaze.m_nShots = 9;
	g_Stargaze.m_fStepTime = 0.1f;
	g_Stargaze.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_Stargaze.m_fReach = 100.0f;
	g_Stargaze.m_fMinDamage = 2.0f;
	g_Stargaze.m_fMaxDamage = 8.0f;
	g_Stargaze.m_Unknownf0 = false;
	g_Stargaze.m_Unknownf1 = false;
	g_Stargaze.m_fRefireTime = 1.557f;
	g_Stargaze.m_pModels = g_StargazeModels;
	g_Stargaze.m_pSprites = g_StargazeSprites;
	g_Stargaze.m_pSounds = g_StargazeSounds;
	ClearAnims();
}
