// EyeDrop.cpp -- how much a crouch lowers the eyes of the player.
//
// cshell.dll 0x200c56e0 to 0x200c58e0. The names are ours.

#include "HeadBob.h"

EyeDrop	g_EyeDrop;


EyeDrop::EyeDrop()
{
	m_fMoveTime = 0.125f;
	m_fHeight = 30.0f;
	m_fTime = 0.0f;
	m_nState = UP;
}


void EyeDrop::Init(float fTime, float fHeight)
{
	m_fMoveTime = fTime;
	m_fHeight = fHeight;
}


void EyeDrop::Update(float fTime, DVector *pOffset)
{
	pOffset->x = pOffset->y = pOffset->z = 0.0f;

	switch(m_nState)
	{
		case RISES:
			m_fTime += fTime;
			if(m_fTime >= m_fMoveTime)
			{
				pOffset->y = 0.0f;
				m_nState = UP;
			}
			else
				pOffset->y = -((1.0f - m_fTime / m_fMoveTime) * m_fHeight);
			break;

		case FALLS:
			m_fTime += fTime;
			if(m_fTime >= m_fMoveTime)
			{
				pOffset->y = -m_fHeight;
				m_nState = DOWN;
			}
			else
				pOffset->y = -(m_fTime / m_fMoveTime) * m_fHeight;
			break;

		case DOWN:
			pOffset->y = -m_fHeight;
			break;
	}
}


void EyeDrop::Start()
{
	if(m_nState == DOWN || m_nState == FALLS)
		return;

	if(m_nState == RISES)
	{
		m_nState = FALLS;
		m_fTime = m_fMoveTime - m_fTime;
	}
	else
	{
		m_fTime = 0.0f;
		m_nState = FALLS;
	}
}


void EyeDrop::Stop()
{
	if(m_nState == UP || m_nState == RISES)
		return;

	if(m_nState == FALLS)
	{
		m_nState = RISES;
		m_fTime = m_fMoveTime - m_fTime;
	}
	else
	{
		m_fTime = 0.0f;
		m_nState = RISES;
	}
}


void EyeDrop::Save(HMESSAGEWRITE hWrite)
{
	g_pClientDE->WriteToMessageFloat(hWrite, m_fMoveTime);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fHeight);
	g_pClientDE->WriteToMessageFloat(hWrite, m_fTime);
	g_pClientDE->WriteToMessageByte(hWrite, m_nState);
}


void EyeDrop::Load(HMESSAGEREAD hRead)
{
	m_fMoveTime = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fHeight = g_pClientDE->ReadFromMessageFloat(hRead);
	m_fTime = g_pClientDE->ReadFromMessageFloat(hRead);
	m_nState = g_pClientDE->ReadFromMessageByte(hRead);
}
