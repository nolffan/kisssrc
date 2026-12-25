// ZeroCannonType.cpp -- the data of the weapon ZeroCannon.
//
// The names are ours.

#include "WeaponType.h"


static WeaponModel g_ZeroCannonModels[] =
{
	{
		"models/weapons/zerocannon/zerocannon.abc",
		"skins/weapons/zerocannon/zerocannon.dtx",
		{
			{"ready"}, {"away"}, {"attacka"}, {0}, {0},
			{"static"}, {"amba"}, {WEAPONLIST_END}
		}
	},
	{
		0,
		0,
		{
			{WEAPONLIST_END}
		}
	},
	{
		"models/weapons/zerocannon/zerocannon_glow.abc",
		"skins/weapons/zerocannon/zerocannon.dtx"
	},
	{WEAPONLIST_END}
};

static char *g_ZeroCannonSprites[] =
{
	"sprites/weapons/zerocannon/zeroflash.spr",
	"sprites/weapons/zerocannon/zerotrail.spr",
	"sprites/weapons/zerocannon/zerotrail2.spr",
	"sprites/particles/frost2.spr",
	"sprites/weapons/zerocannon/smokefrost.spr",
	"sprites/weapons/zerocannon/zerofreeze.spr",
	"sprites/weapons/zerocannon/tpzeromuzzlebase.spr",
	"sprites/weapons/zerocannon/tpzeromuzzle.spr",
	WEAPONLIST_END
};

static char *g_ZeroCannonSounds[] =
{
	"sounds/weapons/zerocannon/ready.wav",
	0,
	"sounds/weapons/zerocannon/attack.wav",
	"sounds/weapons/zerocannon/ambient.wav",
	"sounds/weapons/zerocannon/ambientloop.wav",
	"sounds/weapons/zerocannon/rotate.wav",
	"sounds/weapons/zerocannon/icecrack1.wav",
	"sounds/weapons/zerocannon/icecrack1.wav",
	"sounds/weapons/zerocannon/ricochet1.wav",
	"sounds/weapons/zerocannon/ricochet2.wav",
	"sounds/weapons/zerocannon/ricochet3.wav",
	"sounds/weapons/zerocannon/ricochet4.wav",
	"sounds/weapons/zerocannon/ricochet5.wav",
	"sounds/weapons/zerocannon/ricochet6.wav",
	"sounds/weapons/zerocannon/ricochet7.wav",
	"sounds/weapons/zerocannon/attackdone.wav",
	"sounds/weapons/zerocannon/metalhit1.wav",
	"sounds/weapons/zerocannon/metalhit2.wav",
	"sounds/weapons/zerocannon/metalhit3.wav",
	"sounds/weapons/zerocannon/metalhit4.wav",
	WEAPONLIST_END
};


ZeroCannonType g_ZeroCannon;


// The constructor writes to the global object, not to this.
ZeroCannonType::ZeroCannonType()
{
	g_ZeroCannon.m_nID = ITEM_ZEROCANNON;
	g_ZeroCannon.m_nAmmo = 18;
	g_ZeroCannon.m_Unknown08 = -1;
	g_ZeroCannon.m_Unknown0c = true;
	g_ZeroCannon.m_Unknown10 = 32;
	g_ZeroCannon.m_Unknown20.Init(1.0f, 1.0f, 1.0f);
	g_ZeroCannon.m_Unknown14.Init(0.0f, 0.0f, 0.0f);
	g_ZeroCannon.m_Unknown2c.Init(1.0f, 0.0f, 7.0f);
	g_ZeroCannon.m_Unknown38.Init(0.05f, 0.05f, 0.05f);
	g_ZeroCannon.m_Unknown44 = 0.15f;
	g_ZeroCannon.m_Unknown48 = 3;
	g_ZeroCannon.m_Unknown4c = 0.0f;
	g_ZeroCannon.m_Unknown50.Init(0.1941f, 0.2284f, 0.2392f);
	g_ZeroCannon.m_Unknown5c.Init(-0.4f, -0.4f, -0.4f);
	g_ZeroCannon.m_Unknown68.Init(0.4f, 0.4f, 0.4f);
	g_ZeroCannon.m_Unknown74 = 200.0f;
	g_ZeroCannon.m_Unknown78.Init(0.55f, 0.93f, 0.96f);
	g_ZeroCannon.m_Unknown84.Init(0.0f, 0.0f, 0.0f);
	g_ZeroCannon.m_Unknown90 = 0.25f;
	g_ZeroCannon.m_Unknown94.Init(0.0f, 0.0f, 0.0f);
	g_ZeroCannon.m_Unknowna0.Init(0.0f, 0.0f, 0.0f);
	g_ZeroCannon.m_Unknownac.Init(0.15f, 0.15f, 0.15f);
	g_ZeroCannon.m_Unknownb8 = 0.1f;
	g_ZeroCannon.m_Unknownbc = 3;
	g_ZeroCannon.m_Unknownc0 = 3;
	g_ZeroCannon.m_Unknownc4 = 40;
	g_ZeroCannon.m_nAmmoPerShot = 1;
	g_ZeroCannon.m_nShots = 1;
	g_ZeroCannon.m_vSpread.Init(1.0f, 1.0f, 0.0f);
	g_ZeroCannon.m_fRange = 2000.0f;
	g_ZeroCannon.m_fMinDamage = 6.0f;
	g_ZeroCannon.m_fMaxDamage = 54.0f;
	g_ZeroCannon.m_Unknownf0 = true;
	g_ZeroCannon.m_Unknownf1 = false;
	g_ZeroCannon.m_fRefireTime = 0.09f;
	g_ZeroCannon.m_pModels = g_ZeroCannonModels;
	g_ZeroCannon.m_pSprites = g_ZeroCannonSprites;
	g_ZeroCannon.m_pSounds = g_ZeroCannonSounds;
	ClearAnims();
}
