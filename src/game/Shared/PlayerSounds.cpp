// PlayerSounds.cpp -- the sounds of the players.
//
// object.lto 0x100f7070 to 0x100f72f0, and the tables from 0x10148e60.
// cshell.dll has only the tables, from 0x2011dfb8. The names are ours, but for
// the names of the files.

#ifndef CLIENTSHELL
#include "CacheList.h"
#endif
#include "PlayerSounds.h"
#include "ContainerCodes.h"

WaterSounds	g_WaterSounds[NUM_WATERSOUNDS] =
{
	{
		{"sounds/player/playerstepwater1.wav", "sounds/player/playerstepwater3.wav"},
		{"sounds/player/playerwade1.wav", "sounds/player/playerwade2.wav"},
		{"sounds/player/playerunderwater1.wav", "sounds/player/playerunderwater2.wav"},
		"sounds/player/playerwaterin.wav",
		"sounds/player/playerwaterout.wav",
		{"sounds/player/playerswimsurface1.wav", "sounds/player/playerswimsurface2.wav"}
	},
	{
		{"sounds/player/playerstepwater1.wav", "sounds/player/playerstepwater3.wav"},
		{"sounds/player/playerwade1.wav", "sounds/player/playerwade2.wav"},
		{"sounds/player/playerslowunderwater1.wav", "sounds/player/playerslowunderwater2.wav"},
		"sounds/player/playerslowwaterin.wav",
		"sounds/player/playerslowwaterout.wav",
		{"sounds/player/playerswimsurface1.wav", "sounds/player/playerswimsurface2.wav"}
	},
};

StepSounds	g_StepSounds[NUM_SURFACES] =
{
	{
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerrun3.wav", "sounds/player/playerrun4.wav"},
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerstep3.wav", "sounds/player/playerstep4.wav"},
		{"sounds/player/playerrun1.wav", "sounds/player/playerrun2.wav", "sounds/player/playerrun3.wav", "sounds/player/playerrun4.wav"},
	},
	{
		{"sounds/player/playerstepmetal1.wav", "sounds/player/playerstepmetal2.wav", "sounds/player/playerstepmetal3.wav", "sounds/player/playerstepmetal4.wav"},
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerstep3.wav", "sounds/player/playerstep4.wav"},
		{"sounds/player/playerstepmetal1.wav", "sounds/player/playerstepmetal2.wav", "sounds/player/playerstepmetal3.wav", "sounds/player/playerstepmetal4.wav"},
	},
	{
		{"sounds/player/playerstepwood1.wav", "sounds/player/playerstepwood2.wav", "sounds/player/playerstepwood3.wav", "sounds/player/playerstepwood4.wav"},
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerstep3.wav", "sounds/player/playerstep4.wav"},
		{"sounds/player/playerstepwood1.wav", "sounds/player/playerstepwood2.wav", "sounds/player/playerstepwood3.wav", "sounds/player/playerstepwood4.wav"},
	},
	{
		{"sounds/player/playerstepstone1.wav", "sounds/player/playerstepstone2.wav", "sounds/player/playerstepstone3.wav", "sounds/player/playerstepstone4.wav"},
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerstep3.wav", "sounds/player/playerstep4.wav"},
		{"sounds/player/playerstepstone1.wav", "sounds/player/playerstepstone2.wav", "sounds/player/playerstepstone3.wav", "sounds/player/playerstepstone4.wav"},
	},
	{
		{"sounds/player/playerstepmetal1.wav", "sounds/player/playerstepmetal2.wav", "sounds/player/playerstepmetal3.wav", "sounds/player/playerstepmetal4.wav"},
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerstep3.wav", "sounds/player/playerstep4.wav"},
		{"sounds/player/playerstepmetal1.wav", "sounds/player/playerstepmetal2.wav", "sounds/player/playerstepmetal3.wav", "sounds/player/playerstepmetal4.wav"},
	},
	{
		{"sounds/player/playerstepwater1.wav", "sounds/player/playerstepwater2.wav", "sounds/player/playerstepwater3.wav", "sounds/player/playerstepwater4.wav"},
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerstep3.wav", "sounds/player/playerstep4.wav"},
		{"sounds/player/playerstepwater1.wav", "sounds/player/playerstepwater2.wav", "sounds/player/playerstepwater3.wav", "sounds/player/playerstepwater4.wav"},
	},
	{
		{"sounds/player/playerstepsnow1.wav", "sounds/player/playerstepsnow2.wav", "sounds/player/playerstepsnow3.wav", "sounds/player/playerstepsnow4.wav"},
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerstep3.wav", "sounds/player/playerstep4.wav"},
		{"sounds/player/playerstepsnow1.wav", "sounds/player/playerstepsnow2.wav", "sounds/player/playerstepsnow3.wav", "sounds/player/playerstepsnow4.wav"},
	},
	{
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerrun3.wav", "sounds/player/playerrun4.wav"},
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerstep3.wav", "sounds/player/playerstep4.wav"},
		{"sounds/player/playerrun1.wav", "sounds/player/playerrun2.wav", "sounds/player/playerrun3.wav", "sounds/player/playerrun4.wav"},
	},
	{
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerrun3.wav", "sounds/player/playerrun4.wav"},
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerstep3.wav", "sounds/player/playerstep4.wav"},
		{"sounds/player/playerrun1.wav", "sounds/player/playerrun2.wav", "sounds/player/playerrun3.wav", "sounds/player/playerrun4.wav"},
	},
	{
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerrun3.wav", "sounds/player/playerrun4.wav"},
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerstep3.wav", "sounds/player/playerstep4.wav"},
		{"sounds/player/playerrun1.wav", "sounds/player/playerrun2.wav", "sounds/player/playerrun3.wav", "sounds/player/playerrun4.wav"},
	},
	{
		{"sounds/player/playerstepflesh1.wav", "sounds/player/playerstepflesh2.wav", "sounds/player/playerstepflesh3.wav", "sounds/player/playerstepflesh4.wav"},
		{"sounds/player/playerstepflesh1.wav", "sounds/player/playerstepflesh2.wav", "sounds/player/playerstepflesh3.wav", "sounds/player/playerstepflesh4.wav"},
		{"sounds/player/playerstepflesh1.wav", "sounds/player/playerstepflesh2.wav", "sounds/player/playerstepflesh3.wav", "sounds/player/playerstepflesh4.wav"},
	},
	{
		{"sounds/player/playerstepgrass1.wav", "sounds/player/playerstepgrass2.wav", "sounds/player/playerstepgrass3.wav", "sounds/player/playerstepgrass4.wav"},
		{"sounds/player/playerstepgrass1.wav", "sounds/player/playerstepgrass2.wav", "sounds/player/playerstepgrass3.wav", "sounds/player/playerstepgrass4.wav"},
		{"sounds/player/playerstepgrass1.wav", "sounds/player/playerstepgrass2.wav", "sounds/player/playerstepgrass3.wav", "sounds/player/playerstepgrass4.wav"},
	},
	{
		{"sounds/player/playerstepgravel1.wav", "sounds/player/playerstepgravel2.wav", "sounds/player/playerstepgravel3.wav", "sounds/player/playerstepgravel4.wav"},
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerstep3.wav", "sounds/player/playerstep4.wav"},
		{"sounds/player/playerstepgravel1.wav", "sounds/player/playerstepgravel2.wav", "sounds/player/playerstepgravel3.wav", "sounds/player/playerstepgravel4.wav"},
	},
	{
		{"sounds/player/playerstepdirt1.wav", "sounds/player/playerstepdirt2.wav", "sounds/player/playerstepdirt3.wav", "sounds/player/playerstepdirt4.wav"},
		{"sounds/player/playerstepdirt1.wav", "sounds/player/playerstepdirt2.wav", "sounds/player/playerstepdirt3.wav", "sounds/player/playerstepdirt4.wav"},
		{"sounds/player/playerstepdirt1.wav", "sounds/player/playerstepdirt2.wav", "sounds/player/playerstepdirt3.wav", "sounds/player/playerstepdirt4.wav"},
	},
	{
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerrun3.wav", "sounds/player/playerrun4.wav"},
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerstep3.wav", "sounds/player/playerstep4.wav"},
		{"sounds/player/playerrun1.wav", "sounds/player/playerrun2.wav", "sounds/player/playerrun3.wav", "sounds/player/playerrun4.wav"},
	},
	{
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerrun3.wav", "sounds/player/playerrun4.wav"},
		{"sounds/player/playerstep1.wav", "sounds/player/playerstep2.wav", "sounds/player/playerstep3.wav", "sounds/player/playerstep4.wav"},
		{"sounds/player/playerrun1.wav", "sounds/player/playerrun2.wav", "sounds/player/playerrun3.wav", "sounds/player/playerrun4.wav"},
	},
};

LandSounds	g_LandSounds[NUM_SURFACES] =
{
	{"sounds/player/playerlandstone.wav", "sounds/player/playerlandstone.wav"},
	{"sounds/player/playerlandmetal1.wav", "sounds/player/playerlandmetal2.wav"},
	{"sounds/player/playerlandwood.wav", "sounds/player/playerlandwood.wav"},
	{"sounds/player/playerlandstone.wav", "sounds/player/playerlandstone.wav"},
	{"sounds/player/playerlandmetal1.wav", "sounds/player/playerlandmetal2.wav"},
	{"sounds/player/playerlandwater.wav", "sounds/player/playerlandwater.wav"},
	{"sounds/player/playerlandsnow.wav", "sounds/player/playerlandsnow.wav"},
	{"sounds/player/playerlandstone.wav", "sounds/player/playerlandstone.wav"},
	{"sounds/player/playerlandstone.wav", "sounds/player/playerlandstone.wav"},
	{"sounds/player/playerland1.wav", "sounds/player/playerland2.wav"},
	{"sounds/player/playerlandstone.wav", "sounds/player/playerlandstone.wav"},
	{"sounds/player/playerlandgrass.wav", "sounds/player/playerlandgrass.wav"},
	{"sounds/player/playerlandstone.wav", "sounds/player/playerlandstone.wav"},
	{"sounds/player/playerlandgrass.wav", "sounds/player/playerlandgrass.wav"},
	{"sounds/player/playerlandstone.wav", "sounds/player/playerlandstone.wav"},
	{"sounds/player/playerlandstone.wav", "sounds/player/playerlandstone.wav"},
};

CharacterSounds	g_CharacterSounds[4] =
{
	{
		{"sounds/player/starbearer/playerdeath1.wav",
			"sounds/player/starbearer/playerdeath1.wav",
			"sounds/player/starbearer/playerdeath1.wav"},
		{"sounds/player/starbearer/playerfall1.wav", "sounds/player/starbearer/playerfall2.wav"},
		{"sounds/player/starbearer/playerjump1.wav",
			"sounds/player/starbearer/playerjump2.wav",
			"sounds/player/starbearer/playerjump3.wav"},
		{"sounds/player/starbearer/playerpain1.wav",
			"sounds/player/starbearer/playerpain2.wav",
			"sounds/player/starbearer/playerpain3.wav"},
		"sounds/player/starbearer/playerpainwater.wav",
		"sounds/player/starbearer/playerlockeddoor.wav"
	},
	{
		{"sounds/player/beastking/playerdeath1.wav",
			"sounds/player/beastking/playerdeath1.wav",
			"sounds/player/beastking/playerdeath1.wav"},
		{"sounds/player/beastking/playerfall1.wav", "sounds/player/beastking/playerfall2.wav"},
		{"sounds/player/beastking/playerjump1.wav",
			"sounds/player/beastking/playerjump2.wav",
			"sounds/player/beastking/playerjump3.wav"},
		{"sounds/player/beastking/playerpain1.wav",
			"sounds/player/beastking/playerpain2.wav",
			"sounds/player/beastking/playerpain3.wav"},
		"sounds/player/starbearer/playerpainwater.wav",
		"sounds/player/beastking/playerlockeddoor.wav"
	},
	{
		{"sounds/player/celestial/playerdeath1.wav",
			"sounds/player/celestial/playerdeath1.wav",
			"sounds/player/celestial/playerdeath1.wav"},
		{"sounds/player/celestial/playerfall1.wav", "sounds/player/celestial/playerfall2.wav"},
		{"sounds/player/celestial/playerjump1.wav",
			"sounds/player/celestial/playerjump2.wav",
			"sounds/player/celestial/playerjump3.wav"},
		{"sounds/player/celestial/playerpain1.wav",
			"sounds/player/celestial/playerpain2.wav",
			"sounds/player/celestial/playerpain3.wav"},
		"sounds/player/starbearer/playerpainwater.wav",
		"sounds/player/celestial/playerlockeddoor.wav"
	},
	{
		{"sounds/player/demon/playerdeath1.wav",
			"sounds/player/demon/playerdeath1.wav",
			"sounds/player/demon/playerdeath1.wav"},
		{"sounds/player/demon/playerfall1.wav", "sounds/player/demon/playerfall2.wav"},
		{"sounds/player/demon/playerjump1.wav",
			"sounds/player/demon/playerjump2.wav",
			"sounds/player/demon/playerjump3.wav"},
		{"sounds/player/demon/playerpain1.wav",
			"sounds/player/demon/playerpain2.wav",
			"sounds/player/demon/playerpain3.wav"},
		"sounds/player/starbearer/playerpainwater.wav",
		"sounds/player/demon/playerlockeddoor.wav"
	},
};


#ifndef CLIENTSHELL
void CacheCharacterSounds(int nCharacter)
{
	int i, j;

	for(i=0; i < NUM_SURFACES; i++)
	{
		g_CacheList.Add(FT_SOUND, g_StepSounds[i].m_Walk[0]);
		g_CacheList.Add(FT_SOUND, g_StepSounds[i].m_Walk[1]);
		g_CacheList.Add(FT_SOUND, g_StepSounds[i].m_Walk[2]);
		g_CacheList.Add(FT_SOUND, g_StepSounds[i].m_Walk[3]);
		g_CacheList.Add(FT_SOUND, g_StepSounds[i].m_Run[0]);
		g_CacheList.Add(FT_SOUND, g_StepSounds[i].m_Run[1]);
		g_CacheList.Add(FT_SOUND, g_StepSounds[i].m_Run[2]);
		g_CacheList.Add(FT_SOUND, g_StepSounds[i].m_Run[3]);
		g_CacheList.Add(FT_SOUND, g_StepSounds[i].m_Other[0]);
		g_CacheList.Add(FT_SOUND, g_StepSounds[i].m_Other[1]);
		g_CacheList.Add(FT_SOUND, g_StepSounds[i].m_Other[2]);
		g_CacheList.Add(FT_SOUND, g_StepSounds[i].m_Other[3]);
	}

	for(i=0; i < NUM_SURFACES; i++)
	{
		g_CacheList.Add(FT_SOUND, g_LandSounds[i].m_Land[0]);
		g_CacheList.Add(FT_SOUND, g_LandSounds[i].m_Land[1]);
	}

	for(i=0; i < NUM_WATERSOUNDS; i++)
	{
		for(j=0; j < 2; j++)
			g_CacheList.Add(FT_SOUND, g_WaterSounds[i].m_Step[j]);
		for(j=0; j < 2; j++)
			g_CacheList.Add(FT_SOUND, g_WaterSounds[i].m_Wade[j]);
		for(j=0; j < 2; j++)
			g_CacheList.Add(FT_SOUND, g_WaterSounds[i].m_UnderWater[j]);
		for(j=0; j < 1; j++)
			g_CacheList.Add(FT_SOUND, g_WaterSounds[i].m_In[j]);
		for(j=0; j < 1; j++)
			g_CacheList.Add(FT_SOUND, g_WaterSounds[i].m_Out[j]);
		for(j=0; j < 2; j++)
			g_CacheList.Add(FT_SOUND, g_WaterSounds[i].m_Swim[j]);
	}

	for(i=0; i < 3; i++)
		g_CacheList.Add(FT_SOUND, g_CharacterSounds[nCharacter].m_Death[i]);
	for(i=0; i < 2; i++)
		g_CacheList.Add(FT_SOUND, g_CharacterSounds[nCharacter].m_Fall[i]);
	for(i=0; i < 3; i++)
		g_CacheList.Add(FT_SOUND, g_CharacterSounds[nCharacter].m_Jump[i]);
	for(i=0; i < 3; i++)
		g_CacheList.Add(FT_SOUND, g_CharacterSounds[nCharacter].m_Pain[i]);
	for(i=0; i < 1; i++)
		g_CacheList.Add(FT_SOUND, g_CharacterSounds[nCharacter].m_PainWater[i]);
	g_CacheList.Add(FT_SOUND, g_CharacterSounds[nCharacter].m_pLockedDoor);
}
#endif

#ifdef CLIENTSHELL
int GetWaterSounds(int nCode)
{
	switch(nCode)
	{
		case CC_WATER:
		case CC_COLDWATER:
		case CC_ELECTRIFIEDWATER:
			return 0;

		case CC_LAVA:
		case CC_SLIME:
		case CC_SOULSOUP:
		case CC_BOILINGTAR:
		case CC_QUICKSAND:
		case CC_COLDTAR:
		case CC_BLOOD:
			return 1;
	}
	return 0;
}
#endif
