// HeartbeatSound.h -- a sound that comes back each second at a player.
//
// cshell.dll 0x20075a80 to 0x20075d00. The names are ours.

#ifndef __HEARTBEATSOUND_H__
#define __HEARTBEATSOUND_H__

#include "SfxMgr.h"
#include "Timer.h"

#define SFX_HEARTBEAT		0x44

#define MAX_HEARTBEATS		32

// The size is 0x20.
struct Heartbeat
{
				Heartbeat()			{m_hObject = 0;}

	int			m_nType;			// +0x00: 0 is free, 1 is the sound chaosbeat.wav
	HLOCALOBJ	m_hObject;			// +0x04
	Timer		m_Timer;			// +0x08
	DBYTE		m_nPlayer;			// +0x1c
};

class HeartbeatCreator : public SfxCreator
{
	public:

						HeartbeatCreator()							// 0x20075af0
		{
			for(int i=0; i < MAX_HEARTBEATS; i++)
				m_Beats[i].m_nType = 0;
		}
						~HeartbeatCreator()		{}					// 0x20075b40

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20075b50
		virtual void	Update(float fTime);						// 0x20075c30
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x20075cd0
		virtual void	Clear();									// 0x20075ce0

		Heartbeat		m_Beats[MAX_HEARTBEATS];	// +0x04
};

#endif  // __HEARTBEATSOUND_H__
