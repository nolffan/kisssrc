// LocalSound.cpp -- see LocalSound.h
//
// cshell.dll 0x20062100 to 0x20062180.

#include "LocalSound.h"
#include "Sound.h"

static LocalSoundCreator	g_LocalSounds;
static SfxRegister			g_RegisterLocalSounds(SFX_LOCALSOUND, &g_LocalSounds);


LocalSoundCreator::LocalSoundCreator()
{
}


void LocalSoundCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	char *pName = g_pClientDE->ReadFromMessageString(hMessage);
	SoundInfo sound;
	sound.PlayLocal(pName, 2, 0);
}
