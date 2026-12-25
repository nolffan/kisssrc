// Door.h -- CDoor, the base of all doors.
//
// object.lto 0x10028a60 to 0x10029bd0. The names of the functions and of the members are ours.

#ifndef __DOOR_H__
#define __DOOR_H__

#include "BaseClass.h"
#include "ScriptCommands.h"
#include "SoundState.h"
#include "StrCopy.h"

enum DoorState
{
	DOOR_CLOSED,
	DOOR_OPENING,
	DOOR_OPEN,
	DOOR_CLOSING
};

// The time from the last event.
class ElapsedTime
{
	public:

					ElapsedTime()			{m_fTime = 0.0f;}

		void		Reset()					{m_fTime = 0.0f;}
		void		Add(float fTime)		{m_fTime += fTime;}

		float		m_fTime;
};

// The size is 0x2a8.
class CDoor : public CBaseClass
{
	public:

						CDoor();								// 0x10028bb0
		virtual			~CDoor();								// 0x10028ce0

		DECLARE_GAMECLASS(CDoor)								// 0x10028b50

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x10028d80
		virtual void	InitialUpdate(int nType);							// 0x10029090
		virtual void	Update();											// 0x100291b0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10029970
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10029800
		virtual DBYTE	Unknown25();										// 0x100292b0: can a player use it?

		// These change the state.
		virtual void	StartOpen();							// 0x10029440
		virtual void	EndOpen();								// 0x100294f0
		virtual void	StartClose();							// 0x10029550
		virtual void	EndClose();								// 0x10029570
		virtual void	Reverse();								// 0x100295f0
		virtual void	SetClosed();							// 0x10029620
		virtual void	SetOpen();								// 0x100296b0

		void			SetUseFlag(bool bUse);					// 0x10029240
		bool			IsLocked();								// 0x100292c0
		void			TryLocked(CBaseClass *pUser);			// 0x10029310
		void			StartSound();							// 0x10029420
		void			EndSound();								// 0x10029430
		void			SetState(int nState);					// 0x10029750
		char*			GetName();								// 0x1002bef0

		FixedString<256>	m_PortalName;		// +0x54
		bool			m_bTicket;				// +0x154
		FixedString<128>	m_Name;				// +0x155
		FixedString<128>	m_DoubleDoorName;	// +0x1d5
		FixedString<32>	m_LockName;				// +0x255: a variable of the level
		float			m_fLockLower;			// +0x278
		float			m_fLockUpper;			// +0x27c
		DBYTE			m_bPlayerUse;			// +0x280
		ScriptCommands	*m_pOpenScript;			// +0x284
		bool			m_bOpenScriptOnce;		// +0x288
		bool			m_bNoClip;				// +0x289: when it is not closed
		int				m_nState;				// +0x28c
		ElapsedTime		m_LockedSoundTime;		// +0x290
		ElapsedTime		m_LockedVoiceTime;		// +0x294
		SoundState		*m_pSound;				// +0x298
		bool			m_bOpenScriptPlayed;	// +0x29c
		long			m_nMapMessage;			// +0x2a0
		bool			m_bUseFlag;				// +0x2a4
};

#endif  // __DOOR_H__
