// SoundStart.cpp -- starts the sounds of the engine.
//
// cshell.dll 0x200dc4e0 to 0x200dc8d0. The names are ours.

#include <string.h>
#include "SoundStart.h"
#include "ClientUtil.h"
#include "Settings.h"
#include "Sound.h"

#define MIN_STREAM_TIME		0.2f
#define MAX_STREAM_TIME		1.5f

SoundStart::SoundStart()
{
	m_nResult = LT_ERROR;
	m_bReverb = false;
	m_fReverb = 1.0f;
	m_bInit = false;
}


SoundStart::~SoundStart()
{
	Term();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	SoundStart::Init   [0x200dc510]
//	PURPOSE:	Starts the sounds with the settings. If the 3D provider does
//				not start, it starts the sounds without one.
// ----------------------------------------------------------------------- //

void SoundStart::Init()
{
	if(m_bInit == true)
		return;

	m_nResult = LT_ERROR;
	if(!g_pSettings->m_Group0d74[0].IsOff())		// "no sound"
	{
		m_bInit = false;
		return;
	}

	InitSoundInfo info;
	INITSOUNDINFO_INIT(info);
	info.m_dwFlags = INITSOUNDINFOFLAG_RELOADSOUNDS;

	int nProvider = (int)g_pSettings->m_Group0d74[3].m_fValue;
	char name[_MAX_PATH+1];
	if(nProvider == SOUND3DPROVIDERID_NONE || nProvider == SOUND3DPROVIDERID_UNKNOWN)
	{
		name[0] = 0;
		strncpy(name, g_pSettings->m_Group0d74[4].m_Text, _MAX_PATH);
		name[_MAX_PATH] = 0;
		if(stricmp(name, "None") != 0)
			nProvider = SOUND3DPROVIDERID_UNKNOWN;
	}

	if(nProvider != SOUND3DPROVIDERID_NONE)
	{
		Sound3DProvider *pList;
		g_pClientDE->GetSound3DProviderLists(pList, DFALSE);

		Sound3DProvider *pProvider = pList;
		if(!pProvider)
		{
			m_nResult = LT_NO3DSOUNDPROVIDER;
			ConsolePrintf("No 3D sound providers found. Make sure .M3D files are in working directory.");
		}
		else
		{
			while(pProvider)
			{
				if(nProvider == SOUND3DPROVIDERID_UNKNOWN)
				{
					if(strcoll(name, pProvider->m_szProvider) == 0)
						break;
				}
				else if(pProvider->m_dwProviderID == (DDWORD)nProvider)
					break;
				pProvider = pProvider->m_pNextProvider;
			}

			if(pProvider)
			{
				strcpy(info.m_sz3DProvider, pProvider->m_szProvider);
				info.m_nNum3DVoices = (DBYTE)(int)g_pSettings->m_Group0d74[5].m_fValue;
			}
			g_pClientDE->ReleaseSound3DProviderList(pList);
		}
	}

	info.m_nNumSWVoices = (DBYTE)(int)g_pSettings->m_Group0d74[6].m_fValue;
	info.m_nSampleRate = 44100;
	info.m_nBitsPerSample = 16;
	info.m_nVolume = 100;
	if(!(DBYTE)(int)g_pSettings->m_Group0d74[2].m_fValue)
		info.m_dwFlags |= INITSOUNDINFOFLAG_CONVERT16TO8;

	float fStreamTime = g_pSettings->m_Group0d74[7].m_fValue;
	if(fStreamTime < MIN_STREAM_TIME)
		fStreamTime = MIN_STREAM_TIME;
	else if(fStreamTime > MAX_STREAM_TIME)
		fStreamTime = MAX_STREAM_TIME;
	info.m_fMinStreamTime = fStreamTime;
	m_bReverb = false;
	info.m_fDistanceFactor = 1.0f / 64.0f;

	m_nResult = g_pClientDE->InitSound(&info);
	while(m_nResult != LT_OK && m_nResult == LT_NO3DSOUNDPROVIDER)
	{
		ConsolePrintf("Failed to initialize 3D sound provider %s.", info.m_sz3DProvider);
		ConsolePrintf("Attempting to fall back to stero sound.");
		info.m_sz3DProvider[0] = 0;
		m_nResult = g_pClientDE->InitSound(&info);
	}

	if(m_nResult == LT_OK)
	{
		ConsolePrintf("Sound system initialized.  Sound provider is %s.", info.m_sz3DProvider);
		if(info.m_dwResults & INITSOUNDINFORESULTS_REVERB)
			m_bReverb = true;

		ReverbProperties reverb;
		m_fReverb = g_pSettings->m_Group0d74[8].GetFloat();
		reverb.m_dwParams = REVERBPARAM_VOLUME;
		reverb.m_fVolume = m_fReverb;
		g_pClientDE->SetReverbProperties(&reverb);
	}
	else
		ConsolePrintf("Failed to initialize sound system.");

	int nVolume = (int)g_pSettings->m_Group0d74[1].m_fValue;
	if(nVolume < 0)
		nVolume = 0;
	else if(nVolume > 100)
		nVolume = 100;
	m_nVolume = nVolume;
	g_pClientDE->SetSoundVolume(nVolume);

	m_bInit = true;
	SoundInfo sound;
	sound.PlayLocalVolume("sounds/nothing.wav", 0, 1, 0);
}


void SoundStart::Term()
{
	if(m_bInit)
		m_bInit = false;
}
