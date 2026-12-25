// BeastClawsType.cpp -- the data of the weapon BeastClaws.
//
// The names are ours.

#include "WeaponType.h"


static WeaponModel g_BeastClawsModels[] =
{
	{
		"models/weapons/beastclaws/beastclaws.abc",
		"skins/weapons/beastclaws/beastclaws.dtx",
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

static char *g_BeastClawsSprites[] =
{
	"",
	WEAPONLIST_END
};

static char *g_BeastClawsSounds[] =
{
	0,
	0,
	"sounds/weapons/beastclaws/attack.wav",
	0,
	0,
	"sounds/weapons/beastclaws/hit1.wav",
	"sounds/weapons/beastclaws/hit2.wav",
	"sounds/weapons/beastclaws/hit3.wav",
	"sounds/weapons/beastclaws/hit4.wav",
	"sounds/weapons/beastclaws/clawwallhit1.wav",
	"sounds/weapons/beastclaws/clawwallhit2.wav",
	"sounds/weapons/beastclaws/clawwallhit3.wav",
	WEAPONLIST_END
};


BeastClawsType g_BeastClaws;


// The constructor writes to the global object, not to this.
BeastClawsType::BeastClawsType()
{
	g_BeastClaws.m_nID = ITEM_BEASTCLAWS;
	g_BeastClaws.m_nAmmo = 0;
	g_BeastClaws.m_Unknown08 = 1;
	g_BeastClaws.m_Unknown0c = false;
	g_BeastClaws.m_Unknown10 = 0;
	g_BeastClaws.m_Unknown20 = DVector(8.0f, 8.0f, 8.0f);
	g_BeastClaws.m_Unknown14 = DVector(0.0f, 0.0f, 0.0f);
	g_BeastClaws.m_Unknown2c = DVector(0.0f, 0.0f, 0.0f);
	g_BeastClaws.m_Unknown38 = DVector(0.15f, 0.15f, 0.15f);
	g_BeastClaws.m_Unknown44 = 0.1f;
	g_BeastClaws.m_Unknown4c = 0.0f;
	g_BeastClaws.m_Unknown50 = DVector(1.0f, 0.549f, 0.0196f);
	g_BeastClaws.m_Unknown74 = 0.0f;
	g_BeastClaws.m_Unknown78 = DVector(0.5f, 0.5f, 0.5f);
	g_BeastClaws.m_Unknown84 = DVector(0.0f, 0.0f, 0.0f);
	g_BeastClaws.m_Unknown90 = 0.25f;
	g_BeastClaws.m_Unknown94 = DVector(0.0f, 0.0f, 0.0f);
	g_BeastClaws.m_Unknowna0 = DVector(0.0f, 0.0f, 0.0f);
	g_BeastClaws.m_Unknownac = DVector(0.15f, 0.15f, 0.15f);
	g_BeastClaws.m_Unknownb8 = 0.1f;
	g_BeastClaws.m_Unknownbc = 1;
	g_BeastClaws.m_Unknownc0 = 0;
	g_BeastClaws.m_Unknownc4 = 0;
	g_BeastClaws.m_nAmmoPerShot = 0;
	g_BeastClaws.m_nShots = 10;
	g_BeastClaws.m_fStepTime = 0.01f;
	g_BeastClaws.m_vSpread = DVector(0.0f, 0.0f, 0.0f);
	g_BeastClaws.m_fReach = 100.0f;
	g_BeastClaws.m_fMinDamage = 2.0f;
	g_BeastClaws.m_fMaxDamage = 8.0f;
	g_BeastClaws.m_Unknownf0 = false;
	g_BeastClaws.m_Unknownf1 = false;
	g_BeastClaws.m_fRefireTime = 0.2f;
	g_BeastClaws.m_pModels = g_BeastClawsModels;
	g_BeastClaws.m_pSprites = g_BeastClawsSprites;
	g_BeastClaws.m_pSounds = g_BeastClawsSounds;
	ClearAnims();
}
