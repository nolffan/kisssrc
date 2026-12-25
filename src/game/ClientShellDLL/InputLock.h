// InputLock.h -- the reasons why the game does not read the commands, the keys or the mouse.
//
// cshell.dll 0x200d3e50 to 0x200d41c0. The names are ours, but for those of
// the values: the binary has them in a table of texts.

#ifndef __INPUTLOCK_H__
#define __INPUTLOCK_H__

#include "ClientGlobals.h"

// What is locked.
enum InputLockType
{
	IT_COMMANDS,
	IT_KEYS,
	IT_SERVER_COMMANDS,			// with this one the engine sends no commands
	IT_MOUSE,
	NUM_INPUT_LOCKS
};

// The reasons: bits.
#define DISABLE_PAUSE		0x01
#define DISABLE_CINEMATIC	0x02
#define DISABLE_MENU		0x04
#define DISABLE_LOADING		0x08
#define DISABLE_PAMPHLET	0x10

#define MAX_TIMED_LOCKS		16

// A change at a time in the future. The size is 0x10.
struct TimedLock
{
	int				m_nType;			// +0x00: IT_
	DDWORD			m_dwFlags;			// +0x04
	float			m_fTime;			// +0x08
	bool			m_bUsed;			// +0x0c
	bool			m_bUnlock;			// +0x0d
};

// The size is 0x110.
class InputLock
{
	public:

					InputLock();										// 0x200d3e60
		void		Reset();											// 0x200d3f50
		void		Lock(int nType, DDWORD dwFlags, float fDelay);		// 0x200d3f90
		void		Unlock(int nType, DDWORD dwFlags, float fDelay);	// 0x200d4070
		void		Update();											// 0x200d4150

		void		Clear()
		{
			for(int i=0; i < MAX_TIMED_LOCKS; i++)
				m_Timed[i].m_bUsed = false;
			memset(m_dwLocks, 0, sizeof(m_dwLocks));
		}

		DDWORD		m_dwLocks[NUM_INPUT_LOCKS];		// +0x00
		TimedLock	m_Timed[MAX_TIMED_LOCKS];		// +0x10
};

extern InputLock	g_InputLock;		// 0x201d2340

#endif  // __INPUTLOCK_H__
