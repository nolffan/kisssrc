// TwisterType.cpp -- the data of the weapon Twister.
//
// The names are ours.

#include "WeaponType.h"


static WeaponModel g_TwisterModels[] =
{
	{
		"models/weapons/twister/twister.abc",
		"skins/weapons/twister/twister.dtx",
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
	{WEAPONLIST_END}
};

static char *g_TwisterSprites[] =
{
	"",
	"sprites/weapons/twister/twisterline.spr",
	WEAPONLIST_END
};

static char *g_TwisterSounds[] =
{
	0,
	0,
	"sounds/weapons/twister/attack.wav",
	0,
	0,
	"sounds/weapons/twister/twisterzap1.wav",
	"sounds/weapons/twister/twisterzap2.wav",
	"sounds/weapons/twister/twisterzap3.wav",
	WEAPONLIST_END
};


TwisterType g_Twister;


// The constructor writes to the global object, not to this.
TwisterType::TwisterType()
{
	g_Twister.m_nID = ITEM_TWISTER;
	g_Twister.m_nAmmo = 0;
	g_Twister.m_Unknown08 = 2;
	g_Twister.m_Unknown0c = false;
	g_Twister.m_Unknown10 = 32;
	g_Twister.m_Unknown20 = DVector(8.0f, 8.0f, 8.0f);
	g_Twister.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_Twister.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_Twister.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_Twister.m_Unknown44 = 0.1f;
	g_Twister.m_Unknown4c = 0.0f;
	g_Twister.m_Unknown50 = DVector(1.0f, 0.549f, 0.0196f);
	g_Twister.m_Unknown74 = 0.0f;
	g_Twister.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_Twister.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_Twister.m_Unknown90 = 0.25f;
	g_Twister.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_Twister.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_Twister.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_Twister.m_Unknownb8 = 0.1f;
	g_Twister.m_Unknownbc = 1;
	g_Twister.m_Unknownc0 = 0;
	g_Twister.m_Unknownc4 = 0;
	g_Twister.m_nAmmoPerShot = 0;
	g_Twister.m_nShots = 10;
	g_Twister.m_fStepTime = 0.01f;
	g_Twister.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_Twister.m_fReach = 100.0f;
	g_Twister.m_fMinDamage = 2.0f;
	g_Twister.m_fMaxDamage = 8.0f;
	g_Twister.m_Unknownf0 = true;
	g_Twister.m_Unknownf1 = false;
	g_Twister.m_fRefireTime = 0.1f;
	g_Twister.m_pModels = g_TwisterModels;
	g_Twister.m_pSprites = g_TwisterSprites;
	g_Twister.m_pSounds = g_TwisterSounds;
	ClearAnims();
}
