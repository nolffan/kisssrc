// ScourgeType.cpp -- the data of the weapon Scourge.
//
// The names are ours.

#include "WeaponType.h"


static WeaponModel g_ScourgeModels[] =
{
	{
		"models/weapons/scourge/scourge.abc",
		"skins/weapons/scourge/scourge.dtx",
		{
			{"ready"}, {"away"}, {"attacka"}, {"amba"}, {"ambc"},
			{"grapplepull"}, {"attackb"}, {"attackc"}, {"attackd"}, {WEAPONLIST_END}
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

static char *g_ScourgeSprites[] =
{
	"",
	"sprites/weapons/scourge/whip.spr",
	"sprites/weapons/scourge/scourgehit.spr",
	"sprites/weapons/scourge/scourgetrail.spr",
	WEAPONLIST_END
};

static char *g_ScourgeSounds[] =
{
	0,
	0,
	"sounds/weapons/scourge/swish.wav",
	0,
	0,
	"sounds/weapons/scourge/crack.wav",
	"sounds/weapons/scourge/noammo.wav",
	"sounds/weapons/scourge/grapple1.wav",
	"sounds/weapons/scourge/grapple2.wav",
	"sounds/weapons/scourge/swish.wav",
	"sounds/weapons/scourge/reload.wav",
	WEAPONLIST_END
};


ScourgeType g_Scourge;


// The constructor writes to the global object, not to this.
ScourgeType::ScourgeType()
{
	g_Scourge.m_nID = ITEM_SCOURGE;
	g_Scourge.m_nAmmo = 20;
	g_Scourge.m_Unknown08 = -1;
	g_Scourge.m_Unknown0c = true;
	g_Scourge.m_Unknown10 = 0;
	g_Scourge.m_Unknown20 = DVector(2.0f, 2.0f, 2.0f);
	g_Scourge.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_Scourge.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_Scourge.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_Scourge.m_Unknown44 = 0.1f;
	g_Scourge.m_Unknown4c = 0.0f;
	g_Scourge.m_Unknown50 = DVector(1.0f, 0.549f, 0.0196f);
	g_Scourge.m_Unknown74 = 0.0f;
	g_Scourge.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_Scourge.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_Scourge.m_Unknown90 = 0.25f;
	g_Scourge.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_Scourge.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_Scourge.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_Scourge.m_Unknownb8 = 0.1f;
	g_Scourge.m_Unknownbc = 1;
	g_Scourge.m_Unknownc0 = 0;
	g_Scourge.m_Unknownc4 = 0;
	g_Scourge.m_nAmmoPerShot = 0;
	g_Scourge.m_nShots = 10;
	g_Scourge.m_fStepTime = 0.01f;
	g_Scourge.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_Scourge.m_fReach = 100.0f;
	g_Scourge.m_fMinDamage = 5.0f;
	g_Scourge.m_fMaxDamage = 20.0f;
	g_Scourge.m_Unknownf0 = false;
	g_Scourge.m_Unknownf1 = true;
	g_Scourge.m_fRefireTime = 0.657f;
	g_Scourge.m_pModels = g_ScourgeModels;
	g_Scourge.m_pSprites = g_ScourgeSprites;
	g_Scourge.m_pSounds = g_ScourgeSounds;
	ClearAnims();
}
