// SoundState.h -- the sounds of a thing that moves: the start, the loop and the end. Not complete.
//
// object.lto 0x10043940 to 0x10043ae0, and 0x10102f00 to 0x101032a0. The names are ours.

#ifndef __SOUNDSTATE_H__
#define __SOUNDSTATE_H__

#include "Sound.h"

// The files of the sounds. A sound profile of the level has them.
struct SoundStateFiles
{
					SoundStateFiles(char *pName, char *pStart, char *pLoop, char *pEnd, int nPriority, int nRadius);	// 0x10102eb0

	char			m_Name[256];
	char			m_Start[256];			// +0x100
	char			m_Loop[256];			// +0x200
	char			m_End[256];				// +0x300
	float			m_fInnerRadius;			// +0x400
	float			m_fOuterRadius;			// +0x404
};

// The size is 0x154.
class SoundState : public SoundPlayer
{
	public:

						SoundState();					// 0x10102fa0
						~SoundState();					// 0x10102fd0

		void			Setup(HOBJECT hObject, SoundStateFiles *pFiles);	// 0x10102fe0
		char*			GetName();						// 0x10103000
		void			SetObject(HOBJECT hObject);		// 0x10103010
		void			Start();						// 0x10103020
		void			Update(float fTime);			// 0x10103040
		void			End();							// 0x101030b0
		void			Off();							// 0x101030d0
		void			SetState(int nState);			// 0x101030f0

		SoundStateFiles	*m_pFiles;						// +0x140
		HOBJECT			m_hObject;						// +0x144
		int				m_nState;						// +0x148
		float			m_fTime;						// +0x14c
		float			m_fDuration;					// +0x150
};

// The profiles of the level. CreateSoundState gives NULL if there is no profile with the name.
SoundState*		CreateSoundState(HOBJECT hObject, char *pName);		// 0x10043970
void			CacheSoundProfile(char *pName);						// 0x10043a40

#endif  // __SOUNDSTATE_H__
