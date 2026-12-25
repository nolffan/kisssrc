// ThornBladeType.cpp -- the data of the weapon ThornBlade.
//
// The names are ours.

#include "WeaponType.h"


static WeaponModel g_ThornBladeModels[] =
{
	{
		"models/weapons/thornblade/thornblade.abc",
		"skins/weapons/thornblade/thornblade.dtx",
		{
			{"ready"}, {"away"}, {"attacka"}, {"ambienta"}, {0},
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
		"models/weapons/thornblade/thornblade_sheathe.abc",
		"skins/weapons/thornblade/thornblade_sheathe.dtx",
		{
			{"ready"}, {"away"}, {"attacka"}, {"ambienta"}, {WEAPONLIST_END}
		}
	},
	{WEAPONLIST_END}
};

static char *g_ThornBladeSprites[] =
{
	"",
	"sprites/weapons/thornblade/thornbladetrail.spr",
	WEAPONLIST_END
};

static char *g_ThornBladeSounds[] =
{
	"sounds/weapons/thornblade/sheathe.wav",
	0,
	"sounds/weapons/thornblade/attack.wav",
	0,
	0,
	"sounds/weapons/thornblade/thornhit1.wav",
	"sounds/weapons/thornblade/thornhit2.wav",
	"sounds/weapons/thornblade/thornhit3.wav",
	"sounds/weapons/thornblade/thornhit4.wav",
	"sounds/weapons/thornblade/thornwallhit1.wav",
	"sounds/weapons/thornblade/thornwallhit2.wav",
	"sounds/weapons/thornblade/thornwallhit3.wav",
	WEAPONLIST_END
};


ThornBladeType g_ThornBlade;


// The constructor writes to the global object, not to this.
ThornBladeType::ThornBladeType()
{
	g_ThornBlade.m_nID = ITEM_THORNBLADE;
	g_ThornBlade.m_nAmmo = 0;
	g_ThornBlade.m_Unknown08 = 0;
	g_ThornBlade.m_Unknown0c = false;
	g_ThornBlade.m_Unknown10 = 32;
	g_ThornBlade.m_Unknown20 = DVector(1.0f, 1.0f, 1.0f);
	g_ThornBlade.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_ThornBlade.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_ThornBlade.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_ThornBlade.m_Unknown44 = 0.1f;
	g_ThornBlade.m_Unknown4c = 0.0f;
	g_ThornBlade.m_Unknown50 = DVector(1.0f, 0.549f, 0.0196f);
	g_ThornBlade.m_Unknown74 = 0.0f;
	g_ThornBlade.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_ThornBlade.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_ThornBlade.m_Unknown90 = 0.25f;
	g_ThornBlade.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_ThornBlade.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_ThornBlade.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_ThornBlade.m_Unknownb8 = 0.1f;
	g_ThornBlade.m_Unknownbc = 20;
	g_ThornBlade.m_Unknownc0 = 1;
	g_ThornBlade.m_nAmmoPerShot = 0;
	g_ThornBlade.m_nShots = 10;
	g_ThornBlade.m_fStepTime = 0.01f;
	g_ThornBlade.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_ThornBlade.m_fReach = 96.0f;
	g_ThornBlade.m_fMinDamage = 5.0f;
	g_ThornBlade.m_fMaxDamage = 50.0f;
	g_ThornBlade.m_Unknownf0 = false;
	g_ThornBlade.m_Unknownf1 = false;
	g_ThornBlade.m_fRefireTime = 0.6f;
	g_ThornBlade.m_pModels = g_ThornBladeModels;
	g_ThornBlade.m_pSprites = g_ThornBladeSprites;
	g_ThornBlade.m_pSounds = g_ThornBladeSounds;
	ClearAnims();
}
