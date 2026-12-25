// SoundStart.h -- starts the sounds of the engine. This is only the part that the shell uses.
//
// cshell.dll 0x200dc4e0 to 0x200dcb00. The names are ours.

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

		DDWORD		m_Unknown00[5];
};

extern SoundStart	*g_pSoundStart;		// 0x201d3104

#endif  // __SOUNDSTART_H__
