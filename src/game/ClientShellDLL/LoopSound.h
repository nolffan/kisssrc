// LoopSound.h -- a sound that the client can stop. Partial.
//
// cshell.dll 0x20082400 to 0x200824b0: the source belongs to the weapons. The
// names are ours.

#ifndef __LOOPSOUND_H__
#define __LOOPSOUND_H__

#include "ClientGlobals.h"
#include "Sound.h"

class LoopSound
{
	public:

						LoopSound();		// 0x20082400
						~LoopSound();		// 0x20082420: stops the sound

		HSOUNDDE		m_hSound;			// +0x00
		bool			m_bUnknown04;		// +0x04
		SoundInfo		m_Info;				// +0x08
};

#endif  // __LOOPSOUND_H__
