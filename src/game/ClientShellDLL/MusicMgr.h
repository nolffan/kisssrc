// MusicMgr.h -- the music. This is only the part that the menus use.
//
// cshell.dll 0x200d8700 to 0x200d9d00. The names are ours.

#ifndef __MUSICMGR_H__
#define __MUSICMGR_H__

#include "ClientGlobals.h"

struct MusicSong
{
	char			*m_pName;				// +0x00
};

// The size is 0x94: what SaveState keeps.
struct MusicState
{
	char			m_Name[0x80];
	int				m_Unknown80;
	MusicSong		*m_pSong;				// +0x84
	int				m_Unknown88;
	int				m_Unknown8c;
	bool			m_bLoop;				// +0x90: not sure
};

class MusicMgr
{
	public:

		int				LoadSong(char *pName, int nFlags);	// 0x200d9550
		void			UnloadSong(char *pName);		// 0x200d9660
		void			Play(char *pName);				// 0x200d9960
		void			Stop();							// 0x200d9980
		void			SetVolume(char nVolume);		// 0x200d99a0
		void			SetLoop(bool bLoop);				// 0x200d9a50: not sure
		void			Pause();						// 0x200d9ad0: not sure
		void			Resume();						// 0x200d9b00: not sure
		void			SaveState(MusicState *pState);	// 0x200d9b50
		bool			RestoreState(MusicState *pState);	// 0x200d9bd0

		int				m_Unknown00[6];
		MusicSong		*m_pCurrent;			// +0x18
};

#endif  // __MUSICMGR_H__
