// SoundState.cpp -- the sounds of a thing that moves: the start, the loop and the end.
//
// object.lto 0x10102eb0 to 0x10103380. The names are ours.

#include "SoundState.h"
#include "SaveLoad.h"


SoundStateFiles::SoundStateFiles(char *pName, char *pStart, char *pLoop, char *pEnd, int nPriority, int nRadius)
{
	m_Name.Set(pName);
	m_Start.Set(pStart);
	m_Loop.Set(pLoop);
	m_End.Set(pEnd);
	m_nPriority = nPriority;
	m_nRadius = nRadius;
}


SoundState::SoundState()
{
	m_fTime = 0.0f;
	m_nState = SOUNDSTATE_OFF;
	m_pFiles = 0;
	m_fDuration = 1.0f;
}


SoundState::~SoundState()
{
}


void SoundState::Setup(HOBJECT hObject, SoundStateFiles *pFiles)
{
	m_hObject = hObject;
	m_pFiles = pFiles;
}


char* SoundState::GetName()
{
	if(!m_pFiles)
		return "";
	return m_pFiles->m_Name;
}


void SoundState::SetObject(HOBJECT hObject)
{
	m_hObject = hObject;
}


void SoundState::Start()
{
	if(m_pFiles)
	{
		Off();
		SetState(SOUNDSTATE_START);
	}
}


void SoundState::Update(float fTime)
{
	if(!m_pFiles)
		return;

	if(m_nState == SOUNDSTATE_START)
	{
		m_fTime += fTime;
		if(m_fTime >= m_fDuration)
			SetState(SOUNDSTATE_LOOP);
	}
	else if(m_nState == SOUNDSTATE_END)
	{
		if(IsDone() == true)
			SetState(SOUNDSTATE_OFF);
	}
}


void SoundState::End()
{
	if(m_pFiles)
		SetState(SOUNDSTATE_END);
}


void SoundState::Off()
{
	if(m_pFiles)
		SetState(SOUNDSTATE_OFF);
}


// A state without a sound goes to the next state.
void SoundState::SetState(int nState)
{
	if(!m_pFiles || !m_hObject)
		return;

	switch(nState)
	{
		case SOUNDSTATE_OFF:
			Stop();
			break;

		case SOUNDSTATE_START:
		{
			if(m_pFiles->m_Start.IsEmpty())
				SetState(SOUNDSTATE_LOOP);

			SoundInfo info;
			HSOUNDDE hSound = info.PlayAttached(m_pFiles->m_Start, m_hObject, m_pFiles->m_nPriority, m_pFiles->m_nRadius, PLAYSOUND_GETHANDLE);
			m_fTime = 0.0f;
			if(g_pServerDE->GetSoundDuration(hSound, &m_fDuration) == DE_OK)
				m_fDuration -= 0.55f;
			else
				m_fDuration = 1.0f;
			break;
		}

		case SOUNDSTATE_LOOP:
			if(m_pFiles->m_Loop.IsEmpty())
			{
				SetState(SOUNDSTATE_END);
				return;
			}
			if(m_nState == SOUNDSTATE_START)
				PlayLoop(m_pFiles->m_Loop, m_hObject, m_pFiles->m_nPriority, m_pFiles->m_nRadius);
			break;

		case SOUNDSTATE_END:
			if(m_pFiles->m_End.IsEmpty())
			{
				SetState(SOUNDSTATE_OFF);
				return;
			}
			if(m_nState != SOUNDSTATE_OFF && m_nState != SOUNDSTATE_END)
				PlayAttachedTimed(m_pFiles->m_End, m_hObject, m_pFiles->m_nPriority, m_pFiles->m_nRadius);
			break;
	}

	m_nState = nState;
}


void SoundState::Save(HMESSAGEWRITE hWrite)
{
	SoundPlayer::Save(hWrite);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hObject);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nState);
	SaveFloat(hWrite, m_fTime);
	SaveFloat(hWrite, m_fDuration);
}


void SoundState::Load(HMESSAGEREAD hRead)
{
	SoundPlayer::Load(hRead);
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &m_hObject);
	m_nState = g_pServerDE->ReadFromMessageByte(hRead);
	m_fTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fDuration = g_pServerDE->ReadFromMessageFloat(hRead);
}
