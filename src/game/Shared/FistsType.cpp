// FistsType.cpp -- the data of the weapon Fists.
//
// The names are ours.

#include "WeaponType.h"


static WeaponModel g_FistsModels[] =
{
	{
		"models/weapons/fists/fists.abc",
		"skins/weapons/fists/fists.dtx",
		{
			{"ready"}, {"away"}, {"attacka"}, {"amba"}, {0},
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

static char *g_FistsSprites[] =
{
	"",
	WEAPONLIST_END
};

static char *g_FistsSounds[] =
{
	0,
	0,
	"sounds/weapons/fists/attack.wav",
	0,
	0,
	"sounds/weapons/fists/fisthit1.wav",
	"sounds/weapons/fists/fisthit2.wav",
	"sounds/weapons/fists/fisthit3.wav",
	"sounds/weapons/fists/fisthit4.wav",
	WEAPONLIST_END
};


FistsType g_Fists;


// The constructor writes to the global object, not to this.
FistsType::FistsType()
{
	g_Fists.m_nID = ITEM_FISTS;
	g_Fists.m_nAmmo = 0;
	g_Fists.m_Unknown08 = -1;
	g_Fists.m_Unknown0c = true;
	g_Fists.m_Unknown10 = 0;
	g_Fists.m_Unknown20 = DVector(8.0f, 8.0f, 8.0f);
	g_Fists.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_Fists.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_Fists.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_Fists.m_Unknown44 = 0.1f;
	g_Fists.m_Unknown4c = 0.0f;
	g_Fists.m_Unknown50 = DVector(1.0f, 0.549f, 0.0196f);
	g_Fists.m_Unknown74 = 0.0f;
	g_Fists.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_Fists.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_Fists.m_Unknown90 = 0.25f;
	g_Fists.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_Fists.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_Fists.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_Fists.m_Unknownb8 = 0.1f;
	g_Fists.m_Unknownbc = 2;
	g_Fists.m_Unknownc0 = 0;
	g_Fists.m_Unknownc4 = 0;
	g_Fists.m_nAmmoPerShot = 0;
	g_Fists.m_nShots = 1;
	g_Fists.m_fStepTime = 0.01f;
	g_Fists.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_Fists.m_fReach = 100.0f;
	g_Fists.m_fMinDamage = 2.0f;
	g_Fists.m_fMaxDamage = 8.0f;
	g_Fists.m_Unknownf0 = false;
	g_Fists.m_Unknownf1 = false;
	g_Fists.m_fRefireTime = 0.157f;
	g_Fists.m_pModels = g_FistsModels;
	g_Fists.m_pSprites = g_FistsSprites;
	g_Fists.m_pSounds = g_FistsSounds;
	ClearAnims();
}
