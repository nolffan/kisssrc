// OtherParts.h -- small parts of classes that the menus use, and that other files must have.
//
// Remove a class from this file when its own header is in the tree. The names are ours.

#ifndef __OTHERPARTS_H__
#define __OTHERPARTS_H__

#include "ClientGlobals.h"

// 0x200b73d0. The size is 0x10c.
class CameraSway
{
	public:

		DBYTE			m_Unknown000[0x108];
		bool			m_bStop;				// +0x108: true while the menus are open
};

// 0x2009f5b0. The size is 0x11c.
class HudMgr
{
	public:

		void			ReadKeys();				// 0x2009fa30
};

// 0x2009d890. The size is 0x80.
class WeaponMgr
{
	public:

		void			ReadSlots();			// 0x2009ed40
};

// The sound of the engine. The start of it is at 0x200dc4e0.
class SoundSetup
{
	public:

		void			Init();					// 0x200dc510
		void			Term();					// 0x200dc8c0

		void			SetVolume(int nVolume)
		{
			if(nVolume < 0)
				nVolume = 0;
			else if(nVolume > 100)
				nVolume = 100;
			m_nVolume = nVolume;
			g_pClientDE->SetSoundVolume(nVolume);
		}

		int				m_Unknown00[3];
		bool			m_bReady;				// +0x0c
		int				m_nVolume;				// +0x10: 0 to 100
};

extern SoundSetup	*g_pSoundSetup;		// 0x201d3104

#endif  // __OTHERPARTS_H__
