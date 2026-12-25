// WindBladeType.cpp -- the data of the weapon WindBlade.
//
// The names are ours.

#include "WeaponType.h"


static WeaponModel g_WindBladeModels[] =
{
	{
		"models/weapons/windblade/windblade.abc",
		"skins/weapons/windblade/windblade.dtx",
		{
			{"ready"}, {"away"}, {"attack"}, {"amba"}, {"ambc"},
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
	{
		"models/weapons/windblade/missile.abc",
		"skins/weapons/windblade/windblade.dtx",
		{
			{WEAPONLIST_END}
		}
	},
	{WEAPONLIST_END}
};

static char *g_WindBladeSprites[] =
{
	"",
	"sprites/weapons/zerocannon/zerofreeze.spr",
	"sprites/weapons/windblade/windtrail.spr",
	"sprites/weapons/windblade/expsphere.spr",
	"sprites/weapons/windblade/expshock.spr",
	"sprites/flares/blueflare.spr",
	"sprites/weapons/windblade/windlightning.spr",
	"sprites/beams/ticklerhead.spr",
	WEAPONLIST_END
};

static char *g_WindBladeSounds[] =
{
	"sounds/weapons/windblade/ready.wav",
	0,
	"sounds/weapons/windblade/attack.wav",
	0,
	0,
	"sounds/weapons/windblade/rocket1.wav",
	"sounds/weapons/windblade/rocket2.wav",
	"sounds/weapons/windblade/explode.wav",
	WEAPONLIST_END
};


WindBladeType g_WindBlade;


// The constructor writes to the global object, not to this.
WindBladeType::WindBladeType()
{
	g_WindBlade.m_nID = ITEM_WINDBLADE;
	g_WindBlade.m_nAmmo = 19;
	g_WindBlade.m_Unknown08 = -1;
	g_WindBlade.m_Unknown0c = true;
	g_WindBlade.m_Unknown10 = 32;
	g_WindBlade.m_Unknown20 = DVector(1.0f, 1.0f, 1.0f);
	g_WindBlade.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_WindBlade.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_WindBlade.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_WindBlade.m_Unknown44 = 0.1f;
	g_WindBlade.m_Unknown4c = 0.25f;
	g_WindBlade.m_Unknown50 = DVector(0.097f, 0.1142f, 0.1196f);
	g_WindBlade.m_Unknown5c = DVector(-3.0f, 0.0f, -2.0f);
	g_WindBlade.m_Unknown68 = DVector(-6.0f, 0.0f, 2.0f);
	g_WindBlade.m_Unknown74 = 0.0f;
	g_WindBlade.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_WindBlade.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_WindBlade.m_Unknown90 = 0.25f;
	g_WindBlade.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_WindBlade.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_WindBlade.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_WindBlade.m_Unknownb8 = 0.1f;
	g_WindBlade.m_Unknownbc = 1;
	g_WindBlade.m_Unknownc0 = 0;
	g_WindBlade.m_Unknownc4 = 0;
	g_WindBlade.m_nAmmoPerShot = 2;
	g_WindBlade.m_nShots = 1;
	g_WindBlade.m_fStepTime = 0.01f;
	g_WindBlade.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_WindBlade.m_fReach = 100.0f;
	g_WindBlade.m_fMinDamage = 10.0f;
	g_WindBlade.m_fMaxDamage = 100.0f;
	g_WindBlade.m_Unknownf0 = false;
	g_WindBlade.m_Unknownf1 = true;
	g_WindBlade.m_fRefireTime = 0.69f;
	g_WindBlade.m_pModels = g_WindBladeModels;
	g_WindBlade.m_pSprites = g_WindBladeSprites;
	g_WindBlade.m_pSounds = g_WindBladeSounds;
	ClearAnims();
}
