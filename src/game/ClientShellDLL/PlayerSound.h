// PlayerSound.h -- the sounds of the weapons of the players.
//
// cshell.dll 0x200812d0 to 0x20081690. The names are ours.

#ifndef __PLAYERSOUND_H__
#define __PLAYERSOUND_H__

#include "SfxMgr.h"

#define SFX_PLAYERSOUND		0x43

#define MAX_PLAYERSOUNDS	20

#define PLAYERSOUND_LOOP	0x80
#define PLAYERSOUND_STOP	0x40	// only with PLAYERSOUND_LOOP

class PlayerSoundCreator : public SfxCreator
{
	public:

						PlayerSoundCreator()						// 0x20081340
		{
			memset(m_hObjects, 0, sizeof(m_hObjects));
			for(int i=0; i < MAX_PLAYERSOUNDS; i++)
			{
				m_hObjects[i] = 0;
				m_nSounds[i] = -1;
				m_hSounds[i] = 0;
			}
		}
						~PlayerSoundCreator()	{}					// 0x20081380

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20081390
		virtual void	Update(float fTime);						// 0x20081580
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x200815e0
		virtual void	Clear();									// 0x20081640

		HLOCALOBJ		m_hObjects[MAX_PLAYERSOUNDS];	// +0x04
		int				m_nSounds[MAX_PLAYERSOUNDS];	// +0x54
		HSOUNDDE		m_hSounds[MAX_PLAYERSOUNDS];	// +0xa4
};

#endif  // __PLAYERSOUND_H__
