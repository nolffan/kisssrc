// PunisherType.cpp -- the data of the weapon Punisher.
//
// The names are ours.

#include "WeaponType.h"


static WeaponModel g_PunisherModels[] =
{
	{
		"models/weapons/punisher/punishera.abc",
		"skins/weapons/punisher/punisher.dtx",
		{
			{"ready"}, {"away"}, {"attacka"}, {"ambienta"}, {0},
			{"attackc"}, {"resta"}, {WEAPONLIST_END}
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
		"models/weapons/punisher/punisher_nodesa.abc",
		0,
		{
			{0}, {0}, {"attacka"}, {0}, {"attackc"},
			{"resta"}, {WEAPONLIST_END}
		}
	},
	{
		"models/weapons/punisher/punisherb.abc",
		"skins/weapons/punisher/punisher.dtx",
		{
			{"ready"}, {"awayb"}, {"attackb"}, {"ambienta"}, {0},
			{"attackd"}, {"restb"}, {WEAPONLIST_END}
		}
	},
	{
		"models/weapons/punisher/punisher_nodesb.abc",
		0,
		{
			{0}, {0}, {"attackb"}, {0}, {"attackd"},
			{"restb"}, {WEAPONLIST_END}
		}
	},
	{WEAPONLIST_END}
};

static char *g_PunisherSprites[] =
{
	"",
	"sprites/weapons/punisher/punishertrail.spr",
	WEAPONLIST_END
};

static char *g_PunisherSounds[] =
{
	0,
	0,
	"sounds/weapons/punisher/attack.wav",
	0,
	0,
	"sounds/weapons/punisher/axehit1.wav",
	"sounds/weapons/punisher/axehit2.wav",
	"sounds/weapons/punisher/axehit3.wav",
	"sounds/weapons/punisher/axehit4.wav",
	"sounds/weapons/punisher/axewallhit1.wav",
	"sounds/weapons/punisher/axewallhit2.wav",
	"sounds/weapons/punisher/axewallhit3.wav",
	WEAPONLIST_END
};


PunisherType g_Punisher;


// The constructor writes to the global object, not to this.
PunisherType::PunisherType()
{
	g_Punisher.m_nID = ITEM_PUNISHER;
	g_Punisher.m_nAmmo = 0;
	g_Punisher.m_Unknown08 = 3;
	g_Punisher.m_Unknown0c = false;
	g_Punisher.m_Unknown10 = 32;
	g_Punisher.m_Unknown20 = DVector(8.0f, 8.0f, 8.0f);
	g_Punisher.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_Punisher.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_Punisher.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_Punisher.m_Unknown44 = 0.1f;
	g_Punisher.m_Unknown4c = 0.0f;
	g_Punisher.m_Unknown50 = DVector(1.0f, 0.549f, 0.0196f);
	g_Punisher.m_Unknown74 = 0.0f;
	g_Punisher.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_Punisher.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_Punisher.m_Unknown90 = 0.25f;
	g_Punisher.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_Punisher.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_Punisher.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_Punisher.m_Unknownb8 = 0.1f;
	g_Punisher.m_Unknownbc = 10;
	g_Punisher.m_Unknownc0 = 1;
	g_Punisher.m_Unknownc4 = 0;
	g_Punisher.m_nAmmoPerShot = 0;
	g_Punisher.m_nShots = 10;
	g_Punisher.m_fStepTime = 0.01f;
	g_Punisher.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_Punisher.m_fReach = 128.0f;
	g_Punisher.m_fMinDamage = 10.0f;
	g_Punisher.m_fMaxDamage = 100.0f;
	g_Punisher.m_Unknownf0 = false;
	g_Punisher.m_Unknownf1 = false;
	g_Punisher.m_fRefireTime = 0.657f;
	g_Punisher.m_pModels = g_PunisherModels;
	g_Punisher.m_pSprites = g_PunisherSprites;
	g_Punisher.m_pSounds = g_PunisherSounds;
	ClearAnims();
}
