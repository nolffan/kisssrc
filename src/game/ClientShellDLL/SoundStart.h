// SoundStart.h -- starts the sounds of the engine.
//
// cshell.dll 0x200dc4e0 to 0x200dc8d0. The names are ours.

#ifndef __SOUNDSTART_H__
#define __SOUNDSTART_H__

#include "ClientGlobals.h"

// The size is 0x14.
class SoundStart
{
	public:

					SoundStart();			// 0x200dc4e0
					~SoundStart();			// 0x200dc500
		void		Init();					// 0x200dc510
		void		Term();					// 0x200dc8c0

		void		SetVolume(int nVolume)
		{
			if(nVolume < 0)
				nVolume = 0;
			else if(nVolume > 100)
				nVolume = 100;
			m_nVolume = nVolume;
			g_pClientDE->SetSoundVolume(nVolume);
		}

		DRESULT		m_nResult;				// +0x00: of InitSound
		bool		m_bReverb;				// +0x04: the provider has reverb
		float		m_fReverb;				// +0x08: the volume of the reverb
		bool		m_bInit;				// +0x0c
		int			m_nVolume;				// +0x10: 0 to 100
};

extern SoundStart	*g_pSoundStart;		// 0x201d3104

#endif  // __SOUNDSTART_H__
