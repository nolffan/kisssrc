// Timer.cpp -- a timer that counts down.
//
// object.lto 0x100dd280 to 0x100dd530. The names are ours.

#include "Timer.h"
#include "SaveLoad.h"


Timer::Timer()
{
	m_bActive = false;
	m_fLeft = 0.0f;
	m_fDuration = 1.0f;
	m_fMaxStep = 0.1f;
}


void Timer::Start(float fDuration)
{
	m_bActive = true;
	m_fDuration = fDuration;
	m_fLeft = fDuration;
	if(fDuration == 0.0f)
		SetActive(false);
}


void Timer::Update(float fTime)
{
	if(m_bActive)
	{
		if(fTime > m_fMaxStep)
			fTime = m_fMaxStep;

		m_fLeft -= fTime;
		if(m_fLeft < 0.0f)
		{
			m_fOver = -m_fLeft;
			m_fLeft = 0.0f;
		}

		if(m_fLeft == 0.0f)
			m_bActive = false;
	}
}


float Timer::GetElapsed()
{
	return m_fDuration - m_fLeft;
}


float Timer::GetDuration()
{
	return m_fDuration;
}


float Timer::GetLeft()
{
	return m_fLeft;
}


float Timer::GetFraction(float fTime)
{
	if(!m_bActive)
		return 0.0f;

	Update(fTime);
	if(m_fLeft < 0.0f)
		return 1.0f;

	return 1.0f - m_fLeft / m_fDuration;
}


float Timer::GetFraction()
{
	return GetFraction(0.0f);
}


float Timer::GetFractionLeft(float fTime)
{
	return 1.0f - GetFraction(fTime);
}


float Timer::GetFractionLeft()
{
	return GetFractionLeft(0.0f);
}


void Timer::SetFraction(float fFraction)
{
	if(fFraction >= 0.0f && fFraction <= 1.0f)
		m_fLeft = m_fDuration - fFraction * m_fDuration;
}


bool Timer::IsDone(float fTime)
{
	return GetFraction(fTime) == 1.0f;
}


// The time that is gone becomes the time that is left.
void Timer::Reverse()
{
	m_fLeft = m_fDuration - m_fLeft;
}


bool Timer::IsActive()
{
	return m_bActive;
}


bool Timer::UpdateActive(float fTime)
{
	Update(fTime);
	return m_bActive;
}


void Timer::SetActive(bool bActive)
{
	m_bActive = bActive;
}


void Timer::SetMaxStep(float fMaxStep)
{
	m_fMaxStep = fMaxStep;
}


void Timer::Save(HMESSAGEWRITE hWrite)
{
	g_pGameDE->WriteToMessageByte(hWrite, m_bActive);
	SaveFloat(hWrite, m_fLeft);
	SaveFloat(hWrite, m_fOver);
	SaveFloat(hWrite, m_fDuration);
	SaveFloat(hWrite, m_fMaxStep);
}


void Timer::Load(HMESSAGEREAD hRead)
{
	m_bActive = g_pGameDE->ReadFromMessageByte(hRead) != 0;
	m_fLeft = g_pGameDE->ReadFromMessageFloat(hRead);
	m_fOver = g_pGameDE->ReadFromMessageFloat(hRead);
	m_fDuration = g_pGameDE->ReadFromMessageFloat(hRead);
	m_fMaxStep = g_pGameDE->ReadFromMessageFloat(hRead);
}


#ifdef CLIENTSHELL
float Timer::GetLeft()
{
	return m_fLeft;
}


void Timer::SetFraction(float fPart)
{
	if(fPart >= 0.0f && fPart <= 1.0f)
		m_fLeft = m_fDuration - fPart * m_fDuration;
}


bool Timer::IsDone()
{
	return GetFraction(0.0f) == 1.0f;
}


void Timer::Reverse()
{
	m_fLeft = m_fDuration - m_fLeft;
}


float Timer::GetMaxStep()
{
	return m_fMaxStep;
}
#endif
