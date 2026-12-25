// Interval.cpp -- a time that grows, and gives fixed steps.
//
// cshell.dll 0x200dced0 to 0x200dcf30. The names are ours.

#include "Interval.h"

Interval::Interval()
{
	m_fTime = 0.0f;
}


void Interval::Set(float fTime)
{
	m_fTime = fTime;
}


void Interval::Add(float fTime)
{
	m_fTime += fTime;
}


bool Interval::Take(float fStep, float *pLeft)
{
	if(fStep <= m_fTime)
	{
		m_fTime -= fStep;
		*pLeft = m_fTime;
		return true;
	}
	return false;
}
