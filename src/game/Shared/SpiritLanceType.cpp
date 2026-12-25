// SpiritLanceType.cpp -- the data of the weapon SpiritLance.
//
// The names are ours.

#include "WeaponType.h"


static WeaponModel g_SpiritLanceModels[] =
{
	{
		"models/weapons/spiritlance/spiritlance.abc",
		"skins/weapons/spiritlance/spiritlance.dtx",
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

static char *g_SpiritLanceSprites[] =
{
	"",
	"sprites/weapons/spiritlance/spiritrail.spr",
	"sprites/weapons/spiritlance/spiritsplash.spr",
	"sprites/weapons/spiritlance/spiritscorch.spr",
	WEAPONLIST_END
};

static char *g_SpiritLanceSounds[] =
{
	0,
	0,
	"sounds/weapons/spiritlance/attack.wav",
	0,
	0,
	WEAPONLIST_END
};


SpiritLanceType g_SpiritLance;


// The constructor writes to the global object, not to this.
SpiritLanceType::SpiritLanceType()
{
	g_SpiritLance.m_nID = ITEM_SPIRITLANCE;
	g_SpiritLance.m_nAmmo = 20;
	g_SpiritLance.m_Unknown08 = 1;
	g_SpiritLance.m_Unknown0c = false;
	g_SpiritLance.m_Unknown10 = 0;
	g_SpiritLance.m_Unknown20 = DVector(1.0f, 1.0f, 1.0f);
	g_SpiritLance.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_SpiritLance.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_SpiritLance.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_SpiritLance.m_Unknown44 = 0.1f;
	g_SpiritLance.m_Unknown4c = 0.5f;
	g_SpiritLance.m_Unknown50 = DVector(0.1105f, 0.1921f, 0.116f);
	g_SpiritLance.m_Unknown5c = DVector(-3.0f, 0.0f, -2.0f);
	g_SpiritLance.m_Unknown68 = DVector(-6.0f, 0.0f, 2.0f);
	g_SpiritLance.m_Unknown74 = 0.0f;
	g_SpiritLance.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_SpiritLance.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_SpiritLance.m_Unknown90 = 0.25f;
	g_SpiritLance.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_SpiritLance.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_SpiritLance.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_SpiritLance.m_Unknownb8 = 0.1f;
	g_SpiritLance.m_Unknownbc = 1;
	g_SpiritLance.m_Unknownc0 = 0;
	g_SpiritLance.m_Unknownc4 = 0;
	g_SpiritLance.m_nAmmoPerShot = 25;
	g_SpiritLance.m_nShots = 10;
	g_SpiritLance.m_fStepTime = 0.01f;
	g_SpiritLance.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_SpiritLance.m_fReach = 100.0f;
	g_SpiritLance.m_fMinDamage = 2.0f;
	g_SpiritLance.m_fMaxDamage = 8.0f;
	g_SpiritLance.m_Unknownf0 = false;
	g_SpiritLance.m_Unknownf1 = true;
	g_SpiritLance.m_fRefireTime = 0.1f;
	g_SpiritLance.m_pModels = g_SpiritLanceModels;
	g_SpiritLance.m_pSprites = g_SpiritLanceSprites;
	g_SpiritLance.m_pSounds = g_SpiritLanceSounds;
	ClearAnims();
}
