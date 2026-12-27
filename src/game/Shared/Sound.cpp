// Sound.cpp -- the sounds that the server starts.
//
// object.lto 0x10052840 to 0x10053340. The names are ours.

#include "Sound.h"
#include "SaveLoad.h"


SoundInfo::SoundInfo()
{
	m_pName = m_szSoundName;
	m_pName[_MAX_PATH] = 0;
	memset(this, 0, sizeof(PlaySoundInfo));
}


void SoundInfo::SetRadii(float fInner, float fOuter)
{
	if(fInner < 0.0f)
		fInner = 0.0f;
	else if(fInner > 10000.0f)
		fInner = 10000.0f;

	if(fOuter < fInner)
		fOuter = fInner;
	if(fOuter > 10000.0f)
		fOuter = 10000.0f;

	m_fOuterRadius = fOuter;
	m_fInnerRadius = fInner;
}


HSOUNDDE SoundInfo::PlayVolume(char *pName, DVector *pPos, DBYTE nPriority, int nRadius, DBYTE nVolume, DDWORD dwFlags)
{
	m_dwFlags = PLAYSOUND_3D | PLAYSOUND_CTRL_VOL;
	SetRadius(nRadius);
	m_nPriority = (DBYTE)nPriority;
	SetName(pName);
	m_vPosition = *pPos;
	m_nVolume = nVolume;
	m_dwFlags |= dwFlags;
	return Start();
}


HSOUNDDE SoundInfo::Play3D(char *pName, DVector *pPos, DBYTE nPriority, int nRadius, DDWORD dwFlags)
{
	m_dwFlags = dwFlags | PLAYSOUND_3D;
	SetRadius(nRadius);
	m_nPriority = (DBYTE)nPriority;
	SetName(pName);
	m_vPosition = *pPos;
	return Start();
}


#ifdef CLIENTSHELL
HSOUNDDE SoundInfo::PlayAmbientVolume(char *pName, DVector *pPos, DBYTE nPriority, int nRadius, DBYTE nVolume, DDWORD dwFlags)
{
	m_dwFlags = PLAYSOUND_AMBIENT | PLAYSOUND_CTRL_VOL;
	SetRadius(nRadius);
	m_nPriority = (DBYTE)nPriority;
	SetName(pName);
	m_vPosition = *pPos;
	m_nVolume = nVolume;
	m_dwFlags |= dwFlags;
	return Start();
}
#endif


HSOUNDDE SoundInfo::PlayAmbient(char *pName, DVector *pPos, DBYTE nPriority, int nRadius, DDWORD dwFlags)
{
	m_dwFlags = dwFlags | PLAYSOUND_AMBIENT;
	SetRadius(nRadius);
	m_nPriority = (DBYTE)nPriority;
	SetName(pName);
	m_vPosition = *pPos;
	return Start();
}


HSOUNDDE SoundInfo::Play(char *pName, DVector *pPos)
{
	m_nPriority = 0;
	m_vPosition = *pPos;
	SetName(pName);
	return Start();
}


HSOUNDDE SoundInfo::PlayLocalVolume(char *pName, DBYTE nPriority, DBYTE nVolume, DDWORD dwFlags)
{
	m_dwFlags = PLAYSOUND_CTRL_VOL;
	m_nPriority = (DBYTE)nPriority;
	SetName(pName);
	m_nVolume = nVolume;
	m_dwFlags |= dwFlags;
	return Start();
}


HSOUNDDE SoundInfo::PlayLocal(char *pName, DBYTE nPriority, DDWORD dwFlags)
{
	m_dwFlags = dwFlags;
	m_nPriority = (DBYTE)nPriority;
	SetName(pName);
	return Start();
}


#ifndef CLIENTSHELL
HSOUNDDE SoundInfo::PlayClientLocal(HOBJECT hObject, char *pName, DVector *pPos, DBYTE nPriority, int nRadius, DDWORD dwFlags)
{
	m_dwFlags = dwFlags | PLAYSOUND_CLIENTLOCAL | PLAYSOUND_3D;
	SetRadius(nRadius);
	m_hObject = hObject;
	m_nPriority = (DBYTE)nPriority;
	SetName(pName);
	m_vPosition = *pPos;
	return Start();
}
#endif


HSOUNDDE SoundInfo::PlayAttachedVolume(char *pName, HOBJECT hObject, DBYTE nPriority, int nRadius, DBYTE nVolume, DDWORD dwFlags)
{
	m_dwFlags = PLAYSOUND_ATTACHED | PLAYSOUND_3D | PLAYSOUND_CTRL_VOL;
	SetRadius(nRadius);
	m_nPriority = (DBYTE)nPriority;
	SetName(pName);
	m_nVolume = nVolume;
	m_hObject = hObject;
	m_dwFlags |= dwFlags;
	return Start();
}


HSOUNDDE SoundInfo::PlayAttached(char *pName, HOBJECT hObject, int nPriority, int nRadius, DDWORD dwFlags)
{
	m_dwFlags = dwFlags | PLAYSOUND_ATTACHED | PLAYSOUND_3D;
	SetRadius(nRadius);
	m_nPriority = (DBYTE)nPriority;
	SetName(pName);
	m_hObject = hObject;
	return Start();
}


#ifdef CLIENTSHELL
HSOUNDDE SoundInfo::PlayAttachedAmbientVolume(char *pName, HOBJECT hObject, DBYTE nPriority, int nRadius, DBYTE nVolume, DDWORD dwFlags)
{
	m_dwFlags = PLAYSOUND_ATTACHED | PLAYSOUND_AMBIENT | PLAYSOUND_CTRL_VOL;
	SetRadius(nRadius);
	m_nPriority = (DBYTE)nPriority;
	SetName(pName);
	m_nVolume = nVolume;
	m_hObject = hObject;
	m_dwFlags |= dwFlags;
	return Start();
}


HSOUNDDE SoundInfo::PlayAttachedAmbient(char *pName, HOBJECT hObject, DBYTE nPriority, int nRadius)
{
	m_dwFlags = PLAYSOUND_ATTACHED | PLAYSOUND_AMBIENT;
	SetRadius(nRadius);
	m_nPriority = (DBYTE)nPriority;
	SetName(pName);
	m_hObject = hObject;
	return Start();
}
#endif


// Makes the name lower case. The sounds of one directory are streams.
void SoundInfo::PrepareName()
{
	for(int i=0; i < _MAX_PATH+1; i++)
	{
		if(m_pName[i] > 'A'-1 && m_pName[i] < 'Z'+1)
			m_pName[i] += 'a' - 'A';
	}

	if(strnicmp(m_pName, "sounds\\streaming\\", 17) == 0)
		m_dwFlags |= PLAYSOUND_FILESTREAM;
}


#ifndef CLIENTSHELL

void SoundInfo::Save(HMESSAGEWRITE hWrite)
{
	g_pGameDE->WriteToMessageDWord(hWrite, m_dwFlags);
	g_pGameDE->WriteToMessageString(hWrite, m_szSoundName);
	g_pGameDE->WriteToLoadSaveMessageObject(hWrite, m_hObject);
	g_pGameDE->WriteToMessageByte(hWrite, m_nPriority);
	SaveFloat(hWrite, m_fOuterRadius);
	SaveFloat(hWrite, m_fInnerRadius);
	g_pGameDE->WriteToMessageByte(hWrite, m_nVolume);
	g_pGameDE->WriteToMessageVector(hWrite, &m_vPosition);
}


void SoundInfo::Load(HMESSAGEREAD hRead)
{
	m_dwFlags = g_pGameDE->ReadFromMessageDWord(hRead);
	char *pName = g_pGameDE->ReadFromMessageString(hRead);
	strncpy(m_szSoundName, pName, _MAX_PATH);
	m_szSoundName[_MAX_PATH] = 0;
	g_pGameDE->ReadFromLoadSaveMessageObject(hRead, &m_hObject);
	m_nPriority = g_pGameDE->ReadFromMessageByte(hRead);
	m_fOuterRadius = g_pGameDE->ReadFromMessageFloat(hRead);
	m_fInnerRadius = g_pGameDE->ReadFromMessageFloat(hRead);
	m_nVolume = g_pGameDE->ReadFromMessageByte(hRead);
	g_pGameDE->ReadFromMessageVector(hRead, &m_vPosition);
	m_hSound = 0;
}

#endif  // CLIENTSHELL


SoundPlayer::SoundPlayer()
{
	m_hSound = 0;
	m_bLoop = false;
}


SoundPlayer::~SoundPlayer()
{
	Stop();
}


void SoundPlayer::PlayAttachedTimed(char *pName, HOBJECT hObject, int nPriority, int nRadius)
{
	Stop();
	m_Info.m_dwFlags = PLAYSOUND_ATTACHED | PLAYSOUND_GETHANDLE;
	m_Info.SetName(pName);
	m_Info.m_hObject = hObject;
	m_hSound = m_Info.PlayAttached(pName, hObject, nPriority, nRadius, m_Info.m_dwFlags);
}


void SoundPlayer::Stop()
{
	if(m_hSound)
	{
		g_pGameDE->KillSound(m_hSound);
		m_hSound = 0;
	}
}


void SoundPlayer::PlayLoop(char *pName, HOBJECT hObject, int nPriority, int nRadius)
{
	Stop();
	m_Info.m_dwFlags = PLAYSOUND_ATTACHED | PLAYSOUND_GETHANDLE | PLAYSOUND_LOOP;
	m_bLoop = true;
	m_hSound = m_Info.PlayAttached(pName, hObject, nPriority, nRadius, m_Info.m_dwFlags);
}


void SoundPlayer::Play3D(char *pName, DVector *pPos, DBYTE nPriority, int nRadius, DDWORD dwFlags)
{
	Stop();
	m_hSound = m_Info.Play3D(pName, pPos, nPriority, nRadius, dwFlags | PLAYSOUND_GETHANDLE);
}


#ifdef CLIENTSHELL
DBYTE SoundPlayer::IsDone()
{
	if(!m_hSound)
		return true;

	return (DBYTE)g_pClientDE->IsDone(m_hSound);
}
#else
// The engine writes a DBOOL, but the variable is a bool.
bool SoundPlayer::IsDone()
{
	bool bDone;

	if(m_hSound && g_pGameDE->IsSoundDone(m_hSound, (DBOOL*)&bDone) == DE_OK)
		return bDone ? true : false;

	return true;
}
#endif


void SoundPlayer::PlayAmbient(char *pName, DVector *pPos, float fInner, float fOuter, bool bLoop)
{
	Stop();
	m_Info.m_dwFlags = PLAYSOUND_AMBIENT;
	if(bLoop == true)
		m_Info.m_dwFlags = PLAYSOUND_AMBIENT | PLAYSOUND_LOOP;
	m_bLoop = bLoop;
	m_Info.m_dwFlags |= PLAYSOUND_GETHANDLE;
	m_Info.SetRadii(fInner, fOuter);
	m_hSound = m_Info.Play(pName, pPos);
}


void SoundPlayer::Play3D(char *pName, DVector *pPos, float fInner, float fOuter, bool bLoop)
{
	Stop();
	m_Info.m_dwFlags = PLAYSOUND_3D;
	if(bLoop == true)
		m_Info.m_dwFlags = PLAYSOUND_3D | PLAYSOUND_LOOP;
	m_bLoop = bLoop;
	m_Info.m_dwFlags |= PLAYSOUND_GETHANDLE;
	m_Info.SetRadii(fInner, fOuter);
	m_hSound = m_Info.Play(pName, pPos);
}


#ifndef CLIENTSHELL
void SoundPlayer::Save(HMESSAGEWRITE hWrite)
{
	if(!m_hSound || !m_bLoop)
	{
		g_pGameDE->WriteToMessageByte(hWrite, 0);
		return;
	}

	g_pGameDE->WriteToMessageByte(hWrite, 1);
	m_Info.Save(hWrite);
}


void SoundPlayer::Load(HMESSAGEREAD hRead)
{
	if(g_pGameDE->ReadFromMessageByte(hRead))
	{
		m_bLoop = true;
		m_Info.Load(hRead);
		g_pGameDE->PlaySound(&m_Info);
		m_hSound = m_Info.m_hSound;
	}
}
#endif
