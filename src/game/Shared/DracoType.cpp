// DracoType.cpp -- the data of the weapon Draco.
//
// The names are ours.

#include "WeaponType.h"


static WeaponModel g_DracoModels[] =
{
	{
		"models/weapons/draco/draco.abc",
		"skins/weapons/draco/draco.dtx",
		{
			{"ready"}, {"away"}, {"attack"}, {"amba"}, {"ambc"},
			{"attack2"}, {"attack3"}, {WEAPONLIST_END}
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

static char *g_DracoSprites[] =
{
	"",
	"sprites/weapons/draco/flame.spr",
	"sprites/weapons/draco/scorch.spr",
	"sprites/weapons/draco/dracohit.spr",
	WEAPONLIST_END
};

static char *g_DracoSounds[] =
{
	0,
	0,
	"sounds/weapons/draco/attack.wav",
	0,
	0,
	"sounds/weapons/draco/attackloop.wav",
	"sounds/weapons/draco/ready.wav",
	"sounds/weapons/draco/away.wav",
	"sounds/weapons/draco/attackdone.wav",
	WEAPONLIST_END
};


DracoType g_Draco;


// The constructor writes to the global object, not to this.
DracoType::DracoType()
{
	g_Draco.m_nID = ITEM_DRACO;
	g_Draco.m_nAmmo = 17;
	g_Draco.m_Unknown08 = 3;
	g_Draco.m_Unknown0c = false;
	g_Draco.m_Unknown10 = 0;
	g_Draco.m_Unknown20 = DVector(1.0f, 1.0f, 1.0f);
	g_Draco.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_Draco.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_Draco.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_Draco.m_Unknown44 = 0.1f;
	g_Draco.m_Unknown4c = 0.0f;
	g_Draco.m_Unknown50 = DVector(1.0f, 0.549f, 0.0196f);
	g_Draco.m_Unknown5c = DVector(-0.25f, 0.0f, -0.25f);
	g_Draco.m_Unknown68 = DVector(0.25f, 0.0f, 0.25f);
	g_Draco.m_Unknown74 = 0.0f;
	g_Draco.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_Draco.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_Draco.m_Unknown90 = 0.25f;
	g_Draco.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_Draco.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_Draco.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_Draco.m_Unknownb8 = 0.1f;
	g_Draco.m_Unknownbc = 1;
	g_Draco.m_Unknownc0 = 0;
	g_Draco.m_Unknownc4 = 0;
	g_Draco.m_nAmmoPerShot = 1;
	g_Draco.m_nShots = 10;
	g_Draco.m_fStepTime = 0.01f;
	g_Draco.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_Draco.m_fReach = 100.0f;
	g_Draco.m_fMinDamage = 2.0f;
	g_Draco.m_fMaxDamage = 8.0f;
	g_Draco.m_Unknownf0 = false;
	g_Draco.m_Unknownf1 = false;
	g_Draco.m_fRefireTime = 0.1f;
	g_Draco.m_pModels = g_DracoModels;
	g_Draco.m_pSprites = g_DracoSprites;
	g_Draco.m_pSounds = g_DracoSounds;
	ClearAnims();
}
