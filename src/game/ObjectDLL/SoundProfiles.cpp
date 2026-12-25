// SoundProfiles.cpp -- the profiles of the sounds of the doors, the lifts and other things that move.
//
// object.lto 0x10042e90 to 0x10043ae0. The names are ours, but for the names of the profiles.

#include <string.h>
#include "SoundState.h"
#include "CacheList.h"
#include "ObjectGroup.h"


static OwnerPtrList<SoundStateFiles>	s_Profiles;		// 0x10153568


// Its constructor makes the profiles.
class SoundProfiles
{
	public:

		SoundProfiles();			// 0x10042f60
};

static SoundProfiles	s_ProfileInit;			// 0x10153560


SoundProfiles::SoundProfiles()
{
	s_Profiles.Create(100);
	s_Profiles.AddItem(new SoundStateFiles("firepipe", "sounds\\environment\\firelight.wav", "sounds\\environment\\fireloop.wav", "sounds\\environment\\fireout.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("doorlight", "sounds\\environment\\door1start.wav", "sounds\\environment\\door1loop.wav", "sounds\\environment\\door1end.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("door1", "sounds\\environment\\door1start.wav", "sounds\\environment\\door1loop.wav", "sounds\\environment\\door1end.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("door2", "sounds\\environment\\door2start.wav", "sounds\\environment\\door2loop.wav", "sounds\\environment\\door2end.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("door8", "sounds\\environment\\door8start.wav", "sounds\\environment\\door8loop.wav", "sounds\\environment\\door8end.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("door3", "sounds\\environment\\door3start.wav", "sounds\\environment\\door3loop.wav", "sounds\\environment\\door3end.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("doorslidequick", "sounds\\environment\\doorslide1.wav", "", "", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("doorswingopen", "sounds\\environment\\door4open.wav", "", "", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("doorswingclose", "sounds\\environment\\door4close.wav", "", "", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("lift", "sounds\\environment\\lift1start.wav", "sounds\\environment\\lift1loop.wav", "sounds\\environment\\lift1end.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("lift2", "sounds\\environment\\lift2start.wav", "sounds\\environment\\lift2loop.wav", "sounds\\environment\\lift2end.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("sliding_rock", "sounds\\environment\\door7start.wav", "sounds\\environment\\door7loop.wav", "sounds\\environment\\door7end.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("bridge1", "sounds\\environment\\bridge1start.wav", "sounds\\environment\\bridge1loop.wav", "sounds\\environment\\bridge1end.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("bridge2", "sounds\\environment\\bridge2start.wav", "sounds\\environment\\bridge2loop.wav", "sounds\\environment\\bridge2end.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("hatch1", "sounds\\environment\\hatch1open.wav", "", "sounds\\environment\\hatch1close.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("doorswing1", "sounds\\environment\\door4open.wav", "", "sounds\\environment\\door4close.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("doorswing2", "sounds\\environment\\door5open.wav", "", "sounds\\environment\\door5close.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("doorswing3", "sounds\\environment\\door6open.wav", "", "sounds\\environment\\door6close.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("tent", "sounds\\environment\\tentstart.wav", "sounds\\environment\\tentloop.wav", "sounds\\environment\\tentend.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("unifirepipe", "sounds\\environment\\ufirelight.wav", "sounds\\environment\\ufireloop.wav", "sounds\\environment\\ufireout.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("Genegate", "sounds\\environment\\doorslide2.wav", "sounds\\environment\\door8loop.wav", "sounds\\environment\\shackles.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("doorslide", "sounds\\environment\\door3slideopen.wav", "", "sounds\\environment\\door3slideclose.wav", SOUNDRADIUS_LARGE, 2));
	s_Profiles.AddItem(new SoundStateFiles("shackles", "sounds\\environment\\shackles.wav", "", "", SOUNDRADIUS_LARGE, 2));
}


static bool MatchProfile(char *pName, SoundStateFiles *pFiles)		// 0x10043940
{
	if(pName && pFiles)
		return stricmp(pName, pFiles->m_Name) == 0;
	return false;
}


inline SoundStateFiles* FindProfile(char *pName)
{
	if(pName && pName[0])
		return s_Profiles.Find(pName, MatchProfile);
	return 0;
}


SoundState* CreateSoundState(HOBJECT hObject, char *pName)
{
	SoundStateFiles *pFiles = FindProfile(pName);
	if(!pFiles)
		return 0;

	SoundState *pSound = new SoundState;
	pSound->Setup(hObject, pFiles);
	return pSound;
}


void CacheSoundProfile(char *pName)
{
	SoundStateFiles *pFiles = FindProfile(pName);
	if(pFiles)
	{
		g_CacheList.Add(FT_SOUND, pFiles->m_Start);
		g_CacheList.Add(FT_SOUND, pFiles->m_Loop);
		g_CacheList.Add(FT_SOUND, pFiles->m_End);
	}
}
