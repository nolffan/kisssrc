// HeartbeatSound.cpp -- see HeartbeatSound.h
//
// cshell.dll 0x20075a80 to 0x20075d00.

#include "HeartbeatSound.h"
#include "NetClient.h"
#include "Sound.h"

static HeartbeatCreator	g_Heartbeats;
static SfxRegister		g_RegisterHeartbeats(SFX_HEARTBEAT, &g_Heartbeats);


HeartbeatCreator::HeartbeatCreator()
{
	for(int i=0; i < MAX_HEARTBEATS; i++)
		m_Beats[i].m_nType = 0;
}


HeartbeatCreator::~HeartbeatCreator()
{
}


void HeartbeatCreator::Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage)
{
	DBYTE nPlayer = g_pClientDE->ReadFromMessageByte(hMessage);
	int nType = g_pClientDE->ReadFromMessageByte(hMessage);
	bool bStart = (nType & 0x80) == 0x80;
	nType &= ~0x80;

	PlayerView *pView = g_NetClient.m_Views.Find(nPlayer);
	if(!pView)
		return;

	int i;
	for(i=0; i < MAX_HEARTBEATS; i++)
	{
		if(!m_Beats[i].m_nType)
			break;
	}
	if(bStart)
	{
		if(i < MAX_HEARTBEATS)
		{
			m_Beats[i].m_nType = nType;
			m_Beats[i].m_hObject = pView->m_hObject;
			m_Beats[i].m_nPlayer = nPlayer;
			m_Beats[i].m_Timer.SetActive(false);
		}
	}
	else
	{
		for(i=0; i < MAX_HEARTBEATS; i++)
		{
			if(m_Beats[i].m_nType == nType && m_Beats[i].m_nPlayer == nPlayer)
			{
				m_Beats[i].m_nType = 0;
				return;
			}
		}
	}
}


void HeartbeatCreator::Update(float fTime)
{
	for(int i=0; i < MAX_HEARTBEATS; i++)
	{
		if(m_Beats[i].m_nType)
		{
			m_Beats[i].m_Timer.Update(fTime);
			SoundInfo sound;
			switch(m_Beats[i].m_nType)
			{
				case 1:
					if(!m_Beats[i].m_Timer.IsActive())
					{
						DVector vPos;
						g_pClientDE->GetObjectPos(m_Beats[i].m_hObject, &vPos);
						sound.PlayVolume("sounds/menu/chaosbeat.wav", &vPos, 2, SOUNDRADIUS_MEDIUM, 0xff, 0);
						m_Beats[i].m_Timer.Start(1.0f);
					}
					break;
			}
		}
	}
}


void HeartbeatCreator::OnObjectRemove(ObjectRef &object)
{
}


void HeartbeatCreator::Clear()
{
	for(int i=0; i < MAX_HEARTBEATS; i++)
		m_Beats[i].m_nType = 0;
}
