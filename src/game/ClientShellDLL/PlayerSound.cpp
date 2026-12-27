// PlayerSound.cpp -- see PlayerSound.h
//
// cshell.dll 0x200812d0 to 0x20081690.

#include "PlayerSound.h"
#include "NetClient.h"
#include "Sound.h"
#include "WeaponType.h"

// The table of the weapons belongs to WeaponMgr.cpp.
extern WeaponType	*g_pWeaponTypes[];		// 0x2011057c

static PlayerSoundCreator	g_PlayerSounds;
static SfxRegister			g_RegisterPlayerSounds(SFX_PLAYERSOUND, &g_PlayerSounds);


PlayerSoundCreator::PlayerSoundCreator()
{
	memset(m_hObjects, 0, sizeof(m_hObjects));
	for(int i=0; i < MAX_PLAYERSOUNDS; i++)
	{
		m_hObjects[i] = 0;
		m_nSounds[i] = -1;
		m_hSounds[i] = 0;
	}
}


PlayerSoundCreator::~PlayerSoundCreator()
{
}


void PlayerSoundCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	int i;
	DVector vPos;

	DBYTE nPlayer = g_pClientDE->ReadFromMessageByte(hMessage);
	WeaponType *pType = g_pWeaponTypes[g_pClientDE->ReadFromMessageByte(hMessage)];
	char nByte = g_pClientDE->ReadFromMessageByte(hMessage);
	bool bStop = false;
	bool bLoop = false;
	if(nByte & PLAYERSOUND_LOOP)
	{
		if(nByte & PLAYERSOUND_STOP)
		{
			bStop = true;
			nByte &= ~PLAYERSOUND_STOP;
		}
		bLoop = true;
		nByte &= ~PLAYERSOUND_LOOP;
	}
	int nSound = nByte;

	PlayerView *pView = g_NetClient.m_Views.Find(nPlayer);
	if(!pView)
		return;

	g_pClientDE->GetObjectPos(pView->m_hObject, &vPos);
	if(!bStop)
	{
		SoundInfo sound;
		if(bLoop)
		{
			HSOUNDDE hSound = sound.Play3D(pType->m_pSounds[nSound], &vPos, 1, SOUNDRADIUS_LARGE, 4);
			for(i=0; i < MAX_PLAYERSOUNDS; i++)
			{
				if(!m_hObjects[i])
					break;
			}
			if(i < MAX_PLAYERSOUNDS)
			{
				m_hObjects[i] = pView->m_hObject;
				m_nSounds[i] = nSound;
				m_hSounds[i] = hSound;
			}
		}
		else
			sound.Play3D(pType->m_pSounds[nSound], &vPos, 1, SOUNDRADIUS_LARGE, 0);
	}
	else
	{
		for(i=0; i < MAX_PLAYERSOUNDS; i++)
		{
			if(m_hObjects[i] == pView->m_hObject && m_nSounds[i] == nSound)
			{
				if(m_hSounds[i])
					g_pClientDE->KillSound(m_hSounds[i]);
				m_hObjects[i] = 0;
				m_nSounds[i] = -1;
				m_hSounds[i] = 0;
				return;
			}
		}
	}
}


void PlayerSoundCreator::Update(float fTime)
{
	for(int i=0; i < MAX_PLAYERSOUNDS; i++)
	{
		if(m_hObjects[i] && m_hSounds[i])
		{
			DVector vPos;
			g_pClientDE->GetObjectPos(m_hObjects[i], &vPos);
			g_pClientDE->SetSoundPosition(m_hSounds[i], &vPos);
		}
	}
}


void PlayerSoundCreator::OnObjectRemove(ObjectRef &object)
{
	for(int i=0; i < MAX_PLAYERSOUNDS; i++)
	{
		if(object.m_hObject == m_hObjects[i])
		{
			if(m_hSounds[i])
				g_pClientDE->KillSound(m_hSounds[i]);
			m_hObjects[i] = 0;
			m_nSounds[i] = -1;
			m_hSounds[i] = 0;
		}
	}
}


void PlayerSoundCreator::Clear()
{
	for(int i=0; i < MAX_PLAYERSOUNDS; i++)
	{
		if(m_hSounds[i])
			g_pClientDE->KillSound(m_hSounds[i]);
		m_hObjects[i] = 0;
		m_nSounds[i] = -1;
		m_hSounds[i] = 0;
	}
}
