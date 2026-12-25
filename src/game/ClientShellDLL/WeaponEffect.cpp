// WeaponEffect.cpp -- the sounds of the weapon that another player has.
//
// cshell.dll 0x200df360 to 0x200df730. The names are ours.

#include <string.h>
#include "WeaponEffect.h"
#include "Sound.h"


WeaponEffect::WeaponEffect(PlayerView *pView)
{
	m_pView = pView;
	m_bAttack = false;
	m_pType = 0;
	WeaponEffect::Clear();
	for(int i=0; i < NUM_EFFECT_SOUNDS; i++)
	{
		m_Sounds[i].m_nSound = -1;
		m_Sounds[i].m_hSound = 0;
	}
	m_bKeySound = false;
}


WeaponEffect::~WeaponEffect()
{
	WeaponEffect::Remove();
}


void WeaponEffect::Remove()
{
	StopSounds();
	m_bAttack = false;
}


void WeaponEffect::Start()
{
	m_hAttackSound = 0;
}


void WeaponEffect::Stop()
{
	PlaySound(EFFECTSOUND_SELECT, false);
	Remove();
}


void WeaponEffect::StartAttack()
{
	if(!m_bKeySound)
	{
		if(m_pType->m_Unknownf0)
		{
			if(!m_bAttack)
				PlaySound(EFFECTSOUND_ATTACK, true);
		}
		else
			m_hAttackSound = PlaySound(EFFECTSOUND_ATTACK, false);
	}
	m_bAttack = true;
}


bool WeaponEffect::StopAttack()
{
	if(!m_bAttack)
		return false;

	if(m_pType->m_Unknownf0)
		StopSound(EFFECTSOUND_ATTACK);
	m_bAttack = false;
	return true;
}


void WeaponEffect::Update(float fTime)
{
	MoveSounds(fTime);
}


void WeaponEffect::SetParts(HLOCALOBJ *pParts)
{
	m_pParts = (ObjectHandle*)pParts;
}


void WeaponEffect::SetObject(HLOCALOBJ hObject)
{
	m_hObject = hObject;
}


void WeaponEffect::Clear()
{
	m_hObject = 0;
	m_pParts = 0;
}


void WeaponEffect::OnModelKey(HLOCALOBJ hObject, ArgList *pArgs)
{
	char **ppArgs = pArgs->argv;
	for(int i=0; i < pArgs->argc; i++)
	{
		if(stricmp(ppArgs[i], "attack_sound") == 0)
		{
			if(m_pType->m_Unknownf0)
			{
				if(!m_bAttack)
					PlaySound(EFFECTSOUND_ATTACK, true);
			}
			else
				PlaySound(EFFECTSOUND_ATTACK, false);
		}
	}
}


HSOUNDDE WeaponEffect::PlaySound(int nSound, bool bLoop)
{
	DVector vPos;
	g_pClientDE->GetObjectPos(m_hObject, &vPos);

	HSOUNDDE hSound = 0;
	SoundInfo info;
	if(bLoop)
	{
		int i;

		for(i=0; i < NUM_EFFECT_SOUNDS; i++)
		{
			if(m_Sounds[i].m_nSound == nSound)
				break;
		}
		if(i == NUM_EFFECT_SOUNDS)
		{
			for(i=0; i < NUM_EFFECT_SOUNDS; i++)
			{
				if(!m_Sounds[i].m_hSound)
					break;
			}
			if(i < NUM_EFFECT_SOUNDS)
			{
				hSound = info.PlayVolume(m_pType->m_pSounds[nSound], &vPos, 1, SOUNDRADIUS_LARGE, 255, PLAYSOUND_LOOP);
				m_Sounds[i].m_nSound = nSound;
				m_Sounds[i].m_hSound = hSound;
			}
		}
	}
	else
		hSound = info.PlayVolume(m_pType->m_pSounds[nSound], &vPos, 1, SOUNDRADIUS_LARGE, 255, 0);
	return hSound;
}


void WeaponEffect::StopSound(int nSound)
{
	for(int i=0; i < NUM_EFFECT_SOUNDS; i++)
	{
		if(m_Sounds[i].m_nSound == nSound && m_Sounds[i].m_hSound)
		{
			g_pClientDE->KillSound(m_Sounds[i].m_hSound);
			m_Sounds[i].m_nSound = -1;
			m_Sounds[i].m_hSound = 0;
			return;
		}
	}
}


void WeaponEffect::MoveSounds(float fTime)
{
	for(int i=0; i < NUM_EFFECT_SOUNDS; i++)
	{
		if(m_Sounds[i].m_hSound)
		{
			DVector vPos;
			g_pClientDE->GetObjectPos(m_hObject, &vPos);
			g_pClientDE->SetSoundPosition(m_Sounds[i].m_hSound, &vPos);
		}
	}
}


void WeaponEffect::StopSounds()
{
	for(int i=0; i < NUM_EFFECT_SOUNDS; i++)
	{
		if(m_Sounds[i].m_hSound)
		{
			g_pClientDE->KillSound(m_Sounds[i].m_hSound);
			m_Sounds[i].m_nSound = -1;
			m_Sounds[i].m_hSound = 0;
		}
	}
}
