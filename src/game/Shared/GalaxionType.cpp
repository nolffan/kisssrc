// GalaxionType.cpp -- the data of the weapon Galaxion.
//
// The names are ours.

#include "WeaponType.h"


static WeaponModel g_GalaxionModels[] =
{
	{
		"models/weapons/galaxion/galaxion.abc",
		"skins/weapons/galaxion/galaxion.dtx",
		{
			{"ready"}, {"away"}, {"attack"}, {"amba"}, {0},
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

static char *g_GalaxionSprites[] =
{
	"",
	"sprites/weapons/galaxion/galaxspiral.spr",
	"sprites/weapons/galaxion/vortexparticle.spr",
	"sprites/weapons/galaxion/vortexend1.spr",
	"sprites/weapons/galaxion/vortexend2.spr",
	"sprites/weapons/galaxion/vortexend3.spr",
	WEAPONLIST_END
};

static char *g_GalaxionSounds[] =
{
	0,
	0,
	"sounds/weapons/galaxion/attack.wav",
	0,
	0,
	"sounds/weapons/galaxion/vortex.wav",
	WEAPONLIST_END
};


GalaxionType g_Galaxion;


// The constructor writes to the global object, not to this.
GalaxionType::GalaxionType()
{
	g_Galaxion.m_nID = ITEM_GALAXION;
	g_Galaxion.m_nAmmo = 19;
	g_Galaxion.m_Unknown08 = 2;
	g_Galaxion.m_Unknown0c = false;
	g_Galaxion.m_Unknown10 = 32;
	g_Galaxion.m_Unknown20 = DVector(8.0f, 8.0f, 8.0f);
	g_Galaxion.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_Galaxion.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_Galaxion.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_Galaxion.m_Unknown44 = 0.1f;
	g_Galaxion.m_Unknown4c = 0.25f;
	g_Galaxion.m_Unknown50 = DVector(0.1941f, 0.2284f, 0.2392f);
	g_Galaxion.m_Unknown5c = DVector(-3.0f, 0.0f, -2.0f);
	g_Galaxion.m_Unknown68 = DVector(-6.0f, 0.0f, 2.0f);
	g_Galaxion.m_Unknown74 = 0.0f;
	g_Galaxion.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_Galaxion.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_Galaxion.m_Unknown90 = 0.25f;
	g_Galaxion.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_Galaxion.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_Galaxion.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_Galaxion.m_Unknownb8 = 0.1f;
	g_Galaxion.m_Unknownbc = 1;
	g_Galaxion.m_Unknownc0 = 0;
	g_Galaxion.m_Unknownc4 = 0;
	g_Galaxion.m_nAmmoPerShot = 33;
	g_Galaxion.m_nShots = 10;
	g_Galaxion.m_fStepTime = 0.01f;
	g_Galaxion.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_Galaxion.m_fReach = 100.0f;
	g_Galaxion.m_fMinDamage = 2.0f;
	g_Galaxion.m_fMaxDamage = 8.0f;
	g_Galaxion.m_Unknownf0 = false;
	g_Galaxion.m_Unknownf1 = true;
	g_Galaxion.m_fRefireTime = 1.023f;
	g_Galaxion.m_pModels = g_GalaxionModels;
	g_Galaxion.m_pSprites = g_GalaxionSprites;
	g_Galaxion.m_pSounds = g_GalaxionSounds;
	ClearAnims();
}
