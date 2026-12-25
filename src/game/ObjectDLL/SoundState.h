// SoundState.h -- the sounds of a thing that moves: the start, the loop and the end.
//
// object.lto 0x10043940 to 0x10043ae0, and 0x10102eb0 to 0x10103380. The names are ours.

#ifndef __SOUNDSTATE_H__
#define __SOUNDSTATE_H__

#include "Sound.h"
#include "StrCopy.h"

// The files of the sounds. A sound profile of the level has them.
struct SoundStateFiles
{
					SoundStateFiles(char *pName, char *pStart, char *pLoop, char *pEnd, int nPriority, int nRadius);	// 0x10102eb0

	FixedString<256>	m_Name;
	FixedString<256>	m_Start;			// +0x100
	FixedString<256>	m_Loop;				// +0x200
	FixedString<256>	m_End;				// +0x300
	int				m_nPriority;			// +0x400
	int				m_nRadius;				// +0x404
};

enum SoundStateID
{
	SOUNDSTATE_OFF,
	SOUNDSTATE_START,
	SOUNDSTATE_LOOP,
	SOUNDSTATE_END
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

		void			Save(HMESSAGEWRITE hWrite);		// 0x101032a0
		void			Load(HMESSAGEREAD hRead);		// 0x10103310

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
